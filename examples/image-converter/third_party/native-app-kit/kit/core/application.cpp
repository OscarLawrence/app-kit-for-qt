#include "application.h"

#include <QGuiApplication>
#include <QInputMethod>
#include <QSaveFile>
#include <QStandardPaths>

namespace nak {

Q_LOGGING_CATEGORY(kitLog, "nativeappkit")

void AppIdentity::apply(QGuiApplication &app) const
{
    app.setOrganizationName(organization);
    app.setOrganizationDomain(domain);
    app.setApplicationName(name);
    app.setApplicationDisplayName(displayName);
    app.setApplicationVersion(version);
    app.setDesktopFileName(desktopId);
}

AppPaths AppPaths::current()
{
    using Paths = QStandardPaths;
    return {Paths::writableLocation(Paths::AppConfigLocation),
            Paths::writableLocation(Paths::AppLocalDataLocation),
            Paths::writableLocation(Paths::CacheLocation),
            Paths::writableLocation(Paths::StateLocation)};
}

void onLeavingForeground(QGuiApplication &app, QObject *context, std::function<void()> commit)
{
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, context,
                     [commit = std::move(commit)](Qt::ApplicationState state) {
                         if (state == Qt::ApplicationActive)
                             return;
                         // A word still being composed by the keyboard is not
                         // yet part of any text property.
                         QGuiApplication::inputMethod()->commit();
                         commit();
                     });
}

QString atomicSave(const QString &path, QByteArrayView data)
{
    QSaveFile file(path);
    file.setDirectWriteFallback(false);
    if (!file.open(QIODevice::WriteOnly))
        return file.errorString();
    if (file.write(data.data(), data.size()) != data.size()) {
        file.cancelWriting();
        return file.errorString();
    }
    return file.commit() ? QString{} : file.errorString();
}

} // namespace nak
