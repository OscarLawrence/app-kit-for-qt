#pragma once

#include <QDateTime>
#include <QObject>

#include <memory>

namespace nak {

// Local notifications, which Qt does not provide. Delivery is best effort: the
// system may delay, group or drop it, and an app must stay usable without it.
class Notifications : public QObject
{
    Q_OBJECT

public:
    enum class Permission { Unsupported, NotDetermined, Granted, Denied };
    Q_ENUM(Permission)

    using QObject::QObject;

    // The last known state. refresh() re-reads it; the user can change it in
    // system settings at any time.
    virtual Permission permission() const = 0;
    virtual void refresh() = 0;
    virtual void requestPermission() = 0;
    // Replaces any pending notification with the same id. Returns an immediate
    // error; a later rejection arrives through failed().
    [[nodiscard]] virtual QString schedule(const QString &id, const QString &title,
                                           const QString &body, const QDateTime &when) = 0;
    virtual void cancel(const QString &id) = 0;

signals:
    void permissionChanged();
    void failed(const QString &error);
};

// The Android or iOS service, or one reporting Unsupported elsewhere.
[[nodiscard]] std::unique_ptr<Notifications> createNotifications();

} // namespace nak
