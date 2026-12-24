#include "omarchy.h"

#include "preferences.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>

#include <initializer_list>

namespace nak {
namespace {

QString readSmallTextFile(const QString &path)
{
    constexpr qint64 limit = 64 * 1024;
    QFile file(path);
    if (!QFileInfo(path).isFile() || !file.open(QIODevice::ReadOnly))
        return {};
    const auto bytes = file.read(limit + 1);
    if (bytes.size() > limit || file.error() != QFileDevice::NoError)
        return {};
    return QString::fromUtf8(bytes);
}

PaletteInput readPalette(const QString &path, const QString &lightMarker)
{
    static const QRegularExpression entry(QStringLiteral(
        "^\\s*([a-z0-9_]+)\\s*=\\s*([\"']?)(#[a-fA-F0-9]{6}|light|dark)\\2\\s*(?:#.*)?$"));
    PaletteInput result;
    QHash<QString, QString> modes;
    for (const auto &line : readSmallTextFile(path).split(u'\n')) {
        const auto match = entry.match(line);
        if (!match.hasMatch())
            continue;
        const QString key = match.captured(1);
        const QString value = match.captured(3);
        if (value.startsWith(u'#'))
            result.colors.insert(key, QColor(value));
        else
            modes.insert(key, value);
    }

    const auto alias = [&result](const char *name, std::initializer_list<const char *> alternates) {
        auto &colors = result.colors;
        if (colors.contains(QLatin1StringView(name)))
            return;
        for (const auto *alternate : alternates) {
            const auto color = colors.value(QLatin1StringView(alternate));
            if (color.isValid()) {
                colors.insert(QLatin1StringView(name), color);
                return;
            }
        }
    };
    alias("background", {"bg", "color0"});
    alias("foreground", {"fg", "color7"});
    alias("surface", {"lighter_background"});
    alias("mutedForeground", {"light_foreground", "muted", "color8", "dark_foreground"});
    alias("accent", {"blue", "color4"});
    alias("selection", {"selection_background", "color8"});
    alias("selectionForeground", {"selection_foreground"});
    alias("accentForeground", {"accent_foreground"});
    alias("success", {"green", "color2"});
    alias("warning", {"yellow", "color3"});
    alias("error", {"red", "color1"});

    const auto mode = modes.value(QStringLiteral("mode"), modes.value(QStringLiteral("theme_type")));
    if (mode == QStringLiteral("dark"))
        result.scheme = Qt::ColorScheme::Dark;
    else if (mode == QStringLiteral("light") || QFileInfo(lightMarker).isFile())
        result.scheme = Qt::ColorScheme::Light;
    return result;
}

void addWatchPaths(const QString &file, QSet<QString> &paths)
{
    // Include lexical parents as well as symlink targets. A watch on a file's
    // old inode cannot tell us that a new directory or symlink took its place.
    const QFileInfo info(file);
    if (info.isFile()) {
        paths.insert(info.absoluteFilePath());
        paths.insert(info.canonicalFilePath());
    }
    const QString canonicalParent = QFileInfo(info.absolutePath()).canonicalFilePath();
    if (!canonicalParent.isEmpty())
        paths.insert(canonicalParent);
    QDir directory(info.absolutePath());
    while (!directory.isRoot()) {
        if (directory.exists())
            paths.insert(directory.absolutePath());
        directory.setPath(QFileInfo(directory.absolutePath()).absolutePath());
    }
}

} // namespace

OmarchyPaths OmarchyPaths::installed()
{
    const QDir home = QDir::home();
    const QDir config(qEnvironmentVariable("XDG_CONFIG_HOME", home.filePath(".config")));
    return {home.filePath(".local/state/omarchy/current"),
            qEnvironmentVariable("OMARCHY_LANGUAGE_FILE", config.filePath("omarchy/language"))};
}

OmarchyDesktop::OmarchyDesktop(OmarchyPaths paths, bool enabled, QObject *parent)
    : QObject(parent), m_paths(std::move(paths))
{
    if (!enabled)
        return;
    m_reload.setSingleShot(true);
    m_reload.setInterval(60);
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, [this] { m_reload.start(); });
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, [this] { m_reload.start(); });
    connect(&m_reload, &QTimer::timeout, this, &OmarchyDesktop::refresh);
    refresh();
}

void OmarchyDesktop::refresh()
{
    const QDir current(m_paths.current);
    const QString colors = current.filePath("theme/colors.toml");
    const QString lightMarker = current.filePath("theme/light.mode");
    QSet<QString> paths;
    addWatchPaths(colors, paths);
    addWatchPaths(lightMarker, paths);
    addWatchPaths(current.filePath("theme.generation"), paths);
    addWatchPaths(m_paths.languageFile, paths);
    const auto watched = m_watcher.files() + m_watcher.directories();
    if (!watched.isEmpty())
        m_watcher.removePaths(watched);
    if (!paths.isEmpty())
        m_watcher.addPaths(paths.values());

    const auto palette = readPalette(colors, lightMarker);
    const auto language = languageTag(readSmallTextFile(m_paths.languageFile).section(u'\n', 0, 0).trimmed());
    if (palette.colors == m_palette.colors && palette.scheme == m_palette.scheme && language == m_language)
        return;
    m_palette = palette;
    m_language = language;
    emit changed();
}

} // namespace nak
