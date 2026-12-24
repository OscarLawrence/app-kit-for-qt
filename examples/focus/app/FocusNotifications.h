#pragma once

#include <QString>

// Injected completion-notification seam. The timer never depends on a desktop
// service: an unavailable notifier leaves the in-app completion state active.
class FocusNotifier
{
public:
    virtual ~FocusNotifier() = default;
    virtual bool available() const = 0;
    virtual bool notify(const QString &title, const QString &body) = 0;
};

class UnavailableNotifier final : public FocusNotifier
{
public:
    bool available() const override { return false; }
    bool notify(const QString &, const QString &) override { return false; }
};

class DesktopNotifier final : public FocusNotifier
{
public:
    bool available() const override;
    bool notify(const QString &title, const QString &body) override;
};
