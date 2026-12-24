#pragma once

#include "desktop.h"

#include <QFileSystemWatcher>
#include <QTimer>

namespace nak {

struct OmarchyPaths {
    QString current;
    QString languageFile;

    static OmarchyPaths installed();
};

class OmarchyDesktop final : public QObject
{
    Q_OBJECT

public:
    explicit OmarchyDesktop(OmarchyPaths paths, bool enabled, QObject *parent = nullptr);
    [[nodiscard]] PaletteInput palette() const { return m_palette; }
    [[nodiscard]] QString language() const { return m_language; }

signals:
    void changed();

private:
    void refresh();

    OmarchyPaths m_paths;
    QFileSystemWatcher m_watcher;
    QTimer m_reload;
    PaletteInput m_palette;
    QString m_language;
};

} // namespace nak
