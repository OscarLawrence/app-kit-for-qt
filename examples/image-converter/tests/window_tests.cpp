#include "Backend.h"
#include "Converter.h"
#include "theme.h"
#include "ui_language.h"

#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

namespace {
bool writeNoisyImage(const QString &path, const QSize &size)
{
    QImage image(size, QImage::Format_RGB32);
    quint32 state = 0x12345678u;
    for (int y = 0; y < size.height(); ++y) {
        auto *line = reinterpret_cast<QRgb *>(image.scanLine(y));
        for (int x = 0; x < size.width(); ++x) {
            state = state * 1664525u + 1013904223u;
            line[x] = qRgb(int((state >> 16) & 0xff), int((state >> 8) & 0xff), int(state & 0xff));
        }
    }
    return image.save(path);
}

bool writeImage(const QString &path, const QSize &size)
{
    QImage image(size, QImage::Format_RGB32);
    image.fill(QColor(210, 80, 60));
    for (int y = 0; y < size.height(); ++y) {
        for (int x = 0; x < size.width(); ++x) {
            if ((x / 12 + y / 12) % 2 == 0)
                image.setPixelColor(x, y, QColor(40, 90, 160));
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

QString jpegFormat()
{
    const auto formats = Converter::writableFormats();
    if (formats.contains(QStringLiteral("jpeg")))
        return QStringLiteral("jpeg");
    if (formats.contains(QStringLiteral("jpg")))
        return QStringLiteral("jpg");
    return {};
}

struct WindowFixture {
    Backend backend;
    nak::Theme theme;
    nak::UiLanguage language{{}, {}};
    QQmlApplicationEngine engine;
    QSignalSpy warnings{&engine, &QQmlApplicationEngine::warnings};
    QQuickWindow *window = nullptr;

    void start(Qt::ColorScheme scheme = Qt::ColorScheme::Dark)
    {
        theme.update({}, scheme);
        engine.setInitialProperties({
            {QStringLiteral("backend"), QVariant::fromValue(&backend)},
            {QStringLiteral("theme"), QVariant::fromValue(&theme)},
            {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}
        });
        engine.loadFromModule("ImageConverter.App", "Main");
        QCOMPARE(engine.rootObjects().size(), 1);
        window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
        QVERIFY(window);
        window->requestActivate();
        QVERIFY(QTest::qWaitForWindowExposed(window));
        QVERIFY(QTest::qWaitForWindowActive(window));
        QTRY_VERIFY(window->property("captureReady").toBool());
    }

    QObject *object(const char *name) { return window->findChild<QObject *>(QString::fromLatin1(name)); }

    void click(const char *name)
    {
        auto *item = qobject_cast<QQuickItem *>(object(name));
        QVERIFY(item && item->isVisible() && item->isEnabled());
        const auto center = item->mapToScene(QPointF(item->width() / 2, item->height() / 2));
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center.toPoint());
    }

    void add(const QString &path)
    {
        backend.addUrls({QUrl::fromLocalFile(path)});
        QTRY_VERIFY(backend.hasInputs());
    }

    void capture(const QString &name)
    {
        const auto directory = qEnvironmentVariable("IMAGE_CONVERTER_CAPTURE_DIR");
        if (directory.isEmpty())
            return;
        const auto image = window->grabWindow();
        QVERIFY(!image.isNull());
        QVERIFY(image.save(QDir(directory).filePath(name)));
    }
};
}

class WindowTests : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void previewsAndConverts();
    void keepsExistingAndRetries();
    void cancelsRetriesAndShowsProgress();
    void reportsPartialFailures();
    void switchesCompactPreviewAndFiles();
    void browsesBatchWithKeyboard();
    void showsTheOpenDialog();
    void mobileSessionImportsExportsAndRestores();
};

void WindowTests::init()
{
    // Resizing and minimum-size hints are unsupported in the offscreen QPA.
    // Qt's animation timer also warns intermittently under offscreen load.
    QTest::failOnWarning(QRegularExpression(QStringLiteral(
        R"(\A(?!(?:This plugin does not support propagateSizeHints\(\)|Populating font family aliases took [0-9]+ ms\. Replace uses of missing font family \"Sans Serif\" with one that exists to avoid this cost\.|QUnifiedTimer::stopAnimationDriver: driver is not running)\s*\z))")));
}

void WindowTests::previewsAndConverts()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto input = directory.filePath(QStringLiteral("photo # 雪.png"));
    QVERIFY(writeImage(input, QSize(800, 600)));
    const auto original = readAll(input);
    const auto jpeg = jpegFormat();
    QVERIFY(!jpeg.isEmpty());

    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.click("openButton");
    auto *openDialog = fixture.object("openDialog");
    QVERIFY(openDialog);
    QTRY_VERIFY(openDialog->property("visible").toBool());
    QVERIFY(QMetaObject::invokeMethod(openDialog, "reject"));
    QTRY_VERIFY(!openDialog->property("visible").toBool());

