#include "capture.h"

#include "application.h"

#include <QBuffer>
#include <QCommandLineParser>
#include <QEventLoop>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QTimer>

namespace nak {

void CaptureOptions::enableHeadless(int argc, char *argv[])
{
    for (int i = 1; i < argc; ++i) {
        const QByteArrayView argument(argv[i]);
        if (argument == "--")
            return;
        if (argument == "--capture" || argument.startsWith("--capture=")
            || argument == "--help" || argument == "-h" || argument == "--version" || argument == "-v") {
            qputenv("QT_QPA_PLATFORM", "offscreen");
            qputenv("QT_QUICK_BACKEND", "software");
            qunsetenv("QT_QPA_PLATFORMTHEME");
            return;
        }
    }
}

void CaptureOptions::addOptions(QCommandLineParser &parser)
{
    parser.addOptions({
        {QStringLiteral("capture"), QObject::tr("Capture the window to a PNG and exit."), QStringLiteral("output")},
        {QStringLiteral("size"), QObject::tr("Capture size in logical pixels."), QStringLiteral("WIDTHxHEIGHT")},
        {QStringLiteral("theme"), QObject::tr("Capture theme: light, dark or custom."),
         QStringLiteral("mode"), QStringLiteral("light")},
        {QStringLiteral("text-scale"), QObject::tr("Capture text factor (0.85–1.75)."),
         QStringLiteral("factor"), QStringLiteral("1")},
        {QStringLiteral("language"), QObject::tr("Capture UI language tag."),
         QStringLiteral("tag"), QStringLiteral("en")}
    });
}

QString CaptureOptions::parse(const QCommandLineParser &parser)
{
    if (!parser.isSet("capture")) {
        if (parser.isSet("size") || parser.isSet("theme") || parser.isSet("text-scale") || parser.isSet("language"))
            return QObject::tr("Capture options require --capture.");
        return {};
    }

    output = parser.value("capture");
    if (output.isEmpty())
        return QObject::tr("A PNG output path is required.");
    if (parser.isSet("size")) {
        static const QRegularExpression dimensions(QStringLiteral("\\A([1-9][0-9]{0,3})x([1-9][0-9]{0,3})\\z"));
        const auto match = dimensions.match(parser.value("size"));
        if (!match.hasMatch() || match.captured(1).toInt() > 4096 || match.captured(2).toInt() > 4096)
            return QObject::tr("Use WIDTHxHEIGHT with dimensions from 1 to 4096.");
        size = QSize(match.captured(1).toInt(), match.captured(2).toInt());
    }
    if (!parseThemeMode(parser.value("theme"), preferences.theme)
        || preferences.theme == ThemeMode::Auto || preferences.theme == ThemeMode::System)
        return QObject::tr("Choose a capture theme: light, dark or custom.");
    bool ok = false;
    preferences.textScale = parser.value("text-scale").toDouble(&ok);
    if (!ok || !validTextScale(preferences.textScale))
        return QObject::tr("Use a text scale from 0.85 to 1.75.");
    preferences.language = languageTag(parser.value("language"));
    if (preferences.language.isEmpty())
        return QObject::tr("Use a valid UI language tag.");
    preferences.omarchy = false;
    return {};
}

QString captureWindow(QQuickWindow &window, const QString &output, const std::function<bool()> &ready)
{
    QEventLoop loop;
    QTimer retry;
    QTimer deadline;
    QImage image;
    QObject::connect(&retry, &QTimer::timeout, &loop, [&] {
        if (!window.isExposed() || !ready())
            return;
        image = window.grabWindow();
        if (!image.isNull())
            loop.quit();
    });
    deadline.setSingleShot(true);
    QObject::connect(&deadline, &QTimer::timeout, &loop, &QEventLoop::quit);
    retry.start(25);
    deadline.start(5000);
    loop.exec();
    if (image.isNull())
        return QObject::tr("Timed out waiting for a rendered window.");
    QByteArray png;
    QBuffer buffer(&png);
    if (!buffer.open(QIODevice::WriteOnly) || !image.save(&buffer, "PNG"))
        return QObject::tr("Could not encode the captured image as PNG.");
    return atomicSave(output, png);
}

} // namespace nak
