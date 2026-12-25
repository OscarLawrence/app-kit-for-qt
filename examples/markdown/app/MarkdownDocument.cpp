#include "MarkdownDocument.h"

#include <QCoreApplication>
#include <QStringDecoder>

#include <algorithm>

namespace {
bool supportedText(const QString &text)
{
    // The edit buffer uses U+2029 internally to represent paragraph breaks.
    return text.isValidUtf16() && !text.contains(QChar::Null)
        && !text.contains(QChar::ParagraphSeparator);
}
}

std::optional<Document> Document::decode(QByteArray bytes, QString &error)
{
    if (bytes.size() > maxBytes) {
        error = QCoreApplication::translate("Document", "Markdown files must be 512 KiB or smaller.");
        return std::nullopt;
    }

    Document document;
    document.bom_ = bytes.startsWith("\xef\xbb\xbf");
    const auto body = QByteArrayView(bytes).sliced(document.bom_ ? 3 : 0);
    QStringDecoder decoder(QStringDecoder::Utf8,
                           QStringDecoder::Flag::Stateless | QStringDecoder::Flag::ConvertInitialBom);
    document.savedText_ = decoder(body);
    if (decoder.hasError() || !supportedText(document.savedText_)) {
        error = QCoreApplication::translate("Document",
            "Expected UTF-8 text without NUL or Unicode paragraph separators.");
        return std::nullopt;
    }

    const auto firstEnding = std::find_if(document.savedText_.cbegin(), document.savedText_.cend(),
                                         [](QChar c) { return c == u'\r' || c == u'\n'; });
    if (firstEnding != document.savedText_.cend() && *firstEnding == u'\r') {
        document.ending_ = firstEnding + 1 != document.savedText_.cend() && *(firstEnding + 1) == u'\n'
            ? Ending::CRLF : Ending::CR;
    }
    document.savedText_.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    document.savedText_.replace(u'\r', u'\n');
    document.savedBytes_ = std::move(bytes);
    return document;
}

std::optional<QByteArray> Document::encode(const QString &text, QString &error) const
{
    if (text == savedText_)
        return savedBytes_;
    if (!supportedText(text) || text.contains(u'\r')) {
        error = QCoreApplication::translate("Document", "The editor contains unsupported characters.");
        return std::nullopt;
    }
    QString output = text;
    if (ending_ == Ending::CRLF)
        output.replace(QStringLiteral("\n"), QStringLiteral("\r\n"));
    if (ending_ == Ending::CR)
        output.replace(u'\n', u'\r');
    QByteArray bytes = bom_ || output.startsWith(QChar::ByteOrderMark)
        ? QByteArray("\xef\xbb\xbf") : QByteArray();
    bytes += output.toUtf8();
    if (bytes.size() > maxBytes) {
        error = QCoreApplication::translate("Document", "Markdown files must be 512 KiB or smaller.");
        return std::nullopt;
    }
    return bytes;
}
