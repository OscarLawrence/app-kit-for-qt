#include "system_ui.h"

#include <QtGlobal>

#ifdef Q_OS_ANDROID
#include <QCoreApplication>
#include <QJniEnvironment>
#include <QJniObject>
#endif

namespace nak {

double systemTextScale()
{
#ifdef Q_OS_ANDROID
    const QJniObject context = QNativeInterface::QAndroidApplication::context();
    const auto configuration = context
        .callObjectMethod("getResources", "()Landroid/content/res/Resources;")
        .callObjectMethod("getConfiguration", "()Landroid/content/res/Configuration;");
    const float scale = configuration.isValid() ? configuration.getField<jfloat>("fontScale") : 1.0f;
    if (!QJniEnvironment().checkAndClearExceptions() && scale > 0)
        return double(scale);
#endif
    return 1.0;
}

void setSystemBarsForBackground(bool lightBackground)
{
#ifdef Q_OS_ANDROID
    if (QNativeInterface::QAndroidApplication::sdkVersion() < 30)
        return;
    QNativeInterface::QAndroidApplication::runOnAndroidMainThread([lightBackground] {
        const QJniObject activity = QNativeInterface::QAndroidApplication::context();
        const auto window = activity.callObjectMethod("getWindow", "()Landroid/view/Window;");
        if (!window.isValid())
            return;
        // Otherwise a three-button navigation bar keeps the activity theme's
        // light backing instead of showing the app background.
        window.callMethod<void>("setNavigationBarContrastEnforced", "(Z)V", jboolean(false));
        const auto controller = window.callObjectMethod(
            "getInsetsController", "()Landroid/view/WindowInsetsController;");
        // APPEARANCE_LIGHT_STATUS_BARS | APPEARANCE_LIGHT_NAVIGATION_BARS
        constexpr jint mask = 8 | 16;
        if (controller.isValid())
            controller.callMethod<void>("setSystemBarsAppearance", "(II)V",
                                        lightBackground ? mask : 0, mask);
        QJniEnvironment().checkAndClearExceptions();
    });
#else
    Q_UNUSED(lightBackground);
#endif
}

} // namespace nak
