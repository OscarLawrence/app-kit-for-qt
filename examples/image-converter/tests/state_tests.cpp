#include "Converter.h"

#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDir>
#include <QProcess>
#include <QTemporaryDir>
#include <QTest>

namespace {
bool writeImage(const QString &path, const QSize &size, const QColor &color = QColor(200, 40, 40))
{
    QImage image(size, QImage::Format_RGB32);
    image.fill(color);
    for (int y = 0; y < size.height(); ++y) {
        for (int x = 0; x < size.width(); ++x) {
            if ((x + y) % 7 == 0)
                image.setPixelColor(x, y, QColor(30, 90, 180));
        }
    }
    return image.save(path);
}

QByteArray readAll(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    return file.readAll();
}

QString imageFormat()
{
    const auto formats = Converter::writableFormats();
    for (const auto &candidate : {QStringLiteral("jpeg"), QStringLiteral("jpg")}) {
        if (formats.contains(candidate))
            return candidate;
    }
    return {};
}

QJsonObject runCli(const QString &binary, const QStringList &arguments, int &exitCode,
                   bool &stderrEmpty, QByteArray *standardError = nullptr)
{
    auto environment = QProcessEnvironment::systemEnvironment();
    environment.remove(QStringLiteral("DISPLAY"));
    environment.remove(QStringLiteral("WAYLAND_DISPLAY"));
    environment.insert(QStringLiteral("QT_QPA_PLATFORM"), QStringLiteral("invalid"));
    QProcess process;
    process.setProcessEnvironment(environment);
    process.start(binary, arguments);
    process.waitForFinished();
    exitCode = process.exitCode();
    const auto error = process.readAllStandardError();
    stderrEmpty = error.isEmpty();
    if (standardError)
        *standardError = error;
    return QJsonDocument::fromJson(process.readAllStandardOutput()).object();
}
}

class StateTests : public QObject
{
    Q_OBJECT

private slots:
    void reportsFormats();
    void validatesOptions();
    void checksBounds();
    void convertsAndResizes();
    void namesOutputs();
    void refusesExistingAndAliasing();
    void reportsMixedAndCorruptInputs();
    void cancelsAndRetries();
    void cliFormatsAndConvert();
    void cliRejectsInvalidOptions();
};

void StateTests::reportsFormats()
{
    const auto readable = Converter::readableFormats();
    const auto writable = Converter::writableFormats();
    QVERIFY(readable.contains(QStringLiteral("png")));
    QVERIFY(writable.contains(QStringLiteral("png")));
    QVERIFY(!imageFormat().isEmpty());
    for (int i = 1; i < readable.size(); ++i)
        QVERIFY(readable.at(i - 1) < readable.at(i));
    for (int i = 1; i < writable.size(); ++i)
        QVERIFY(writable.at(i - 1) < writable.at(i));
}

void StateTests::validatesOptions()
{
    const auto jpeg = imageFormat();
    QVERIFY(!jpeg.isEmpty());
    QVERIFY(!Converter::validateOptions(ConvertOptions{}).isEmpty());
    QVERIFY(!Converter::validateOptions({QStringLiteral("definitely-not-a-format"), -1, {}, {}}).isEmpty());
    QVERIFY(!Converter::validateOptions({jpeg, 101, {}, {}}).isEmpty());
    QVERIFY(!Converter::validateOptions({jpeg, -2, {}, {}}).isEmpty());
    QVERIFY(!Converter::validateOptions({jpeg, 80, QSize(-1, 0), {}}).isEmpty());
    QVERIFY(Converter::validateOptions({jpeg, 80, QSize(40, 40), {}}).isEmpty());
    QVERIFY(!Converter::validateOptions({jpeg, 80, {}, QStringLiteral("/path/that/does/not/exist-odk")}).isEmpty());
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto file = directory.filePath(QStringLiteral("file.txt"));
    QFile other(file);
    QVERIFY(other.open(QIODevice::WriteOnly));
    other.close();
    QVERIFY(!Converter::validateOptions({jpeg, 80, {}, file}).isEmpty());
    QVERIFY(Converter::validateOptions(ConvertOptions{jpeg, -1, QSize(0, 0), directory.path()}).isEmpty());
}

void StateTests::checksBounds()
{
    QVERIFY(!Converter::acceptableSize(QSize()));
    QVERIFY(!Converter::acceptableSize(QSize(0, 10)));
    QVERIFY(!Converter::acceptableSize(QSize(-4, 10)));
    QVERIFY(Converter::acceptableSize(QSize(4000, 3000)));
    QVERIFY(!Converter::acceptableSize(QSize(8000, 5000)));
    QString error;
    QVERIFY(Converter::probe(QStringLiteral("/definitely/missing-odk.png"), error).isEmpty());
    QVERIFY(!error.isEmpty());
}

