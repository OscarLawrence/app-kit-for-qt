#include "counter.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <cstdlib>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("Native App Kit"));
    app.setOrganizationDomain(QStringLiteral("nativeappkit.dev"));
    app.setApplicationName(QStringLiteral("counter"));
    app.setApplicationDisplayName(QGuiApplication::tr("Counter"));
    app.setApplicationVersion(QStringLiteral(COUNTER_VERSION));
    app.setDesktopFileName(QStringLiteral("dev.nativeappkit.Counter"));

    Counter counter;
    QQmlApplicationEngine engine;
    engine.setInitialProperties({{QStringLiteral("counter"), QVariant::fromValue(&counter)}});
    engine.loadFromModule("NativeAppKit.Counter", "Main");
    if (engine.rootObjects().isEmpty())
        return EXIT_FAILURE;

    return app.exec();
}
