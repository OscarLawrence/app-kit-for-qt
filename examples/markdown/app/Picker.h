#pragma once

#include <QObject>
#include <QUrl>
#include <QtQmlIntegration/qqmlintegration.h>

class Picker final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Picker is provided by the application.")
    Q_PROPERTY(bool useDialogs READ useDialogs CONSTANT FINAL)
    Q_PROPERTY(bool active READ active NOTIFY activeChanged FINAL)

public:
    // documentUrls: select picked document URLs (mobile) instead of local paths.
    explicit Picker(bool useDialogs = true, bool documentUrls = false)
        : useDialogs_(useDialogs), documentUrls_(documentUrls) {}

    bool useDialogs() const { return useDialogs_; }
    bool active() const { return active_; }
    void request(bool saving);
    Q_INVOKABLE void resolve(const QUrl &url = {});
    Q_INVOKABLE void unavailable();

signals:
    void activeChanged();
    void requested(bool saving);
    void selected(const QString &path);
    void cancelled();
    void failed(const QString &error);

private:
    bool useDialogs_;
    bool documentUrls_;
    bool active_ = false;
};
