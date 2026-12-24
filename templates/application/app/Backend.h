#pragma once

#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>

class Backend final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Backend is provided by the application.")
    Q_PROPERTY(bool active READ active NOTIFY activeChanged FINAL)

public:
    using QObject::QObject;

    bool active() const;
    Q_INVOKABLE void toggle();

signals:
    void activeChanged();

private:
    bool active_ = false;
};
