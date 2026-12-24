#include "Preview.h"

#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>

namespace {
class LocalPreview final : public QTextDocument
{
    QVariant loadResource(int, const QUrl &) override { return {}; }
};
}

QString renderMarkdown(const QString &markdown)
{
    LocalPreview document;
    auto features = QTextDocument::MarkdownFeatures(QTextDocument::MarkdownDialectGitHub);
    features.setFlag(QTextDocument::MarkdownNoHTML);
    document.setMarkdown(markdown, features);

    // Qt Quick consumes the resulting HTML. Remove image formats before
    // serializing so its renderer never receives a resource URL to load.
    struct Image { int start; int end; QString alt; };
    QList<Image> images;
    for (auto block = document.begin(); block.isValid(); block = block.next()) {
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const auto part = it.fragment();
            const auto format = part.charFormat();
            if (format.isImageFormat()) {
                images.append({part.position(), part.position() + part.length(),
                               format.stringProperty(QTextFormat::ImageAltText)});
            }
        }
    }
    for (auto it = images.crbegin(); it != images.crend(); ++it) {
        QTextCursor cursor(&document);
        cursor.setPosition(it->start);
        cursor.setPosition(it->end, QTextCursor::KeepAnchor);
        cursor.insertText(it->alt, QTextCharFormat());
    }

    // Keep block/inline formatting while letting the themed control own body font and color.
    const QString html = document.toHtml();
    const auto start = html.indexOf(u'>', html.indexOf(QStringLiteral("<body")));
    const auto end = html.lastIndexOf(QStringLiteral("</body>"));
    return html.mid(start + 1, end - start - 1);
}
