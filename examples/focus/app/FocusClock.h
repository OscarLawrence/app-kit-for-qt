#pragma once

#include <QString>
#include <QtGlobal>

// Injected time source. monotonicMs() includes time spent suspended where the
// platform offers a suspend-inclusive clock; wallClockMs() is only used to
// reconcile a persisted running session across a reboot.
class FocusClock
{
public:
    virtual ~FocusClock() = default;
    virtual qint64 monotonicMs() const = 0;
    virtual qint64 wallClockMs() const = 0;
    virtual QString bootId() const = 0;
};

class SystemClock final : public FocusClock
{
public:
    qint64 monotonicMs() const override;
    qint64 wallClockMs() const override;
    QString bootId() const override;
};
