#include "Backend.h"
#include "application.h"
#include "document_io.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QLocale>
#include <QtConcurrentRun>

#include <algorithm>
#include <optional>
#include <utility>

Backend::Backend(QObject *parent) : QObject(parent)
{
    const auto writable = Converter::writableFormats();
    format_ = writable.contains(QStringLiteral("png"))
        ? QStringLiteral("png")
        : writable.value(0);

    connect(&job_, &QFutureWatcher<BatchResult>::finished, this, [this] {
        const auto result = job_.result();
        for (int i = 0; i < result.items.size() && i < jobIndices_.size(); ++i)
            applyResult(inputs_[jobIndices_.at(i)], result.items.at(i));
        emit inputsChanged();

        int done = 0;
        int failed = 0;
        int skipped = 0;
        for (const auto &input : inputs_) {
            if (input.status == QStringLiteral("done"))
                ++done;
            else if (input.status == QStringLiteral("failed"))
                ++failed;
            else if (input.status == QStringLiteral("skipped"))
                ++skipped;
        }
        if (result.cancelled)
            setSummary(tr("Cancelled. %1 of %2 images converted.").arg(done).arg(inputs_.size()));
        else if (failed == 0 && skipped == 0)
            setSummary(tr("Converted all %1 images.").arg(done));
        else
            setSummary(tr("Converted %1 of %2 images; %3 failed.").arg(done).arg(inputs_.size()).arg(failed));

        setProgress(result.cancelled ? progress_ : 1.0,
                    result.cancelled ? tr("Cancelled") : tr("Finished"));
        setBusy(false);
    });
}

Backend::~Backend()
{
    if (job_.isRunning() && cancel_)
        cancel_->store(true);
    job_.waitForFinished();
    import_.waitForFinished();
    export_.waitForFinished();
}

QStringList Backend::formats() const
{
    return Converter::writableFormats();
}

QString Backend::outputLabel() const
{
    if (outputDir_.isEmpty())
        return tr("Next to source");
    return QDir(outputDir_).dirName().isEmpty() ? outputDir_ : QDir(outputDir_).dirName();
}

QVariantList Backend::inputs() const
{
    QVariantList list;
    list.reserve(inputs_.size());
    for (const auto &input : inputs_) {
        const QFileInfo info(input.path);
        list.append(QVariantMap{
            {QStringLiteral("name"), info.fileName()},
            {QStringLiteral("path"), input.path},
            {QStringLiteral("status"), input.status},
            {QStringLiteral("detail"), input.detail},
        });
    }
    return list;
}

void Backend::applyResult(Input &input, const ItemResult &item)
{
    input.output = item.output;
    if (item.ok) {
        input.status = QStringLiteral("done");
        input.detail = tr("%1 × %2 · %3").arg(item.outputSize.width())
                           .arg(item.outputSize.height())
                           .arg(QLocale().formattedDataSize(item.bytes));
    } else if (item.skipped) {
        input.status = QStringLiteral("skipped");
        input.detail = item.error;
    } else {
        input.status = QStringLiteral("failed");
        input.detail = item.error;
    }
}

bool Backend::hasPending() const
{
    for (const auto &input : inputs_) {
        if (input.status != QStringLiteral("done"))
            return true;
    }
    return false;
}

bool Backend::hasResults() const
{
    for (const auto &input : inputs_) {
        if (input.status != QStringLiteral("pending"))
            return true;
    }
    return false;
}

bool Backend::canConvert() const
{
    return !busy_ && !transferring_ && hasPending();
}

QString Backend::actionText() const
{
    return hasResults() ? tr("Retry") : tr("Convert");
}

void Backend::setFormat(const QString &format)
{
    const auto normalized = format.toLower();
    if (busy_ || format_ == normalized || !formats().contains(normalized))
        return;
    format_ = normalized;
    resetStatuses();
    emit formatChanged();
}

void Backend::setQuality(int quality)
{
    const int clamped = qBound(0, quality, 100);
    if (busy_ || quality_ == clamped)
        return;
    quality_ = clamped;
    resetStatuses();
    emit qualityChanged();
}

void Backend::setMaxWidth(int width)
{
    const int clamped = qBound(0, width, 20000);
    if (busy_ || maxWidth_ == clamped)
        return;
    maxWidth_ = clamped;
    resetStatuses();
    emit resizeChanged();
}

void Backend::setMaxHeight(int height)
{
    const int clamped = qBound(0, height, 20000);
    if (busy_ || maxHeight_ == clamped)
        return;
    maxHeight_ = clamped;
    resetStatuses();
    emit resizeChanged();
}

