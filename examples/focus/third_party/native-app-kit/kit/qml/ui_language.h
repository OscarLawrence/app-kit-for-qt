#pragma once

#include <QLocale>
#include <QObject>
#include <QTranslator>
#include <QtQml/qqmlregistration.h>

#include <memory>

namespace nak {

class UiLanguage final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("UiLanguage is owned by the application")
    Q_PROPERTY(QString tag READ tag NOTIFY changed FINAL)
    Q_PROPERTY(bool rightToLeft READ rightToLeft NOTIFY changed FINAL)

public:
    UiLanguage(QString catalog, QString directory, QObject *parent = nullptr);
    ~UiLanguage() override;

    void update(const QString &appOverride, const QString &desktopLanguage,
                const QStringList &systemLanguages = QLocale::system().uiLanguages());

    [[nodiscard]] QString tag() const { return m_tag; }
    [[nodiscard]] bool rightToLeft() const;

signals:
    void changed();

private:
    QString m_catalog;
    QString m_directory;
    QString m_tag = QStringLiteral("en");
    QStringList m_candidates;
    std::unique_ptr<QTranslator> m_translator;
};

} // namespace nak
