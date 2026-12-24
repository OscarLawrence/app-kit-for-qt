#include "desktop.h"

#include <QEvent>
#include <QGuiApplication>
#include <QPalette>
#include <QStyleHints>

namespace nak {

SystemAppearance::SystemAppearance(QObject *parent) : QObject(parent)
{
    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
            this, &SystemAppearance::changed);
    qApp->installEventFilter(this);
}

Qt::ColorScheme SystemAppearance::scheme() const
{
    const auto scheme = QGuiApplication::styleHints()->colorScheme();
    if (scheme != Qt::ColorScheme::Unknown)
        return scheme;

    const auto palette = QGuiApplication::palette();
    return palette.color(QPalette::Window).lightnessF() < 0.5
               && palette.color(QPalette::WindowText).lightnessF() > 0.5
        ? Qt::ColorScheme::Dark : Qt::ColorScheme::Light;
}

bool SystemAppearance::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == qApp && event->type() == QEvent::ApplicationPaletteChange)
        emit changed();
    return false;
}

} // namespace nak
