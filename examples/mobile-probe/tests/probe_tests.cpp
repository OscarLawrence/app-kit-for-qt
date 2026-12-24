#include "mobile_appearance.h"
#include "probe.h"

#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>

using Permission = nak::Notifications::Permission;

namespace {

class FakeNotifications final : public nak::Notifications
{
public:
    Permission state = Permission::NotDetermined;
    QString refusal;
    int requests = 0;
    QStringList scheduled, cancelledIds;

    Permission permission() const override { return state; }
    void refresh() override {}
    void requestPermission() override { ++requests; }
    QString schedule(const QString &id, const QString &, const QString &, const QDateTime &) override
    {
        if (refusal.isEmpty())
            scheduled << id;
        return refusal;
    }
    void cancel(const QString &id) override { cancelledIds << id; }
    void answer(Permission next)
    {
        state = next;
        emit permissionChanged();
    }
};

QByteArray contents(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray{};
}

Probe::Documents returning(nak::DocumentRead read, QString writeError = {})
{
    return {[read](const QUrl &) { return read; },
            [writeError](const QUrl &, const QByteArray &) { return writeError; }};
}

} // namespace

class ProbeTests : public QObject
{
    Q_OBJECT

private slots:
    void draftSurvivesRestart();
    void draftFailuresKeepData();
    void exportFailureKeepsDraft();
    void importResults();
    void reminderPermission();
    void adaptiveWindow();

private:
    static void settle(Probe &probe) { QTRY_VERIFY(!probe.busy()); }
};

void ProbeTests::draftSurvivesRestart()
{
    QTemporaryDir directory;
    const auto path = directory.filePath("new/draft.txt");
    FakeNotifications notifications;
    Probe first(path, returning({}), notifications);
    QSignalSpy changed(&first, &Probe::noteChanged);
    first.setNote(QStringLiteral("Überarbeiten"));
    QCOMPARE(changed.size(), 1);
    QVERIFY(first.unexported());
    // Leaving the foreground commits without waiting for the timer. The second
    // instance starts while the first still exists, as after a process kill.
    first.commit();
    QCOMPARE(first.status(), Probe::Status::DraftSaved);
    Probe second(path, returning({}), notifications);
    QCOMPARE(second.note(), QStringLiteral("Überarbeiten"));
    QVERIFY(second.unexported());

    first.setNote(QStringLiteral("typed"));
    QTRY_COMPARE(contents(path), QByteArray("typed"));
}

void ProbeTests::draftFailuresKeepData()
{
    QTemporaryDir directory;
    FakeNotifications notifications;
    const auto path = directory.filePath("draft.txt");
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("\xff\xfe");
    file.close();
    {
        Probe probe(path, returning({}), notifications);
        QVERIFY(!probe.error().isEmpty());
        probe.setNote(QStringLiteral("new"));
        probe.commit();
    }
    QCOMPARE(contents(path), QByteArray("\xff\xfe"));

    // A draft path below a regular file cannot be created.
    Probe probe(path + QStringLiteral("/draft.txt"), returning({}), notifications);
    probe.setNote(QStringLiteral("kept"));
    probe.commit();
    QVERIFY(!probe.error().isEmpty());
    QCOMPARE(probe.note(), QStringLiteral("kept"));
}

void ProbeTests::exportFailureKeepsDraft()
{
    QTemporaryDir directory;
    const auto path = directory.filePath("draft.txt");
    FakeNotifications notifications;
    Probe probe(path, returning({}, QStringLiteral("disk full")), notifications);
    probe.setNote(QStringLiteral("precious"));
    probe.exportDocument(QUrl("content://fake/out"));
    settle(probe);
    QVERIFY(probe.error().contains(QStringLiteral("disk full")));
    QVERIFY(probe.unexported());
    QCOMPARE(contents(path), QByteArray("precious"));

    Probe working(path, returning({}), notifications);
    working.exportDocument(QUrl("content://fake/out"));
    settle(working);
    QCOMPARE(working.status(), Probe::Status::Exported);
    QVERIFY(!working.unexported());
}

void ProbeTests::importResults()
{
    QTemporaryDir directory;
    const auto path = directory.filePath("draft.txt");
    FakeNotifications notifications;
    for (const auto &read : {nak::DocumentRead{{}, QStringLiteral("revoked")},
                             nak::DocumentRead{QByteArray("\xff"), {}}}) {
        Probe probe(path, returning(read), notifications);
        probe.setNote(QStringLiteral("mine"));
        probe.importDocument(QUrl("content://fake/in"));
        settle(probe);
        QVERIFY(!probe.error().isEmpty());
        QCOMPARE(probe.note(), QStringLiteral("mine"));
        probe.cancelled();
        QCOMPARE(probe.status(), Probe::Status::Cancelled);
        QCOMPARE(probe.note(), QStringLiteral("mine"));
        QVERIFY(probe.error().isEmpty());
    }
    Probe probe(path, returning({QByteArray("theirs"), {}}), notifications);
    probe.importDocument(QUrl("content://fake/in"));
    settle(probe);
    QCOMPARE(probe.note(), QStringLiteral("theirs"));
    QCOMPARE(contents(path), QByteArray("theirs"));
    QVERIFY(!probe.unexported());
}

