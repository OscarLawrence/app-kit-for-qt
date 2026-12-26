#include "Backend.h"
#include "DraftKeeper.h"
#include "DesktopFiles.h"
#include "Preview.h"
#include "theme.h"
#include "ui_language.h"

#include <QDir>
#include <QGuiApplication>
#include <QQmlComponent>
#include <QTextCursor>
#include <QTextDocument>
#include <QKeySequence>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

namespace {
struct WindowFixture {
    explicit WindowFixture(bool realPicker = false) : picker(realPicker) {}

    Picker picker;
    Backend backend{picker};
    nak::Theme theme;
    nak::UiLanguage language{{}, {}};
    QQmlApplicationEngine engine;
    QSignalSpy warnings{&engine, &QQmlApplicationEngine::warnings};
    QSignalSpy requests{&picker, &Picker::requested};
    QQuickWindow *window = nullptr;

    void start(Qt::ColorScheme scheme = Qt::ColorScheme::Dark)
    {
        theme.update({}, scheme);
        engine.setInitialProperties({
            {QStringLiteral("backend"), QVariant::fromValue(&backend)},
            {QStringLiteral("picker"), QVariant::fromValue(&picker)},
            {QStringLiteral("theme"), QVariant::fromValue(&theme)},
            {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}
        });
        engine.loadFromModule("Markdown.App", "Main");
        QCOMPARE(engine.rootObjects().size(), 1);
        window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
        QVERIFY(window);
        window->requestActivate();
        QVERIFY(QTest::qWaitForWindowExposed(window));
        QVERIFY(QTest::qWaitForWindowActive(window));
        QTRY_VERIFY(window->property("captureReady").toBool());
    }

    QObject *object(const char *name) { return window->findChild<QObject *>(QString::fromLatin1(name)); }

    void key(QKeySequence::StandardKey shortcut)
    {
        const auto bindings = QKeySequence::keyBindings(shortcut);
        QVERIFY(!bindings.isEmpty());
        QTest::keySequence(window, bindings.constFirst());
    }

    void click(const char *name)
    {
        auto *item = qobject_cast<QQuickItem *>(object(name));
        QVERIFY(item && item->isVisible() && item->isEnabled());
        const auto center = item->mapToScene(QPointF(item->width() / 2, item->height() / 2));
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center.toPoint());
    }

    void open(const QString &path)
    {
        key(QKeySequence::Open);
        QTRY_VERIFY(picker.active());
        QVERIFY(!requests.constLast().constFirst().toBool());
        picker.resolve(QUrl::fromLocalFile(path));
        QTRY_VERIFY(!backend.busy());
        QCOMPARE(backend.path(), path);
    }