void StateTests::convertsAndResizes()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto input = directory.filePath(QStringLiteral("photo #1.png"));
    QVERIFY(writeImage(input, QSize(80, 60)));
    const auto original = readAll(input);
    const auto jpeg = imageFormat();
    QVERIFY(!jpeg.isEmpty());

    const ConvertOptions options{jpeg, 85, QSize(40, 0), {}};
    const auto result = Converter::run({input}, options);
    QCOMPARE(result.items.size(), 1);
    QVERIFY2(result.items.constFirst().ok, qPrintable(result.items.constFirst().error));
    QCOMPARE(result.succeeded, 1);
    QCOMPARE(result.failed, 0);
    QVERIFY(!result.cancelled);
    const auto &item = result.items.constFirst();
    QVERIFY2(item.ok, qPrintable(item.error));
    QCOMPARE(item.sourceSize, QSize(80, 60));
    QCOMPARE(item.outputSize, QSize(40, 30));
    QCOMPARE(item.output, directory.filePath(QStringLiteral("photo #1.") + jpeg));
    QVERIFY(item.bytes > 0);
    QCOMPARE(QFileInfo(item.output).size(), item.bytes);
    QImage written(item.output);
    QCOMPARE(written.size(), QSize(40, 30));
    QCOMPARE(readAll(input), original);

    // Smaller bounds never upscale.
    const auto smallDir = directory.filePath(QStringLiteral("small"));
    QVERIFY(QDir().mkdir(smallDir));
    const auto small = Converter::run({input}, ConvertOptions{jpeg, -1, QSize(200, 200), smallDir});
    QVERIFY2(small.items.constFirst().ok, qPrintable(small.items.constFirst().error));
    QCOMPARE(small.items.constFirst().outputSize, QSize(80, 60));
}

void StateTests::namesOutputs()
{
    const ConvertOptions options{QStringLiteral("png"), -1, {}, {}};
    // Windows absolute paths carry a drive.
    const QDir root(QDir::rootPath());
    for (const auto &name : {QStringLiteral("tmp/field.notes.v2.png"), QStringLiteral("tmp/航海 # copy.png")})
        QCOMPARE(Converter::outputPathFor(root.filePath(name), options), root.filePath(name));
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const ConvertOptions target{QStringLiteral("webp"), -1, {}, directory.path()};
    QCOMPARE(Converter::outputPathFor(QStringLiteral("/other/place/pixel.png"), target),
             directory.filePath(QStringLiteral("pixel.webp")));
}

void StateTests::refusesExistingAndAliasing()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto input = directory.filePath(QStringLiteral("keep.png"));
    QVERIFY(writeImage(input, QSize(20, 20)));
    const auto original = readAll(input);

    const auto alias = Converter::run({input}, ConvertOptions{QStringLiteral("png"), -1, {}, {}});
    QCOMPARE(alias.failed, 1);
    QVERIFY(alias.items.constFirst().error.contains(QStringLiteral("matches the input")));
    QCOMPARE(readAll(input), original);

    const auto jpeg = imageFormat();
    QVERIFY(!jpeg.isEmpty());
    const auto destination = directory.filePath(QStringLiteral("keep.") + jpeg);
    QFile existing(destination);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    QCOMPARE(existing.write("keep me"), qint64(7));
    existing.close();

    const auto conflict = Converter::run({input}, ConvertOptions{jpeg, -1, {}, {}});
    QCOMPARE(conflict.failed, 1);
    QVERIFY(conflict.items.constFirst().error.contains(QStringLiteral("already exists")));
    QCOMPARE(readAll(destination), QByteArray("keep me"));
    QCOMPARE(readAll(input), original);

    const auto missing = Converter::run({input}, ConvertOptions{jpeg, -1, {}, directory.filePath(QStringLiteral("missing"))});
    QCOMPARE(missing.failed, 1);
    QCOMPARE(readAll(input), original);

#ifdef Q_OS_UNIX
    const auto link = directory.filePath(QStringLiteral("linked.png"));
    const auto target = directory.filePath(QStringLiteral("linked-target.png"));
    QVERIFY(writeImage(target, QSize(10, 10)));
    QVERIFY(QFile::link(target, link));
    QVERIFY(QFile::remove(destination));
    QVERIFY(QFile::link(target, destination));
    const auto symlink = Converter::run({input}, ConvertOptions{jpeg, -1, {}, {}});
    QCOMPARE(symlink.failed, 1);
    QVERIFY(symlink.items.constFirst().error.contains(QStringLiteral("symbolic link")));
    QCOMPARE(readAll(target), readAll(link));
#endif
}