    fixture.add(input);
    QCOMPARE(fixture.backend.inputs().size(), 1);
    QVERIFY(fixture.backend.previewUrl().isLocalFile());
    QCOMPARE(fixture.backend.previewInfo(), QStringLiteral("800 × 600 px"));
    auto *previewImage = qobject_cast<QQuickItem *>(fixture.object("previewImage"));
    QVERIFY(previewImage);
    QTRY_COMPARE(previewImage->property("status").toInt(), 1); // Image.Ready
    QTRY_VERIFY(previewImage->property("paintedWidth").toReal() > 0);
    fixture.capture(QStringLiteral("preview-light.png"));

    fixture.backend.setFormat(jpeg);
    fixture.backend.setMaxWidth(40);
    QCOMPARE(fixture.backend.format(), jpeg);
    QTRY_VERIFY(fixture.object("convertButton")->property("enabled").toBool());
    fixture.theme.update({}, Qt::ColorScheme::Dark);
    fixture.click("convertButton");
    QVERIFY(fixture.backend.busy());
    QVERIFY(fixture.object("progressBar")->property("visible").toBool());
    QVERIFY(fixture.object("cancelButton")->property("visible").toBool());
    fixture.capture(QStringLiteral("progress-dark.png"));
    QTRY_VERIFY(!fixture.backend.busy());
    QTRY_VERIFY(fixture.backend.summary().contains(QStringLiteral("Converted all 1")));
    QCOMPARE(fixture.backend.inputs().constFirst().toMap().value(QStringLiteral("status")).toString(),
             QStringLiteral("done"));
    QVERIFY(fixture.backend.inputs().constFirst().toMap().value(QStringLiteral("detail")).toString()
                .startsWith(QStringLiteral("40 × 30")));
    QTRY_VERIFY(previewImage->property("paintedWidth").toReal() > 0);
    fixture.capture(QStringLiteral("complete-dark.png"));

    const auto output = directory.filePath(QStringLiteral("photo # 雪.") + jpeg);
    QVERIFY2(QFile::exists(output), qPrintable(output));
    QCOMPARE(QImage(output).size(), QSize(40, 30));
    QCOMPARE(readAll(input), original);
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::keepsExistingAndRetries()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto input = directory.filePath(QStringLiteral("source.png"));
    QVERIFY(writeImage(input, QSize(60, 40)));
    const auto original = readAll(input);
    const auto jpeg = jpegFormat();
    QVERIFY(!jpeg.isEmpty());
    const auto output = directory.filePath(QStringLiteral("source.") + jpeg);
    {
        QFile existing(output);
        QVERIFY(existing.open(QIODevice::WriteOnly));
        existing.write("keep me");
    }

    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.add(input);
    fixture.backend.setFormat(jpeg);
    fixture.click("convertButton");
    QTRY_VERIFY(!fixture.backend.busy());
    QTRY_VERIFY(fixture.backend.summary().contains(QStringLiteral("failed")));
    const auto failed = fixture.backend.inputs().constFirst().toMap();
    QCOMPARE(failed.value(QStringLiteral("status")).toString(), QStringLiteral("failed"));
    QVERIFY(failed.value(QStringLiteral("detail")).toString().contains(QStringLiteral("already exists")));
    QCOMPARE(readAll(output), QByteArray("keep me"));
    QCOMPARE(readAll(input), original);
    QCOMPARE(fixture.object("convertButton")->property("text").toString(), QStringLiteral("Retry"));

