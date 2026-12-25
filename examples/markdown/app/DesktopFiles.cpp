#include "DesktopFiles.h"
#include "MarkdownDocument.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QTemporaryFile>

namespace {
QString message(const char *text, const QString &detail = {})
{
    const auto translated = QCoreApplication::translate("DesktopFiles", text);
    return detail.isEmpty() ? translated : translated.arg(detail);
}

QString checkDestination(const QString &path, const QByteArray &expected)
{
    const QFileInfo target(path);
    if (target.isSymLink())
        return message("Saving through a symbolic link is disabled. Choose a new file with Save As.");
    QString error;
    if (desktop::read(path, error) != expected)
        return message("The file changed on disk or cannot be read. Use Save As to keep your edits in a new file.");
    return {};
}

QString saveNew(const QString &path, const QByteArray &bytes)
{
    const QFileInfo target(path);
    QTemporaryFile file(target.absoluteDir().filePath(QStringLiteral(".markdown-XXXXXX")));
    if (!file.open() || file.write(bytes) != bytes.size() || !file.flush())
        return message("Could not write the file: %1", file.errorString());
    // Unlike QSaveFile::commit(), this atomic rename refuses an existing destination.
    if (!file.rename(target.absoluteFilePath())) {
        if (QFileInfo::exists(path) || QFileInfo(path).isSymLink())
            return message("That file already exists. Choose a new name with Save As.");
        return message("Could not commit the file: %1", file.errorString());
    }
    file.setAutoRemove(false);
    return {};
}
}

std::optional<QByteArray> desktop::read(const QString &path, QString &error)
{
    if (!QFileInfo(path).isFile()) {
        error = message("The selected path is not a readable regular file.");
        return std::nullopt;
    }
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        error = message("Could not open the file: %1", file.errorString());
        return std::nullopt;
    }
    QByteArray bytes = file.read(Document::maxBytes + 1);
    if (file.error() != QFileDevice::NoError) {
        error = message("Could not read the file: %1", file.errorString());
        return std::nullopt;
    }
    if (bytes.size() > Document::maxBytes) {
        error = message("Markdown files must be 512 KiB or smaller.");
        return std::nullopt;
    }
    return bytes;
}

QString desktop::save(const QString &path, const QByteArray &bytes,
                      const std::optional<QByteArray> &expected)
{
    if (!expected)
        return saveNew(path, bytes);
    if (const auto error = checkDestination(path, *expected); !error.isEmpty())
        return error;
    if (*expected == bytes)
        return {};

    QSaveFile file(path);
    file.setDirectWriteFallback(false);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size())
        return message("Could not write the file: %1", file.errorString());

    // Check again after staging. This is optimistic revision checking, not a file lock.
    if (const auto error = checkDestination(path, *expected); !error.isEmpty())
        return error;
    if (!file.commit())
        return message("Could not commit the file: %1", file.errorString());
    return {};
}
