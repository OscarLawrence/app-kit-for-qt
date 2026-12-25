#include "FocusTimer.h"
#include "FocusReminders.h"
#include "fakes.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

namespace {

QByteArray fileBytes(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray{};
}

bool writeBytes(const QString &path, const QByteArray &data)
{
    const QString directory = QFileInfo(path).absolutePath();
    if (!QDir().mkpath(directory))
        return false;
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(data) == data.size();
}

} // namespace

namespace {
struct FakeNotifications final : nak::Notifications {
    Permission state = Permission::NotDetermined;
    int requests = 0;
    QMap<QString, QDateTime> pending;

    Permission permission() const override { return state; }
    void refresh() override {}
    void requestPermission() override { ++requests; }
    QString schedule(const QString &id, const QString &, const QString &, const QDateTime &when) override
    {
        pending.insert(id, when);
        return {};
    }
    void cancel(const QString &id) override { pending.remove(id); }
    void answer(Permission next)
    {
        state = next;
        emit permissionChanged();
    }
};
}

class StateTests : public QObject
{
    Q_OBJECT

private slots:
    void defaultsAndValidation();
    void persistsDurations();
    void invalidStateFallsBack();
    void saveFailurePreservesFile();
    void startPauseResetAndSuspend();
    void delayedTickAndTransitions();
    void notificationsOncePerTransition();
    void suspendGapTransitionsOnce();
    void unavailableNotifierKeepsInAppSignals();
    void coldRestartReconciles();
    void coldRestartAfterDeadline();
    void pausedRestartDoesNotElapse();
    void rebootFallsBackToWallClock();
    void wallClockChangesDoNotAffectRunning();
    void schedulesRemindersWithTheTimer();
    void survivesDeniedReminders();
};

void StateTests::defaultsAndValidation()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));

    QCOMPARE(timer.focusMinutes(), 25);
    QCOMPARE(timer.breakMinutes(), 5);
    QCOMPARE(timer.phase(), FocusTimer::Focus);
    QCOMPARE(timer.status(), FocusTimer::Idle);
    QCOMPARE(timer.remainingMs(), qint64(25 * 60 * 1000));
    QCOMPARE(timer.minimumMinutes(), 1);
    QCOMPARE(timer.maximumMinutes(), 180);
    QVERIFY(timer.durationsEditable());
    QVERIFY(timer.durationError().isEmpty());
    QVERIFY(timer.storageError().isEmpty());
    QVERIFY(timer.notificationsAvailable());
    QVERIFY(!timer.hasCompletion());

    QVERIFY(!timer.setFocusMinutes(0));
    QVERIFY(!timer.durationError().isEmpty());
    QCOMPARE(timer.focusMinutes(), 25);
    QVERIFY(!timer.setFocusMinutes(-5));
    QVERIFY(!timer.setFocusMinutes(181));
    QCOMPARE(timer.focusMinutes(), 25);
    QVERIFY(!timer.setBreakMinutes(0));
    QVERIFY(!timer.setBreakMinutes(181));
    QCOMPARE(timer.breakMinutes(), 5);

    QVERIFY(timer.setFocusMinutes(1));
    QCOMPARE(timer.focusMinutes(), 1);
    QCOMPARE(timer.remainingMs(), qint64(60000));
    QVERIFY(timer.durationError().isEmpty());
    QVERIFY(timer.setFocusMinutes(180));
    QVERIFY(timer.setBreakMinutes(10));
    QCOMPARE(timer.breakMinutes(), 10);

    timer.start();
    QCOMPARE(timer.status(), FocusTimer::Running);
    QVERIFY(!timer.durationsEditable());
    QVERIFY(!timer.setFocusMinutes(30));
    QVERIFY(!timer.durationError().isEmpty());
    QCOMPARE(timer.focusMinutes(), 180);
    timer.pause();
    QCOMPARE(timer.status(), FocusTimer::Paused);
    QVERIFY(!timer.durationsEditable());
    QVERIFY(!timer.setBreakMinutes(20));
    QCOMPARE(timer.breakMinutes(), 10);
    timer.reset();
    QCOMPARE(timer.status(), FocusTimer::Idle);
    QVERIFY(timer.durationsEditable());
    QVERIFY(timer.setFocusMinutes(30));
    QCOMPARE(timer.focusMinutes(), 30);
    QVERIFY(timer.durationError().isEmpty());
    QVERIFY(notifier.messages.isEmpty());
}

