#include "FocusTimer.h"
#include "capture.h"
#include "fakes.h"
#include "theme.h"
#include "ui_language.h"

#include <QDir>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

namespace {

FakeNotifier &availability(FakeNotifier &notifier, bool available)
{
    notifier.isAvailable = available;
    return notifier;
}

struct Harness {
    explicit Harness(bool notifierAvailable = true)
        : timer(clock, availability(notifier, notifierAvailable), dir.filePath("state/session.ini"))
        , language({}, {})
    {}

    QTemporaryDir dir;
    FakeClock clock;
    FakeNotifier notifier;
    FocusTimer timer;
    nak::Theme theme;
    nak::UiLanguage language;
    QQmlApplicationEngine engine;

    void prepare(Qt::ColorScheme scheme)
    {
        theme.update({}, scheme);
        engine.setInitialProperties({
            {QStringLiteral("timer"), QVariant::fromValue(&timer)},
            {QStringLiteral("theme"), QVariant::fromValue(&theme)},
            {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}
        });
    }

    QQuickWindow *load()
    {
        engine.loadFromModule("Focus.App", "Main");
        if (engine.rootObjects().size() != 1)
            return nullptr;
        return qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    }
};

void failOnUnexpectedWarnings()
{
#ifdef Q_OS_MACOS
    // The offscreen Qt backend can emit this one-time system font diagnostic.
    // Qt's animation timer also warns intermittently under offscreen load.
    QTest::failOnWarning(QRegularExpression(QStringLiteral(
        R"(\A(?!This plugin does not support propagateSizeHints\(\)\z)(?!Populating font family aliases took [0-9]+ ms\. Replace uses of missing font family "Sans Serif" with one that exists to avoid this cost\.\s*\z)(?!QUnifiedTimer::stopAnimationDriver: driver is not running\s*\z).*\z)")));
#else
    // Offscreen QPA emits this when a changing minimum size is propagated.
    // Qt's animation timer also warns intermittently under offscreen load.
    QTest::failOnWarning(QRegularExpression(QStringLiteral(
        R"(\A(?!This plugin does not support propagateSizeHints\(\)\z)(?!QUnifiedTimer::stopAnimationDriver: driver is not running\s*\z).*\z)")));
#endif
}

void clickButton(QQuickWindow *window, QQuickItem *button)
{
    const auto center = button->boundingRect().center();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, button->mapToScene(center).toPoint());
}

QString capture(QQuickWindow *window, const QString &name)
{
    const QString directory = qEnvironmentVariable("FOCUS_CAPTURE_DIR");
    if (directory.isEmpty())
        return {};
    const QString path = QDir(directory).filePath(name);
    const QString error = nak::captureWindow(*window, path, [] { return true; });
    if (error.isEmpty())
        qInfo().noquote() << "Captured" << path;
    return error;
}

} // namespace

class WindowTests : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void interaction_data();
    void interaction();
    void shortcuts();
    void completionAndTheme();
    void durationsAndErrors();
};

void WindowTests::initTestCase()
{
    QLocale::setDefault(QLocale::c());
}

void WindowTests::interaction_data()
{
    QTest::addColumn<bool>("compact");
    QTest::newRow("normal-mouse") << false;
    QTest::newRow("compact-keyboard") << true;
}

