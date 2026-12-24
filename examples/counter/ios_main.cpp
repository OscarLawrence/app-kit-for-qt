#include "application.h"
#include "counter.h"
#include "theme.h"
#include "ui_language.h"

#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSettings>

#include <cstdlib>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    nak::AppIdentity{QStringLiteral("Native App Kit"), QStringLiteral("nativeappkit.dev"),
                     QStringLiteral("counter"), QStringLiteral("Counter"),
                     QStringLiteral(COUNTER_VERSION), {}}.apply(app);

    const QDir config(nak::AppPaths::current().config);
    QSettings::Status preferenceStatus;
    const auto preferences = nak::PreferenceStore(config.filePath("preferences.ini")).load(preferenceStatus);
    if (preferenceStatus != QSettings::NoError)
        qCWarning(nak::kitLog) << "counter.preferences.read:" << preferenceStatus;

    QSettings settings(config.filePath("counter.ini"), QSettings::IniFormat);
    const auto countKey = QStringLiteral("count");
    Counter counter(settings.value(countKey, 0).toInt());
    if (settings.status() != QSettings::NoError)
        qCWarning(nak::kitLog) << "counter.settings.read:" << settings.status();
    const auto save = [&] {
        settings.setValue(countKey, counter.count());
        settings.sync();
        if (settings.status() != QSettings::NoError)
            qCWarning(nak::kitLog) << "counter.settings.write:" << settings.status();
    };
    QObject::connect(&counter, &Counter::countChanged, &settings, save);
    // iOS can stop a background process without a shutdown callback; commit on background.
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &settings,
                     [&save](Qt::ApplicationState state) {
                         if (state != Qt::ApplicationActive)
                             save();
                     });

    nak::SystemAppearance system;
    nak::Theme theme;
    const auto updateTheme = [&] { theme.update(preferences, system.scheme(), {}, {}); };
    QObject::connect(&system, &nak::SystemAppearance::changed, &theme, updateTheme);
    updateTheme();
    nak::UiLanguage language(QStringLiteral("counter"), QStringLiteral(":/i18n"));
    language.update(preferences.language, {});

    QQmlApplicationEngine engine;
    QObject::connect(&language, &nak::UiLanguage::changed, &engine, &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("counter"), QVariant::fromValue(&counter)},
        {QStringLiteral("theme"), QVariant::fromValue(&theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}
    });
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                     [] { QCoreApplication::exit(EXIT_FAILURE); }, Qt::QueuedConnection);
    engine.loadFromModule("NativeAppKit.Counter", "Main");
    return app.exec();
}
