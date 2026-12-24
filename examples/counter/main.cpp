#include "counter.h"
#include "application.h"
#include "capture.h"
#include "theme.h"
#include "ui_language.h"

#ifdef NAK_HAS_OMARCHY
#include "omarchy.h"
#endif

#include <QCommandLineParser>
#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>

#include <cstdlib>

int main(int argc, char *argv[])
{
    nak::CaptureOptions::enableHeadless(argc, argv);
    QGuiApplication app(argc, argv);
    nak::AppIdentity{QStringLiteral("Native App Kit"), QStringLiteral("nativeappkit.dev"),
                     QStringLiteral("counter"), QStringLiteral("Counter"),
                     QStringLiteral(COUNTER_VERSION), QStringLiteral("dev.nativeappkit.Counter")}.apply(app);

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addVersionOption();
    nak::CaptureOptions::addOptions(parser);
    if (!parser.parse(app.arguments()) || !parser.positionalArguments().isEmpty()) {
        qCWarning(nak::kitLog).noquote() << "counter.arguments:"
            << (parser.errorText().isEmpty() ? app.translate("Main", "Unexpected positional arguments.")
                                             : parser.errorText());
        return 2;
    }
    if (parser.isSet("help"))
        parser.showHelp();
    if (parser.isSet("version"))
        parser.showVersion();
    nak::CaptureOptions capture;
    if (const auto error = capture.parse(parser); !error.isEmpty()) {
        qCWarning(nak::kitLog).noquote() << "counter.capture.arguments:" << error;
        return 2;
    }

    auto preferences = capture.preferences;
    if (capture.output.isEmpty()) {
        const QDir config(nak::AppPaths::current().config);
        QSettings::Status status;
        preferences = nak::PreferenceStore(config.filePath("preferences.ini")).load(status);
        if (status != QSettings::NoError)
            qCWarning(nak::kitLog) << "counter.preferences.read:" << status;
    }

    const nak::PaletteInput custom{{{QStringLiteral("accent"), QColor("#7346a6")}},
                                   Qt::ColorScheme::Light};
    nak::SystemAppearance system;
    nak::Theme theme;
    nak::UiLanguage language(QStringLiteral("counter"), QStringLiteral(":/i18n"));
#ifdef NAK_HAS_OMARCHY
    nak::OmarchyDesktop omarchy(nak::OmarchyPaths::installed(), preferences.omarchy);
#endif
    const auto refresh = [&] {
#ifdef NAK_HAS_OMARCHY
        theme.update(preferences, system.scheme(), omarchy.palette(), custom);
        language.update(preferences.language, omarchy.language());
#else
        theme.update(preferences, system.scheme(), {}, custom);
        language.update(preferences.language, {});
#endif
        app.setApplicationDisplayName(QCoreApplication::translate("Main", "Counter"));
    };
    QObject::connect(&system, &nak::SystemAppearance::changed, &theme, refresh);
#ifdef NAK_HAS_OMARCHY
    QObject::connect(&omarchy, &nak::OmarchyDesktop::changed, &theme, refresh);
#endif
    refresh();

    Counter counter;
    QQmlApplicationEngine engine;
    QObject::connect(&language, &nak::UiLanguage::changed, &engine, &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("counter"), QVariant::fromValue(&counter)},
        {QStringLiteral("theme"), QVariant::fromValue(&theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}
    });
    engine.loadFromModule("NativeAppKit.Counter", "Main");
    if (engine.rootObjects().isEmpty())
        return EXIT_FAILURE;

    if (!capture.output.isEmpty()) {
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
        if (!window)
            return EXIT_FAILURE;
        if (capture.size.isValid()) {
            if (capture.size.width() < window->minimumWidth() || capture.size.height() < window->minimumHeight()) {
                qCWarning(nak::kitLog) << "counter.capture.size: minimum" << window->minimumSize();
                return 2;
            }
            window->resize(capture.size);
        }
        const auto error = nak::captureWindow(*window, capture.output,
            [window] { return window->property("captureReady").toBool(); });
        if (!error.isEmpty()) {
            qCWarning(nak::kitLog).noquote() << "counter.capture.write:" << error;
            return EXIT_FAILURE;
        }
        qCInfo(nak::kitLog).noquote() << "counter.capture.saved:" << capture.output;
        return EXIT_SUCCESS;
    }
    return app.exec();
}
