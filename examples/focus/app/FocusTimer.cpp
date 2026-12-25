#include "FocusTimer.h"

FocusTimer::FocusTimer(FocusClock &clock, FocusNotifier &notifier,
                       const QString &statePath, QObject *parent)
    : QObject(parent), clock_(clock), notifier_(notifier), store_(statePath)
{
    timer_.setInterval(250);
    connect(&timer_, &QTimer::timeout, this, &FocusTimer::reconcile);
    notificationsAvailable_ = notifier_.available();

    QString error;
    const FocusSnapshot snapshot = store_.load(&error);
    if (!error.isEmpty())
        storageError_ = tr("Could not read timer state (%1).").arg(error);
    applySnapshot(snapshot);
    if (status_ == Status::Running) {
        reconcile();
        updateTimer();
    }
}

qint64 FocusTimer::remainingSeconds() const
{
    return (remainingMs_ + 999) / 1000;
}

qint64 FocusTimer::phaseDurationMs(Phase phase) const
{
    return qint64(phase == Phase::Focus ? focusMinutes_ : breakMinutes_) * 60000;
}

void FocusTimer::applySnapshot(const FocusSnapshot &snapshot)
{
    focusMinutes_ = validFocusMinutes(snapshot.focusMinutes)
        ? snapshot.focusMinutes : focusDefaultMinutes;
    breakMinutes_ = validFocusMinutes(snapshot.breakMinutes)
        ? snapshot.breakMinutes : breakDefaultMinutes;
    phase_ = snapshot.phase == FocusPhase::Break ? Phase::Break : Phase::Focus;
    status_ = snapshot.status == FocusStatus::Running ? Status::Running
        : snapshot.status == FocusStatus::Paused ? Status::Paused : Status::Idle;
    remainingMs_ = snapshot.remainingMs;
    deadlineMs_ = 0;

    if (status_ == Status::Idle) {
        phase_ = Phase::Focus;
        remainingMs_ = phaseDurationMs(phase_);
        return;
    }
    if (status_ == Status::Paused) {
        const qint64 maximum = phaseDurationMs(phase_);
        if (remainingMs_ <= 0 || remainingMs_ > maximum) {
            phase_ = Phase::Focus;
            status_ = Status::Idle;
            remainingMs_ = phaseDurationMs(phase_);
        }
        return;
    }

    if (!snapshot.hasClockReference) {
        status_ = Status::Paused;
        return;
    }

    const qint64 nowMono = clock_.monotonicMs();
    const qint64 nowWall = clock_.wallClockMs();
    const QString bootId = clock_.bootId();
    const bool bootKnown = !snapshot.bootId.isEmpty() && !bootId.isEmpty();
    const qint64 monoDelta = nowMono - snapshot.savedMonotonicMs;
    const qint64 wallDelta = nowWall - snapshot.savedWallClockMs;

    qint64 elapsed = 0;
    if (bootKnown && snapshot.bootId == bootId) {
        // Suspend-inclusive monotonic time on the same boot. Wall-clock changes
        // while running or closed do not alter the session.
        elapsed = qMax<qint64>(0, monoDelta);
    } else if (bootKnown) {
        // Different boot: the monotonic epoch restarted. Reconcile with the
        // persisted wall clock and never add time if the clock moved backward.
        elapsed = qMax<qint64>(0, wallDelta);
    } else if (nowMono >= snapshot.savedMonotonicMs) {
        elapsed = monoDelta;
    } else {
        // Without a boot token, a downward monotonic reset indicates reboot.
        elapsed = qMax<qint64>(0, wallDelta);
    }
    // Keep elapsed time past the deadline so reconcile() processes transitions
    // in order with the exact overflow into the next phase.
    deadlineMs_ = nowMono + snapshot.remainingMs - elapsed;
}

bool FocusTimer::setFocusMinutes(int minutes)
{
    if (!validFocusMinutes(minutes)) {
        setDurationError(tr("Durations must be between %1 and %2 minutes.")
                             .arg(focusMinMinutes).arg(focusMaxMinutes));
        return false;
    }
    if (status_ != Status::Idle) {
        setDurationError(tr("Reset the timer before changing durations."));
        return false;
    }
    if (focusMinutes_ == minutes) {
        setDurationError({});
        return true;
    }
    focusMinutes_ = minutes;
    remainingMs_ = phaseDurationMs(Phase::Focus);
    setDurationError({});
    emit durationsChanged();
    emit remainingChanged();
    persist();
    return true;
}

bool FocusTimer::setBreakMinutes(int minutes)
{
    if (!validFocusMinutes(minutes)) {
        setDurationError(tr("Durations must be between %1 and %2 minutes.")
                             .arg(focusMinMinutes).arg(focusMaxMinutes));
        return false;
    }
    if (status_ != Status::Idle) {
        setDurationError(tr("Reset the timer before changing durations."));
        return false;
    }
    if (breakMinutes_ == minutes) {
        setDurationError({});
        return true;
    }
    breakMinutes_ = minutes;
    setDurationError({});
    emit durationsChanged();
    persist();
    return true;
}

