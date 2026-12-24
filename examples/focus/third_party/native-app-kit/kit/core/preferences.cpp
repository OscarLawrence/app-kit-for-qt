#include "preferences.h"

#include <QLocale>
#include <QRegularExpression>

#include <array>

namespace nak {
namespace {

constexpr std::array modeNames = {"auto", "system", "light", "dark", "custom"};

} // namespace

QString themeModeName(ThemeMode mode)
{
    return QString::fromLatin1(modeNames.at(static_cast<size_t>(mode)));
}

bool parseThemeMode(const QString &name, ThemeMode &mode)
{
    for (size_t i = 0; i < modeNames.size(); ++i) {
        if (name == QLatin1StringView(modeNames[i])) {
            mode = static_cast<ThemeMode>(i);
            return true;
        }
    }
    return false;
}

bool validTextScale(double scale)
{
    return scale >= 0.85 && scale <= 1.75;
}

QString languageTag(const QString &value)
{
    static const QRegularExpression tag(QStringLiteral(
        "\\A([a-zA-Z]{2,3})(?:[-_]([a-zA-Z]{4}))?(?:[-_]([a-zA-Z]{2}|[0-9]{3}))?\\z"));
    const auto match = tag.match(value);
    if (!match.hasMatch() || QLocale(value).language() == QLocale::C)
        return {};

    QString normalized = match.captured(1).toLower();
    if (!match.captured(2).isEmpty()) {
        const QString script = match.captured(2).toLower();
        normalized += u'-' + script.first(1).toUpper() + script.sliced(1);
    }
    if (!match.captured(3).isEmpty())
        normalized += u'-' + match.captured(3).toUpper();
    return normalized;
}

PreferenceStore::PreferenceStore(const QString &path) : m_path(path) {}

Preferences PreferenceStore::load(QSettings::Status &status) const
{
    QSettings settings(m_path, QSettings::IniFormat);
    settings.sync();
    status = settings.status();
    Preferences result;
    if (status != QSettings::NoError)
        return result;

    static_cast<void>(parseThemeMode(settings.value("appearance/theme").toString(), result.theme));
    const QString integration = settings.value("integration/omarchy").toString();
    if (integration == QStringLiteral("false"))
        result.omarchy = false;
    bool ok = false;
    const double scale = settings.value("appearance/textScale").toDouble(&ok);
    if (ok && validTextScale(scale))
        result.textScale = scale;
    result.language = languageTag(settings.value("interface/language").toString());
    return result;
}

QSettings::Status PreferenceStore::save(const Preferences &preferences) const
{
    const auto mode = static_cast<size_t>(preferences.theme);
    const QString language = languageTag(preferences.language);
    if (mode >= modeNames.size() || !validTextScale(preferences.textScale)
        || (!preferences.language.isEmpty() && language.isEmpty()))
        return QSettings::FormatError;

    QSettings settings(m_path, QSettings::IniFormat);
    settings.setAtomicSyncRequired(true);
    settings.sync();
    if (settings.status() != QSettings::NoError)
        return settings.status();
    settings.setValue("appearance/theme", themeModeName(preferences.theme));
    settings.setValue("appearance/textScale", preferences.textScale);
    settings.setValue("integration/omarchy", preferences.omarchy);
    settings.setValue("interface/language", language);
    settings.sync();
    return settings.status();
}

} // namespace nak
