#include "FocusReminders.h"
#include "FocusTimer.h"

#include <QDateTime>

namespace {
const auto focusEnd = QStringLiteral("focus-end");
const auto breakEnd = QStringLiteral("break-end");
}

FocusReminders::FocusReminders(FocusTimer &timer, nak::Notifications &notifications, QObject *parent)
    : QObject(parent), timer_(timer), notifications_(notifications)
{
    connect(&timer_, &FocusTimer::statusChanged, this, &FocusReminders::sync);
    connect(&notifications_, &nak::Notifications::permissionChanged, this, [this] {
        timer_.refreshNotificationAvailability();
        sync();
    });
    connect(&notifications_, &nak::Notifications::failed, &timer_, &FocusTimer::reportNotificationError);
    sync();
}

void FocusReminders::sync()
{
    using Permission = nak::Notifications::Permission;
    if (timer_.status() != FocusTimer::Running) {
        // A break that ran out leaves the timer idle. Its notification may still
        // be on its way (the system delivers late), so only a pause or reset cancels.
        if (timer_.status() == FocusTimer::Idle && timer_.hasCompletion())
            return;
        timer_.reportNotificationError({});
        notifications_.cancel(focusEnd);
        notifications_.cancel(breakEnd);
        return;
    }
    if (notifications_.permission() == Permission::NotDetermined && !asked_) {
        asked_ = true;
        notifications_.requestPermission();
    }
    if (notifications_.permission() != Permission::Granted)
        return;

    timer_.reportNotificationError({});
    qint64 remaining = timer_.remainingMs();
    if (timer_.phase() == FocusTimer::Focus) {
        schedule(focusEnd, FocusTimer::tr("Focus complete"), FocusTimer::tr("Time for a break."), remaining);
        remaining += qint64(timer_.breakMinutes()) * 60000;
    }
    schedule(breakEnd, FocusTimer::tr("Break complete"), FocusTimer::tr("Ready to focus again."), remaining);
}

void FocusReminders::schedule(const QString &id, const QString &title, const QString &body, qint64 inMs)
{
    const auto error = notifications_.schedule(id, title, body,
                                               QDateTime::currentDateTimeUtc().addMSecs(inMs));
    if (!error.isEmpty())
        timer_.reportNotificationError(error);
}
