#pragma once

#include "desktop.h"
#include "preferences.h"

#include <QtQml/qqmlregistration.h>

namespace nak {

struct ThemeColors {
    Q_GADGET
    QML_VALUE_TYPE(themeColors)
    Q_PROPERTY(QColor background MEMBER background CONSTANT)
    Q_PROPERTY(QColor surface MEMBER surface CONSTANT)
    Q_PROPERTY(QColor foreground MEMBER foreground CONSTANT)
    Q_PROPERTY(QColor mutedForeground MEMBER mutedForeground CONSTANT)
    Q_PROPERTY(QColor border MEMBER border CONSTANT)
    Q_PROPERTY(QColor accent MEMBER accent CONSTANT)
    Q_PROPERTY(QColor accentForeground MEMBER accentForeground CONSTANT)
    Q_PROPERTY(QColor focus MEMBER focus CONSTANT)
    Q_PROPERTY(QColor selection MEMBER selection CONSTANT)
    Q_PROPERTY(QColor selectionForeground MEMBER selectionForeground CONSTANT)
    Q_PROPERTY(QColor success MEMBER success CONSTANT)
    Q_PROPERTY(QColor warning MEMBER warning CONSTANT)
    Q_PROPERTY(QColor error MEMBER error CONSTANT)

public:
    QColor background, surface, foreground, mutedForeground, border;
    QColor accent, accentForeground, focus, selection, selectionForeground;
    QColor success, warning, error;

    bool operator==(const ThemeColors &) const = default;
};

struct ThemeMetrics {
    Q_GADGET
    QML_VALUE_TYPE(themeMetrics)
    Q_PROPERTY(int spaceXs MEMBER spaceXs CONSTANT)
    Q_PROPERTY(int spaceSm MEMBER spaceSm CONSTANT)
    Q_PROPERTY(int spaceMd MEMBER spaceMd CONSTANT)
    Q_PROPERTY(int spaceLg MEMBER spaceLg CONSTANT)
    Q_PROPERTY(int spaceXl MEMBER spaceXl CONSTANT)
    Q_PROPERTY(int spaceXxl MEMBER spaceXxl CONSTANT)
    Q_PROPERTY(int radiusSmall MEMBER radiusSmall CONSTANT)
    Q_PROPERTY(int radius MEMBER radius CONSTANT)
    Q_PROPERTY(int controlHeight MEMBER controlHeight CONSTANT)
    Q_PROPERTY(int touchTarget MEMBER touchTarget CONSTANT)

public:
    int spaceXs = 4;
    int spaceSm = 8;
    int spaceMd = 12;
    int spaceLg = 16;
    int spaceXl = 24;
    int spaceXxl = 32;
    int radiusSmall = 4;
    int radius = 8;
    int controlHeight = 36;
    // The smallest comfortable hit area: larger where input is a finger.
#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
    int touchTarget = 48;
#else
    int touchTarget = 36;
#endif
};

class Theme final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Theme is owned by the application")
    Q_PROPERTY(nak::ThemeColors colors READ colors NOTIFY colorsChanged FINAL)
    Q_PROPERTY(nak::ThemeMetrics metrics READ metrics CONSTANT FINAL)
    Q_PROPERTY(double textScale READ textScale NOTIFY textScaleChanged FINAL)
    Q_PROPERTY(int secondarySize READ secondarySize NOTIFY textScaleChanged FINAL)
    Q_PROPERTY(int bodySize READ bodySize NOTIFY textScaleChanged FINAL)
    Q_PROPERTY(int titleSize READ titleSize NOTIFY textScaleChanged FINAL)

public:
    explicit Theme(QObject *parent = nullptr);
    void update(const Preferences &preferences, Qt::ColorScheme system,
                const PaletteInput &omarchy = {}, const PaletteInput &custom = {});

    [[nodiscard]] ThemeColors colors() const { return m_colors; }
    [[nodiscard]] ThemeMetrics metrics() const { return {}; }
    [[nodiscard]] double textScale() const { return m_textScale; }
    [[nodiscard]] int secondarySize() const { return qRound(14 * m_textScale); }
    [[nodiscard]] int bodySize() const { return qRound(16 * m_textScale); }
    [[nodiscard]] int titleSize() const { return qRound(20 * m_textScale); }

signals:
    void colorsChanged();
    void textScaleChanged();

private:
    ThemeColors m_colors;
    double m_textScale = 1;
};

[[nodiscard]] double contrastRatio(const QColor &first, const QColor &second);

} // namespace nak