void StateTests::reportsMixedAndCorruptInputs()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto good = directory.filePath(QStringLiteral("good.png"));
    const auto corrupt = directory.filePath(QStringLiteral("corrupt.png"));
    const auto missing = directory.filePath(QStringLiteral("missing.png"));
    QVERIFY(writeImage(good, QSize(30, 20)));
    {
        QFile file(corrupt);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("not an image");
    }
    const auto goodBytes = readAll(good);
    const auto corruptBytes = readAll(corrupt);
    const auto jpeg = imageFormat();
    QVERIFY(!jpeg.isEmpty());

    const auto result = Converter::run({good, corrupt, missing}, ConvertOptions{jpeg, 80, {}, {}});
    QCOMPARE(result.items.size(), 3);
    QCOMPARE(result.succeeded, 1);
    QCOMPARE(result.failed, 2);
    QVERIFY(result.items.at(0).ok);
    QVERIFY(!result.items.at(1).ok);
    QVERIFY(!result.items.at(1).error.isEmpty());
    QVERIFY(!result.items.at(2).ok);
    QVERIFY(!result.items.at(2).error.isEmpty());
    QCOMPARE(readAll(good), goodBytes);
    QCOMPARE(readAll(corrupt), corruptBytes);
    QVERIFY(!QFile::exists(directory.filePath(QStringLiteral("missing.") + jpeg)));
}

void StateTests::cancelsAndRetries()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QStringList inputs;
    for (int i = 0; i < 3; ++i) {
        const auto path = directory.filePath(QStringLiteral("batch-%1.png").arg(i));
        QVERIFY(writeImage(path, QSize(20 + i, 20)));
        inputs.append(path);
    }
    const auto jpeg = imageFormat();
    QVERIFY(!jpeg.isEmpty());
    const ConvertOptions options{jpeg, 80, {}, {}};

    std::atomic_bool cancel{false};
    QStringList completedReports;
    const auto first = Converter::run(inputs, options, &cancel,
        [&](int index, int completed, int total, const ItemResult *finished) {
            if (!finished)
                completedReports.append(QStringLiteral("%1/%2").arg(index).arg(total));
            if (finished && completed == 1)
                cancel.store(true);
        });
    QVERIFY(first.cancelled);
    QCOMPARE(first.succeeded, 1);
    QCOMPARE(first.skipped, 2);
    QCOMPARE(first.failed, 0);
    QVERIFY(first.items.at(0).ok);
    QVERIFY(first.items.at(1).skipped);
    QVERIFY(first.items.at(2).skipped);
    QVERIFY(QFile::exists(first.items.at(0).output));
    QVERIFY(!QFile::exists(Converter::outputPathFor(inputs.at(1), options)));
    QVERIFY(!QFile::exists(Converter::outputPathFor(inputs.at(2), options)));
    QCOMPARE(completedReports.constFirst(), QStringLiteral("0/3"));

    QStringList retry;
    for (const auto &item : first.items) {
        if (!item.ok)
            retry.append(item.input);
    }
    QCOMPARE(retry.size(), 2);
    std::atomic_bool cancelSecond{false};
    const auto second = Converter::run(retry, options, &cancelSecond);
    QCOMPARE(second.succeeded, 2);
    QCOMPARE(second.failed, 0);
    for (const auto &item : second.items)
        QVERIFY(QFile::exists(item.output));
}

