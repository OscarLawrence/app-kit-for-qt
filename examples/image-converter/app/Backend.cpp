#include "Backend.h"

#include <QDir>
#include <QFileInfo>
#include <QJsonValue>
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
    return !busy_ && hasPending();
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
    if (busy_)
        return;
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
    if (busy_)
        return;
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
    if (busy_ || inputs_.isEmpty())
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
