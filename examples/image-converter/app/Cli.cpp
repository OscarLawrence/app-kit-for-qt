#include "Cli.h"
#include "Converter.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

namespace {
QJsonArray stringArray(const QStringList &values)
{
    QJsonArray array;
    for (const auto &value : values)
        array.append(value);
    return array;
}

int runFormats(QCoreApplication &app)
{
    QCommandLineParser parser;
    parser.setApplicationDescription(QCoreApplication::translate(
        "Formats", "List the image formats available from deployed Qt image plugins."));
    parser.addHelpOption();
    parser.addOption({QStringLiteral("json"), QCoreApplication::translate("Formats", "Print a JSON result.")});
    auto arguments = app.arguments();
    arguments.removeAt(1);
    if (!parser.parse(arguments)) {
        QTextStream(stderr) << parser.errorText() << '\n';
        return 2;
    }
    if (parser.isSet("help"))
        parser.showHelp();
    if (!parser.positionalArguments().isEmpty()) {
        QTextStream(stderr) << QCoreApplication::translate("Formats", "Usage: image-converter formats [--json]\n");
        return 2;
    }
    const auto readable = Converter::readableFormats();
    const auto writable = Converter::writableFormats();
    if (parser.isSet("json")) {
        const QJsonObject result{{QStringLiteral("schemaVersion"), 1},
                                 {QStringLiteral("read"), stringArray(readable)},
                                 {QStringLiteral("write"), stringArray(writable)}};
        QTextStream(stdout) << QString::fromUtf8(QJsonDocument(result).toJson(QJsonDocument::Compact)) << '\n';
    } else {
        QTextStream(stdout) << QCoreApplication::translate("Formats", "Read: %1\n").arg(readable.join(QStringLiteral(", ")));
        QTextStream(stdout) << QCoreApplication::translate("Formats", "Write: %1\n").arg(writable.join(QStringLiteral(", ")));
    }
    return 0;
}

bool parseBound(const QString &text, int &value)
{
    bool ok = false;
    const int parsed = text.toInt(&ok);
    if (!ok || parsed < 0 || parsed > 20000)
        return false;
    value = parsed;
    return true;
}

int runConvert(QCoreApplication &app)
{
    QCommandLineParser parser;
    parser.setApplicationDescription(QCoreApplication::translate(
        "Convert", "Resize and convert local images. Output files are written atomically."));
    parser.addHelpOption();
    parser.addOption({QStringList{QStringLiteral("f"), QStringLiteral("format")},
                      QCoreApplication::translate("Convert", "Output image format."), QStringLiteral("format")});
    parser.addOption({QStringLiteral("quality"), QCoreApplication::translate("Convert", "Writer quality 0-100."),
                      QStringLiteral("quality")});
    parser.addOption({QStringLiteral("width"), QCoreApplication::translate("Convert", "Maximum width in pixels."),
                      QStringLiteral("pixels")});
    parser.addOption({QStringLiteral("height"), QCoreApplication::translate("Convert", "Maximum height in pixels."),
                      QStringLiteral("pixels")});
    parser.addOption({QStringLiteral("output-dir"), QCoreApplication::translate("Convert", "Output folder."),
                      QStringLiteral("dir")});
    parser.addOption({QStringLiteral("json"), QCoreApplication::translate("Convert", "Print a JSON result.")});
    auto arguments = app.arguments();
    arguments.removeAt(1);
    if (!parser.parse(arguments)) {
        QTextStream(stderr) << parser.errorText() << '\n';
        return 2;
    }
    if (parser.isSet("help"))
        parser.showHelp();
    const auto inputs = parser.positionalArguments();
    if (inputs.isEmpty()) {
        QTextStream(stderr) << QCoreApplication::translate(
            "Convert", "Usage: image-converter convert --format FMT [options] INPUT...\n");
        return 2;
    }

    ConvertOptions options;
    options.format = parser.value("format").toLower();
    options.outputDir = parser.value("output-dir");
    if (parser.isSet("quality")) {
        bool ok = false;
        const int quality = parser.value("quality").toInt(&ok);
        if (!ok || quality < 0 || quality > 100) {
            QTextStream(stderr) << QCoreApplication::translate(
                "Convert", "Quality must be a number from 0 to 100.\n");
            return 2;
        }
        options.quality = quality;
    }
    int width = 0;
    int height = 0;
    if (parser.isSet("width") && !parseBound(parser.value("width"), width)) {
        QTextStream(stderr) << QCoreApplication::translate(
            "Convert", "Width must be a number from 0 to 20000.\n");
        return 2;
    }
    if (parser.isSet("height") && !parseBound(parser.value("height"), height)) {
        QTextStream(stderr) << QCoreApplication::translate(
            "Convert", "Height must be a number from 0 to 20000.\n");
        return 2;
    }
    options.maxSize = QSize(width, height);
    if (const auto error = Converter::validateOptions(options); !error.isEmpty()) {
        QTextStream(stderr) << error << '\n';
        return 2;
    }

    const auto result = Converter::run(inputs, options);
    if (parser.isSet("json")) {
        QJsonArray items;
        for (const auto &item : result.items) {
            QJsonObject object{{QStringLiteral("input"), item.input}, {QStringLiteral("ok"), item.ok}};
            if (item.ok) {
                object.insert(QStringLiteral("output"), item.output);
                object.insert(QStringLiteral("width"), item.outputSize.width());
                object.insert(QStringLiteral("height"), item.outputSize.height());
                object.insert(QStringLiteral("bytes"), QString::number(item.bytes));
            } else {
                object.insert(QStringLiteral("error"), item.error);
                if (item.skipped)
                    object.insert(QStringLiteral("skipped"), true);
            }
            items.append(object);
        }
        const QJsonObject object{{QStringLiteral("schemaVersion"), 1},
                                 {QStringLiteral("format"), options.format},
                                 {QStringLiteral("total"), inputs.size()},
                                 {QStringLiteral("succeeded"), result.succeeded},
                                 {QStringLiteral("failed"), result.failed},
                                 {QStringLiteral("skipped"), result.skipped},
                                 {QStringLiteral("cancelled"), result.cancelled},
                                 {QStringLiteral("items"), items}};
        QTextStream(stdout) << QString::fromUtf8(QJsonDocument(object).toJson(QJsonDocument::Compact)) << '\n';
    } else {
        for (const auto &item : result.items) {
            if (item.ok) {
                QTextStream(stdout) << QCoreApplication::translate("Convert", "Wrote %1 (%2 × %3, %4 bytes)\n")
                                           .arg(item.output).arg(item.outputSize.width())
                                           .arg(item.outputSize.height()).arg(item.bytes);
            } else {
                QTextStream(stderr) << item.input << QStringLiteral(": ") << item.error << '\n';
            }
        }
        QTextStream(stdout) << QCoreApplication::translate("Convert", "Converted %1 of %2 images.\n")
                                   .arg(result.succeeded).arg(inputs.size());
    }
    return result.failed == 0 && result.skipped == 0 ? 0 : 1;
}
}

int runCli(int argc, char *argv[])
{
    const bool convert = QByteArrayView(argv[1]) == "convert";
    QCoreApplication app(argc, argv);
    app.setApplicationName(convert ? QStringLiteral("image-converter convert")
                                   : QStringLiteral("image-converter formats"));
    return convert ? runConvert(app) : runFormats(app);
}
