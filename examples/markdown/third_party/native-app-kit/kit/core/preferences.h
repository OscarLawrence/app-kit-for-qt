#pragma once

#include <QSettings>

namespace nak {

enum class ThemeMode { Auto, System, Light, Dark, Custom };

[[nodiscard]] QString themeModeName(ThemeMode mode);
[[nodiscard]] bool parseThemeMode(const QString &name, ThemeMode &mode);
[[nodiscard]] bool validTextScale(double scale);
[[nodiscard]] QString languageTag(const QString &value);

struct Preferences {
    ThemeMode theme = ThemeMode::Auto;
    bool omarchy = true;
    double textScale = 1;
    QString language;

    bool operator==(const Preferences &) const = default;
};

class PreferenceStore
{
public:
    explicit PreferenceStore(const QString &path);

    [[nodiscard]] Preferences load(QSettings::Status &status) const;
    [[nodiscard]] QSettings::Status save(const Preferences &preferences) const;

private:
    QString m_path;
};

} // namespace nak
