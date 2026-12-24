#include "notifications.h"

#include <QCoreApplication>
#include <QGuiApplication>
#include <QJniEnvironment>
#include <QJniObject>

namespace nak {
namespace {

constexpr auto javaClass = "dev/nativeappkit/kit/Notifications";

class AndroidNotifications final : public Notifications
{
public:
    AndroidNotifications()
    {
        // The permission dialog and system settings both return through Active.
        connect(qGuiApp, &QGuiApplication::applicationStateChanged, this,
                [this](Qt::ApplicationState state) {
                    if (state == Qt::ApplicationActive)
                        refresh();
                });
        refresh();
    }

    Permission permission() const override { return permission_; }

    void refresh() override
    {
        const auto context = QNativeInterface::QAndroidApplication::context();
        const jint value = QJniObject::callStaticMethod<jint>(
            javaClass, "permission", "(Landroid/content/Context;)I", context.object<jobject>());
        QJniEnvironment environment;
        const auto next = environment.checkAndClearExceptions() ? Permission::Unsupported
            : value == 1 ? Permission::Granted
            : value == 2 ? Permission::Denied : Permission::NotDetermined;
        if (next != permission_) {
            permission_ = next;
            emit permissionChanged();
        }
    }

    void requestPermission() override
    {
        QNativeInterface::QAndroidApplication::runOnAndroidMainThread([] {
            const auto context = QNativeInterface::QAndroidApplication::context();
            QJniObject::callStaticMethod<void>(
                javaClass, "request", "(Landroid/content/Context;)V", context.object<jobject>());
            QJniEnvironment().checkAndClearExceptions();
        }).waitForFinished();
        // Not refreshed here: the dialog is still open. Its answer is read when
        // the app becomes active again.
    }

    QString schedule(const QString &id, const QString &title, const QString &body,
                     const QDateTime &when) override
    {
        const auto context = QNativeInterface::QAndroidApplication::context();
        const auto error = QJniObject::callStaticObjectMethod(
            javaClass, "schedule",
            "(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;J)"
            "Ljava/lang/String;",
            context.object<jobject>(), QJniObject::fromString(id).object<jstring>(),
            QJniObject::fromString(title).object<jstring>(),
            QJniObject::fromString(body).object<jstring>(), jlong(when.toMSecsSinceEpoch()));
        if (QJniEnvironment().checkAndClearExceptions())
            return QCoreApplication::translate("Notifications", "The notification could not be scheduled.");
        return error.toString();
    }

    void cancel(const QString &id) override
    {
        const auto context = QNativeInterface::QAndroidApplication::context();
        QJniObject::callStaticMethod<void>(
            javaClass, "cancel", "(Landroid/content/Context;Ljava/lang/String;)V",
            context.object<jobject>(), QJniObject::fromString(id).object<jstring>());
        QJniEnvironment().checkAndClearExceptions();
    }

private:
    Permission permission_ = Permission::NotDetermined;
};

} // namespace

std::unique_ptr<Notifications> createNotifications()
{
    return std::make_unique<AndroidNotifications>();
}

} // namespace nak