void StateTests::persistsDurations()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath("state/session.ini");
    {
        FocusTimer timer(clock, notifier, path);
        QVERIFY(timer.setFocusMinutes(40));
        QVERIFY(timer.setBreakMinutes(12));
        QVERIFY(timer.storageError().isEmpty());
    }
    QVERIFY(QFileInfo::exists(path));
    {
        FocusTimer timer(clock, notifier, path);
        QCOMPARE(timer.focusMinutes(), 40);
        QCOMPARE(timer.breakMinutes(), 12);
        QCOMPARE(timer.status(), FocusTimer::Idle);
        QCOMPARE(timer.phase(), FocusTimer::Focus);
        QCOMPARE(timer.remainingMs(), qint64(40 * 60000));
        QVERIFY(timer.storageError().isEmpty());
    }
    const QString ephemeral = directory.filePath("none/session.ini");
    {
        FocusTimer timer(clock, notifier, QString{});
        QVERIFY(timer.setFocusMinutes(35));
        QVERIFY(timer.storageError().isEmpty());
        QVERIFY(!QFileInfo::exists(ephemeral));
    }
}

void StateTests::invalidStateFallsBack()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const QString invalid = directory.filePath("invalid.ini");
    QVERIFY(writeBytes(invalid,
        "[General]\nfocusMinutes=0\nbreakMinutes=999\nphase=weird\nstatus=running\n"
        "remainingMs=-5\nsavedMonotonicMs=abc\nsavedWallClockMs=def\nbootId=\n"));
    {
        FocusTimer timer(clock, notifier, invalid);
        QCOMPARE(timer.focusMinutes(), 25);
        QCOMPARE(timer.breakMinutes(), 5);
        QCOMPARE(timer.phase(), FocusTimer::Focus);
        QCOMPARE(timer.status(), FocusTimer::Idle);
        QCOMPARE(timer.remainingMs(), qint64(25 * 60000));
        QVERIFY(timer.storageError().isEmpty());
    }

    const QString paused = directory.filePath("paused.ini");
    QVERIFY(writeBytes(paused,
        "[General]\nfocusMinutes=0\nbreakMinutes=10\nphase=break\nstatus=paused\n"
        "remainingMs=60000\n"));
    {
        FocusTimer timer(clock, notifier, paused);
        QCOMPARE(timer.focusMinutes(), 25);
        QCOMPARE(timer.breakMinutes(), 10);
        QCOMPARE(timer.phase(), FocusTimer::Break);
        QCOMPARE(timer.status(), FocusTimer::Paused);
        QCOMPARE(timer.remainingMs(), qint64(60000));
    }

    const QString runningWithoutClock = directory.filePath("no-clock.ini");
    QVERIFY(writeBytes(runningWithoutClock,
        "[General]\nfocusMinutes=5\nbreakMinutes=5\nphase=focus\nstatus=running\n"
        "remainingMs=60000\n"));
    {
        FocusTimer timer(clock, notifier, runningWithoutClock);
        QCOMPARE(timer.focusMinutes(), 5);
        QCOMPARE(timer.status(), FocusTimer::Paused);
        QCOMPARE(timer.phase(), FocusTimer::Focus);
        QCOMPARE(timer.remainingMs(), qint64(60000));
        QVERIFY(notifier.messages.isEmpty());
    }

    const QString garbage = directory.filePath("garbage.ini");
    QVERIFY(writeBytes(garbage, "not an ini file at all\n"));
    {
        FocusTimer timer(clock, notifier, garbage);
        QCOMPARE(timer.focusMinutes(), 25);
        QCOMPARE(timer.breakMinutes(), 5);
        QCOMPARE(timer.status(), FocusTimer::Idle);
        QCOMPARE(timer.remainingMs(), qint64(25 * 60000));
    }
}

void StateTests::saveFailurePreservesFile()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath("state/session.ini");
    FocusTimer timer(clock, notifier, path);
    QVERIFY(timer.setFocusMinutes(30));
    const QByteArray original = fileBytes(path);
    QVERIFY(!original.isEmpty());
    QVERIFY(timer.storageError().isEmpty());

