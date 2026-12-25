#pragma once

namespace nak {

// The user's system text size relative to the default, which Qt does not apply
// to explicit font sizes. 1.0 where there is no such setting.
[[nodiscard]] double systemTextScale();

// Asks Android for dark icons on a light app background, or light icons on a
// dark one. Needs API 30; does nothing elsewhere (iOS follows Qt's window flags).
void setSystemBarsForBackground(bool lightBackground);

} // namespace nak
