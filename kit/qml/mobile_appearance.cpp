#include "mobile_appearance.h"

#include "application.h"
#include "system_ui.h"

#include <QDir>
#include <QGuiApplication>

namespace nak {

MobileAppearance::MobileAppearance(const QString &catalog)
    : language(catalog, QStringLiteral(":/i18n"))
{
    const QDir config(AppPaths::current().config);
    QSettings::Status status;
    preferences_ = PreferenceStore(config.filePath(QStringLiteral("preferences.ini"))).load(status);
    if (status != QSettings::NoError)
        qCWarning(kitLog) << "kit.preferences.read:" << status;
    QObject::connect(&system_, &SystemAppearance::changed, &theme, [this] { refresh(); });
    // The system text size is changed outside the app.
    QObject::connect(qGuiApp, &QGuiApplication::applicationStateChanged, &theme,
                     [this](Qt::ApplicationState state) {
                         if (state == Qt::ApplicationActive)
                             refresh();
                     });
    refresh();
    language.update(preferences_.language, {});
}

void MobileAppearance::refresh()
{
    auto preferences = preferences_;
    // Layouts are verified up to the kit's largest text factor.
    preferences.textScale = qBound(0.85, preferences_.textScale * systemTextScale(), 1.75);
    theme.update(preferences, system_.scheme());
    setSystemBarsForBackground(theme.colors().background.lightnessF() > 0.5);
}

} // namespace nak
