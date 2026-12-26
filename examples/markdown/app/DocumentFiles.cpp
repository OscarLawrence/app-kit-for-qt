#include "DocumentFiles.h"
#include "DesktopFiles.h"
#include "MarkdownDocument.h"
#include "document_io.h"

#include <QFileInfo>
#include <QUrl>

DocumentFiles desktopFiles()
{
    return {[](const QString &path, QString &error) { return desktop::read(path, error); },
            [](const QString &path, const QByteArray &bytes, const std::optional<QByteArray> &expected) {
                return desktop::save(path, bytes, expected);
            },
            [](const QString &path) { return QFileInfo(path).fileName(); }, false};
}

DocumentFiles pickedDocuments()
{
    return {[](const QString &location, QString &error) -> std::optional<QByteArray> {
                auto result = nak::readDocument(QUrl(location), Document::maxBytes);
                if (!result.error.isEmpty()) {
                    error = result.error;
                    return std::nullopt;
                }
                return std::move(result.bytes);
            },
            [](const QString &location, const QByteArray &bytes, const std::optional<QByteArray> &) {
                return nak::exportDocument(QUrl(location), bytes);
            },
            [](const QString &location) {
                const QUrl url(location);
                // Qt's content file engine reports the provider's display name.
                return url.isLocalFile() ? url.fileName() : QFileInfo(location).fileName();
            },
            true};
}
