#include "counter.h"
#include "capture.h"
#include "theme.h"
#include "ui_language.h"

#include <QDir>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QTest>
#include <QTranslator>

namespace {

QVariantMap rootProperties(Counter &counter, nak::Theme &theme, nak::UiLanguage &language)
{
    return {{QStringLiteral("counter"), QVariant::fromValue(&counter)},
            {QStringLiteral("theme"), QVariant::fromValue(&theme)},
            {QStringLiteral("uiLanguage"), QVariant::fromValue(&language)}};
}

class FixtureTranslator final : public QTranslator
{
public:
    bool isEmpty() const override { return false; }

    QString translate(const char *context, const char *source, const char *, int) const override
    {
        if (QByteArrayView(context) != "Main")
            return {};
        if (QByteArrayView(source) == "Counter")
            return QStringLiteral("العدّاد");
        if (QByteArrayView(source) == "Total count")
            return QStringLiteral("العدد الإجمالي");
        if (QByteArrayView(source) == "Count")
            return QStringLiteral("أضف واحدًا");
        if (QByteArrayView(source) == "Tab to focus · Space to count")
            return QStringLiteral("اضغط على مفتاح الجدولة للانتقال إلى الزر ثم اضغط على مفتاح المسافة لزيادة العدد الإجمالي");
        return {};
    }
};

} // namespace

class CounterWindowTests : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void interaction_data();
    void interaction();
    void liveThemeAndLanguage();
#ifdef COUNTER_HAS_CATALOGS
    void embeddedCatalogs();
#endif
};

void CounterWindowTests::initTestCase()
{
    QLocale::setDefault(QLocale::c());
}

void CounterWindowTests::interaction_data()
{
    QTest::addColumn<bool>("compact");
    QTest::newRow("normal-mouse") << false;
    QTest::newRow("compact-keyboard") << true;
}

void CounterWindowTests::interaction()
{
    QFETCH(bool, compact);
    // Qt's animation timer warns intermittently under offscreen load.
    QTest::failOnWarning(QRegularExpression(QStringLiteral(
        R"(\A(?!QUnifiedTimer::stopAnimationDriver: driver is not running\s*\z))")));

    Counter counter;
    nak::Theme theme;
    theme.update({}, Qt::ColorScheme::Dark);
    nak::UiLanguage language({}, {});
    QQmlApplicationEngine engine;
    QSignalSpy warnings(&engine, &QQmlApplicationEngine::warnings);
    engine.setInitialProperties(rootProperties(counter, theme, language));
    engine.loadFromModule("NativeAppKit.Counter", "Main");
    QCOMPARE(engine.rootObjects().size(), 1);
    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    QVERIFY(window);
    auto *label = window->findChild<QQuickItem *>(QStringLiteral("countLabel"));
    auto *button = window->findChild<QQuickItem *>(QStringLiteral("countButton"));
    auto *mark = window->findChild<QQuickItem *>(QStringLiteral("counterMark"));
    QVERIFY(label);
    QVERIFY(button);
    QVERIFY(mark);

    if (compact)
        window->resize(window->minimumSize());
    window->requestActivate();
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QVERIFY(QTest::qWaitForWindowActive(window));
    QTRY_COMPARE(mark->property("status").toInt(), 1); // Image.Ready
    QCOMPARE(label->property("text").toString(), QStringLiteral("0"));
    QVERIFY(button->isVisible());

    if (compact) {
        QVERIFY(!button->hasActiveFocus());
        QTest::keyClick(window, Qt::Key_Tab);
        QTRY_VERIFY(button->hasActiveFocus());
        QVERIFY(button->property("visualFocus").toBool());
        QTest::keyClick(window, Qt::Key_Space);
        QTest::keyClick(window, Qt::Key_Space);
    } else {
        const auto center = button->boundingRect().center();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, button->mapToScene(center).toPoint());
    }

    const int expected = compact ? 2 : 1;
    QCOMPARE(counter.count(), expected);
    QTRY_COMPARE(label->property("text").toString(), QString::number(expected));

    const QString captureDir = qEnvironmentVariable("COUNTER_CAPTURE_DIR");
    if (!captureDir.isEmpty()) {
        const QString path = QDir(captureDir).filePath(
            QString::fromLatin1(QTest::currentDataTag()) + QStringLiteral(".png"));
        const auto error = nak::captureWindow(*window, path, [] { return true; });
        QVERIFY2(error.isEmpty(), qPrintable(error));
        qInfo().noquote() << "Captured" << path;
    }
    QCOMPARE(warnings.count(), 0);
}

