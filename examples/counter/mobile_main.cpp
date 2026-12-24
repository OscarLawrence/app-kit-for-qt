#include "application.h"
#include "counter.h"
#include "mobile_appearance.h"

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
    QSettings settings(config.filePath("counter.ini"), QSettings::IniFormat);
    settings.sync();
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
    nak::onLeavingForeground(app, &settings, save);

    nak::MobileAppearance appearance(QStringLiteral("counter"));
    QQmlApplicationEngine engine;
    QObject::connect(&appearance.language, &nak::UiLanguage::changed, &engine,
                     &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("counter"), QVariant::fromValue(&counter)},
        {QStringLiteral("theme"), QVariant::fromValue(&appearance.theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&appearance.language)}
    });
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                     [] { QCoreApplication::exit(EXIT_FAILURE); }, Qt::QueuedConnection);
    engine.loadFromModule("NativeAppKit.Counter", "Main");
    return app.exec();
}
