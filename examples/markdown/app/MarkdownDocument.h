#pragma once

#include <QByteArray>
#include <QString>

#include <optional>

class Document
{
public:
    static constexpr qsizetype maxBytes = 512 * 1024;
    static std::optional<Document> decode(QByteArray bytes, QString &error);

    const QString &savedText() const { return savedText_; }
    const QByteArray &savedBytes() const { return savedBytes_; }
    std::optional<QByteArray> encode(const QString &text, QString &error) const;

private:
    enum class Ending { LF, CRLF, CR };

    QString savedText_;
    QByteArray savedBytes_;
    Ending ending_ = Ending::LF;
    bool bom_ = false;
};
