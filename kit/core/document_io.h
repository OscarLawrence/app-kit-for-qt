#pragma once

#include <QByteArray>
#include <QByteArrayView>
#include <QString>
#include <QUrl>

class QFileDevice;

namespace nak {

struct DocumentRead {
    QByteArray bytes;
    QString error;
};

// Reads a user-picked document: a local file URL (including iOS security-scoped
// ones) or an Android content URL. Documents larger than maxBytes are refused.
[[nodiscard]] DocumentRead readDocument(const QUrl &url, qint64 maxBytes);

// Writes into a user-picked destination and reads it back to verify it. This is
// NOT atomic: a provider document cannot be replaced by rename, so a failure or
// process death can leave it partial. Keep a private draft until this succeeds.
// An empty result means the destination holds exactly the given bytes.
[[nodiscard]] QString exportDocument(const QUrl &url, QByteArrayView data);

// The write step of exportDocument, for an already open device. Providers need
// not truncate on open, so a shorter document is cut to its new length here.
[[nodiscard]] QString overwriteDevice(QFileDevice &file, QByteArrayView data);

} // namespace nak
