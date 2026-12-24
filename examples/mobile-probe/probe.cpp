#include "probe.h"

#include "application.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStringDecoder>
#include <QtConcurrentRun>

namespace {

std::optional<QString> decode(const QByteArray &bytes)
{
    QStringDecoder decoder(QStringDecoder::Utf8, QStringDecoder::Flag::Stateless);
    const QString text = decoder.decode(bytes);
    if (decoder.hasError() || text.contains(QChar::Null))
        return std::nullopt;
    return text;
}

} // namespace

Probe::Documents Probe::systemDocuments()
{
    return {[](const QUrl &url) { return nak::readDocument(url, maxBytes); },
            [](const QUrl &url, const QByteArray &bytes) { return nak::exportDocument(url, bytes); }};
}

Probe::Probe(QString draftPath, Documents documents, nak::Notifications &notifications)
    : draftPath_(std::move(draftPath)), documents_(std::move(documents)), notifications_(notifications)
{
    saveTimer_.setSingleShot(true);
    saveTimer_.setInterval(500);
    connect(&saveTimer_, &QTimer::timeout, this, &Probe::commit);
    connect(&job_, &QFutureWatcherBase::finished, this, &Probe::finish);
    connect(&notifications_, &nak::Notifications::permissionChanged, this, &Probe::onPermissionChanged);
    connect(&notifications_, &nak::Notifications::failed, this, &Probe::setError);

    QFile draft(draftPath_);
    if (!draft.exists())
        return;
    const auto text = draft.open(QIODevice::ReadOnly) ? decode(draft.readAll()) : std::nullopt;
    if (!text || draft.error() != QFileDevice::NoError) {
        // Leave the unreadable file in place rather than saving over it.
        draftUnreadable_ = true;
        error_ = tr("The saved draft could not be read. It was left unchanged.");
        return;
    }
    note_ = *text;
    unexported_ = !note_.isEmpty();
}

Probe::~Probe()
{
    job_.waitForFinished();
    commit();
}

void Probe::setNote(const QString &note)
{
    if (note == note_)
        return;
    note_ = note;
    draftChanged_ = true;
    saveTimer_.start();
    emit noteChanged();
    setUnexported(!note_.isEmpty());
    setStatus(Status::Idle);
}

void Probe::commit()
{
    saveTimer_.stop();
    if (!draftChanged_ || draftUnreadable_)
        return;
    if (!QDir().mkpath(QFileInfo(draftPath_).absolutePath())) {
        setError(tr("The draft folder could not be created."));
        return;
    }
    if (const auto error = nak::atomicSave(draftPath_, note_.toUtf8()); !error.isEmpty()) {
        setError(tr("The draft could not be saved: %1").arg(error));
        return;
    }
    draftChanged_ = false;
    setError({});
    if (status_ == Status::Idle)
        setStatus(Status::DraftSaved);
}

void Probe::importDocument(const QUrl &url)
{
    if (busy_)
        return;
    setBusy(true);
    setError({});
    job_.setFuture(QtConcurrent::run([read = documents_.read, url] {
        return Result{read(url), {}, true, {}};
    }));
}

void Probe::exportDocument(const QUrl &url)
{
    if (busy_)
        return;
    // The draft is the copy that survives a failed or interrupted export.
    commit();
    setBusy(true);
    setError({});
    job_.setFuture(QtConcurrent::run([write = documents_.write, url, text = note_] {
        return Result{{}, write(url, text.toUtf8()), false, text};
    }));
}

void Probe::finish()
{
    const auto result = job_.result();
    setBusy(false);
    if (!result.importing) {
        if (!result.error.isEmpty()) {
            setError(tr("Export failed: %1").arg(result.error));
            return;
        }
        // Edits made while the export ran are still unexported.
        setUnexported(note_ != result.exported && !note_.isEmpty());
        setStatus(Status::Exported);
        return;
    }
    if (!result.read.error.isEmpty()) {
        setError(tr("Import failed: %1").arg(result.read.error));
        return;
    }
    const auto text = decode(result.read.bytes);
    if (!text) {
        setError(tr("Import failed: %1").arg(tr("The document is not UTF-8 text.")));
        return;
    }
    // An explicit import replaces an unreadable draft.
    draftUnreadable_ = false;
    setNote(*text);
    commit();
    setUnexported(false);
    setStatus(Status::Imported);
}

void Probe::cancelled()
{
    setError({});
    setStatus(Status::Cancelled);
}

bool Probe::remindersAvailable() const
{
    return notifications_.permission() != nak::Notifications::Permission::Unsupported;
}

void Probe::remind(int seconds, const QString &title, const QString &body)
{
    using Permission = nak::Notifications::Permission;
    setError({});
    const Reminder reminder{seconds, title, body};
    switch (notifications_.permission()) {
    case Permission::Granted:
        schedule(reminder);
        break;
    case Permission::NotDetermined:
        pending_ = reminder;
        setStatus(Status::ReminderPending);
        notifications_.requestPermission();
        break;
    case Permission::Denied:
        setStatus(Status::ReminderDenied);
        break;
    case Permission::Unsupported:
        setError(tr("Reminders are not available on this platform."));
        break;
    }
}

void Probe::cancelReminder()
{
    pending_.reset();
    notifications_.cancel(QStringLiteral("note"));
    setStatus(Status::ReminderCancelled);
}

void Probe::schedule(const Reminder &reminder)
{
    const auto when = QDateTime::currentDateTimeUtc().addSecs(reminder.seconds);
    const auto error = notifications_.schedule(QStringLiteral("note"), reminder.title,
                                               reminder.body, when);
    if (error.isEmpty())
        setStatus(Status::ReminderScheduled);
    else
        setError(error);
}

void Probe::onPermissionChanged()
{
    using Permission = nak::Notifications::Permission;
    emit permissionChanged();
    if (!pending_ || notifications_.permission() == Permission::NotDetermined)
        return;
    const auto reminder = *pending_;
    pending_.reset();
    if (notifications_.permission() == Permission::Granted)
        schedule(reminder);
    else
        setStatus(Status::ReminderDenied);
}

void Probe::setStatus(Status status)
{
    if (status == status_)
        return;
    status_ = status;
    emit statusChanged();
}

void Probe::setError(const QString &error)
{
    if (error == error_)
        return;
    error_ = error;
    emit errorChanged();
}

void Probe::setUnexported(bool unexported)
{
    if (unexported == unexported_)
        return;
    unexported_ = unexported;
    emit unexportedChanged();
}

void Probe::setBusy(bool busy)
{
    if (busy == busy_)
        return;
    busy_ = busy;
    emit busyChanged();
}
