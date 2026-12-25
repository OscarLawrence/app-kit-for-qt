#include "Backend.h"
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
                     QStringLiteral("image-converter"), QStringLiteral("Image Converter"),
                     QStringLiteral(STARTER_VERSION), QStringLiteral("dev.nativeappkit.ImageConverter")}.apply(app);

    Backend backend;
    backend.useSession(QDir(nak::AppPaths::current().data).filePath(QStringLiteral("session")));

    nak::MobileAppearance appearance(QStringLiteral("image-converter"));
    QQmlApplicationEngine engine;
    QObject::connect(&appearance.language, &nak::UiLanguage::changed, &engine,
                     &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("backend"), QVariant::fromValue(&backend)},
        {QStringLiteral("theme"), QVariant::fromValue(&appearance.theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&appearance.language)}
    });
    engine.loadFromModule("ImageConverter.App", "Main");
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}
