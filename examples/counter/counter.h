#pragma once

#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>

class Counter final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Counter is provided by the application.")
    Q_PROPERTY(int count READ count NOTIFY countChanged FINAL)

public:
    using QObject::QObject;
    explicit Counter(int initialCount);

    int count() const;
    Q_INVOKABLE void increment();

signals:
    void countChanged();

private:
    int count_ = 0;
};
