#include "ui_language.h"

#include "preferences.h"

#include <QCoreApplication>

namespace nak {

UiLanguage::UiLanguage(QString catalog, QString directory, QObject *parent)
    : QObject(parent), m_catalog(std::move(catalog)), m_directory(std::move(directory))
{}

UiLanguage::~UiLanguage()
{
    if (m_translator)
        QCoreApplication::removeTranslator(m_translator.get());
}

bool UiLanguage::rightToLeft() const
{
    return QLocale(m_tag).textDirection() == Qt::RightToLeft;
}

void UiLanguage::update(const QString &appOverride, const QString &desktopLanguage,
                        const QStringList &systemLanguages)
{
    QString preferred = languageTag(appOverride);
    if (preferred.isEmpty())
        preferred = languageTag(desktopLanguage);

    QStringList candidates;
    if (!preferred.isEmpty()) {
        candidates.append(preferred);
    } else {
        for (const auto &system : systemLanguages) {
            const auto tag = languageTag(system);
            if (!tag.isEmpty() && !candidates.contains(tag))
                candidates.append(tag);
        }
    }
    if (candidates == m_candidates)
        return;
    m_candidates = candidates;

    // Keep source strings when a preferred catalog is unavailable. System
    // languages, unlike explicit preferences, are an ordered negotiation list.
    QString selected = candidates.value(0, QStringLiteral("en"));
    std::unique_ptr<QTranslator> next;
    for (const auto &candidate : candidates) {
        const QLocale locale(candidate);
        if (locale.language() == QLocale::English) {
            selected = candidate;
            break;
        }
        auto translator = std::make_unique<QTranslator>();
        if (!m_catalog.isEmpty() && translator->load(locale, m_catalog, "_", m_directory)
            && !translator->isEmpty()) {
            selected = candidate;
            next = std::move(translator);
            break;
        }
    }

    const bool changedState = selected != m_tag || m_translator || next;
    if (m_translator)
        QCoreApplication::removeTranslator(m_translator.get());
    m_tag = selected;
    m_translator = std::move(next);
    if (m_translator)
        QCoreApplication::installTranslator(m_translator.get());
    if (changedState)
        emit changed();
}

} // namespace nak
