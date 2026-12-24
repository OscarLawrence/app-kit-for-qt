#include "Backend.h"
#include "Cli.h"
#include "application.h"
#include "capture.h"
#include "theme.h"
#include "ui_language.h"

#ifdef NAK_HAS_OMARCHY
#include "omarchy.h"
#endif

#include <QCommandLineParser>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QIcon>
#include <QPainter>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSvgRenderer>

#include <cstdlib>

int main(int argc, char *argv[])
{
    if (argc > 1 && (QByteArrayView(argv[1]) == "convert" || QByteArrayView(argv[1]) == "formats"))
        return runCli(argc, argv);

    nak::CaptureOptions::enableHeadless(argc, argv);
    QGuiApplication app(argc, argv);
    nak::AppIdentity{QStringLiteral("nativeappkit.dev"), QStringLiteral("nativeappkit.dev"),
                     QStringLiteral("image-converter"), QStringLiteral("Image Converter"),
                     QStringLiteral(STARTER_VERSION), QStringLiteral("dev.nativeappkit.ImageConverter")}.apply(app);

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument(QStringLiteral("open"), app.translate("Main", "Open local images."),
                                 QStringLiteral("[open [PATH...]]"));
    nak::CaptureOptions::addOptions(parser);
    if (!parser.parse(app.arguments())) {
        qCWarning(nak::kitLog).noquote() << parser.errorText();
        return 2;
    }
    if (parser.isSet("help"))
        parser.showHelp();
    if (parser.isSet("version"))
        parser.showVersion();
    const auto positional = parser.positionalArguments();
    if (!positional.isEmpty() && positional.constFirst() != "open") {
        qCWarning(nak::kitLog).noquote() << app.translate("Main", "Usage: image-converter [open [PATH...]]");
        return 2;
    }
    nak::CaptureOptions capture;
    if (const auto error = capture.parse(parser); !error.isEmpty()) {
        qCWarning(nak::kitLog).noquote() << error;
        return 2;
    }

    QSvgRenderer iconSource(QStringLiteral(":/qt/qml/ImageConverter/App/icon.svg"));
    QPixmap icon(64, 64);
    icon.fill(Qt::transparent);
    {
        QPainter painter(&icon);
        iconSource.render(&painter);
    }
    app.setWindowIcon(QIcon(icon));

    auto preferences = capture.preferences;
    if (capture.output.isEmpty()) {
        const QDir config(nak::AppPaths::current().config);
        QSettings::Status status;
        preferences = nak::PreferenceStore(config.filePath("preferences.ini")).load(status);
        if (status != QSettings::NoError)
            qCWarning(nak::kitLog) << "preferences.read:" << status;
    }

    nak::SystemAppearance system;
    nak::Theme theme;
    nak::UiLanguage language(QStringLiteral("image-converter"), QStringLiteral(":/i18n"));
#ifdef NAK_HAS_OMARCHY
    nak::OmarchyDesktop omarchy(nak::OmarchyPaths::installed(), preferences.omarchy);
#endif
    const auto refresh = [&] {
#ifdef NAK_HAS_OMARCHY
        theme.update(preferences, system.scheme(), omarchy.palette());
        language.update(preferences.language, omarchy.language());
#else
        theme.update(preferences, system.scheme());
        language.update(preferences.language, {});
#endif
        app.setApplicationDisplayName(QCoreApplication::translate("Main", "Image Converter"));
    };
    QObject::connect(&system, &nak::SystemAppearance::changed, &theme, refresh);
#ifdef NAK_HAS_OMARCHY
    QObject::connect(&omarchy, &nak::OmarchyDesktop::changed, &theme, refresh);
#endif
    refresh();

    Backend backend;
    QQmlApplicationEngine engine;
    QObject::connect(&language, &nak::UiLanguage::changed, &engine, &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("backend"), QVariant::fromValue(&backend)},
        {QStringLiteral("theme"), QVariant::fromValue(&theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}
    });
    engine.loadFromModule("ImageConverter.App", "Main");
    if (engine.rootObjects().isEmpty())
        return EXIT_FAILURE;
    if (positional.size() > 1) {
        QList<QUrl> urls;
        for (qsizetype i = 1; i < positional.size(); ++i)
            urls.append(QUrl::fromLocalFile(QFileInfo(positional.at(i)).absoluteFilePath()));
        backend.addUrls(urls);
    }
    if (capture.output.isEmpty())
        return app.exec();

    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    if (!window)
        return EXIT_FAILURE;
    if (capture.size.isValid()) {
        if (capture.size.width() < window->minimumWidth() || capture.size.height() < window->minimumHeight()) {
            qCWarning(nak::kitLog) << "capture.size: minimum" << window->minimumSize();
            return 2;
        }
        window->resize(capture.size);
    }
    const auto error = nak::captureWindow(*window, capture.output,
        [window] { return window->property("captureReady").toBool(); });
    if (!error.isEmpty()) {
        qCWarning(nak::kitLog).noquote() << "capture.write:" << error;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