void WindowTests::interaction()
{
    QFETCH(bool, compact);
    failOnUnexpectedWarnings();
    Harness harness;
    QVERIFY(harness.dir.isValid());
    harness.prepare(Qt::ColorScheme::Dark);
    QSignalSpy warnings(&harness.engine, &QQmlApplicationEngine::warnings);
    auto *window = harness.load();
    QVERIFY(window);
    QCOMPARE(window->title(), QStringLiteral("Focus"));

    auto *mark = window->findChild<QQuickItem *>(QStringLiteral("focusMark"));
    auto *start = window->findChild<QQuickItem *>(QStringLiteral("startButton"));
    auto *pause = window->findChild<QQuickItem *>(QStringLiteral("pauseButton"));
    auto *reset = window->findChild<QQuickItem *>(QStringLiteral("resetButton"));
    auto *remaining = window->findChild<QQuickItem *>(QStringLiteral("remainingLabel"));
    auto *phaseStatus = window->findChild<QQuickItem *>(QStringLiteral("phaseStatus"));
    auto *completion = window->findChild<QQuickItem *>(QStringLiteral("completionMessage"));
    auto *focusSpin = window->findChild<QQuickItem *>(QStringLiteral("focusMinutesSpin"));
    auto *breakSpin = window->findChild<QQuickItem *>(QStringLiteral("breakMinutesSpin"));
    auto *notificationStatus = window->findChild<QQuickItem *>(QStringLiteral("notificationStatus"));
    auto *shortcutHint = window->findChild<QQuickItem *>(QStringLiteral("shortcutHint"));
    QVERIFY(mark && start && pause && reset && remaining && phaseStatus && completion);
    QVERIFY(focusSpin && breakSpin && notificationStatus && shortcutHint);

    window->requestActivate();
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QVERIFY(QTest::qWaitForWindowActive(window));
    QTRY_VERIFY(window->property("captureReady").toBool());

    QCOMPARE(remaining->property("text").toString(), QStringLiteral("25:00"));
    QCOMPARE(phaseStatus->property("text").toString(), QStringLiteral("Focus · Ready"));
    QCOMPARE(completion->property("text").toString(), QString());
    QVERIFY(start->isVisible() && pause->isVisible() && reset->isVisible());
    QVERIFY(focusSpin->isVisible() && breakSpin->isVisible());
    QVERIFY(shortcutHint->isVisible() && notificationStatus->isVisible());
    QVERIFY(start->isEnabled());
    QVERIFY(!pause->isEnabled());
    QVERIFY(reset->isEnabled());
    QVERIFY(focusSpin->isEnabled());
    QVERIFY(breakSpin->isEnabled());
    QCOMPARE(notificationStatus->property("text").toString(),
             QStringLiteral("System notifications: on"));
    QCOMPARE(focusSpin->property("from").toInt(), 1);
    QCOMPARE(focusSpin->property("to").toInt(), 180);

    if (compact) {
        window->resize(window->minimumWidth(), window->minimumHeight());
        QTest::keyClick(window, Qt::Key_Tab);
        QTRY_VERIFY(start->hasActiveFocus());
        QVERIFY(start->property("visualFocus").toBool());
        auto error = capture(window, QStringLiteral("compact-focus.png"));
        QVERIFY2(error.isEmpty(), qPrintable(error));

        QTest::keyClick(window, Qt::Key_Space);
        QTRY_COMPARE(harness.timer.status(), FocusTimer::Running);
        QVERIFY(start->isEnabled() == false);
        QVERIFY(pause->isEnabled());
        QVERIFY(!focusSpin->isEnabled());
        QVERIFY(!breakSpin->isEnabled());
        harness.clock.advance(5 * 60000);
        harness.timer.reconcile();
        QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("20:00"));
        error = capture(window, QStringLiteral("compact-running.png"));
        QVERIFY2(error.isEmpty(), qPrintable(error));

        QTest::keyClick(window, Qt::Key_P, Qt::ControlModifier);
        QTRY_COMPARE(harness.timer.status(), FocusTimer::Paused);
        QTRY_COMPARE(start->property("text").toString(), QStringLiteral("Resume"));
        QVERIFY(start->isEnabled());
        error = capture(window, QStringLiteral("compact-paused.png"));
        QVERIFY2(error.isEmpty(), qPrintable(error));

        QTest::keyClick(window, Qt::Key_R, Qt::ControlModifier);
        QTRY_COMPARE(harness.timer.status(), FocusTimer::Idle);
        QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("25:00"));
        QTRY_VERIFY(focusSpin->isEnabled());
    } else {
        clickButton(window, start);
        QTRY_COMPARE(harness.timer.status(), FocusTimer::Running);
        harness.clock.advance(5 * 60000);
        harness.timer.reconcile();
        QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("20:00"));
        auto error = capture(window, QStringLiteral("normal-running.png"));
        QVERIFY2(error.isEmpty(), qPrintable(error));

        clickButton(window, pause);
        QTRY_COMPARE(harness.timer.status(), FocusTimer::Paused);
        QTRY_COMPARE(start->property("text").toString(), QStringLiteral("Resume"));
        QCOMPARE(remaining->property("text").toString(), QStringLiteral("20:00"));

        clickButton(window, reset);
        QTRY_COMPARE(harness.timer.status(), FocusTimer::Idle);
        QTRY_COMPARE(start->property("text").toString(), QStringLiteral("Start"));
        QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("25:00"));
        QVERIFY(focusSpin->isEnabled());
    }
    QCOMPARE(warnings.count(), 0);
}