void ProbeTests::reminderPermission()
{
    QTemporaryDir directory;
    FakeNotifications notifications;
    Probe probe(directory.filePath("draft.txt"), returning({}), notifications);
    probe.setNote(QStringLiteral("note"));

    probe.remind(10, "t", "b");
    QCOMPARE(notifications.requests, 1);
    QCOMPARE(probe.status(), Probe::Status::ReminderPending);
    notifications.answer(Permission::Denied);
    QCOMPARE(probe.status(), Probe::Status::ReminderDenied);
    probe.remind(10, "t", "b");
    QCOMPARE(notifications.requests, 1);
    QVERIFY(notifications.scheduled.isEmpty());
    QCOMPARE(probe.note(), QStringLiteral("note"));

    // Enabled later in system settings.
    notifications.answer(Permission::Granted);
    QVERIFY(notifications.scheduled.isEmpty());
    probe.remind(10, "t", "b");
    QCOMPARE(notifications.scheduled, QStringList{"note"});
    QCOMPARE(probe.status(), Probe::Status::ReminderScheduled);

    notifications.state = Permission::NotDetermined;
    probe.remind(10, "t", "b");
    probe.cancelReminder();
    notifications.answer(Permission::Granted);
    QCOMPARE(notifications.scheduled.size(), 1);
    QCOMPARE(notifications.cancelledIds, QStringList{"note"});

    notifications.refusal = QStringLiteral("refused");
    probe.remind(10, "t", "b");
    QCOMPARE(probe.error(), QStringLiteral("refused"));
}

void ProbeTests::adaptiveWindow()
{
    QTemporaryDir directory;
    FakeNotifications notifications;
    Probe probe(directory.filePath("draft.txt"), returning({}), notifications);
    nak::MobileAppearance appearance(QStringLiteral("probe"));
    QQmlApplicationEngine engine;
    QSignalSpy warnings(&engine, &QQmlEngine::warnings);
    engine.setInitialProperties({
        {QStringLiteral("probe"), QVariant::fromValue(&probe)},
        {QStringLiteral("theme"), QVariant::fromValue(&appearance.theme)},
        {QStringLiteral("uiLanguage"), QVariant::fromValue(&appearance.language)}
    });
    engine.loadFromModule("NativeAppKit.Probe", "Main");
    QCOMPARE(engine.rootObjects().size(), 1);
    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    QVERIFY(window);
    QVERIFY(QTest::qWaitForWindowExposed(window));

    auto *panes = window->findChild<QQuickItem *>("panes");
    auto *note = window->findChild<QQuickItem *>("notePage");
    auto *services = window->findChild<QQuickItem *>("servicesPage");
    auto *editor = window->findChild<QQuickItem *>("editor");
    QVERIFY(panes && note && services && editor);

    window->resize(760, 480);
    QTRY_VERIFY(!panes->property("compact").toBool());
    QTRY_VERIFY(note->isVisible() && services->isVisible());

    window->resize(360, 480);
    QTRY_VERIFY(panes->property("compact").toBool());
    QTRY_VERIFY(note->isVisible() && !services->isVisible());
    panes->setProperty("currentPane", 1);
    QTRY_VERIFY(!note->isVisible() && services->isVisible());
    // Back returns to the first pane before it closes the window.
    QVERIFY(!window->close());
    QCOMPARE(panes->property("currentPane").toInt(), 0);
    QVERIFY(window->isVisible());

    // Typed text reaches the model; a short window scrolls to keep the cursor visible.
    window->resize(360, 200);
    editor->forceActiveFocus();
    for (int line = 0; line < 20; ++line) {
        QTest::keyClick(window, Qt::Key_A);
        QTest::keyClick(window, Qt::Key_Return);
    }
    QCOMPARE(probe.note().count(u'a', Qt::CaseInsensitive), 20);
    QTRY_VERIFY(note->property("contentY").toReal() > 0);
    QCOMPARE(warnings.size(), 0);
}

int main(int argc, char *argv[])
{
    QStandardPaths::setTestModeEnabled(true);
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("Native App Kit Tests"));
    app.setApplicationName(QStringLiteral("probe-tests"));
    ProbeTests tests;
    return QTest::qExec(&tests, argc, argv);
}

#include "probe_tests.moc"