    void capture(const QString &name)
    {
        const auto directory = qEnvironmentVariable("MARKDOWN_CAPTURE_DIR");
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
    void editUndoAndSave();
    void keepDraftOnFailureAndConflict();
    void dismissUnsavedSafely();
    void findAndRenderAtCompactWidth();
    void previewOmitsAssets();
    void showsTheQtPicker();
    void mobileDraftSurvivesAndExports();
};

void WindowTests::init()
{
    // Resizing and minimum-size hints are unsupported in the offscreen QPA.
    // Qt's animation timer also warns intermittently under offscreen load.
    QTest::failOnWarning(QRegularExpression(QStringLiteral(
        R"(\A(?!(?:This plugin does not support propagateSizeHints\(\)|Populating font family aliases took [0-9]+ ms\. Replace uses of missing font family "Sans Serif" with one that exists to avoid this cost\.|QUnifiedTimer::stopAnimationDriver: driver is not running)\s*\z))")));
}

void WindowTests::editUndoAndSave()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("航海 # café.md"));
    const QByteArray original("\xef\xbb\xbf# Café\r\none two\u2028three\r\n");
    QVERIFY(desktop::save(path, original, std::nullopt).isEmpty());
    WindowFixture fixture;
    fixture.start();
    fixture.open(path);
    auto *editor = fixture.object("editor");
    QVERIFY(editor);
    QTRY_VERIFY(editor->property("activeFocus").toBool());
    QTRY_COMPARE(editor->property("cursorPosition").toInt(), 0);
    QVERIFY(!fixture.backend.dirty());
    QSignalSpy dirty(&fixture.backend, &Backend::dirtyChanged);

    fixture.key(QKeySequence::Save);
    QTRY_VERIFY(!fixture.backend.busy());
    QString error;
    QCOMPARE(desktop::read(path, error), std::optional(original));
    QTest::keyClick(fixture.window, Qt::Key_X);
    QTRY_VERIFY(fixture.backend.dirty());
    fixture.key(QKeySequence::Undo);
    QTRY_VERIFY(!fixture.backend.dirty());
    QCOMPARE(dirty.count(), 2);
    fixture.click("redoButton");
    QTRY_VERIFY(fixture.backend.dirty());
    fixture.key(QKeySequence::Save);
    QTRY_VERIFY(!fixture.backend.busy());
    QCOMPARE(fixture.backend.error(), QString());
    QVERIFY(!fixture.backend.dirty());
    QByteArray edited = original;
    edited.insert(3, 'x');
    QCOMPARE(desktop::read(path, error), std::optional(edited));
    fixture.key(QKeySequence::Undo);
    QTRY_VERIFY(fixture.backend.dirty());
    fixture.key(QKeySequence::Redo);
    QTRY_VERIFY(!fixture.backend.dirty());
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::keepDraftOnFailureAndConflict()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("input.md"));
    QVERIFY(desktop::save(path, "old", std::nullopt).isEmpty());
    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.open(path);

    fixture.key(QKeySequence::New);
    QTRY_VERIFY(fixture.backend.path().isEmpty());
    QTest::keyClick(fixture.window, Qt::Key_A);
    QTRY_VERIFY(fixture.backend.dirty());
    fixture.key(QKeySequence::Save);
    QTRY_VERIFY(fixture.picker.active());
    QVERIFY(fixture.requests.constLast().constFirst().toBool());
    fixture.picker.resolve(QUrl::fromLocalFile(directory.filePath(QStringLiteral("missing/file.md"))));
    QTRY_VERIFY(!fixture.backend.busy());
    QVERIFY(!fixture.backend.error().isEmpty());
    QVERIFY(fixture.backend.path().isEmpty());
    QVERIFY(fixture.backend.dirty());

    fixture.key(QKeySequence::Open);
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    fixture.click("discardButton");
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve(QUrl(QStringLiteral("https://example.invalid/test.md")));
    QCOMPARE(fixture.backend.error(), QStringLiteral("Choose a local file."));
    QVERIFY(fixture.backend.path().isEmpty());
    QVERIFY(fixture.backend.dirty());

    fixture.key(QKeySequence::Open);
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    fixture.click("discardButton");
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve(QUrl::fromLocalFile(path));
    QTRY_COMPARE(fixture.backend.path(), path);
    QVERIFY(!fixture.backend.dirty());
    fixture.key(QKeySequence::MoveToEndOfDocument);
    QTest::keyClick(fixture.window, Qt::Key_A);
    QTRY_VERIFY(fixture.backend.dirty());

    QVERIFY(desktop::save(path, "external", QByteArray("old")).isEmpty());
    fixture.key(QKeySequence::Save);
    QTRY_VERIFY(!fixture.backend.busy());
    QVERIFY(fixture.backend.error().contains(QStringLiteral("changed on disk")));
    QVERIFY(fixture.backend.dirty());
    QCOMPARE(fixture.backend.path(), path);
    QString error;
    QCOMPARE(desktop::read(path, error), std::optional(QByteArray("external")));
    QTRY_VERIFY(fixture.object("preview")->property("text").toString().contains(QStringLiteral("olda")));
    fixture.capture(QStringLiteral("conflict.png"));

    const auto copy = directory.filePath(QStringLiteral("copy.md"));
    fixture.key(QKeySequence::SaveAs);
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve(QUrl::fromLocalFile(copy));
    QTRY_COMPARE(fixture.backend.path(), copy);
    QVERIFY(!fixture.backend.dirty());
    QCOMPARE(desktop::read(copy, error), std::optional(QByteArray("olda")));
    QCOMPARE(desktop::read(path, error), std::optional(QByteArray("external")));
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::dismissUnsavedSafely()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("draft.md"));
    WindowFixture fixture;
    fixture.start();
    QTest::keyClick(fixture.window, Qt::Key_A);
    QTRY_VERIFY(fixture.backend.dirty());

    fixture.window->close();
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    QTRY_VERIFY(fixture.object("keepEditing")->property("activeFocus").toBool());
    fixture.capture(QStringLiteral("dismissal.png"));
    QTest::keyClick(fixture.window, Qt::Key_Escape);
    QTRY_VERIFY(!fixture.object("dismissal")->property("opened").toBool());
    QVERIFY(fixture.window->isVisible());
    QVERIFY(fixture.backend.dirty());

    fixture.key(QKeySequence::Open);
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    fixture.click("discardButton");
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve();
    QVERIFY(fixture.backend.dirty());
    QVERIFY(fixture.backend.path().isEmpty());

    fixture.key(QKeySequence::Open);
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    fixture.click("discardButton");
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve(QUrl::fromLocalFile(path));
    QTRY_VERIFY(!fixture.backend.busy());
    QVERIFY(!fixture.backend.error().isEmpty());
    QVERIFY(fixture.backend.dirty());

    fixture.key(QKeySequence::New);
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    fixture.click("saveBeforeDismissal");
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve();
    QVERIFY(fixture.backend.dirty());

    fixture.key(QKeySequence::New);
    QTRY_VERIFY(fixture.object("dismissal")->property("opened").toBool());
    fixture.click("saveBeforeDismissal");
    QTRY_VERIFY(fixture.picker.active());
    fixture.picker.resolve(QUrl::fromLocalFile(path));
    QTRY_VERIFY(!fixture.backend.busy());
    QVERIFY(fixture.backend.path().isEmpty());
    QVERIFY(!fixture.backend.dirty());
    QString error;
    QCOMPARE(desktop::read(path, error), std::optional(QByteArray("a")));
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::findAndRenderAtCompactWidth()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("Field Notes.md"));
    const QByteArray markdown("# Field notes\n\nA **native** Markdown preview for a quick draft.\n\n"
                              "- Pack a compass\n- Take a compass reading\n\n"
                              "> Return before dusk.\n\n`route.md`\n");
    QVERIFY(desktop::save(path, markdown, std::nullopt).isEmpty());
    WindowFixture fixture;
    fixture.start(Qt::ColorScheme::Light);
    fixture.open(path);
    auto *editor = qobject_cast<QQuickItem *>(fixture.object("editor"));
    auto *preview = qobject_cast<QQuickItem *>(fixture.object("preview"));
    QVERIFY(editor && preview);
    QVERIFY(editor->isVisible());
    QVERIFY(preview->isVisible());
    QTRY_VERIFY(preview->property("text").toString().contains(QStringLiteral("<h1")));
    fixture.capture(QStringLiteral("split-light.png"));
    fixture.window->resize(320, 420);
    QTRY_VERIFY(!preview->isVisible());
    auto *findButton = qobject_cast<QQuickItem *>(fixture.object("findButton"));
    QVERIFY(findButton);
    QTRY_VERIFY(findButton->mapToScene(QPointF(findButton->width(), 0)).x() <= fixture.window->width());
    fixture.click("previewButton");
    QTRY_VERIFY(preview->isVisible() && !editor->isVisible());
    fixture.capture(QStringLiteral("compact-preview.png"));
    fixture.key(QKeySequence::Find);
    auto *find = fixture.object("findField");
    QVERIFY(find);
    QTRY_VERIFY(find->property("activeFocus").toBool());
    QVERIFY(editor->isVisible());
    find->setProperty("text", QStringLiteral("Compass"));
    QTest::keyClick(fixture.window, Qt::Key_Return);
    QCOMPARE(editor->property("selectedText").toString(), QStringLiteral("compass"));
    const auto first = editor->property("selectionStart").toInt();
    QTest::keyClick(fixture.window, Qt::Key_Return);
    QVERIFY(editor->property("selectionStart").toInt() > first);
    QTest::keyClick(fixture.window, Qt::Key_Return);
    QCOMPARE(editor->property("selectionStart").toInt(), first);
    fixture.capture(QStringLiteral("compact-find.png"));
    QTest::keyClick(fixture.window, Qt::Key_Escape);
    QTRY_VERIFY(editor->hasActiveFocus());
    QVERIFY(!find->property("visible").toBool());
    fixture.capture(QStringLiteral("compact-editor.png"));
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::previewOmitsAssets()
{
    const auto html = renderMarkdown(QStringLiteral(
        "# Heading\n\n![remote caption](https://example.invalid/test.png) "
        "![local caption](file:///tmp/test.png)\n\n"
        "<img src=\"https://example.invalid/raw.png\">\n\n"
        "[a link](https://example.invalid/page)"));
    QVERIFY(html.contains(QStringLiteral("<h1")));
    QVERIFY(html.contains(QStringLiteral("remote caption")));
    QVERIFY(html.contains(QStringLiteral("local caption")));
    QVERIFY(!html.contains(QStringLiteral("<img")));
    QVERIFY(!html.contains(QStringLiteral("test.png")));
    QVERIFY(!html.contains(QStringLiteral("src=\"https://example.invalid/raw.png\"")));
}

