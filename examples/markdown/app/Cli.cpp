#include "Cli.h"
#include "DesktopFiles.h"
#include "MarkdownDocument.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

int runCheck(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("markdown check"));
    QCommandLineParser parser;
    parser.setApplicationDescription(QCoreApplication::translate(
        "Check", "Check whether a local file can be edited as UTF-8 Markdown."));
    parser.addHelpOption();
    parser.addOption({QStringLiteral("json"), QCoreApplication::translate("Check", "Print a JSON result.")});
    parser.addPositionalArgument(QStringLiteral("path"), QCoreApplication::translate("Check", "Markdown file."));
    auto arguments = app.arguments();
    arguments.removeAt(1);
    if (!parser.parse(arguments)) {
        QTextStream(stderr) << parser.errorText() << '\n';
        return 2;
    }
    if (parser.isSet("help"))
        parser.showHelp();
    if (parser.positionalArguments().size() != 1) {
        QTextStream(stderr) << QCoreApplication::translate("Check", "Usage: markdown check [--json] PATH\n");
        return 2;
    }

    QString error;
    auto bytes = desktop::read(parser.positionalArguments().constFirst(), error);
    const auto size = bytes ? bytes->size() : 0;
    const bool valid = bytes && Document::decode(std::move(*bytes), error).has_value();
    if (parser.isSet("json")) {
        QJsonObject result{{QStringLiteral("schemaVersion"), 1}, {QStringLiteral("valid"), valid}};
        if (valid)
            result.insert(QStringLiteral("bytes"), size);
        QTextStream(stdout) << QString::fromUtf8(QJsonDocument(result).toJson(QJsonDocument::Compact)) << '\n';
    } else if (valid) {
        QTextStream(stdout) << QCoreApplication::translate("Check", "Valid UTF-8 Markdown input (%1 bytes).")
                                  .arg(size) << '\n';
    }
    if (!valid)
        QTextStream(stderr) << error << '\n';
    return valid ? 0 : 1;
}
