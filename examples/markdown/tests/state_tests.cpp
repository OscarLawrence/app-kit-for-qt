#include "DesktopFiles.h"
#include "MarkdownDocument.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTemporaryDir>
#include <QTest>

class StateTests : public QObject
{
    Q_OBJECT

private slots:
    void roundTrip_data();
    void roundTrip();
    void refusesUnsupported();
    void checksDestinationRevision();
    void refusesInvalidDestinations();
    void checkCommand();
};

void StateTests::roundTrip_data()
{
    QTest::addColumn<QByteArray>("bytes");
    QTest::addColumn<QByteArray>("afterEdit");
    QTest::addColumn<QString>("text");
    QTest::newRow("empty") << QByteArray() << QByteArray("new\n") << QString();
    QTest::newRow("utf8-lf") << QByteArray("# 雪\ncafé 🙂\n")
        << QByteArray("# 雪\ncafé 🙂\nnew\n") << QStringLiteral("# 雪\ncafé 🙂\n");
    QTest::newRow("bom-crlf") << QByteArray("\xef\xbb\xbf# Å\r\nrow")
        << QByteArray("\xef\xbb\xbf# Å\r\nrownew\r\n") << QStringLiteral("# Å\nrow");
    QTest::newRow("bare-cr") << QByteArray("one\rtwo\r")
        << QByteArray("one\rtwo\rnew\r") << QStringLiteral("one\ntwo\n");
    QTest::newRow("mixed") << QByteArray("one\r\ntwo\nthree\r")
        << QByteArray("one\r\ntwo\r\nthree\r\nnew\r\n") << QStringLiteral("one\ntwo\nthree\n");
    QTest::newRow("double-bom-and-line-separator") << QByteArray("\xef\xbb\xbf\xef\xbb\xbf\u2028")
        << QByteArray("\xef\xbb\xbf\xef\xbb\xbf\u2028new\n") << QStringLiteral("\ufeff\u2028");
}

void StateTests::roundTrip()
{
    QFETCH(QByteArray, bytes);
    QFETCH(QByteArray, afterEdit);
    QFETCH(QString, text);
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("a # 雪 café.md"));
    QString error;
    const auto document = Document::decode(bytes, error);
    QVERIFY2(document, qPrintable(error));
    QCOMPARE(document->savedText(), text);
    QCOMPARE(document->encode(text, error), std::optional(bytes));
    QVERIFY(desktop::save(path, bytes, std::nullopt).isEmpty());
    QCOMPARE(desktop::read(path, error), std::optional(bytes));
    const auto edited = document->encode(text + QStringLiteral("new\n"), error);
    QCOMPARE(edited, std::optional(afterEdit));
    QVERIFY(desktop::save(path, *edited, bytes).isEmpty());
    QCOMPARE(desktop::read(path, error), std::optional(afterEdit));
}

void StateTests::refusesUnsupported()
{
    QString error;
    QVERIFY(!Document::decode(QByteArray("\xc3"), error));
    QVERIFY(!Document::decode(QByteArray("\xc3\x28"), error));
    QVERIFY(!Document::decode(QByteArray("abc\0def", 7), error));
    QVERIFY(!Document::decode(QByteArray("abc\u2029def"), error));
    QVERIFY(!Document::decode(QByteArray(Document::maxBytes + 1, 'a'), error));
    QVERIFY(Document::decode(QByteArray(Document::maxBytes, 'a'), error));
}

void StateTests::checksDestinationRevision()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("revision.md"));
    QString error;
    QVERIFY(desktop::save(path, "old", std::nullopt).isEmpty());
    QVERIFY(desktop::save(path, "new", QByteArray("old")).isEmpty());
    QVERIFY(!desktop::save(path, "our", QByteArray("old")).isEmpty());
    QCOMPARE(desktop::read(path, error), std::optional(QByteArray("new")));
    QVERIFY(!desktop::save(path, "our", std::nullopt).isEmpty());
    QCOMPARE(desktop::read(path, error), std::optional(QByteArray("new")));
    QVERIFY(QFile::remove(path));
    QVERIFY(!desktop::save(path, "our", QByteArray("new")).isEmpty());
    QVERIFY(!QFile::exists(path));
}

void StateTests::refusesInvalidDestinations()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QVERIFY(!desktop::save(directory.path(), "x", std::nullopt).isEmpty());
    QVERIFY(!desktop::save(directory.filePath(QStringLiteral("missing/file.md")), "x", std::nullopt).isEmpty());
#ifdef Q_OS_UNIX
    const auto path = directory.filePath(QStringLiteral("target.md"));
    const auto link = directory.filePath(QStringLiteral("link.md"));
    QVERIFY(desktop::save(path, "old", std::nullopt).isEmpty());
    QVERIFY(QFile::link(path, link));
    QVERIFY(!desktop::save(link, "new", QByteArray("old")).isEmpty());
    QString error;
    QCOMPARE(desktop::read(path, error), std::optional(QByteArray("old")));
    QVERIFY(QFileInfo(link).isSymLink());
#endif
}

void StateTests::checkCommand()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("チェック.md"));
    const auto binary = qEnvironmentVariable("MARKDOWN_TEST_BINARY");
    QVERIFY(!binary.isEmpty());
    auto environment = QProcessEnvironment::systemEnvironment();
    environment.remove(QStringLiteral("DISPLAY"));
    environment.remove(QStringLiteral("WAYLAND_DISPLAY"));
    environment.insert(QStringLiteral("QT_QPA_PLATFORM"), QStringLiteral("invalid"));
    QProcess process;
    process.setProcessEnvironment(environment);

    QVERIFY(desktop::save(path, "# check\n", std::nullopt).isEmpty());
    process.start(binary, {QStringLiteral("check"), QStringLiteral("--json"), path});
    QVERIFY(process.waitForFinished());
    QCOMPARE(process.exitStatus(), QProcess::NormalExit);
    QCOMPARE(process.exitCode(), 0);
    QVERIFY(process.readAllStandardError().isEmpty());
    auto json = QJsonDocument::fromJson(process.readAllStandardOutput()).object();
    QCOMPARE(json.value(QStringLiteral("schemaVersion")).toInt(), 1);
    QVERIFY(json.value(QStringLiteral("valid")).toBool());
    QCOMPARE(json.value(QStringLiteral("bytes")).toInt(), 8);

    QVERIFY(desktop::save(path, "\xc3", QByteArray("# check\n")).isEmpty());
    process.start(binary, {QStringLiteral("check"), path, QStringLiteral("--json")});
    QVERIFY(process.waitForFinished());
    QCOMPARE(process.exitStatus(), QProcess::NormalExit);
    QCOMPARE(process.exitCode(), 1);
    QVERIFY(!process.readAllStandardError().isEmpty());
    json = QJsonDocument::fromJson(process.readAllStandardOutput()).object();
    QCOMPARE(json.value(QStringLiteral("valid")).toBool(true), false);
    QVERIFY(!json.contains(QStringLiteral("bytes")));

    process.start(binary, {QStringLiteral("check")});
    QVERIFY(process.waitForFinished());
    QCOMPARE(process.exitStatus(), QProcess::NormalExit);
    QCOMPARE(process.exitCode(), 2);
}

QTEST_GUILESS_MAIN(StateTests)
#include "state_tests.moc"
