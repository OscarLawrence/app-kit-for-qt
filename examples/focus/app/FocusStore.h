#pragma once

#include <QString>
#include <QtGlobal>

enum class FocusPhase { Focus, Break };
enum class FocusStatus { Idle, Running, Paused };

constexpr int focusMinMinutes = 1;
constexpr int focusMaxMinutes = 180;
constexpr int focusDefaultMinutes = 25;
constexpr int breakDefaultMinutes = 5;

[[nodiscard]] bool validFocusMinutes(int minutes);

struct FocusSnapshot {
    int focusMinutes = focusDefaultMinutes;
    int breakMinutes = breakDefaultMinutes;
    FocusPhase phase = FocusPhase::Focus;
    FocusStatus status = FocusStatus::Idle;
    qint64 remainingMs = qint64(focusDefaultMinutes) * 60000;
    qint64 savedMonotonicMs = 0;
    qint64 savedWallClockMs = 0;
    QString bootId;
    bool hasClockReference = false;
};

// Checked INI persistence for validated durations and the last committed
// session phase. Runs without a GUI; an empty path keeps state in memory only.
class FocusStore
{
public:
    explicit FocusStore(QString path);

    [[nodiscard]] bool hasPath() const { return !m_path.isEmpty(); }
    [[nodiscard]] FocusSnapshot load(QString *error = nullptr) const;
    [[nodiscard]] bool save(const FocusSnapshot &snapshot, QString *error = nullptr) const;

private:
    QString m_path;
};
