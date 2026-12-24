#pragma once

#include <QList>
#include <QSize>
#include <QString>
#include <QStringList>

#include <atomic>
#include <functional>

struct ConvertOptions {
    QString format;
    int quality = -1; // -1 keeps the writer default, 0-100 sets it explicitly.
    QSize maxSize{0, 0}; // Zero width or height means unconstrained on that axis.
    QString outputDir; // Empty writes next to each input.
};

struct ItemResult {
    QString input;
    QString output;
    bool ok = false;
    bool skipped = false;
    QString error;
    QSize sourceSize;
    QSize outputSize;
    qint64 bytes = 0;
};

struct BatchResult {
    QList<ItemResult> items;
    bool cancelled = false;
    int succeeded = 0;
    int failed = 0;
    int skipped = 0;
};

class Converter
{
public:
    static constexpr qint64 maxInputBytes = 32 * 1024 * 1024;
    static constexpr qint64 maxPixels = 32LL * 1024 * 1024;

    static QStringList readableFormats();
    static QStringList writableFormats();
    static bool acceptableSize(const QSize &size);
    static QString validateOptions(const ConvertOptions &options);
    static QString outputPathFor(const QString &input, const ConvertOptions &options);
    static QSize probe(const QString &input, QString &error);

    // Progress reports (index, completed, total, finished): finished is null when
    // an item starts and points at that item's result when it ends.
    static BatchResult run(const QStringList &inputs, const ConvertOptions &options,
                           const std::atomic_bool *cancel = nullptr,
                           const std::function<void(int index, int completed, int total,
                                                    const ItemResult *finished)> &progress = {});
};