#ifdef Q_OS_UNIX
    const QString stateDirectory = QFileInfo(path).absolutePath();
    const auto permissions = QFile::permissions(stateDirectory);
    QVERIFY(QFile::setPermissions(stateDirectory, QFile::ReadOwner | QFile::ExeOwner));
    if (QFileInfo(stateDirectory).isWritable()) {
        QVERIFY(QFile::setPermissions(stateDirectory, permissions));
        QSKIP("directory permissions are not enforced on this filesystem");
    }
    const bool accepted = timer.setFocusMinutes(35);
    const QByteArray unchanged = fileBytes(path);
    const QString error = timer.storageError();
    QVERIFY(QFile::setPermissions(stateDirectory, permissions));
    QVERIFY(accepted);
    QCOMPARE(unchanged, original);
    QVERIFY(!error.isEmpty());
    QVERIFY(!timer.storageError().isEmpty());
    QCOMPARE(timer.focusMinutes(), 35);
    QVERIFY(timer.setFocusMinutes(36));
    QVERIFY(timer.storageError().isEmpty());
    QVERIFY(fileBytes(path) != original);
    FocusTimer reloaded(clock, notifier, path);
    QCOMPARE(reloaded.focusMinutes(), 36);
#else
    QSKIP("requires Unix directory permissions");
#endif
}

void StateTests::startPauseResetAndSuspend()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));
    QVERIFY(timer.setFocusMinutes(10));
    QSignalSpy statusSpy(&timer, &FocusTimer::statusChanged);

    timer.start();
    QCOMPARE(timer.status(), FocusTimer::Running);
    QVERIFY(!timer.durationsEditable());
    clock.advance(30000);
    timer.reconcile();
    QCOMPARE(timer.remainingMs(), qint64(570000));

    timer.pause();
    QCOMPARE(timer.status(), FocusTimer::Paused);
    QCOMPARE(timer.remainingMs(), qint64(570000));
    clock.advance(2 * 60 * 60 * 1000);
    timer.reconcile();
    QCOMPARE(timer.remainingMs(), qint64(570000));
    QCOMPARE(timer.status(), FocusTimer::Paused);

    timer.start();
    QCOMPARE(timer.status(), FocusTimer::Running);
    clock.advance(20000);
    timer.reconcile();
    QCOMPARE(timer.remainingMs(), qint64(550000));

    timer.reset();
    QCOMPARE(timer.status(), FocusTimer::Idle);
    QCOMPARE(timer.phase(), FocusTimer::Focus);
    QCOMPARE(timer.remainingMs(), qint64(600000));
    QCOMPARE(statusSpy.count(), 4);
    QVERIFY(notifier.messages.isEmpty());
}

void StateTests::delayedTickAndTransitions()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));
    QSignalSpy completed(&timer, &FocusTimer::phaseCompleted);
    timer.start();

    clock.advance(10000);
    timer.reconcile();
    QCOMPARE(timer.remainingMs(), qint64(25 * 60000 - 10000));
    QCOMPARE(notifier.messages.size(), 0);

    // One delayed tick after the deadline must use elapsed time, not tick count.
    clock.advance(25 * 60000);
    timer.reconcile();
    QCOMPARE(timer.phase(), FocusTimer::Break);
    QCOMPARE(timer.status(), FocusTimer::Running);
    QCOMPARE(timer.remainingMs(), qint64(5 * 60000 - 10000));
    QCOMPARE(completed.count(), 1);
    QCOMPARE(notifier.messages.size(), 1);
    QCOMPARE(notifier.messages.at(0).title, QStringLiteral("Focus complete"));
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 1);

    clock.advance(4 * 60000 + 50000);
    timer.reconcile();
    QCOMPARE(timer.phase(), FocusTimer::Focus);
    QCOMPARE(timer.status(), FocusTimer::Idle);
    QCOMPARE(timer.remainingMs(), qint64(25 * 60000));
    QCOMPARE(completed.count(), 2);
    QCOMPARE(notifier.messages.size(), 2);
    QCOMPARE(notifier.messages.at(1).title, QStringLiteral("Break complete"));
    QVERIFY(timer.hasCompletion());
    QCOMPARE(timer.lastCompletedPhase(), FocusTimer::Break);
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 2);
    QCOMPARE(completed.count(), 2);
}

void StateTests::notificationsOncePerTransition()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));
    QVERIFY(timer.setFocusMinutes(1));
    QVERIFY(timer.setBreakMinutes(1));
    QSignalSpy completed(&timer, &FocusTimer::phaseCompleted);
    timer.start();

    clock.advance(15000);
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 0);
    QCOMPARE(completed.count(), 0);

    clock.advance(45000);
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 1);
    QCOMPARE(completed.count(), 1);
    QCOMPARE(notifier.messages.at(0).title, QStringLiteral("Focus complete"));
    QCOMPARE(notifier.messages.at(0).body, QStringLiteral("Time for a break."));
    timer.reconcile();
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 1);

    clock.advance(60000);
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 2);
    QCOMPARE(completed.count(), 2);
    QCOMPARE(notifier.messages.at(1).title, QStringLiteral("Break complete"));
    QCOMPARE(notifier.messages.at(1).body, QStringLiteral("Ready to focus again."));
    timer.reconcile();
    QCOMPARE(notifier.messages.size(), 2);
}

