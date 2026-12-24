#include "theme.h"

#include <algorithm>
#include <cmath>
#include <tuple>

namespace nak {
namespace {

double luminance(const QColor &color)
{
    const auto linear = [](double channel) {
        return channel <= 0.04045 ? channel / 12.92 : std::pow((channel + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * linear(color.redF()) + 0.7152 * linear(color.greenF())
        + 0.0722 * linear(color.blueF());
}

QColor mix(const QColor &first, const QColor &second, double fraction)
{
    return QColor::fromRgbF(std::lerp(first.redF(), second.redF(), fraction),
                            std::lerp(first.greenF(), second.greenF(), fraction),
                            std::lerp(first.blueF(), second.blueF(), fraction));
}

bool opaque(const QColor &color)
{
    return color.isValid() && color.alpha() == 255;
}

bool meets(const QColor &color, const QColor &against, double minimum)
{
    return opaque(color) && opaque(against) && contrastRatio(color, against) >= minimum;
}

QColor readableInk(const QColor &fill, const QColor &preferred)
{
    if (meets(preferred, fill, 4.5))
        return preferred;
    return contrastRatio(Qt::black, fill) >= contrastRatio(Qt::white, fill) ? Qt::black : Qt::white;
}

ThemeColors defaults(bool dark)
{
    if (dark) {
        return {QColor("#111820"), QColor("#1b2632"), QColor("#f2f6fa"), QColor("#b9cad8"),
                QColor("#728599"), QColor("#8de1eb"), QColor("#101c24"), QColor("#ffce75"),
                QColor("#344f69"), QColor("#ffffff"), QColor("#9ad5ac"), QColor("#ffce75"),
                QColor("#ff9a9f")};
    }
    return {QColor("#f5f8fb"), QColor("#ffffff"), QColor("#182734"), QColor("#465968"),
            QColor("#788996"), QColor("#006775"), QColor("#ffffff"), QColor("#8b4700"),
            QColor("#215776"), QColor("#ffffff"), QColor("#1b6035"), QColor("#7c4400"),
            QColor("#9b2936")};
}

ThemeColors adapt(const PaletteInput &input, Qt::ColorScheme system, bool requireBase)
{
    const auto color = [&input](const char *name) { return input.colors.value(QString::fromLatin1(name)); };
    const auto background = color("background");
    const auto foreground = color("foreground");
    if (requireBase && !meets(foreground, background, 4.5))
        return defaults(system == Qt::ColorScheme::Dark);

    bool dark = system == Qt::ColorScheme::Dark;
    if (input.scheme != Qt::ColorScheme::Unknown)
        dark = input.scheme == Qt::ColorScheme::Dark;
    else if (opaque(background))
        dark = luminance(background) < 0.179;

    auto result = defaults(dark);
    if (meets(foreground, background, 4.5)) {
        result.background = background;
        result.foreground = foreground;
    } else if (meets(result.foreground, background, 4.5)) {
        result.background = background;
    } else if (meets(foreground, result.background, 4.5)) {
        result.foreground = foreground;
    }

    if (meets(color("surface"), result.foreground, 4.5))
        result.surface = color("surface");
    else if (!meets(result.surface, result.foreground, 4.5)
             || result.background != defaults(dark).background) {
        const auto tinted = mix(result.background, result.foreground, 0.06);
        result.surface = meets(tinted, result.foreground, 4.5) ? tinted : result.background;
    }

    const auto onBoth = [&result](const QColor &candidate, double minimum) {
        return meets(candidate, result.background, minimum) && meets(candidate, result.surface, minimum);
    };
    for (auto [role, name, minimum] : {
             std::tuple{&ThemeColors::mutedForeground, "mutedForeground", 4.5},
             {&ThemeColors::border, "border", 3.0}, {&ThemeColors::focus, "focus", 3.0},
             {&ThemeColors::success, "success", 4.5}, {&ThemeColors::warning, "warning", 4.5},
             {&ThemeColors::error, "error", 4.5}}) {
        if (onBoth(color(name), minimum))
            result.*role = color(name);
        else if (!onBoth(result.*role, minimum))
            result.*role = result.foreground;
    }

    if (meets(color("accent"), result.background, 3.0))
        result.accent = color("accent");
    else if (!meets(result.accent, result.background, 3.0))
        result.accent = result.foreground;
    result.accentForeground = readableInk(result.accent,
        opaque(color("accentForeground")) ? color("accentForeground") : result.accentForeground);

    if (opaque(color("selection")))
        result.selection = color("selection");
    result.selectionForeground = readableInk(result.selection,
        opaque(color("selectionForeground")) ? color("selectionForeground") : result.selectionForeground);
    return result;
}

} // namespace

double contrastRatio(const QColor &first, const QColor &second)
{
    const auto [low, high] = std::minmax({luminance(first), luminance(second)});
    return (high + 0.05) / (low + 0.05);
}

Theme::Theme(QObject *parent) : QObject(parent), m_colors(defaults(false)) {}

void Theme::update(const Preferences &preferences, Qt::ColorScheme system,
                   const PaletteInput &omarchy, const PaletteInput &custom)
{
    ThemeColors next;
    switch (preferences.theme) {
    case ThemeMode::Auto:
        next = preferences.omarchy ? adapt(omarchy, system, true) : defaults(system == Qt::ColorScheme::Dark);
        break;
    case ThemeMode::System:
        next = defaults(system == Qt::ColorScheme::Dark);
        break;
    case ThemeMode::Light:
        next = defaults(false);
        break;
    case ThemeMode::Dark:
        next = defaults(true);
        break;
    case ThemeMode::Custom:
        next = adapt(custom, system, false);
        break;
    }

    const double scale = validTextScale(preferences.textScale) ? preferences.textScale : 1;
    const bool paletteChanged = next != m_colors;
    const bool scaleChanged = scale != m_textScale;
    m_colors = next;
    m_textScale = scale;
    if (paletteChanged)
        emit colorsChanged();
    if (scaleChanged)
        emit textScaleChanged();
}

} // namespace nak
