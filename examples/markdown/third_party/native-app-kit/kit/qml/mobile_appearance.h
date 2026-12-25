#pragma once

#include "desktop.h"
#include "theme.h"
#include "ui_language.h"

namespace nak {

// Theme and language for a mobile entry point: private preferences plus the
// live system appearance. There is no desktop integration on mobile.
class MobileAppearance final
{
public:
    explicit MobileAppearance(const QString &catalog);

    Theme theme;
    UiLanguage language;

private:
    void refresh();

    Preferences preferences_;
    SystemAppearance system_;
};

} // namespace nak