void StateTests::suspendGapTransitionsOnce()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));
    QSignalSpy completed(&timer, &FocusTimer::phaseCompleted);
    timer.start();

    clock.advance(2 * 60 * 60 * 1000);
    timer.reconcile();
    QCOMPARE(timer.phase(), FocusTimer::Focus);
    QCOMPARE(timer.status(), FocusTimer::Idle);
    QCOMPARE(timer.remainingMs(), qint64(25 * 60000));
    QCOMPARE(completed.count(), 2);
    QCOMPARE(notifier.messages.size(), 2);
    QCOMPARE(notifier.messages.at(0).title, QStringLiteral("Focus complete"));
    QCOMPARE(notifier.messages.at(1).title, QStringLiteral("Break complete"));
    QCOMPARE(timer.lastCompletedPhase(), FocusTimer::Break);
    timer.reconcile();
    QCOMPARE(completed.count(), 2);
    QCOMPARE(notifier.messages.size(), 2);
}

void StateTests::unavailableNotifierKeepsInAppSignals()
{
    FakeClock clock;
    FakeNotifier notifier;
    notifier.isAvailable = false;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));
    QVERIFY(!timer.notificationsAvailable());
    QVERIFY(timer.setFocusMinutes(1));
    QVERIFY(timer.setBreakMinutes(1));
    QSignalSpy completed(&timer, &FocusTimer::phaseCompleted);
    timer.start();

    clock.advance(60000);
    timer.reconcile();
    QCOMPARE(completed.count(), 1);
    QVERIFY(timer.hasCompletion());
    QCOMPARE(timer.lastCompletedPhase(), FocusTimer::Focus);
    QCOMPARE(timer.phase(), FocusTimer::Break);
    QVERIFY(notifier.messages.isEmpty());
    QVERIFY(!timer.notificationsAvailable());
}

void StateTests::coldRestartReconciles()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath("state/session.ini");
    {
        FocusTimer first(clock, notifier, path);
        QVERIFY(first.setFocusMinutes(10));
        QVERIFY(first.setBreakMinutes(5));
        first.start();
        clock.advance(2 * 60 * 1000);
        first.reconcile();
        QCOMPARE(first.remainingMs(), qint64(8 * 60 * 1000));
    }
    clock.advance(3 * 60 * 1000);
    FocusTimer restarted(clock, notifier, path);
    QCOMPARE(restarted.status(), FocusTimer::Running);
    QCOMPARE(restarted.phase(), FocusTimer::Focus);
    QCOMPARE(restarted.remainingMs(), qint64(5 * 60 * 1000));
    QCOMPARE(restarted.focusMinutes(), 10);
    QCOMPARE(restarted.breakMinutes(), 5);
    QVERIFY(notifier.messages.isEmpty());
    QVERIFY(!restarted.hasCompletion());
}

void StateTests::coldRestartAfterDeadline()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath("state/session.ini");
    {
        FocusTimer first(clock, notifier, path);
        QVERIFY(first.setFocusMinutes(1));
        QVERIFY(first.setBreakMinutes(1));
        first.start();
    }
    clock.advance(65000);
    FocusTimer restarted(clock, notifier, path);
    QCOMPARE(restarted.phase(), FocusTimer::Break);
    QCOMPARE(restarted.status(), FocusTimer::Running);
    QCOMPARE(restarted.remainingMs(), qint64(55000));
    QCOMPARE(notifier.messages.size(), 1);
    QCOMPARE(notifier.messages.at(0).title, QStringLiteral("Focus complete"));
    QVERIFY(restarted.hasCompletion());
    QCOMPARE(restarted.lastCompletedPhase(), FocusTimer::Focus);
}

void StateTests::pausedRestartDoesNotElapse()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath("state/session.ini");
    {
        FocusTimer first(clock, notifier, path);
        QVERIFY(first.setFocusMinutes(10));
        first.start();
        clock.advance(2 * 60 * 1000);
        first.pause();
        QCOMPARE(first.status(), FocusTimer::Paused);
        QCOMPARE(first.remainingMs(), qint64(8 * 60 * 1000));
    }
    clock.advance(3 * 60 * 60 * 1000);
    FocusTimer restarted(clock, notifier, path);
    QCOMPARE(restarted.status(), FocusTimer::Paused);
    QCOMPARE(restarted.phase(), FocusTimer::Focus);
    QCOMPARE(restarted.remainingMs(), qint64(8 * 60 * 1000));
    restarted.reconcile();
    QCOMPARE(restarted.remainingMs(), qint64(8 * 60 * 1000));
    QVERIFY(notifier.messages.isEmpty());
}

