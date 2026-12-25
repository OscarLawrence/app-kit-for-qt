#include "FocusClock.h"
#include "FocusReminders.h"
#include "FocusTimer.h"
#include "application.h"
#include "mobile_appearance.h"

#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <cstdlib>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    nak::AppIdentity{QStringLiteral("nativeappkit.dev"), QStringLiteral("nativeappkit.dev"),
                     QStringLiteral("focus"), QStringLiteral("Focus"),
                     QStringLiteral(STARTER_VERSION), QStringLiteral("dev.nativeappkit.Focus")}.apply(app);

    const auto notifications = nak::createNotifications();
    SystemClock clock;
    ScheduledNotifier notifier(*notifications);
    FocusTimer timer(clock, notifier,
                     QDir(nak::AppPaths::current().config).filePath(QStringLiteral("session.ini")));
    FocusReminders reminders(timer, *notifications);
    // Catch up as soon as the app returns, without waiting for the next tick.
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &timer,
                     [&timer](Qt::ApplicationState state) {
                         if (state == Qt::ApplicationActive) {
                             timer.reconcile();
                             timer.refreshNotificationAvailability();
                         }
                     });

    nak::MobileAppearance appearance(QStringLiteral("focus"));
    QQmlApplicationEngine engine;
    QObject::connect(&appearance.language, &nak::UiLanguage::changed, &engine,
                     &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("timer"), QVariant::fromValue(&timer)},
        {QStringLiteral("theme"), QVariant::fromValue(&appearance.theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&appearance.language)}
    });
    engine.loadFromModule("Focus.App", "Main");
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}