    QVERIFY(QFile::remove(output));
    fixture.click("convertButton");
    QTRY_VERIFY(!fixture.backend.busy());
    QTRY_VERIFY(fixture.backend.summary().contains(QStringLiteral("Converted all 1")));
    QCOMPARE(fixture.backend.inputs().constFirst().toMap().value(QStringLiteral("status")).toString(),
             QStringLiteral("done"));
    QCOMPARE(QImage(output).size(), QSize(60, 40));
    QCOMPARE(readAll(input), original);
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::cancelsRetriesAndShowsProgress()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto outDir = directory.filePath(QStringLiteral("converted"));
    QVERIFY(QDir().mkdir(outDir));
    QStringList inputs;
    for (int i = 0; i < 4; ++i) {
        const auto path = directory.filePath(QStringLiteral("batch-%1.png").arg(i));
        QVERIFY(writeNoisyImage(path, QSize(1600, 1200)));
        inputs.append(path);
    }

    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Dark);
    for (const auto &path : inputs)
        fixture.add(path);
    QCOMPARE(fixture.backend.inputs().size(), 4);
    fixture.backend.setOutputDirectory(QUrl::fromLocalFile(outDir));
    QCOMPARE(fixture.backend.outputDir(), outDir);
    QCOMPARE(fixture.backend.outputLabel(), QStringLiteral("converted"));
    fixture.click("convertButton");
    for (int waited = 0; waited < 2000 && fixture.backend.busy() && fixture.backend.progress() <= 0; ++waited)
        QTest::qWait(5);
    QVERIFY(fixture.backend.busy());
    QVERIFY(fixture.backend.progress() > 0);
    fixture.capture(QStringLiteral("progress-dark.png"));
    fixture.click("cancelButton");
    QTRY_VERIFY(!fixture.backend.busy());
    QTRY_VERIFY(fixture.backend.summary().contains(QStringLiteral("Cancelled")));
    const auto items = fixture.backend.inputs();
    bool skipped = false;
    bool done = false;
    for (const auto &entry : items) {
        const auto status = entry.toMap().value(QStringLiteral("status")).toString();
        skipped = skipped || status == QStringLiteral("skipped");
        done = done || status == QStringLiteral("done");
    }
    QVERIFY(done);
    QVERIFY(skipped);
    QCOMPARE(fixture.object("convertButton")->property("text").toString(), QStringLiteral("Retry"));

    fixture.click("convertButton");
    QTRY_VERIFY(!fixture.backend.busy());
    QTRY_VERIFY(fixture.backend.summary().contains(QStringLiteral("Converted all 4")));
    for (int i = 0; i < 4; ++i)
        QVERIFY(QFile::exists(QDir(outDir).filePath(QStringLiteral("batch-%1.png").arg(i))));
    fixture.capture(QStringLiteral("retried-dark.png"));
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::reportsPartialFailures()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto corrupt = directory.filePath(QStringLiteral("broken.png"));
    {
        QFile file(corrupt);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("not an image");
    }
    const auto good = directory.filePath(QStringLiteral("good.png"));
    QVERIFY(writeImage(good, QSize(50, 30)));
    const auto originalGood = readAll(good);
    const auto originalCorrupt = readAll(corrupt);
    const auto jpeg = jpegFormat();
    QVERIFY(!jpeg.isEmpty());

    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.add(corrupt);
    QCOMPARE(fixture.backend.previewInfo(), QStringLiteral("Preview unavailable"));
    fixture.add(good);
    fixture.backend.setFormat(jpeg);
    fixture.click("convertButton");
    QTRY_VERIFY(!fixture.backend.busy());
    QVERIFY(fixture.backend.summary().contains(QStringLiteral("1 of 2 images")));
    QVERIFY(fixture.backend.summary().contains(QStringLiteral("1 failed")));
    const auto items = fixture.backend.inputs();
    QCOMPARE(items.at(0).toMap().value(QStringLiteral("status")).toString(), QStringLiteral("failed"));
    QCOMPARE(items.at(1).toMap().value(QStringLiteral("status")).toString(), QStringLiteral("done"));
    QCOMPARE(readAll(good), originalGood);
    QCOMPARE(readAll(corrupt), originalCorrupt);
    QVERIFY(!QFile::exists(directory.filePath(QStringLiteral("broken.") + jpeg)));
    QVERIFY(QFile::exists(directory.filePath(QStringLiteral("good.") + jpeg)));
    fixture.capture(QStringLiteral("partial.png"));
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::switchesCompactPreviewAndFiles()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto input = directory.filePath(QStringLiteral("compact.png"));
    QVERIFY(writeImage(input, QSize(320, 240)));

    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.add(input);
    fixture.backend.setMaxWidth(20000);
    fixture.backend.setMaxHeight(20000);
    fixture.window->resize(320, 420);
    auto *previewImage = qobject_cast<QQuickItem *>(fixture.object("previewImage"));
    QVERIFY(previewImage);
    QTRY_VERIFY(!previewImage->isVisible());
    auto *toggle = qobject_cast<QQuickItem *>(fixture.object("previewToggle"));
    QVERIFY(toggle && toggle->isVisible());
    fixture.capture(QStringLiteral("compact-files.png"));
    fixture.click("previewToggle");
    QTRY_VERIFY(previewImage->isVisible());
    QTRY_COMPARE(previewImage->property("status").toInt(), 1); // Image.Ready
    QTRY_VERIFY(previewImage->property("paintedWidth").toReal() > 0);
    fixture.capture(QStringLiteral("compact-preview.png"));

    for (const auto name : {"openButton", "convertButton", "outputButton"}) {
        auto *item = qobject_cast<QQuickItem *>(fixture.object(name));
        QVERIFY2(item, name);
        QVERIFY2(item->isVisible(), name);
        const auto edge = item->mapToScene(QPointF(item->width(), 0)).x();
        QVERIFY2(edge <= fixture.window->width() + 0.5, name);
    }
    fixture.click("filesToggle");
    QTRY_VERIFY(!previewImage->isVisible());
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::browsesBatchWithKeyboard()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QList<QUrl> urls;
    for (int i = 0; i < 12; ++i) {
        const auto path = directory.filePath(QStringLiteral("input-%1.png").arg(i + 1));
        QVERIFY(writeImage(path, QSize(32, 24)));
        urls.append(QUrl::fromLocalFile(path));
    }

    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.window->resize(320, 420);
    fixture.backend.addUrls(urls);
    auto *previewToggle = qobject_cast<QQuickItem *>(fixture.object("previewToggle"));
    auto *list = qobject_cast<QQuickItem *>(fixture.object("inputsList"));
    QVERIFY(previewToggle && list);
    QTRY_COMPARE(list->property("count").toInt(), 12);
    previewToggle->forceActiveFocus();
    // Platform focus policies can include different controls in the tab chain.
    for (int i = 0; i < 16 && !list->hasActiveFocus(); ++i)
        QTest::keyClick(fixture.window, Qt::Key_Tab);
    QVERIFY(list->hasActiveFocus());
    QCOMPARE(list->property("currentIndex").toInt(), 0);
    for (int i = 0; i < 11; ++i)
        QTest::keyClick(fixture.window, Qt::Key_Down);
    QCOMPARE(list->property("currentIndex").toInt(), 11);
    QTRY_VERIFY(list->property("atYEnd").toBool());
    fixture.capture(QStringLiteral("compact-keyboard-files.png"));
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::showsTheOpenDialog()
{
    WindowFixture fixture;
    fixture.start();
    fixture.click("openButton");
    auto *dialog = fixture.object("openDialog");
    QVERIFY(dialog);
    QTRY_VERIFY(dialog->property("visible").toBool());
    QVERIFY(QMetaObject::invokeMethod(dialog, "reject"));
    QTRY_VERIFY(!dialog->property("visible").toBool());
    QVERIFY(fixture.object("folderDialog"));
    QCOMPARE(fixture.warnings.count(), 0);
}
void WindowTests::mobileSessionImportsExportsAndRestores()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto session = directory.filePath(QStringLiteral("session"));
    const auto source = directory.filePath(QStringLiteral("photo.png"));
    QVERIFY(writeImage(source, QSize(40, 30)));
    const auto original = readAll(source);
    const auto jpeg = jpegFormat();
    QVERIFY(!jpeg.isEmpty());
    const auto url = QUrl::fromLocalFile(source);
    const auto status = [](const Backend &backend, int row, const char *key) {
        return backend.inputs().at(row).toMap().value(QString::fromLatin1(key)).toString();
    };
    {
        Backend backend;
        backend.useSession(session);
        backend.setFormat(jpeg);
        // Two documents with one name keep separate outputs.
        backend.addUrls({url, url});
        QTRY_VERIFY(!backend.transferring());
        QCOMPARE(backend.inputs().size(), 2);
        QCOMPARE(status(backend, 1, "name"), QStringLiteral("photo-2.png"));
        backend.start();
        QTRY_VERIFY(!backend.busy());
        QCOMPARE(status(backend, 1, "status"), QStringLiteral("done"));
        QVERIFY(backend.hasUnexported());

        backend.exportOutput(0, QUrl::fromLocalFile(directory.filePath(QStringLiteral("no/such/x.jpg"))));
        QTRY_VERIFY(!backend.transferring());
        QVERIFY(!backend.error().isEmpty());
        const auto target = directory.filePath(QStringLiteral("saved.") + jpeg);
        backend.exportOutput(0, QUrl::fromLocalFile(target));
        QTRY_VERIFY(!backend.transferring());
        QVERIFY2(backend.error().isEmpty(), qPrintable(backend.error()));
        QVERIFY(QImage(target).size() == QSize(40, 30));
    }
    // A new process finds the results, including the one not yet exported.
    {
        Backend backend;
        backend.useSession(session);
        QCOMPARE(backend.inputs().size(), 2);
        QCOMPARE(backend.format(), jpeg);
        QCOMPARE(status(backend, 1, "status"), QStringLiteral("done"));
        QVERIFY(backend.hasUnexported());
        QVERIFY(status(backend, 0, "detail").contains(QStringLiteral("Exported")));

        // A lost output means converting again, not a refusal.
        QVERIFY(QFile::remove(session + QStringLiteral("/out/photo-2.") + jpeg));
    }
    {
        Backend backend;
        backend.useSession(session);
        QCOMPARE(status(backend, 1, "status"), QStringLiteral("pending"));
        backend.start();
        QTRY_VERIFY(!backend.busy());
        QCOMPARE(status(backend, 1, "status"), QStringLiteral("done"));
        backend.clearInputs();
        QVERIFY(QDir(session + QStringLiteral("/in")).isEmpty());
        QVERIFY(QDir(session + QStringLiteral("/out")).isEmpty());
    }
    QCOMPARE(readAll(source), original);
}


QTEST_MAIN(WindowTests)
#include "window_tests.moc"
