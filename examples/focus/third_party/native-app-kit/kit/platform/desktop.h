#pragma once

#include <QColor>
#include <QHash>
#include <QObject>

namespace nak {

struct PaletteInput {
    QHash<QString, QColor> colors;
    Qt::ColorScheme scheme = Qt::ColorScheme::Unknown;
};

class SystemAppearance final : public QObject
{
    Q_OBJECT

public:
    explicit SystemAppearance(QObject *parent = nullptr);
    [[nodiscard]] Qt::ColorScheme scheme() const;

signals:
    void changed();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

} // namespace nak
