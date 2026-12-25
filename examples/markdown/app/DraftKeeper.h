#pragma once

#include <QObject>
#include <QString>
#include <QTimer>

class Backend;

// Mobile only: the system may end a background process at any time, so the edit
// buffer is kept in a private file until it is exported.
class DraftKeeper final : public QObject
{
    Q_OBJECT

public:
    DraftKeeper(Backend &backend, QString path, QObject *parent = nullptr);

    // Call once the editor is attached, before the first commit().
    void restore();
    void commit();

private:
    Backend &backend_;
    QString path_;
    QTimer delay_;
    bool writable_ = false;
};