void WindowTests::showsTheQtPicker()
{
    WindowFixture fixture(true);
    fixture.start();
    fixture.key(QKeySequence::Open);
    auto *dialog = fixture.object("qtFileDialog");
    QVERIFY(dialog);
    QTRY_VERIFY(dialog->property("visible").toBool());
    QVERIFY(QMetaObject::invokeMethod(dialog, "reject"));
    QTRY_VERIFY(!fixture.picker.active());
    QVERIFY(fixture.backend.error().isEmpty());
    QCOMPARE(fixture.warnings.count(), 0);
}

void WindowTests::mobileDraftSurvivesAndExports()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto draftPath = directory.filePath(QStringLiteral("data/draft.json"));
    const auto source = directory.filePath(QStringLiteral("source.md"));
    const auto target = directory.filePath(QStringLiteral("copy.md"));
    const QByteArray original("# One\r\ntwo\r\n");
    QVERIFY(desktop::save(source, original, std::nullopt).isEmpty());
    const auto location = [](const QString &path) {
        return QUrl::fromLocalFile(path).toString(QUrl::FullyEncoded);
    };

    const auto session = [&](auto &&body) {
        Picker picker(false, true);
        Backend backend(picker, pickedDocuments());
        DraftKeeper keeper(backend, draftPath);
        QQuickTextDocument *editor = nullptr;
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData("import QtQuick\nTextEdit {}", {});
        std::unique_ptr<QObject> item(component.create());
        QVERIFY(item);
        editor = item->property("textDocument").value<QQuickTextDocument *>();
        QVERIFY(editor);
        backend.attach(editor);
        keeper.restore();
        body(picker, backend, keeper, *editor->textDocument());
    };

    session([&](Picker &picker, Backend &backend, DraftKeeper &keeper, QTextDocument &text) {
        backend.requestOpen();
        picker.resolve(QUrl::fromLocalFile(source));
        QTRY_VERIFY(!backend.busy());
        QCOMPARE(backend.name(), QStringLiteral("source.md"));
        QTextCursor cursor(&text);
        cursor.movePosition(QTextCursor::End);
        cursor.insertText(QStringLiteral("edited"));
        QVERIFY(backend.dirty());
        keeper.commit();
    });
    // The process ended: the edit is restored and still counts as not exported.
    session([&](Picker &picker, Backend &backend, DraftKeeper &, QTextDocument &text) {
        QVERIFY(backend.dirty());
        QCOMPARE(text.toPlainText(), QStringLiteral("# One\ntwo\nedited"));
        QCOMPARE(backend.name(), QStringLiteral("source.md"));
        QCOMPARE(backend.path(), location(source));

        // Save is an export: it asks for a destination; a failure keeps the draft.
        backend.save();
        QVERIFY(picker.active());
        picker.resolve(QUrl::fromLocalFile(directory.filePath(QStringLiteral("missing/x.md"))));
        QTRY_VERIFY(!backend.busy());
        QVERIFY(!backend.error().isEmpty());
        QVERIFY(backend.dirty());

        backend.save();
        picker.resolve(QUrl::fromLocalFile(target));
        QTRY_VERIFY(!backend.busy());
        QVERIFY2(backend.error().isEmpty(), qPrintable(backend.error()));
        QVERIFY(!backend.dirty());
    });
    QFile exported(target);
    QVERIFY(exported.open(QIODevice::ReadOnly));
    QCOMPARE(exported.readAll(), QByteArray("# One\r\ntwo\r\nedited"));
    QFile untouched(source);
    QVERIFY(untouched.open(QIODevice::ReadOnly));
    QCOMPARE(untouched.readAll(), original);

    // A damaged draft is set aside, not overwritten.
    QFile damaged(draftPath);
    QVERIFY(damaged.open(QIODevice::WriteOnly));
    damaged.write("not json");
    damaged.close();
    session([&](Picker &, Backend &backend, DraftKeeper &keeper, QTextDocument &) {
        QVERIFY(!backend.error().isEmpty());
        keeper.commit();
    });
    const auto aside = QDir(directory.filePath(QStringLiteral("data")))
        .entryList({QStringLiteral("draft.json.damaged-*")}, QDir::Files);
    QCOMPARE(aside.size(), 1);
}

QTEST_MAIN(WindowTests)
#include "window_tests.moc"
