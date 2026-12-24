#include "FocusStore.h"

#include <QDir>
#include <QFileInfo>
#include <QSettings>

namespace {

qint64 durationMs(int minutes)
{
    return qint64(minutes) * 60000;
}

int readMinutes(const QSettings &settings, const char *key, int fallback)
{
    bool ok = false;
    const int value = settings.value(QString::fromLatin1(key)).toInt(&ok);
    return ok && validFocusMinutes(value) ? value : fallback;
}

QString statusName(FocusStatus status)
{
    switch (status) {
    case FocusStatus::Running:
        return QStringLiteral("running");
    case FocusStatus::Paused:
        return QStringLiteral("paused");
    case FocusStatus::Idle:
        break;
    }
    return QStringLiteral("idle");
}

} // namespace

bool validFocusMinutes(int minutes)
{
    return minutes >= focusMinMinutes && minutes <= focusMaxMinutes;
}

FocusStore::FocusStore(QString path) : m_path(std::move(path)) {}

FocusSnapshot FocusStore::load(QString *error) const
{
    FocusSnapshot result;
    if (m_path.isEmpty())
        return result;

    QSettings settings(m_path, QSettings::IniFormat);
    settings.sync();
    if (settings.status() != QSettings::NoError) {
        if (error)
            *error = QStringLiteral("read-status-%1").arg(static_cast<int>(settings.status()));
        return result;
    }

    result.focusMinutes = readMinutes(settings, "focusMinutes", focusDefaultMinutes);
    result.breakMinutes = readMinutes(settings, "breakMinutes", breakDefaultMinutes);
    result.phase = settings.value(QStringLiteral("phase")).toString() == QStringLiteral("break")
        ? FocusPhase::Break : FocusPhase::Focus;

    const QString status = settings.value(QStringLiteral("status")).toString();
    const auto resetToIdle = [&result] {
        result.phase = FocusPhase::Focus;
        result.status = FocusStatus::Idle;
        result.remainingMs = durationMs(result.focusMinutes);
        result.savedMonotonicMs = 0;
        result.savedWallClockMs = 0;
        result.bootId.clear();
        result.hasClockReference = false;
    };
    if (status != QStringLiteral("running") && status != QStringLiteral("paused")) {
        resetToIdle();
        return result;
    }

    const qint64 phaseDuration = durationMs(result.phase == FocusPhase::Focus
        ? result.focusMinutes : result.breakMinutes);
    bool remainingOk = false;
    const qint64 remaining = settings.value(QStringLiteral("remainingMs")).toLongLong(&remainingOk);
    if (!remainingOk || remaining <= 0 || remaining > phaseDuration) {
        resetToIdle();
        return result;
    }
    result.remainingMs = remaining;

    if (status == QStringLiteral("paused")) {
        result.status = FocusStatus::Paused;
        return result;
    }

    bool monoOk = false;
    bool wallOk = false;
    const qint64 savedMono = settings.value(QStringLiteral("savedMonotonicMs")).toLongLong(&monoOk);
    const qint64 savedWall = settings.value(QStringLiteral("savedWallClockMs")).toLongLong(&wallOk);
    if (!monoOk || !wallOk || savedMono < 0 || savedWall < 0) {
        // A running state without usable clock references stays paused at the
        // saved remaining time rather than guessing elapsed time.
        result.status = FocusStatus::Paused;
        return result;
    }
    result.status = FocusStatus::Running;
    result.savedMonotonicMs = savedMono;
    result.savedWallClockMs = savedWall;
    result.bootId = settings.value(QStringLiteral("bootId")).toString();
    result.hasClockReference = true;
    return result;
}

bool FocusStore::save(const FocusSnapshot &snapshot, QString *error) const
{
    if (m_path.isEmpty())
        return true;
    if (!validFocusMinutes(snapshot.focusMinutes) || !validFocusMinutes(snapshot.breakMinutes)) {
        if (error)
            *error = QStringLiteral("invalid-duration");
        return false;
    }

    const QString directory = QFileInfo(m_path).absolutePath();
    if (!directory.isEmpty() && !QDir().mkpath(directory)) {
        if (error)
            *error = QStringLiteral("create-directory");
        return false;
    }

    QSettings settings(m_path, QSettings::IniFormat);
    settings.setAtomicSyncRequired(true);
    settings.sync();
    if (settings.status() != QSettings::NoError) {
        if (error)
            *error = QStringLiteral("write-status-%1").arg(static_cast<int>(settings.status()));
        return false;
    }
    settings.setValue(QStringLiteral("focusMinutes"), snapshot.focusMinutes);
    settings.setValue(QStringLiteral("breakMinutes"), snapshot.breakMinutes);
    settings.setValue(QStringLiteral("phase"),
                      snapshot.phase == FocusPhase::Break ? QStringLiteral("break") : QStringLiteral("focus"));
    settings.setValue(QStringLiteral("status"), statusName(snapshot.status));
    settings.setValue(QStringLiteral("remainingMs"), snapshot.remainingMs);
    settings.setValue(QStringLiteral("savedMonotonicMs"), snapshot.savedMonotonicMs);
    settings.setValue(QStringLiteral("savedWallClockMs"), snapshot.savedWallClockMs);
    settings.setValue(QStringLiteral("bootId"), snapshot.bootId);
    settings.sync();
    if (settings.status() != QSettings::NoError) {
        if (error)
            *error = QStringLiteral("write-status-%1").arg(static_cast<int>(settings.status()));
        return false;
    }
    return true;
}
