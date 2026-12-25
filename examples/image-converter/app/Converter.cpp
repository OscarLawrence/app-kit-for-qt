#include "Converter.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QImageWriter>
#include <QTemporaryDir>

namespace {
QString message(const char *text, const QString &detail = {})
{
    const auto translated = QCoreApplication::translate("Converter", text);
    return detail.isEmpty() ? translated : translated.arg(detail);
}

QStringList formats(const QList<QByteArray> &raw)
{
    QStringList list;
    for (const auto &format : raw) {
        const auto name = QString::fromLatin1(format).toLower();
        if (!list.contains(name))
            list.append(name);
    }
    list.sort();
    return list;
}

bool samePath(const QString &first, const QString &second)
{
    const QFileInfo a(first);
    const QFileInfo b(second);
    if (a.exists() && b.exists()) {
        const auto canonicalA = a.canonicalFilePath();
        const auto canonicalB = b.canonicalFilePath();
        if (!canonicalA.isEmpty() && canonicalA == canonicalB)
            return true;
    }
    return QDir::cleanPath(a.absoluteFilePath()) == QDir::cleanPath(b.absoluteFilePath());
}

QString checkDestination(const QString &input, const QString &output)
{
    if (samePath(input, output))
        return message("Output path matches the input file. Choose another format or output folder.");
    const QFileInfo target(output);
    if (target.isSymLink())
        return message("The destination is a symbolic link. Choose another output folder or format.");
    if (target.exists())
        return message("The destination already exists. Choose another output folder or format.");
    return {};
}

bool convertOne(ItemResult &item, const ConvertOptions &options, const std::atomic_bool *cancel)
{
    const QFileInfo inputInfo(item.input);
    if (!inputInfo.isFile()) {
        item.error = message("Input is not a readable regular file.");
        return false;
    }
    if (inputInfo.size() > Converter::maxInputBytes) {
        item.error = message("Input is larger than 32 MiB.");
        return false;
    }
    item.output = Converter::outputPathFor(item.input, options);
    if (const auto error = checkDestination(item.input, item.output); !error.isEmpty()) {
        item.error = error;
        return false;
    }

    QImageReader reader(item.input);
    reader.setAutoTransform(true);
    if (!reader.canRead()) {
        item.error = message("Could not read the image: %1", reader.errorString());
        return false;
    }
    const auto headerSize = reader.size();
    if (headerSize.isValid() && !Converter::acceptableSize(headerSize)) {
        item.error = message("Image dimensions are too large: %1 × %2.")
                         .arg(headerSize.width()).arg(headerSize.height());
        return false;
    }
    QImage image = reader.read();
    if (image.isNull()) {
        item.error = message("Could not decode the image: %1", reader.errorString());
        return false;
    }
    if (!Converter::acceptableSize(image.size())) {
        item.error = message("Image dimensions are too large: %1 × %2.")
                         .arg(image.width()).arg(image.height());
        return false;
    }
    item.sourceSize = image.size();
    if (cancel && cancel->load()) {
        item.skipped = true;
        item.error = message("Cancelled before writing.");
        return false;
    }

    if (options.maxSize.width() > 0 || options.maxSize.height() > 0) {
        const int width = options.maxSize.width() > 0 ? options.maxSize.width() : image.width();
        const int height = options.maxSize.height() > 0 ? options.maxSize.height() : image.height();
        if (image.width() > width || image.height() > height) {
            image = image.scaled(width, height, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            if (image.isNull()) {
                item.error = message("Could not resize the image.");
                return false;
            }
        }
    }

    const QFileInfo target(item.output);
    const QDir directory = target.absoluteDir();
    if (!directory.exists()) {
        item.error = message("The output folder does not exist.");
        return false;
    }
    // A private directory for the partial file, removed on every path.
    QTemporaryDir temporary(directory.filePath(QStringLiteral(".image-converter-XXXXXX")));
    if (!temporary.isValid()) {
        item.error = message("Could not create a temporary file: %1", temporary.errorString());
        return false;
    }
    const auto temporaryPath = temporary.filePath(QStringLiteral("output"));

    // Scoped: the writer holds the file open until destroyed, and Windows cannot
    // rename an open file.
    {
        QImageWriter writer(temporaryPath, options.format.toLower().toLatin1());
        if (options.quality >= 0)
            writer.setQuality(options.quality);
        if (!writer.write(image)) {
            item.error = message("Could not write the image: %1", writer.errorString());
            return false;
        }
    }
    // This rename refuses an existing destination, so another file cannot be lost.
    QFile written(temporaryPath);
    if (!written.rename(target.absoluteFilePath())) {
        if (QFileInfo::exists(item.output) || QFileInfo(item.output).isSymLink())
            item.error = message("The destination already exists. Choose another output folder or format.");
        else
            item.error = message("Could not commit the output file: %1", written.errorString());
        return false;
    }
    item.outputSize = image.size();
    item.bytes = QFileInfo(item.output).size();
    item.ok = true;
    return true;
}
}

QStringList Converter::readableFormats()
{
    return formats(QImageReader::supportedImageFormats());
}

QStringList Converter::writableFormats()
{
    return formats(QImageWriter::supportedImageFormats());
}

bool Converter::acceptableSize(const QSize &size)
{
    if (size.width() <= 0 || size.height() <= 0)
        return false;
    return qint64(size.width()) * qint64(size.height()) <= maxPixels;
}

QString Converter::validateOptions(const ConvertOptions &options)
{
    const auto format = options.format.toLower();
    if (format.isEmpty())
        return message("Choose an output format.");
    if (!writableFormats().contains(format))
        return message("This build cannot write %1 images.", format);
    if (options.quality < -1 || options.quality > 100)
        return message("Quality must be between 0 and 100.");
    if (options.maxSize.width() < 0 || options.maxSize.height() < 0)
        return message("Resize bounds must not be negative.");
    if (!options.outputDir.isEmpty()) {
        const QFileInfo directory(options.outputDir);
        if (!directory.exists())
            return message("The output folder does not exist.");
        if (!directory.isDir())
            return message("The output folder is not a directory.");
    }
    return {};
}

QString Converter::outputPathFor(const QString &input, const ConvertOptions &options)
{
    const QFileInfo info(input);
    const auto directory = options.outputDir.isEmpty() ? info.absolutePath()
                                                       : QDir(options.outputDir).absolutePath();
    auto base = info.completeBaseName();
    if (base.isEmpty())
        base = QStringLiteral("image");
    return QDir(directory).filePath(base + QLatin1Char('.') + options.format.toLower());
}

QSize Converter::probe(const QString &input, QString &error)
{
    const QFileInfo info(input);
    if (!info.isFile()) {
        error = message("Input is not a readable regular file.");
        return {};
    }
    QImageReader reader(input);
    reader.setAutoTransform(true);
    if (!reader.canRead()) {
        error = message("Could not read the image: %1", reader.errorString());
        return {};
    }
    const auto size = reader.size();
    if (!size.isValid()) {
        error = message("Could not read the image dimensions.");
        return {};
    }
    return size;
}

BatchResult Converter::run(const QStringList &inputs, const ConvertOptions &options,
                           const std::atomic_bool *cancel,
                           const std::function<void(int, int, int, const ItemResult *)> &progress)
{
    BatchResult result;
    const int total = inputs.size();
    result.items.reserve(total);
    for (int i = 0; i < total; ++i) {
        ItemResult item;
        item.input = inputs.at(i);
        if (cancel && cancel->load()) {
            result.cancelled = true;
            item.skipped = true;
            item.error = message("Cancelled.");
            ++result.skipped;
            result.items.append(item);
            continue;
        }
        if (progress)
            progress(i, i, total, nullptr);
        if (!convertOne(item, options, cancel)) {
            if (item.skipped) {
                ++result.skipped;
                result.cancelled = true;
            } else {
                ++result.failed;
            }
        } else {
            ++result.succeeded;
        }
        result.items.append(item);
        if (progress)
            progress(i, i + 1, total, &item);
    }
    return result;
}
