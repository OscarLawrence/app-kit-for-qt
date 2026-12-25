#pragma once

#include "FocusNotifications.h"
#include "notifications.h"

#include <QObject>

class FocusTimer;

// On mobile the process is suspended in the background, so completion cannot be
// announced when it happens. The system is told the phase end times up front.
class ScheduledNotifier final : public FocusNotifier
{
public:
    explicit ScheduledNotifier(const nak::Notifications &notifications) : notifications_(notifications) {}

    bool available() const override
    {
        return notifications_.permission() == nak::Notifications::Permission::Granted;
    }
    // Already scheduled by FocusReminders.
    bool notify(const QString &, const QString &) override { return true; }

private:
    const nak::Notifications &notifications_;
};

// Keeps the pending system notifications in step with the timer. Delivery is
// best effort and the timer never depends on it.
class FocusReminders final : public QObject
{
    Q_OBJECT

public:
    FocusReminders(FocusTimer &timer, nak::Notifications &notifications, QObject *parent = nullptr);

private:
    void sync();
    void schedule(const QString &id, const QString &title, const QString &body, qint64 inMs);

    FocusTimer &timer_;
    nak::Notifications &notifications_;
    bool asked_ = false;
};
