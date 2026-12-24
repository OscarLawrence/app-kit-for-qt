#include "application.h"
#include "mobile_appearance.h"
#include "probe.h"

#if !defined(Q_OS_ANDROID) && !defined(Q_OS_IOS)
#include "capture.h"

#include <QCommandLineParser>
#include <QQuickWindow>
#endif

#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <cstdlib>

int main(int argc, char *argv[])
{
#if !defined(Q_OS_ANDROID) && !defined(Q_OS_IOS)
    nak::CaptureOptions::enableHeadless(argc, argv);
#endif
    QGuiApplication app(argc, argv);
    nak::AppIdentity{QStringLiteral("Native App Kit"), QStringLiteral("nativeappkit.dev"),
                     QStringLiteral("probe"), QStringLiteral("Probe"),
                     QStringLiteral(PROBE_VERSION), QStringLiteral("dev.nativeappkit.Probe")}.apply(app);

    QString draft = QDir(nak::AppPaths::current().data).filePath(QStringLiteral("draft.txt"));
#if !defined(Q_OS_ANDROID) && !defined(Q_OS_IOS)
    QCommandLineParser parser;
    parser.addHelpOption();
    nak::CaptureOptions::addOptions(parser);
    parser.process(app);
    nak::CaptureOptions capture;
    if (const auto error = capture.parse(parser); !error.isEmpty()) {
        qCWarning(nak::kitLog).noquote() << "probe.capture.arguments:" << error;
        return 2;
    }
    // Captures must not read or write the user's note.
    if (!capture.output.isEmpty())
        draft = QDir(QDir::tempPath()).filePath(QStringLiteral("nak-probe-capture-no-draft"));
#endif

    const auto notifications = nak::createNotifications();
    Probe probe(draft, Probe::systemDocuments(), *notifications);
    nak::onLeavingForeground(app, &probe, [&probe] { probe.commit(); });

    nak::MobileAppearance appearance(QStringLiteral("probe"));
    QQmlApplicationEngine engine;
    QObject::connect(&appearance.language, &nak::UiLanguage::changed, &engine,
                     &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties({
        {QStringLiteral("probe"), QVariant::fromValue(&probe)},
        {QStringLiteral("theme"), QVariant::fromValue(&appearance.theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&appearance.language)}
    });
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                     [] { QCoreApplication::exit(EXIT_FAILURE); }, Qt::QueuedConnection);
    engine.loadFromModule("NativeAppKit.Probe", "Main");

#if !defined(Q_OS_ANDROID) && !defined(Q_OS_IOS)
    if (!capture.output.isEmpty()) {
        auto *window = engine.rootObjects().isEmpty()
            ? nullptr : qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
        if (!window)
            return EXIT_FAILURE;
        if (capture.size.isValid())
            window->resize(capture.size);
        const auto error = nak::captureWindow(*window, capture.output, [] { return true; });
        if (!error.isEmpty()) {
            qCWarning(nak::kitLog).noquote() << "probe.capture.write:" << error;
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    }
#endif
    return app.exec();
}
