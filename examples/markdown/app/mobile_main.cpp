#include "Backend.h"
#include "DraftKeeper.h"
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
                     QStringLiteral("markdown"), QStringLiteral("Markdown"),
                     QStringLiteral(STARTER_VERSION), QStringLiteral("dev.nativeappkit.Markdown")}.apply(app);

    Picker picker(true, true);
    Backend backend(picker, pickedDocuments());
    DraftKeeper draft(backend, QDir(nak::AppPaths::current().data).filePath(QStringLiteral("draft.json")));

    nak::MobileAppearance appearance(QStringLiteral("markdown"));
    QQmlApplicationEngine engine;
    QObject::connect(&appearance.language, &nak::UiLanguage::changed, &engine,
                     &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("backend"), QVariant::fromValue(&backend)},
        {QStringLiteral("picker"), QVariant::fromValue(&picker)},
        {QStringLiteral("theme"), QVariant::fromValue(&appearance.theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&appearance.language)}
    });
    engine.loadFromModule("Markdown.App", "Main");
    if (engine.rootObjects().isEmpty())
        return EXIT_FAILURE;
    draft.restore();
    nak::onLeavingForeground(app, &draft, [&draft] { draft.commit(); });
    QObject::connect(&app, &QGuiApplication::aboutToQuit, &draft, &DraftKeeper::commit);
    return app.exec();
}
