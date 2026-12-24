#pragma once

#include "FocusClock.h"
#include "FocusNotifications.h"

#include <QList>
#include <QString>

struct FakeClock final : FocusClock {
    qint64 monotonic = 1000000;
    qint64 wall = 1700000000000;
    QString boot = QStringLiteral("boot-a");

    qint64 monotonicMs() const override { return monotonic; }
    qint64 wallClockMs() const override { return wall; }
    QString bootId() const override { return boot; }

    void advance(qint64 ms)
    {
        monotonic += ms;
        wall += ms;
    }

    void advanceMonotonic(qint64 ms) { monotonic += ms; }
    void advanceWall(qint64 ms) { wall += ms; }

    void reboot(qint64 wallAdvance, qint64 newMonotonic = 5000)
    {
        boot = QStringLiteral("boot-b");
        monotonic = newMonotonic;
        wall += wallAdvance;
    }
};

struct FakeNotifier final : FocusNotifier {
    struct Message {
        QString title;
        QString body;
    };

    bool isAvailable = true;
    bool succeed = true;
    QList<Message> messages;

    bool available() const override { return isAvailable; }

    bool notify(const QString &title, const QString &body) override
    {
        messages.append({title, body});
        return succeed;
    }
};
