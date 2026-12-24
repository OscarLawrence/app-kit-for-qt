#include "counter.h"

#include <QSignalSpy>
#include <QTest>

class CounterStateTests : public QObject
{
    Q_OBJECT

private slots:
    void startsAtZero();
    void startsFromPersistedCount();
    void incrementsAndNotifies();
};

void CounterStateTests::startsAtZero()
{
    const Counter counter;
    QCOMPARE(counter.count(), 0);
}

void CounterStateTests::startsFromPersistedCount()
{
    const Counter restored(7);
    QCOMPARE(restored.count(), 7);
    const Counter clamped(-3);
    QCOMPARE(clamped.count(), 0);
}

void CounterStateTests::incrementsAndNotifies()
{
    QList<int> announcedValues;
    Counter counter;
    QSignalSpy changed(&counter, &Counter::countChanged);
    QVERIFY(changed.isValid());

    connect(&counter, &Counter::countChanged, this, [&] {
        announcedValues.append(counter.count());
    });

    counter.increment();
    QCOMPARE(counter.count(), 1);
    QCOMPARE(changed.count(), 1);

    counter.increment();
    QCOMPARE(counter.count(), 2);
    QCOMPARE(changed.count(), 2);
    QCOMPARE(announcedValues, (QList<int>{1, 2}));
}

QTEST_APPLESS_MAIN(CounterStateTests)
#include "state_tests.moc"