void Backend::addUrls(const QList<QUrl> &urls)
{
    if (busy_ || transferring_)
        return;
    if (privateOutput()) {
        importDocuments(urls);
        return;
    }
    QString problem;
    bool added = false;
    for (const auto &url : urls) {
        if (!url.isLocalFile() || !url.host().isEmpty()) {
            problem = tr("Only local image files can be added.");
            continue;
        }
        const auto path = url.toLocalFile();
        const QFileInfo info(path);
        if (!QDir::isAbsolutePath(path) || !info.isFile()) {
            problem = tr("Only local image files can be added.");
            continue;
        }
        const auto absolute = info.absoluteFilePath();
        const bool duplicate = std::any_of(inputs_.cbegin(), inputs_.cend(),
            [&absolute](const Input &input) { return input.path == absolute; });
        if (duplicate)
            continue;
        inputs_.append(Input{absolute, QStringLiteral("pending"), {}, {}});
        added = true;
    }
    if (!added) {
        if (!problem.isEmpty())
            setError(problem);
        return;
    }
    setError({});
    clearResults();
    if (!previewUrl_.isLocalFile())
        updatePreview();
    emit inputsChanged();
    emit stateChanged();
}

void Backend::setOutputDirectory(const QUrl &url)
{
    if (busy_)
        return;
    if (!url.isLocalFile() || !url.host().isEmpty()) {
        setError(tr("Choose a local output folder."));
        return;
    }
    const auto path = url.toLocalFile();
    const QFileInfo info(path);
    if (!QDir::isAbsolutePath(path) || !info.isDir()) {
        setError(tr("The output folder does not exist."));
        return;
    }
    const auto absolute = info.absoluteFilePath();
    if (outputDir_ == absolute)
        return;
    setError({});
    outputDir_ = absolute;
    resetStatuses();
    emit outputDirChanged();
}

void Backend::clearOutputDirectory()
{
    if (busy_ || outputDir_.isEmpty())
        return;
    outputDir_.clear();
    resetStatuses();
    emit outputDirChanged();
}

void Backend::clearInputs()
{
    if (busy_ || transferring_)
        return;
    // Only the private copies and results; picked originals are never touched.
    if (privateOutput()) {
        for (const auto &input : std::as_const(inputs_)) {
            QFile::remove(input.path);
            if (!input.output.isEmpty())
                QFile::remove(input.output);
        }
    }
    inputs_.clear();
    clearResults();
    updatePreview();
    emit inputsChanged();
    emit stateChanged();
}

void Backend::resetStatuses()
{
    for (auto &input : inputs_) {
        input.status = QStringLiteral("pending");
        input.detail.clear();
        input.output.clear();
        input.exported = false;
    }
    if (inputs_.isEmpty())
        return;
    clearResults();
    emit inputsChanged();
    emit stateChanged();
}

void Backend::clearResults()
{
    if (!summary_.isEmpty())
        setSummary({});
    if (!error_.isEmpty())
        setError({});
}

void Backend::updatePreview()
{
    QUrl url;
    QString info;
    if (!inputs_.isEmpty()) {
        QString probeError;
        const auto size = Converter::probe(inputs_.constFirst().path, probeError);
        if (size.isValid()) {
            url = QUrl::fromLocalFile(inputs_.constFirst().path);
            info = tr("%1 × %2 px").arg(size.width()).arg(size.height());
        } else {
            info = tr("Preview unavailable");
        }
    }
    if (previewUrl_ == url && previewInfo_ == info)
        return;
    previewUrl_ = url;
    previewInfo_ = info;
    emit previewChanged();
}

void Backend::start()
{
    if (busy_ || transferring_ || inputs_.isEmpty())
        return;
    const ConvertOptions options{format_, quality_, QSize(maxWidth_, maxHeight_), outputDir_};
    if (const auto error = Converter::validateOptions(options); !error.isEmpty()) {
        setError(error);
        return;
    }
    QStringList paths;
    jobIndices_.clear();
    for (int i = 0; i < inputs_.size(); ++i) {
        if (inputs_.at(i).status != QStringLiteral("done")) {
            paths.append(inputs_.at(i).path);
            // A leftover of an interrupted run; private, and about to be rewritten.
            if (privateOutput())
                QFile::remove(Converter::outputPathFor(inputs_.at(i).path, options));
            jobIndices_.append(i);
        }
    }
    if (paths.isEmpty())
        return;

    setError({});
    setSummary({});
    setProgress(0, tr("Starting…"));
    jobTotal_ = paths.size();
    cancel_ = std::make_shared<std::atomic_bool>(false);
    const auto cancel = cancel_;
    setBusy(true);
    job_.setFuture(QtConcurrent::run([this, paths, options, cancel, indices = jobIndices_] {
        return Converter::run(paths, options, cancel.get(),
                              [this, indices](int index, int completed, int total,
                                              const ItemResult *finished) {
            const std::optional<ItemResult> done = finished ? std::optional<ItemResult>(*finished)
                                                            : std::nullopt;
            QMetaObject::invokeMethod(this, [this, index, completed, total, indices, done] {
                if (!busy_)
                    return;
                if (index >= 0 && index < indices.size()) {
                    auto &input = inputs_[indices.at(index)];
                    if (done) {
                        applyResult(input, *done);
                    } else {
                        input.status = QStringLiteral("converting");
                        input.detail = tr("Converting…");
                    }
                    emit inputsChanged();
                }
                setProgress(total > 0 ? double(completed) / total : 0,
                            tr("Converted %1 of %2").arg(completed).arg(total));
            }, Qt::QueuedConnection);
        });
    }));
}

