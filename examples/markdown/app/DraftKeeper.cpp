#include "DraftKeeper.h"
#include "Backend.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

DraftKeeper::DraftKeeper(Backend &backend, QString path, QObject *parent)
    : QObject(parent), backend_(backend), path_(std::move(path))
{
    delay_.setSingleShot(true);
    delay_.setInterval(1000);
    connect(&delay_, &QTimer::timeout, this, &DraftKeeper::commit);
    const auto later = [this] {
        if (!delay_.isActive())
            delay_.start();
    };
    connect(&backend_, &Backend::contentsEdited, this, later);
    connect(&backend_, &Backend::documentReplaced, this, &DraftKeeper::commit);
    connect(&backend_, &Backend::pathChanged, this, later);
    connect(&backend_, &Backend::dirtyChanged, this, later);
}

void DraftKeeper::restore()
{
    QFile file(path_);
    if (!file.exists()) {
        writable_ = true;
        return;
    }
    QJsonObject stored;
    if (file.open(QIODevice::ReadOnly))
        stored = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    const bool complete = stored.value(u"text").isString() && stored.value(u"exported").isString();
    if (complete
        && backend_.restoreDraft({stored.value(u"text").toString(),
                                  QByteArray::fromBase64(stored.value(u"exported").toString().toLatin1()),
                                  stored.value(u"location").toString(),
                                  stored.value(u"name").toString()})) {
        writable_ = true;
        return;
    }
    // Keep the unreadable bytes aside; never save over them.
    const auto aside = path_ + QStringLiteral(".damaged-%1").arg(QDateTime::currentMSecsSinceEpoch());
    writable_ = file.rename(aside);
    backend_.reportError(tr("The saved draft could not be read. It was left unchanged."));
}

void DraftKeeper::commit()
{
    delay_.stop();
    if (!writable_)
        return;
    const auto draft = backend_.draft();
    const QJsonObject stored{{QStringLiteral("text"), draft.text},
                             {QStringLiteral("exported"), QString::fromLatin1(draft.savedBytes.toBase64())},
                             {QStringLiteral("location"), draft.location},
                             {QStringLiteral("name"), draft.name}};
    const auto bytes = QJsonDocument(stored).toJson(QJsonDocument::Compact);
    QSaveFile file(path_);
    if (!QDir().mkpath(QFileInfo(path_).absolutePath()) || !file.open(QIODevice::WriteOnly)
        || file.write(bytes) != bytes.size() || !file.commit())
        backend_.reportError(tr("The draft could not be saved: %1").arg(file.errorString()));
}
