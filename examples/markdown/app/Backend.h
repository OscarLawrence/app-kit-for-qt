#pragma once

#include "MarkdownDocument.h"
#include "DocumentFiles.h"
#include "Picker.h"

#include <QFutureWatcher>
#include <QPointer>
#include <QQuickTextDocument>

class Backend final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Backend is provided by the application.")
    Q_PROPERTY(QString name READ name NOTIFY pathChanged FINAL)
    Q_PROPERTY(QString path READ path NOTIFY pathChanged FINAL)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged FINAL)
    Q_PROPERTY(bool dirty READ dirty NOTIFY dirtyChanged FINAL)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged FINAL)
    Q_PROPERTY(bool opening READ opening NOTIFY busyChanged FINAL)

public:
    struct Draft { QString text; QByteArray savedBytes; QString location; QString name; };

    explicit Backend(Picker &picker, DocumentFiles files = desktopFiles());

    Draft draft() const;
    [[nodiscard]] bool restoreDraft(const Draft &draft);
    void reportError(const QString &error) { setError(error); }

    QString path() const { return path_; }
    QString name() const;
    QString error() const { return error_; }
    bool dirty() const { return dirty_; }
    bool busy() const { return busy_; }
    bool opening() const { return busy_ && !writing_; }

    void openPath(const QString &path);
    Q_INVOKABLE void attach(QQuickTextDocument *editor);
    Q_INVOKABLE void requestNew();
    Q_INVOKABLE void requestOpen();
    Q_INVOKABLE void requestClose();
    Q_INVOKABLE void save();
    Q_INVOKABLE void saveAs();
    Q_INVOKABLE void cancelDismissal();
    Q_INVOKABLE void discardAndContinue();
    Q_INVOKABLE void saveAndContinue();
    Q_INVOKABLE int find(const QString &query, int start, bool backwards) const;
    Q_INVOKABLE QString preview() const;

signals:
    void pathChanged();
    void errorChanged();
    void dirtyChanged();
    void busyChanged();
    void contentsEdited();
    void documentReplaced();
    void confirmDismissal();
    void closeApproved();

private:
    enum class Action { None, New, Open, Close };
    struct Result { QString path; std::optional<Document> document; QString error; };

    void request(Action action);
    void continueDismissal();
    void writePath(const QString &path, bool replacing);
    void setError(QString error);
    void setBusy(bool busy);
    void updateDirty();
    void replaceDocument(Document document, const QString &path);
    QString editorText() const;

    Picker &picker_;
    DocumentFiles files_;
    QString name_;
    QPointer<QTextDocument> editor_;
    Document saved_;
    QString path_;
    QString error_;
    QFutureWatcher<Result> job_;
    Action pending_ = Action::None;
    bool pickingSave_ = false;
    bool writing_ = false;
    bool dirty_ = false;
    bool busy_ = false;
};