void FocusTimer::start()
{
    if (status_ == Status::Running)
        return;
    if (status_ == Status::Idle)
        remainingMs_ = phaseDurationMs(phase_);
    const qint64 now = clock_.monotonicMs();
    deadlineMs_ = now + remainingMs_;
    status_ = Status::Running;
    if (hasCompletion_) {
        hasCompletion_ = false;
        emit completionChanged();
    }
    setDurationError({});
    emit statusChanged();
    updateTimer();
    persist();
}

void FocusTimer::pause()
{
    if (status_ != Status::Running)
        return;
    reconcile();
    if (status_ != Status::Running)
        return;
    const qint64 now = clock_.monotonicMs();
    const qint64 left = qMax<qint64>(0, deadlineMs_ - now);
    if (remainingMs_ != left) {
        remainingMs_ = left;
        emit remainingChanged();
    }
    status_ = Status::Paused;
    deadlineMs_ = 0;
    updateTimer();
    emit statusChanged();
    persist();
}

void FocusTimer::reset()
{
    timer_.stop();
    const bool hadCompletion = hasCompletion_;
    phase_ = Phase::Focus;
    status_ = Status::Idle;
    remainingMs_ = phaseDurationMs(Phase::Focus);
    deadlineMs_ = 0;
    hasCompletion_ = false;
    setDurationError({});
    if (hadCompletion)
        emit completionChanged();
    emit phaseChanged();
    emit statusChanged();
    emit remainingChanged();
    persist();
}

void FocusTimer::reconcile()
{
    if (status_ != Status::Running)
        return;
    const qint64 now = clock_.monotonicMs();
    bool phaseChangedFlag = false;
    bool statusChangedFlag = false;
    bool remainingChangedFlag = false;
    bool transitioned = false;

    while (status_ == Status::Running) {
        const qint64 left = deadlineMs_ - now;
        if (left > 0) {
            if (remainingMs_ != left) {
                remainingMs_ = left;
                remainingChangedFlag = true;
            }
            break;
        }
        const Phase completed = phase_;
        const qint64 overflow = -left;
        transitioned = true;
        hasCompletion_ = true;
        lastCompletedPhase_ = completed;
        emit completionChanged();
        emit phaseCompleted(completed);
        deliverNotification(completed);
        if (completed == Phase::Focus) {
            phase_ = Phase::Break;
            phaseChangedFlag = true;
            remainingMs_ = phaseDurationMs(Phase::Break);
            remainingChangedFlag = true;
            deadlineMs_ = now + remainingMs_ - overflow;
        } else {
            phase_ = Phase::Focus;
            phaseChangedFlag = true;
            status_ = Status::Idle;
            statusChangedFlag = true;
            remainingMs_ = phaseDurationMs(Phase::Focus);
            remainingChangedFlag = true;
            deadlineMs_ = 0;
            break;
        }
    }

    if (phaseChangedFlag)
        emit phaseChanged();
    if (statusChangedFlag) {
        emit statusChanged();
        updateTimer();
    }
    if (remainingChangedFlag)
        emit remainingChanged();
    if (transitioned)
        persist();
}

void FocusTimer::updateTimer()
{
    if (status_ == Status::Running) {
        if (!timer_.isActive())
            timer_.start();
    } else {
        timer_.stop();
    }
}

void FocusTimer::persist()
{
    if (!store_.hasPath()) {
        setStorageError({});
        return;
    }
    FocusSnapshot snapshot;
    snapshot.focusMinutes = focusMinutes_;
    snapshot.breakMinutes = breakMinutes_;
    snapshot.phase = phase_ == Phase::Break ? FocusPhase::Break : FocusPhase::Focus;
    snapshot.status = status_ == Status::Running ? FocusStatus::Running
        : status_ == Status::Paused ? FocusStatus::Paused : FocusStatus::Idle;
    if (status_ == Status::Running) {
        snapshot.savedMonotonicMs = clock_.monotonicMs();
        snapshot.savedWallClockMs = clock_.wallClockMs();
        snapshot.bootId = clock_.bootId();
        snapshot.hasClockReference = true;
        snapshot.remainingMs = qMax<qint64>(0, deadlineMs_ - snapshot.savedMonotonicMs);
    } else {
        snapshot.remainingMs = remainingMs_;
    }
    QString error;
    if (store_.save(snapshot, &error))
        setStorageError({});
    else
        setStorageError(tr("Could not save timer state (%1).").arg(error));
}

void FocusTimer::refreshNotificationAvailability()
{
    const bool available = notifier_.available();
    if (available == notificationsAvailable_)
        return;
    notificationsAvailable_ = available;
    emit notificationsAvailableChanged();
}

void FocusTimer::reportNotificationError(const QString &error)
{
    if (notificationError_ == error)
        return;
    notificationError_ = error;
    emit notificationErrorChanged();
}

void FocusTimer::deliverNotification(Phase completed)
{
    refreshNotificationAvailability();
    if (!notificationsAvailable_)
        return;
    const QString title = completed == Phase::Focus
        ? tr("Focus complete") : tr("Break complete");
    const QString body = completed == Phase::Focus
        ? tr("Time for a break.") : tr("Ready to focus again.");
    notifier_.notify(title, body);
}

void FocusTimer::setDurationError(const QString &error)
{
    if (durationError_ == error)
        return;
    durationError_ = error;
    emit durationErrorChanged();
}

void FocusTimer::setStorageError(const QString &error)
{
    if (storageError_ == error)
        return;
    storageError_ = error;
    emit storageErrorChanged();
}
