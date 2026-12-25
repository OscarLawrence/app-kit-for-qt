#include "Backend.h"
#include "Preview.h"

#include <QtConcurrentRun>

#include <algorithm>
#include <utility>

Backend::Backend(Picker &picker, DocumentFiles files) : picker_(picker), files_(std::move(files))
{
    connect(&picker_, &Picker::selected, this, [this](const QString &path) {
        if (pickingSave_)
            writePath(path, false);
        else
            openPath(path);
    });
    connect(&picker_, &Picker::cancelled, this, &Backend::cancelDismissal);
    connect(&picker_, &Picker::failed, this, [this](const QString &error) {
        cancelDismissal();
        setError(error);
    });
    connect(&job_, &QFutureWatcher<Result>::finished, this, [this] {
        auto result = job_.result();
        setError(std::move(result.error));
        if (!result.document) {
            cancelDismissal();
            setBusy(false);
            return;
        }

        if (writing_) {
            saved_ = std::move(*result.document);
            if (path_ != result.path) {
                path_ = std::move(result.path);
                name_ = files_.name(path_);
                emit pathChanged();
            }
            updateDirty();
        } else {
            replaceDocument(std::move(*result.document), result.path);
        }
        setBusy(false);
        if (writing_ && pending_ != Action::None && dirty_)
            emit confirmDismissal();
        else if (writing_)
            continueDismissal();
    });
}

QString Backend::name() const
{
    return name_.isEmpty() ? tr("Untitled.md") : name_;
}

void Backend::attach(QQuickTextDocument *editor)
{
    editor_ = editor->textDocument();
    connect(editor_, &QTextDocument::contentsChanged, this, [this] {
        updateDirty();
        emit contentsEdited();
    });
}

QString Backend::editorText() const
{
    // Unlike TextEdit.text and toPlainText(), raw text retains NBSP and U+2028.
    return editor_ ? editor_->toRawText().replace(QChar::ParagraphSeparator, u'\n') : QString();
}

void Backend::replaceDocument(Document document, const QString &path)
{
    saved_ = std::move(document);
    path_ = path;
    name_ = path_.isEmpty() ? QString() : files_.name(path_);
    if (editor_) {
        // Reset the edit buffer and its undo history on document replacement.
        editor_->setPlainText(saved_.savedText());
        editor_->clearUndoRedoStacks();
    }
    emit pathChanged();
    updateDirty();
    emit documentReplaced();
}

void Backend::requestNew() { request(Action::New); }
void Backend::requestOpen() { request(Action::Open); }
void Backend::requestClose() { request(Action::Close); }

void Backend::request(Action action)
{
    if (busy_ || picker_.active() || pending_ != Action::None)
        return;
    pending_ = action;
    if (dirty_)
        emit confirmDismissal();
    else
        continueDismissal();
}

void Backend::continueDismissal()
{
    const auto action = std::exchange(pending_, Action::None);
    switch (action) {
    case Action::None:
        break;
    case Action::New:
        setError({});
        replaceDocument({}, {});
        break;
    case Action::Open:
        pickingSave_ = false;
        picker_.request(false);
        break;
    case Action::Close:
        emit closeApproved();
        break;
    }
}

void Backend::cancelDismissal() { pending_ = Action::None; }
void Backend::discardAndContinue() { continueDismissal(); }
void Backend::saveAndContinue() { save(); }

void Backend::openPath(const QString &path)
{
    if (busy_)
        return;
    writing_ = false;
    setError({});
    setBusy(true);
    job_.setFuture(QtConcurrent::run([path, read = files_.read] {
        Result result{path, std::nullopt, {}};
        if (auto bytes = read(path, result.error))
            result.document = Document::decode(std::move(*bytes), result.error);
        return result;
    }));
}

void Backend::save()
{
    if (busy_ || picker_.active())
        return;
    if (path_.isEmpty() || files_.exportOnly)
        saveAs();
    else
        writePath(path_, true);
}

void Backend::saveAs()
{
    if (busy_ || picker_.active())
        return;
    pickingSave_ = true;
    picker_.request(true);
}

void Backend::writePath(const QString &path, bool replacing)
{
    writing_ = true;
    setError({});
    setBusy(true);
    const auto text = editorText();
    job_.setFuture(QtConcurrent::run([path, replacing, text, saved = saved_, write = files_.write] {
        Result result{path, std::nullopt, {}};
        auto bytes = saved.encode(text, result.error);
        if (!bytes)
            return result;
        auto snapshot = Document::decode(*bytes, result.error);
        if (!snapshot)
            return result;
        const auto expected = replacing ? std::optional(saved.savedBytes()) : std::nullopt;
        result.error = write(path, *bytes, expected);
        if (result.error.isEmpty())
            result.document = std::move(snapshot);
        return result;
    }));
}

Backend::Draft Backend::draft() const
{
    return {editorText(), saved_.savedBytes(), path_, name_};
}

bool Backend::restoreDraft(const Draft &draft)
{
    QString error;
    auto saved = Document::decode(draft.savedBytes, error);
    if (!saved || !editor_)
        return false;
    saved_ = std::move(*saved);
    path_ = draft.location;
    name_ = draft.name;
    editor_->setPlainText(draft.text);
    editor_->clearUndoRedoStacks();
    emit pathChanged();
    updateDirty();
    emit documentReplaced();
    return true;
}

int Backend::find(const QString &query, int start, bool backwards) const
{
    if (query.isEmpty())
        return -1;
    const auto text = editorText();
    const auto position = std::clamp<qsizetype>(start, 0, text.size());
    if (backwards) {
        const auto match = position > 0 ? text.lastIndexOf(query, position - 1, Qt::CaseInsensitive) : -1;
        return int(match >= 0 ? match : text.lastIndexOf(query, -1, Qt::CaseInsensitive));
    }
    const auto match = text.indexOf(query, position, Qt::CaseInsensitive);
    return int(match >= 0 ? match : text.indexOf(query, 0, Qt::CaseInsensitive));
}

QString Backend::preview() const
{
    const auto text = editorText();
    if (text.size() > Document::maxBytes)
        return tr("This draft is too large to preview.");
    return renderMarkdown(text);
}

void Backend::setError(QString error)
{
    if (error_ == error)
        return;
    error_ = std::move(error);
    emit errorChanged();
}

void Backend::setBusy(bool busy)
{
    busy_ = busy;
    emit busyChanged();
}

void Backend::updateDirty()
{
    const bool dirty = editorText() != saved_.savedText();
    if (dirty_ == dirty)
        return;
    dirty_ = dirty;
    emit dirtyChanged();
}
