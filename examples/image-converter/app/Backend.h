#pragma once

#include "Converter.h"

#include <QFutureWatcher>
#include <QList>
#include <QUrl>
#include <QVariantList>
#include <QtQmlIntegration/qqmlintegration.h>

#include <atomic>
#include <memory>

class Backend final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Backend is provided by the application.")
    Q_PROPERTY(QStringList formats READ formats CONSTANT FINAL)
    Q_PROPERTY(QString format READ format WRITE setFormat NOTIFY formatChanged FINAL)
    Q_PROPERTY(int quality READ quality WRITE setQuality NOTIFY qualityChanged FINAL)
    Q_PROPERTY(int maxWidth READ maxWidth WRITE setMaxWidth NOTIFY resizeChanged FINAL)
    Q_PROPERTY(int maxHeight READ maxHeight WRITE setMaxHeight NOTIFY resizeChanged FINAL)
    Q_PROPERTY(QString outputDir READ outputDir NOTIFY outputDirChanged FINAL)
    Q_PROPERTY(QString outputLabel READ outputLabel NOTIFY outputDirChanged FINAL)
    Q_PROPERTY(QVariantList inputs READ inputs NOTIFY inputsChanged FINAL)
    Q_PROPERTY(bool hasInputs READ hasInputs NOTIFY inputsChanged FINAL)
    Q_PROPERTY(QUrl previewUrl READ previewUrl NOTIFY previewChanged FINAL)
    Q_PROPERTY(QString previewInfo READ previewInfo NOTIFY previewChanged FINAL)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged FINAL)
    Q_PROPERTY(bool canConvert READ canConvert NOTIFY stateChanged FINAL)
    Q_PROPERTY(QString actionText READ actionText NOTIFY stateChanged FINAL)
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged FINAL)
    Q_PROPERTY(QString progressText READ progressText NOTIFY progressChanged FINAL)
    Q_PROPERTY(QString summary READ summary NOTIFY summaryChanged FINAL)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged FINAL)
    Q_PROPERTY(bool privateOutput READ privateOutput CONSTANT FINAL)
    Q_PROPERTY(bool transferring READ transferring NOTIFY transferringChanged FINAL)
    Q_PROPERTY(bool hasUnexported READ hasUnexported NOTIFY inputsChanged FINAL)

public:
    explicit Backend(QObject *parent = nullptr);
    ~Backend() override;

    QStringList formats() const;
    QString format() const { return format_; }
    int quality() const { return quality_; }
    int maxWidth() const { return maxWidth_; }
    int maxHeight() const { return maxHeight_; }
    QString outputDir() const { return outputDir_; }
    QString outputLabel() const;
    QVariantList inputs() const;
    bool hasInputs() const { return !inputs_.isEmpty(); }
    QUrl previewUrl() const { return previewUrl_; }
    QString previewInfo() const { return previewInfo_; }
    bool busy() const { return busy_; }
    bool canConvert() const;
    QString actionText() const;
    double progress() const { return progress_; }
    QString progressText() const { return progressText_; }
    QString summary() const { return summary_; }
    QString error() const { return error_; }
    bool privateOutput() const { return !session_.isEmpty(); }
    bool transferring() const { return transferring_; }
    bool hasUnexported() const;

    // Mobile: picked images are copied into `directory`, converted there and
    // exported one at a time. Restores what an earlier process left there.
    // Call before the UI is loaded.
    void useSession(const QString &directory);
    Q_INVOKABLE void exportOutput(int row, const QUrl &destination);
    Q_INVOKABLE QString outputName(int row) const;

    void setFormat(const QString &format);
    void setQuality(int quality);
    void setMaxWidth(int width);
    void setMaxHeight(int height);

    Q_INVOKABLE void addUrls(const QList<QUrl> &urls);
    Q_INVOKABLE void setOutputDirectory(const QUrl &url = {});
    Q_INVOKABLE void clearOutputDirectory();
    Q_INVOKABLE void clearInputs();
    Q_INVOKABLE void start();
    Q_INVOKABLE void cancel();

signals:
    void formatChanged();
    void qualityChanged();
    void resizeChanged();
    void outputDirChanged();
    void inputsChanged();
    void previewChanged();
    void busyChanged();
    void stateChanged();
    void progressChanged();
    void summaryChanged();
    void errorChanged();
    void transferringChanged();

private:
    struct Input {
        QString path;
        QString status; // pending, converting, done, failed, skipped
        QString detail;
        QString output;
        bool exported = false;
    };

    void applyResult(Input &input, const ItemResult &item);
    void resetStatuses();
    void clearResults();
    void updatePreview();
    void setBusy(bool busy);
    void setProgress(double progress, QString text);
    void setSummary(QString summary);
    void setError(QString error);
    bool hasPending() const;
    bool hasResults() const;
    void importDocuments(const QList<QUrl> &urls);
    void setTransferring(bool transferring);
    void persist();

    struct Import { QStringList paths; QString error; };
    struct Export { QString output; QString error; };

    QList<Input> inputs_;
    QString session_;
    bool sessionWritable_ = false;
    bool transferring_ = false;
    QFutureWatcher<Import> import_;
    QFutureWatcher<Export> export_;
    QString format_;
    int quality_ = 90;
    int maxWidth_ = 0;
    int maxHeight_ = 0;
    QString outputDir_;
    QUrl previewUrl_;
    QString previewInfo_;
    QFutureWatcher<BatchResult> job_;
    QList<int> jobIndices_;
    std::shared_ptr<std::atomic_bool> cancel_;
    int jobTotal_ = 0;
    bool busy_ = false;
    double progress_ = 0;
    QString progressText_;
    QString summary_;
    QString error_;
};
