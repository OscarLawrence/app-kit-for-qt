#pragma once

#include <QByteArray>
#include <QString>

#include <functional>
#include <optional>

// Where documents come from and go to. A location is a local path on desktop
// and a picked document URL on mobile.
struct DocumentFiles {
    std::function<std::optional<QByteArray>(const QString &location, QString &error)> read;
    std::function<QString(const QString &location, const QByteArray &bytes,
                          const std::optional<QByteArray> &expected)> write;
    std::function<QString(const QString &location)> name;
    // Saving is always an export to a newly picked destination, because a picked
    // document cannot be replaced atomically.
    bool exportOnly = false;
};

DocumentFiles desktopFiles();
DocumentFiles pickedDocuments();
