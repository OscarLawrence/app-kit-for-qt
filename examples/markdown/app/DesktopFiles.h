#pragma once

#include <QByteArray>
#include <QString>

#include <optional>

namespace desktop {
std::optional<QByteArray> read(const QString &path, QString &error);
QString save(const QString &path, const QByteArray &bytes,
             const std::optional<QByteArray> &expected);
}