void StateTests::cliFormatsAndConvert()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto binary = qEnvironmentVariable("IMAGE_CONVERTER_TEST_BINARY");
    QVERIFY(!binary.isEmpty());

    int exitCode = -1;
    bool stderrEmpty = false;
    auto json = runCli(binary, {QStringLiteral("formats"), QStringLiteral("--json")}, exitCode, stderrEmpty);
    QCOMPARE(exitCode, 0);
    QVERIFY(stderrEmpty);
    QCOMPARE(json.value(QStringLiteral("schemaVersion")).toInt(), 1);
    QStringList readable;
    for (const auto &value : json.value(QStringLiteral("read")).toArray())
        readable.append(value.toString());
    QStringList writable;
    for (const auto &value : json.value(QStringLiteral("write")).toArray())
        writable.append(value.toString());
    QVERIFY(readable.contains(QStringLiteral("png")));
    QVERIFY(writable.contains(QStringLiteral("png")));

    const auto input = directory.filePath(QStringLiteral("cli # 雪.png"));
    QVERIFY(writeImage(input, QSize(80, 60)));
    const auto original = readAll(input);
    const auto outDir = directory.filePath(QStringLiteral("cli-out"));
    QVERIFY(QDir().mkdir(outDir));
    json = runCli(binary, {QStringLiteral("convert"), QStringLiteral("--json"), QStringLiteral("--format"),
                           QStringLiteral("png"), QStringLiteral("--width"), QStringLiteral("40"),
                           QStringLiteral("--height"), QStringLiteral("40"), QStringLiteral("--output-dir"),
                           outDir, input},
                  exitCode, stderrEmpty);
    QCOMPARE(exitCode, 0);
    QVERIFY(stderrEmpty);
    QCOMPARE(json.value(QStringLiteral("schemaVersion")).toInt(), 1);
    QCOMPARE(json.value(QStringLiteral("total")).toInt(), 1);
    QCOMPARE(json.value(QStringLiteral("succeeded")).toInt(), 1);
    QCOMPARE(json.value(QStringLiteral("failed")).toInt(), 0);
    const auto item = json.value(QStringLiteral("items")).toArray().at(0).toObject();
    QVERIFY(item.value(QStringLiteral("ok")).toBool());
    QCOMPARE(item.value(QStringLiteral("width")).toInt(), 40);
    QCOMPARE(item.value(QStringLiteral("height")).toInt(), 30);
    QCOMPARE(item.value(QStringLiteral("output")).toString(), QDir(outDir).filePath(QStringLiteral("cli # 雪.png")));
    QCOMPARE(QImage(item.value(QStringLiteral("output")).toString()).size(), QSize(40, 30));
    QCOMPARE(readAll(input), original);

    // An existing destination is refused and keeps its bytes.
    const auto outputBytes = readAll(QDir(outDir).filePath(QStringLiteral("cli # 雪.png")));
    json = runCli(binary, {QStringLiteral("convert"), QStringLiteral("--json"), QStringLiteral("--format"),
                           QStringLiteral("png"), QStringLiteral("--output-dir"), outDir, input},
                  exitCode, stderrEmpty);
    QCOMPARE(exitCode, 1);
    QVERIFY(stderrEmpty);
    QCOMPARE(json.value(QStringLiteral("failed")).toInt(), 1);
    QCOMPARE(readAll(QDir(outDir).filePath(QStringLiteral("cli # 雪.png"))), outputBytes);
    const auto corrupt = directory.filePath(QStringLiteral("broken.png"));
    {
        QFile file(corrupt);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("broken");
    }
    json = runCli(binary, {QStringLiteral("convert"), QStringLiteral("--json"), QStringLiteral("--format"),
                           QStringLiteral("png"), QStringLiteral("--output-dir"), directory.path(), corrupt},
                  exitCode, stderrEmpty);
    QCOMPARE(exitCode, 1);
    QVERIFY(stderrEmpty);
    QCOMPARE(json.value(QStringLiteral("failed")).toInt(), 1);
    const auto failedItem = json.value(QStringLiteral("items")).toArray().at(0).toObject();
    QVERIFY(!failedItem.value(QStringLiteral("ok")).toBool());
    QVERIFY(!failedItem.value(QStringLiteral("error")).toString().isEmpty());

    const auto plainDir = directory.filePath(QStringLiteral("plain-out"));
    QVERIFY(QDir().mkdir(plainDir));
    runCli(binary, {QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"),
                    QStringLiteral("--output-dir"), plainDir, input},
           exitCode, stderrEmpty);
    QCOMPARE(exitCode, 0);
    QVERIFY(stderrEmpty);
    QVERIFY(QFile::exists(QDir(plainDir).filePath(QStringLiteral("cli # 雪.png"))));
}

void StateTests::cliRejectsInvalidOptions()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto binary = qEnvironmentVariable("IMAGE_CONVERTER_TEST_BINARY");
    QVERIFY(!binary.isEmpty());
    const auto input = directory.filePath(QStringLiteral("input.png"));
    QVERIFY(writeImage(input, QSize(10, 10)));
    const auto outputDir = directory.path();

    struct Case { QStringList arguments; };
    const QList<Case> cases{
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("nope-not-real"), input}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"), QStringLiteral("--quality"),
          QStringLiteral("101"), input}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"), QStringLiteral("--quality"),
          QStringLiteral("-5"), input}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"), QStringLiteral("--width"),
          QStringLiteral("wide"), input}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"), QStringLiteral("--height"),
          QStringLiteral("-1"), input}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"), QStringLiteral("--output-dir"),
          directory.filePath(QStringLiteral("missing")), input}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png")}},
        {{QStringLiteral("convert"), input}},
        {{QStringLiteral("formats"), QStringLiteral("extra")}},
        {{QStringLiteral("convert"), QStringLiteral("--format"), QStringLiteral("png"),
          QStringLiteral("--output-dir"), outputDir, QStringLiteral("--unknown-option"), input}},
    };
    for (const auto &entry : cases) {
        int exitCode = -1;
        bool stderrEmpty = false;
        QByteArray error;
        runCli(binary, entry.arguments, exitCode, stderrEmpty, &error);
        QVERIFY2(exitCode == 2, qPrintable(entry.arguments.join(QLatin1Char(' '))));
        QVERIFY2(!stderrEmpty, qPrintable(entry.arguments.join(QLatin1Char(' '))));
    }
}

QTEST_GUILESS_MAIN(StateTests)
#include "state_tests.moc"