void Backend::cancel()
{
    if (busy_ && cancel_)
        cancel_->store(true);
}

namespace {
QString pickedName(const QUrl &url)
{
    // Qt's content file engine reports the provider's display name.
    auto name = url.isLocalFile() ? url.fileName() : QFileInfo(url.toString(QUrl::FullyEncoded)).fileName();
    name.replace(u'/', u'_');
    name.replace(u'\\', u'_');
    while (name.startsWith(u'.'))
        name.remove(0, 1);
    if (name.size() > 100)
        name = name.right(100);
    return name.isEmpty() ? QStringLiteral("image") : name;
}
}

void Backend::useSession(const QString &directory)
{
    session_ = directory;
    const QDir session(session_);
    if (!session.mkpath(QStringLiteral("in")) || !session.mkpath(QStringLiteral("out"))) {
        setError(tr("The private image folder could not be created."));
        return;
    }
    outputDir_ = session.filePath(QStringLiteral("out"));
    connect(&import_, &QFutureWatcher<Import>::finished, this, [this] {
        const auto result = import_.result();
        for (const auto &path : result.paths)
            inputs_.append(Input{path, QStringLiteral("pending"), {}, {}});
        setTransferring(false);
        if (!result.paths.isEmpty()) {
            clearResults();
            if (!previewUrl_.isLocalFile())
                updatePreview();
            emit inputsChanged();
            emit stateChanged();
        }
        setError(result.error);
    });
    connect(&export_, &QFutureWatcher<Export>::finished, this, [this] {
        const auto result = export_.result();
        setTransferring(false);
        if (!result.error.isEmpty()) {
            setError(tr("Export failed: %1").arg(result.error));
            return;
        }
        for (auto &input : inputs_) {
            if (input.output == result.output && !input.exported) {
                input.exported = true;
                input.detail = tr("%1 · Exported").arg(input.detail);
            }
        }
        setError({});
        emit inputsChanged();
    });

    QFile file(session.filePath(QStringLiteral("session.json")));
    QJsonObject stored;
    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly))
            stored = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
        if (!stored.value(u"inputs").isArray()) {
            // Keep the files and the unreadable list; start an empty one.
            sessionWritable_ = file.rename(file.fileName()
                + QStringLiteral(".damaged-%1").arg(QDateTime::currentMSecsSinceEpoch()));
            setError(tr("The previous image list could not be read."));
        } else {
            sessionWritable_ = true;
        }
    } else {
        sessionWritable_ = true;
    }

    // Names only: the container path can change between launches (iOS).
    const auto entries = stored.value(u"inputs").toArray();
    for (const auto &entry : entries) {
        const auto object = entry.toObject();
        const auto name = QFileInfo(object.value(u"file").toString()).fileName();
        const auto path = session.filePath(QStringLiteral("in/") + name);
        if (name.isEmpty() || !QFileInfo(path).isFile())
            continue;
        Input input{path, object.value(u"status").toString(), object.value(u"detail").toString(), {}};
        input.exported = object.value(u"exported").toBool();
        const auto output = QFileInfo(object.value(u"output").toString()).fileName();
        if (!output.isEmpty())
            input.output = QDir(outputDir_).filePath(output);
        const bool finished = input.status == QStringLiteral("failed")
            || (input.status == QStringLiteral("done") && QFileInfo(input.output).isFile());
        if (!finished) {
            input.status = QStringLiteral("pending");
            input.detail.clear();
            input.output.clear();
            input.exported = false;
        }
        inputs_.append(input);
    }
    const auto writable = Converter::writableFormats();
    if (const auto format = stored.value(u"format").toString(); writable.contains(format))
        format_ = format;
    quality_ = qBound(0, stored.value(u"quality").toInt(quality_), 100);
    maxWidth_ = qBound(0, stored.value(u"maxWidth").toInt(), 20000);
    maxHeight_ = qBound(0, stored.value(u"maxHeight").toInt(), 20000);
    updatePreview();

    connect(this, &Backend::inputsChanged, this, &Backend::persist);
    connect(this, &Backend::formatChanged, this, &Backend::persist);
    connect(this, &Backend::qualityChanged, this, &Backend::persist);
    connect(this, &Backend::resizeChanged, this, &Backend::persist);
}