void CounterWindowTests::liveThemeAndLanguage()
{
    // Offscreen QPA emits this when a translated minimum size is propagated;
    // Qt's animation timer warns intermittently under offscreen load.
    QTest::failOnWarning(QRegularExpression(QStringLiteral(
        R"(\A(?!This plugin does not support propagateSizeHints\(\)\z)(?!QUnifiedTimer::stopAnimationDriver: driver is not running\s*\z).*\z)")));
    FixtureTranslator translator;
    Counter counter;
    nak::Theme theme;
    nak::UiLanguage language({}, {});
    nak::Preferences preferences;
    preferences.omarchy = false;
    preferences.textScale = 1.5;
    theme.update(preferences, Qt::ColorScheme::Light);
    QQmlApplicationEngine engine;
    QSignalSpy warnings(&engine, &QQmlApplicationEngine::warnings);
    connect(&language, &nak::UiLanguage::changed, &engine, &QQmlApplicationEngine::retranslate);
    engine.setInitialProperties(rootProperties(counter, theme, language));
    engine.loadFromModule("NativeAppKit.Counter", "Main");
    QCOMPARE(engine.rootObjects().size(), 1);
    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    QVERIFY(window);
    window->resize(320, 480);
    QVERIFY(QTest::qWaitForWindowExposed(window));
    auto *heading = window->findChild<QQuickItem *>("heading");
    auto *mark = window->findChild<QQuickItem *>("counterMark");
    auto *hint = window->findChild<QQuickItem *>("keyboardHint");
    auto *button = window->findChild<QQuickItem *>("countButton");
    QVERIFY(heading && mark && hint && button);
    QTRY_COMPARE(mark->property("status").toInt(), 1);
    QTRY_VERIFY(mark->x() < heading->x());
    QCOMPARE(window->color(), theme.colors().background);
    theme.update(preferences, Qt::ColorScheme::Dark);
    QTRY_COMPARE(window->color(), theme.colors().background);
    QCOMPARE(window->color(), QColor("#111820"));

    QVERIFY(QCoreApplication::installTranslator(&translator));
    language.update({}, "ar", {"en"});
    QTRY_COMPARE(window->title(), QStringLiteral("العدّاد"));
    QTRY_VERIFY(mark->x() > heading->x());
    QTRY_VERIFY(hint->property("lineCount").toInt() > 1);
    QTRY_VERIFY(hint->property("contentHeight").toReal() <= hint->height());
    QTRY_VERIFY(hint->mapToScene(QPointF(0, hint->height())).y() <= window->height());
    QTRY_VERIFY(hint->mapToScene(QPointF()).y() >= button->mapToScene(QPointF(0, button->height())).y());

    const QString captureDir = qEnvironmentVariable("COUNTER_CAPTURE_DIR");
    if (!captureDir.isEmpty()) {
        const auto path = QDir(captureDir).filePath("compact-rtl-long.png");
        const auto error = nak::captureWindow(*window, path, [] { return true; });
        QVERIFY2(error.isEmpty(), qPrintable(error));
        qInfo().noquote() << "Captured" << path;
    }

    QVERIFY(QCoreApplication::removeTranslator(&translator));
    language.update("en", "ar", {"ar"});
    QTRY_COMPARE(window->title(), QStringLiteral("Counter"));
    QTRY_VERIFY(mark->x() < heading->x());
    QCOMPARE(warnings.count(), 0);
}

#ifdef COUNTER_HAS_CATALOGS
void CounterWindowTests::embeddedCatalogs()
{
    nak::UiLanguage language(QStringLiteral("counter"), QStringLiteral(":/i18n"));
    language.update("de-AT", "ar", {"en"});
    QCOMPARE(QCoreApplication::translate("Main", "Counter"), QStringLiteral("Zähler"));
    QVERIFY(!language.rightToLeft());
    language.update({}, "ar", {"en"});
    QCOMPARE(QCoreApplication::translate("Main", "Counter"), QStringLiteral("العدّاد"));
    QVERIFY(language.rightToLeft());
    language.update("en", "ar", {});
    QCOMPARE(QCoreApplication::translate("Main", "Counter"), QStringLiteral("Counter"));
    QVERIFY(!language.rightToLeft());
}
#endif

QTEST_MAIN(CounterWindowTests)
#include "window_tests.moc"
