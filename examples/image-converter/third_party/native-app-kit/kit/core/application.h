#pragma once

#include <QByteArrayView>
#include <QLoggingCategory>
#include <QString>

class QGuiApplication;

namespace nak {

Q_DECLARE_LOGGING_CATEGORY(kitLog)

struct AppIdentity {
    QString organization;
    QString domain;
    QString name;
    QString displayName;
    QString version;
    QString desktopId;

    void apply(QGuiApplication &app) const;
};

struct AppPaths {
    QString config;
    QString data;
    QString cache;
    QString state;

    static AppPaths current();
};

// An empty result means the file was committed successfully.
[[nodiscard]] QString atomicSave(const QString &path, QByteArrayView data);

} // namespace nak