void Backend::persist()
{
    if (!sessionWritable_)
        return;
    QJsonArray entries;
    for (const auto &input : std::as_const(inputs_)) {
        entries.append(QJsonObject{{QStringLiteral("file"), QFileInfo(input.path).fileName()},
                                   {QStringLiteral("status"), input.status},
                                   {QStringLiteral("detail"), input.detail},
                                   {QStringLiteral("output"), QFileInfo(input.output).fileName()},
                                   {QStringLiteral("exported"), input.exported}});
    }
    const QJsonObject stored{{QStringLiteral("inputs"), entries}, {QStringLiteral("format"), format_},
                             {QStringLiteral("quality"), quality_}, {QStringLiteral("maxWidth"), maxWidth_},
                             {QStringLiteral("maxHeight"), maxHeight_}};
    const auto path = QDir(session_).filePath(QStringLiteral("session.json"));
    if (const auto error = nak::atomicSave(path, QJsonDocument(stored).toJson(QJsonDocument::Compact));
        !error.isEmpty())
        setError(tr("The image list could not be saved: %1").arg(error));
}

void Backend::importDocuments(const QList<QUrl> &urls)
{
    if (urls.isEmpty())
        return;
    // Output names derive from the base name, so keep base names unique.
    QSet<QString> used;
    for (const auto &input : std::as_const(inputs_))
        used.insert(QFileInfo(input.path).completeBaseName().toLower());
    setError({});
    setTransferring(true);
    import_.setFuture(QtConcurrent::run([urls, used, folder = QDir(session_).filePath(QStringLiteral("in"))]() mutable {
        Import result;
        for (const auto &url : urls) {
            const auto read = nak::readDocument(url, Converter::maxInputBytes);
            const auto picked = QFileInfo(pickedName(url));
            if (!read.error.isEmpty()) {
                result.error = Backend::tr("Could not import %1: %2").arg(picked.fileName(), read.error);
                continue;
            }
            const auto stem = picked.completeBaseName().isEmpty() ? QStringLiteral("image")
                                                                  : picked.completeBaseName();
            auto base = stem;
            for (int n = 2; used.contains(base.toLower()); ++n)
                base = QStringLiteral("%1-%2").arg(stem).arg(n);
            const auto suffix = picked.suffix().isEmpty() ? QString() : u'.' + picked.suffix();
            const auto path = QDir(folder).filePath(base + suffix);
            if (const auto error = nak::atomicSave(path, read.bytes); !error.isEmpty()) {
                result.error = Backend::tr("Could not import %1: %2").arg(picked.fileName(), error);
                continue;
            }
            used.insert(base.toLower());
            result.paths.append(path);
        }
        return result;
    }));
}

void Backend::exportOutput(int row, const QUrl &destination)
{
    if (busy_ || transferring_ || row < 0 || row >= inputs_.size() || inputs_.at(row).output.isEmpty())
        return;
    setError({});
    setTransferring(true);
    export_.setFuture(QtConcurrent::run([output = inputs_.at(row).output, destination] {
        QFile file(output);
        if (!file.open(QIODevice::ReadOnly))
            return Export{output, file.errorString()};
        const auto bytes = file.readAll();
        if (file.error() != QFileDevice::NoError)
            return Export{output, file.errorString()};
        return Export{output, nak::exportDocument(destination, bytes)};
    }));
}

QString Backend::outputName(int row) const
{
    return row < 0 || row >= inputs_.size() ? QString() : QFileInfo(inputs_.at(row).output).fileName();
}

bool Backend::hasUnexported() const
{
    return privateOutput() && std::any_of(inputs_.cbegin(), inputs_.cend(), [](const Input &input) {
        return input.status == QStringLiteral("done") && !input.exported;
    });
}

void Backend::setTransferring(bool transferring)
{
    if (transferring_ == transferring)
        return;
    transferring_ = transferring;
    emit transferringChanged();
    emit stateChanged();
}

void Backend::setBusy(bool busy)
{
    if (busy_ == busy)
        return;
    busy_ = busy;
    emit busyChanged();
    emit stateChanged();
}

void Backend::setProgress(double progress, QString text)
{
    if (progress_ == progress && progressText_ == text)
        return;
    progress_ = progress;
    progressText_ = std::move(text);
    emit progressChanged();
}

void Backend::setSummary(QString summary)
{
    if (summary_ == summary)
        return;
    summary_ = std::move(summary);
    emit summaryChanged();
}

void Backend::setError(QString error)
{
    if (error_ == error)
        return;
    error_ = std::move(error);
    emit errorChanged();
}
