#include "Picker.h"

#include <QDir>

void Picker::request(bool saving)
{
    if (active_)
        return;
    active_ = true;
    emit activeChanged();
    emit requested(saving);
}

void Picker::resolve(const QUrl &url)
{
    if (!active_)
        return;
    active_ = false;
    emit activeChanged();
    const auto path = url.toLocalFile();
    if (url.isEmpty())
        emit cancelled();
    else if (documentUrls_ && (url.isLocalFile() || url.scheme() == QLatin1String("content")))
        emit selected(url.toString(QUrl::FullyEncoded));
    else if (!url.isLocalFile() || !url.host().isEmpty() || !QDir::isAbsolutePath(path))
        emit failed(tr("Choose a local file."));
    else
        emit selected(path);
}

void Picker::unavailable()
{
    if (!active_)
        return;
    active_ = false;
    emit activeChanged();
    emit failed(tr("Could not show the file dialog."));
}
