#pragma once

#include "document_io.h"
#include "notifications.h"

#include <QFutureWatcher>
#include <QTimer>
#include <QtQmlIntegration/qqmlintegration.h>

#include <functional>

// One text note that exercises the kit's mobile services: a private draft that
// survives process death, document import and export, and a local reminder.
class Probe final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Probe is provided by the application.")
    Q_PROPERTY(QString note READ note WRITE setNote NOTIFY noteChanged FINAL)
    Q_PROPERTY(bool unexported READ unexported NOTIFY unexportedChanged FINAL)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged FINAL)
    Q_PROPERTY(Status status READ status NOTIFY statusChanged FINAL)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged FINAL)
    Q_PROPERTY(bool remindersAvailable READ remindersAvailable NOTIFY permissionChanged FINAL)

public:
    enum class Status {
        Idle, DraftSaved, Imported, Exported, Cancelled,
        ReminderPending, ReminderScheduled, ReminderDenied, ReminderCancelled
    };
    Q_ENUM(Status)

    static constexpr qint64 maxBytes = 256 * 1024;

    // The document functions run on a worker thread.
    struct Documents {
        std::function<nak::DocumentRead(const QUrl &)> read;
        std::function<QString(const QUrl &, const QByteArray &)> write;
    };
    static Documents systemDocuments();

    Probe(QString draftPath, Documents documents, nak::Notifications &notifications);
    ~Probe() override;

    QString note() const { return note_; }
    void setNote(const QString &note);
    bool unexported() const { return unexported_; }
    bool busy() const { return busy_; }
    Status status() const { return status_; }
    QString error() const { return error_; }
    bool remindersAvailable() const;

    Q_INVOKABLE void importDocument(const QUrl &url);
    Q_INVOKABLE void exportDocument(const QUrl &url);
    Q_INVOKABLE void cancelled();
    Q_INVOKABLE void remind(int seconds, const QString &title, const QString &body);
    Q_INVOKABLE void cancelReminder();

    // Writes the draft now if it changed. Safe to call at any time.
    void commit();

signals:
    void noteChanged();
    void unexportedChanged();
    void busyChanged();
    void statusChanged();
    void errorChanged();
    void permissionChanged();

private:
    struct Result {
        nak::DocumentRead read;
        QString error;
        bool importing = false;
        QString exported;
    };
    struct Reminder {
        int seconds = 0;
        QString title, body;
    };

    void finish();
    void schedule(const Reminder &reminder);
    void onPermissionChanged();
    void setStatus(Status status);
    void setError(const QString &error);
    void setUnexported(bool unexported);
    void setBusy(bool busy);

    QString draftPath_;
    Documents documents_;
    nak::Notifications &notifications_;
    QString note_;
    QString error_;
    Status status_ = Status::Idle;
    std::optional<Reminder> pending_;
    QTimer saveTimer_;
    QFutureWatcher<Result> job_;
    bool draftChanged_ = false;
    bool draftUnreadable_ = false;
    bool unexported_ = false;
    bool busy_ = false;
};
