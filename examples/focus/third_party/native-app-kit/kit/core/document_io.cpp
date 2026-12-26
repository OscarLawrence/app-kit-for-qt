#include "document_io.h"

#include <QCoreApplication>
#include <QFile>

namespace nak {
namespace {

QString documentName(const QUrl &url)
{
    if (url.isLocalFile())
        return url.toLocalFile();
    if (url.scheme() == QLatin1String("content"))
        return url.toString(QUrl::FullyEncoded);
    return {};
}

QString unsupported()
{
    return QCoreApplication::translate("Document", "This location is not supported.");
}

} // namespace

DocumentRead readDocument(const QUrl &url, qint64 maxBytes)
{
    const auto name = documentName(url);
    if (name.isEmpty())
        return {{}, unsupported()};
    QFile file(name);
    if (!file.open(QIODevice::ReadOnly))
        return {{}, file.errorString()};
    // Provider sizes can be missing or wrong, so bound what is actually read.
    QByteArray bytes;
    while (bytes.size() <= maxBytes) {
        const auto chunk = file.read(64 * 1024);
        if (chunk.isEmpty())
            break;
        bytes += chunk;
    }
    if (file.error() != QFileDevice::NoError)
        return {{}, file.errorString()};
    if (bytes.size() > maxBytes)
        return {{}, QCoreApplication::translate("Document", "The document is too large.")};
    return {bytes, {}};
}

QString overwriteDevice(QFileDevice &file, QByteArrayView data)
{
    if (file.write(data.data(), data.size()) != data.size() || !file.flush())
        return file.errorString();
    // Some providers hand out descriptors that cannot be resized. The caller's
    // read-back decides whether the result is correct.
    if (!file.resize(data.size()))
        file.unsetError();
    return {};
}

QString exportDocument(const QUrl &url, QByteArrayView data)
{
    const auto name = documentName(url);
    if (name.isEmpty())
        return unsupported();
    {
        QFile file(name);
        if (!file.open(QIODevice::WriteOnly))
            return file.errorString();
        if (const auto error = overwriteDevice(file, data); !error.isEmpty())
            return error;
        file.close();
        if (file.error() != QFileDevice::NoError)
            return file.errorString();
    }
    const auto written = readDocument(url, data.size());
    if (!written.error.isEmpty() || written.bytes != data)
        return QCoreApplication::translate("Document", "The destination could not be verified after writing.");
    return {};
}

} // namespace nak
