#include "Backend.h"

#include <QSignalSpy>
#include <QTest>

class StateTests : public QObject
{
    Q_OBJECT

private slots:
    void toggleNotifies();
};

void StateTests::toggleNotifies()
{
    Backend backend;
    QSignalSpy changes(&backend, &Backend::activeChanged);
    QVERIFY(changes.isValid());
    QVERIFY(!backend.active());
    backend.toggle();
    QVERIFY(backend.active());
    QCOMPARE(changes.count(), 1);
    backend.toggle();
    QVERIFY(!backend.active());
    QCOMPARE(changes.count(), 2);
}

QTEST_APPLESS_MAIN(StateTests)
#include "state_tests.moc"
