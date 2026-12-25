#pragma once

#include "FocusClock.h"
#include "FocusNotifications.h"
#include "FocusStore.h"

#include <QObject>
#include <QTimer>
#include <QtQmlIntegration/qqmlintegration.h>

class FocusTimer final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("FocusTimer is provided by the application.")
    Q_PROPERTY(Phase phase READ phase NOTIFY phaseChanged FINAL)
    Q_PROPERTY(Status status READ status NOTIFY statusChanged FINAL)
    Q_PROPERTY(qint64 remainingMs READ remainingMs NOTIFY remainingChanged FINAL)
    Q_PROPERTY(qint64 remainingSeconds READ remainingSeconds NOTIFY remainingChanged FINAL)
    Q_PROPERTY(int focusMinutes READ focusMinutes NOTIFY durationsChanged FINAL)
    Q_PROPERTY(int breakMinutes READ breakMinutes NOTIFY durationsChanged FINAL)
    Q_PROPERTY(int minimumMinutes READ minimumMinutes CONSTANT FINAL)
    Q_PROPERTY(int maximumMinutes READ maximumMinutes CONSTANT FINAL)
    Q_PROPERTY(bool durationsEditable READ durationsEditable NOTIFY statusChanged FINAL)
    Q_PROPERTY(bool notificationsAvailable READ notificationsAvailable NOTIFY notificationsAvailableChanged FINAL)
    Q_PROPERTY(bool hasCompletion READ hasCompletion NOTIFY completionChanged FINAL)
    Q_PROPERTY(Phase lastCompletedPhase READ lastCompletedPhase NOTIFY completionChanged FINAL)
    Q_PROPERTY(QString durationError READ durationError NOTIFY durationErrorChanged FINAL)
    Q_PROPERTY(QString storageError READ storageError NOTIFY storageErrorChanged FINAL)
    Q_PROPERTY(QString notificationError READ notificationError NOTIFY notificationErrorChanged FINAL)

public:
    enum Phase { Focus = 0, Break = 1 };
    Q_ENUM(Phase)
    enum Status { Idle = 0, Running = 1, Paused = 2 };
    Q_ENUM(Status)

    explicit FocusTimer(FocusClock &clock, FocusNotifier &notifier,
                        const QString &statePath = {}, QObject *parent = nullptr);

    [[nodiscard]] Phase phase() const { return phase_; }
    [[nodiscard]] Status status() const { return status_; }
    [[nodiscard]] qint64 remainingMs() const { return remainingMs_; }
    [[nodiscard]] qint64 remainingSeconds() const;
    [[nodiscard]] int focusMinutes() const { return focusMinutes_; }
    [[nodiscard]] int breakMinutes() const { return breakMinutes_; }
    [[nodiscard]] int minimumMinutes() const { return focusMinMinutes; }
    [[nodiscard]] int maximumMinutes() const { return focusMaxMinutes; }
    [[nodiscard]] bool durationsEditable() const { return status_ == Status::Idle; }
    [[nodiscard]] bool notificationsAvailable() const { return notificationsAvailable_; }
    [[nodiscard]] bool hasCompletion() const { return hasCompletion_; }
    [[nodiscard]] Phase lastCompletedPhase() const { return lastCompletedPhase_; }
    [[nodiscard]] QString durationError() const { return durationError_; }
    [[nodiscard]] QString storageError() const { return storageError_; }
    [[nodiscard]] QString notificationError() const { return notificationError_; }
    void refreshNotificationAvailability();
    void reportNotificationError(const QString &error);

    Q_INVOKABLE bool setFocusMinutes(int minutes);
    Q_INVOKABLE bool setBreakMinutes(int minutes);
    Q_INVOKABLE void start();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void reset();
    void reconcile();

signals:
    void phaseChanged();
    void statusChanged();
    void remainingChanged();
    void durationsChanged();
    void notificationsAvailableChanged();
    void completionChanged();
    void durationErrorChanged();
    void storageErrorChanged();
    void notificationErrorChanged();
    void phaseCompleted(FocusTimer::Phase completedPhase);

private:
    [[nodiscard]] qint64 phaseDurationMs(Phase phase) const;
    void applySnapshot(const FocusSnapshot &snapshot);
    void updateTimer();
    void persist();
    void deliverNotification(Phase completed);
    void setDurationError(const QString &error);
    void setStorageError(const QString &error);

    FocusClock &clock_;
    FocusNotifier &notifier_;
    FocusStore store_;
    QTimer timer_;
    Phase phase_ = Phase::Focus;
    Status status_ = Status::Idle;
    int focusMinutes_ = focusDefaultMinutes;
    int breakMinutes_ = breakDefaultMinutes;
    qint64 remainingMs_ = qint64(focusDefaultMinutes) * 60000;
    qint64 deadlineMs_ = 0;
    bool notificationsAvailable_ = false;
    bool hasCompletion_ = false;
    Phase lastCompletedPhase_ = Phase::Focus;
    QString durationError_;
    QString storageError_;
    QString notificationError_;
};
