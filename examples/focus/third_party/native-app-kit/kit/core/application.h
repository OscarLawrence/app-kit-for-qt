#pragma once

#include <QByteArrayView>
#include <QLoggingCategory>
#include <QString>

#include <functional>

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

// Calls commit whenever the application stops being active. A mobile system may
// end a background process without any later callback.
void onLeavingForeground(QGuiApplication &app, QObject *context, std::function<void()> commit);

// An empty result means the file was committed successfully.
[[nodiscard]] QString atomicSave(const QString &path, QByteArrayView data);

} // namespace nak