void WindowTests::shortcuts()
{
    failOnUnexpectedWarnings();
    Harness harness;
    QVERIFY(harness.dir.isValid());
    harness.prepare(Qt::ColorScheme::Dark);
    QSignalSpy warnings(&harness.engine, &QQmlApplicationEngine::warnings);
    auto *window = harness.load();
    QVERIFY(window);
    auto *remaining = window->findChild<QQuickItem *>(QStringLiteral("remainingLabel"));
    auto *focusSpin = window->findChild<QQuickItem *>(QStringLiteral("focusMinutesSpin"));
    QVERIFY(remaining && focusSpin);

    window->requestActivate();
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QVERIFY(QTest::qWaitForWindowActive(window));
    QTRY_VERIFY(window->property("captureReady").toBool());

    QTest::keyClick(window, Qt::Key_Return, Qt::ControlModifier);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Running);
    QVERIFY(!focusSpin->isEnabled());
    harness.clock.advance(60000);
    harness.timer.reconcile();
    QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("24:00"));

    QTest::keyClick(window, Qt::Key_P, Qt::ControlModifier);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Paused);
    QVERIFY(!focusSpin->isEnabled());

    QTest::keyClick(window, Qt::Key_R, Qt::ControlModifier);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Idle);
    QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("25:00"));
    QCOMPARE(harness.timer.phase(), FocusTimer::Focus);
    QVERIFY(focusSpin->isEnabled());
    QVERIFY(harness.notifier.messages.isEmpty());
    QCOMPARE(warnings.count(), 0);
}

void WindowTests::completionAndTheme()
{
    failOnUnexpectedWarnings();
    Harness harness;
    QVERIFY(harness.dir.isValid());
    QVERIFY(harness.timer.setFocusMinutes(1));
    QVERIFY(harness.timer.setBreakMinutes(1));
    harness.prepare(Qt::ColorScheme::Light);
    QSignalSpy warnings(&harness.engine, &QQmlApplicationEngine::warnings);
    auto *window = harness.load();
    QVERIFY(window);
    auto *remaining = window->findChild<QQuickItem *>(QStringLiteral("remainingLabel"));
    auto *phaseStatus = window->findChild<QQuickItem *>(QStringLiteral("phaseStatus"));
    auto *completion = window->findChild<QQuickItem *>(QStringLiteral("completionMessage"));
    auto *reset = window->findChild<QQuickItem *>(QStringLiteral("resetButton"));
    QVERIFY(remaining && phaseStatus && completion && reset);

    QCOMPARE(window->color(), harness.theme.colors().background);
    const QColor lightBackground = harness.theme.colors().background;
    harness.theme.update({}, Qt::ColorScheme::Dark);
    QTRY_COMPARE(window->color(), harness.theme.colors().background);
    QVERIFY(window->color() != lightBackground);

    window->requestActivate();
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QVERIFY(QTest::qWaitForWindowActive(window));
    QTRY_VERIFY(window->property("captureReady").toBool());
    QCOMPARE(remaining->property("text").toString(), QStringLiteral("01:00"));
    QCOMPARE(phaseStatus->property("text").toString(), QStringLiteral("Focus · Ready"));
    QCOMPARE(completion->property("text").toString(), QString());

    QTest::keyClick(window, Qt::Key_Return, Qt::ControlModifier);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Running);
    harness.clock.advance(60000);
    harness.timer.reconcile();
    QTRY_COMPARE(completion->property("text").toString(),
                 QStringLiteral("Focus complete. Break started."));
    QTRY_COMPARE(phaseStatus->property("text").toString(), QStringLiteral("Break · Running"));
    QCOMPARE(harness.notifier.messages.size(), 1);
    QCOMPARE(harness.notifier.messages.at(0).title, QStringLiteral("Focus complete"));
    QCOMPARE(harness.notifier.messages.at(0).body, QStringLiteral("Time for a break."));
    auto error = capture(window, QStringLiteral("completion.png"));
    QVERIFY2(error.isEmpty(), qPrintable(error));

    harness.clock.advance(60000);
    harness.timer.reconcile();
    QTRY_COMPARE(completion->property("text").toString(),
                 QStringLiteral("Break complete. Ready to focus again."));
    QTRY_COMPARE(phaseStatus->property("text").toString(), QStringLiteral("Focus · Ready"));
    QCOMPARE(harness.notifier.messages.size(), 2);
    QCOMPARE(harness.notifier.messages.at(1).title, QStringLiteral("Break complete"));
    QVERIFY(harness.timer.hasCompletion());
    QCOMPARE(harness.timer.lastCompletedPhase(), FocusTimer::Break);

    clickButton(window, reset);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Idle);
    QTRY_COMPARE(completion->property("text").toString(), QString());
    QVERIFY(!harness.timer.hasCompletion());
    QCOMPARE(warnings.count(), 0);
}

