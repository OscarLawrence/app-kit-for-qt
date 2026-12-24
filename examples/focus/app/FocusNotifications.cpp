#include "FocusNotifications.h"

#include <QtGlobal>

#if defined(Q_OS_LINUX) && defined(FOCUS_HAS_FREEDESKTOP_NOTIFICATIONS)
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QStringList>
#include <QVariantMap>
#endif

bool DesktopNotifier::available() const
{
#if defined(Q_OS_LINUX) && defined(FOCUS_HAS_FREEDESKTOP_NOTIFICATIONS)
    const QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected() || !bus.interface())
        return false;
    const QDBusReply<bool> registered =
        bus.interface()->isServiceRegistered(QStringLiteral("org.freedesktop.Notifications"));
    return registered.isValid() && registered.value();
#else
    return false;
#endif
}

bool DesktopNotifier::notify(const QString &title, const QString &body)
{
#if defined(Q_OS_LINUX) && defined(FOCUS_HAS_FREEDESKTOP_NOTIFICATIONS)
    if (!available())
        return false;
    QDBusMessage message = QDBusMessage::createMethodCall(
        QStringLiteral("org.freedesktop.Notifications"),
        QStringLiteral("/org/freedesktop/Notifications"),
        QStringLiteral("org.freedesktop.Notifications"),
        QStringLiteral("Notify"));
    message << QStringLiteral("Focus") << 0u << QStringLiteral("dev.nativeappkit.Focus")
            << title << body << QStringList{} << QVariantMap{} << 5000;
    return QDBusConnection::sessionBus().send(message);
#else
    Q_UNUSED(title)
    Q_UNUSED(body)
    return false;
#endif
}
