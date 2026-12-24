#include "counter.h"

#include <QDir>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QTest>

class CounterWindowTests : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void interaction_data();
    void interaction();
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
    QTest::failOnWarning();

    Counter counter;
    QQmlApplicationEngine engine;
    QSignalSpy warnings(&engine, &QQmlApplicationEngine::warnings);
    engine.setInitialProperties({{QStringLiteral("counter"), QVariant::fromValue(&counter)}});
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
        const QImage image = window->grabWindow();
        QVERIFY(!image.isNull());
        const QString path = QDir(captureDir).filePath(
            QString::fromLatin1(QTest::currentDataTag()) + QStringLiteral(".png"));
        QVERIFY2(image.save(path), qPrintable(path));
        qInfo().noquote() << "Captured" << path << image.size();
    }
    QCOMPARE(warnings.count(), 0);
}

QTEST_MAIN(CounterWindowTests)
#include "window_tests.moc"