void WindowTests::durationsAndErrors()
{
    failOnUnexpectedWarnings();
    Harness harness;
    QVERIFY(harness.dir.isValid());
    harness.prepare(Qt::ColorScheme::Dark);
    QSignalSpy warnings(&harness.engine, &QQmlApplicationEngine::warnings);
    auto *window = harness.load();
    QVERIFY(window);
    auto *start = window->findChild<QQuickItem *>(QStringLiteral("startButton"));
    auto *reset = window->findChild<QQuickItem *>(QStringLiteral("resetButton"));
    auto *remaining = window->findChild<QQuickItem *>(QStringLiteral("remainingLabel"));
    auto *focusSpin = window->findChild<QQuickItem *>(QStringLiteral("focusMinutesSpin"));
    auto *breakSpin = window->findChild<QQuickItem *>(QStringLiteral("breakMinutesSpin"));
    auto *errorLabel = window->findChild<QQuickItem *>(QStringLiteral("errorLabel"));
    QVERIFY(start && reset && remaining && focusSpin && breakSpin && errorLabel);

    window->requestActivate();
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QVERIFY(QTest::qWaitForWindowActive(window));
    QTRY_VERIFY(window->property("captureReady").toBool());
    QCOMPARE(focusSpin->property("value").toInt(), 25);
    QCOMPARE(breakSpin->property("value").toInt(), 5);

    QVERIFY(harness.timer.setFocusMinutes(30));
    QTRY_COMPARE(focusSpin->property("value").toInt(), 30);
    QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("30:00"));
    QVERIFY(harness.timer.setBreakMinutes(10));
    QTRY_COMPARE(breakSpin->property("value").toInt(), 10);

    QVERIFY(!harness.timer.setFocusMinutes(0));
    QTRY_VERIFY(errorLabel->isVisible());
    QVERIFY(!errorLabel->property("text").toString().isEmpty());
    QVERIFY(!harness.timer.setBreakMinutes(500));
    QTRY_VERIFY(errorLabel->isVisible());

    clickButton(window, start);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Running);
    QVERIFY(!focusSpin->isEnabled());
    QVERIFY(!breakSpin->isEnabled());
    QVERIFY(!harness.timer.setFocusMinutes(40));
    QVERIFY(!harness.timer.durationsEditable());

    clickButton(window, reset);
    QTRY_COMPARE(harness.timer.status(), FocusTimer::Idle);
    QTRY_VERIFY(focusSpin->isEnabled());
    QVERIFY(harness.timer.setFocusMinutes(40));
    QTRY_VERIFY(!errorLabel->isVisible());
    QTRY_COMPARE(remaining->property("text").toString(), QStringLiteral("40:00"));
    QCOMPARE(warnings.count(), 0);
}

QTEST_MAIN(WindowTests)
#include "window_tests.moc"
