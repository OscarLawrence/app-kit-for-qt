# ADR 0001: Portable Qt Quick foundation

**Status:** Accepted in Milestone 1. Milestone 2 verified the static QML module and its generated plugin in the app and UI test, Basic rendering with software and native OpenGL, and the Make workflow on Omarchy with Qt 6.12.1. See [verification](../DEVELOPMENT.md#milestone-2-verification). Minimum toolchains, Ninja and other platforms still need verification.

The Python decision describes the original generator. See
[ADR 0006](0006-standalone-go-cli.md) for its planned replacement.

**Decision:** Use C++20, Qt 6.8+, CMake 3.25+, and Python 3.11+ for the generator. Initial CI compiler families are GCC 12+, Clang 16+ / Apple Clang 16+, and MSVC from VS 2022 (17.10+ as the initial baseline). Treat these as policy floors to test, not verified compatibility. Use a fixed Qt patch/SDK per CI job, with a Qt 6.8.x floor job and a current Omarchy system Qt run. Use Ninja by default; support Unix Makefiles on this host. Match the Windows Qt kit to its MSVC ABI and macOS Qt kits to the intended architecture.

**Why:** C++20 offers language improvements with broadly available toolchains; C++23 is unnecessary. Qt 6.8 provides stable public APIs for system color scheme, QML modules and CMake deployment, and is a long-lived Qt line. Availability and patch updates vary by Qt distribution and license. CMake 3.25 supports shared presets and portable Qt integration without requiring the local rolling-release toolchain. Python 3.11 supplies the needed standard-library tooling without a runtime Python requirement for generated apps.

**Alternatives:** The Omarchy template uses C++17, globs, context properties, raw `.qrc`, mandatory Qt D-Bus and bash/Arch scripts. Retain the C++ backend, native `QGuiApplication`, real-window tests and embedded assets, but use explicit targets, QML modules, type registration and CMake/CTest entry points. Folio already demonstrates module compilation; its private Wayland code and much larger dependency graph are not a baseline. Qt Widgets is useful for some apps but is outside the initial UI convention. A browser frontend conflicts with the native runtime requirement.

**Tradeoff:** Typed modules take more build setup. Prove static QML linking, resource registration and `qmllint` on both the app and UI test early. Initially use Qt Quick Controls Basic with a tested palette for a common visual baseline rather than inheriting Material rendering behavior or maintaining a control framework.