void StateTests::rebootFallsBackToWallClock()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath("state/session.ini");
    {
        FocusTimer first(clock, notifier, path);
        QVERIFY(first.setFocusMinutes(10));
        first.start();
        clock.advance(2 * 60 * 1000);
    }
    clock.reboot(6 * 60 * 1000);
    FocusTimer restarted(clock, notifier, path);
    QCOMPARE(restarted.status(), FocusTimer::Running);
    QCOMPARE(restarted.phase(), FocusTimer::Focus);
    QCOMPARE(restarted.remainingMs(), qint64(2 * 60 * 1000));

    FakeClock backwardClock;
    FakeNotifier backwardNotifier;
    const QString backwardPath = directory.filePath("backward/session.ini");
    {
        FocusTimer first(backwardClock, backwardNotifier, backwardPath);
        QVERIFY(first.setFocusMinutes(10));
        first.start();
    }
    backwardClock.reboot(-5 * 60 * 1000);
    FocusTimer clamped(backwardClock, backwardNotifier, backwardPath);
    QCOMPARE(clamped.status(), FocusTimer::Running);
    QCOMPARE(clamped.remainingMs(), qint64(10 * 60 * 1000));
}

void StateTests::wallClockChangesDoNotAffectRunning()
{
    FakeClock clock;
    FakeNotifier notifier;
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    FocusTimer timer(clock, notifier, directory.filePath("state/session.ini"));
    QVERIFY(timer.setFocusMinutes(10));
    timer.start();

    clock.advanceMonotonic(15000);
    clock.advanceWall(60 * 60 * 1000);
    timer.reconcile();
    QCOMPARE(timer.remainingMs(), qint64(10 * 60000 - 15000));

    clock.advanceMonotonic(15000);
    clock.advanceWall(-2 * 60 * 60 * 1000);
    timer.reconcile();
    QCOMPARE(timer.remainingMs(), qint64(10 * 60000 - 30000));
    QCOMPARE(timer.status(), FocusTimer::Running);
}

void StateTests::schedulesRemindersWithTheTimer()
{
    using Permission = nak::Notifications::Permission;
    FakeClock clock;
    FakeNotifications system;
    ScheduledNotifier notifier(system);
    FocusTimer timer(clock, notifier);
    FocusReminders reminders(timer, system);
    QVERIFY(timer.setFocusMinutes(2));
    QVERIFY(timer.setBreakMinutes(1));

    // Permission is asked on the first start, and the answer schedules.
    timer.start();
    QCOMPARE(system.requests, 1);
    QVERIFY(system.pending.isEmpty());
    system.answer(Permission::Granted);
    QVERIFY(timer.notificationsAvailable());
    QCOMPARE(system.pending.size(), 2);
    const auto gap = system.pending.value("focus-end").msecsTo(system.pending.value("break-end"));
    QVERIFY(qAbs(gap - 60000) < 1000);

    timer.pause();
    QVERIFY(system.pending.isEmpty());
    timer.start();
    QCOMPARE(system.pending.size(), 2);
    timer.reset();
    QVERIFY(system.pending.isEmpty());

    // A break that runs out keeps its notification: the system delivers late.
    timer.start();
    clock.advance(3 * 60000 + 10);
    timer.reconcile();
    QCOMPARE(timer.status(), FocusTimer::Idle);
    QCOMPARE(system.pending.size(), 2);
}

void StateTests::survivesDeniedReminders()
{
    FakeClock clock;
    FakeNotifications system;
    ScheduledNotifier notifier(system);
    FocusTimer timer(clock, notifier);
    FocusReminders reminders(timer, system);
    timer.start();
    system.answer(nak::Notifications::Permission::Denied);
    timer.pause();
    timer.start();
    QCOMPARE(system.requests, 1);
    QVERIFY(system.pending.isEmpty());
    QVERIFY(!timer.notificationsAvailable());
    clock.advance(25 * 60000 + 10);
    timer.reconcile();
    QVERIFY(timer.hasCompletion());
}

QTEST_GUILESS_MAIN(StateTests)
#include "state_tests.moc"
