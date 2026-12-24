# Architecture

The design was accepted in Milestone 1. Milestone 2 implements the Counter; shared directories and interfaces below are introduced only when used.

## Boundaries

| Layer | Owns | Dependency direction |
|---|---|---|
| Application logic | Models, state transitions, document and job policies, command operations | Qt and kit core; independent of QML |
| App UI and entry point | Typed backend injection, QML views, launch mode, service selection, metadata | App logic, kit core, platform and `NativeAppKit.Controls` |
| Kit core | Identity and paths, persistence primitives, diagnostics, localization lifecycle | Public Qt APIs; no knowledge of apps or desktop integrations |
| Kit platform | Qt-first services, with narrow adapters for demonstrated OS gaps | Core and platform-selected Qt modules |
| Kit QML | Design-token consumer, shared window and controls when reused | Public kit state, Qt Quick Controls; no app-specific policy |
| Tools and templates | Standalone project generation, fixtures, and packaging inputs | Versioned kit sources and documented CLI; no application runtime dependency |

`main` selects the launch path, sets stable identity before paths/settings are consulted, owns services and backend, and creates the QML engine last so it is destroyed first. Set organization, domain, name and version; keep the reverse-DNS bundle/desktop ID separate from display name, executable slug and QML URI. Keep IDs stable across display name changes and use a test namespace for the Counter.

Counter's app-owned `counter_module` is a static backing target for `NativeAppKit.Counter`. It registers `Counter` as a named, uncreatable QML type and embeds `Main.qml` and the SVG with `qt_add_qml_module`. The app and window test link the generated `counter_moduleplugin` and let Qt's CMake integration import it. Both inject an existing `Counter` as a required root property and load the same resource-backed `Main` with `QQmlApplicationEngine::loadFromModule`. The app exits nonzero if root creation fails. The state test links the backing target directly. The build, headless window test and staged launch were verified without source QML import paths. Use `qt_add_resources` for other assets and Qt's translation tooling for catalogs when added.

## Application services

- **Persistence:** `QStandardPaths` supplies app-local data, config, cache and state; use `QSettings` for validated preferences and check `sync()` / status at persistence boundaries. Store user documents at user-selected locations. Use SQLite through Qt SQL only for an app that needs it. Introduce a revision or a migration when a persistent format evolves.
- **Documents and files:** Pass `QUrl` through the UI boundary; check local-file semantics before operating on paths. Use `QSaveFile` with direct-write fallback disabled, check the full write and commit, and only update the saved snapshot after success. This gives atomic replacement on supported filesystems, not universal crash durability or conflict locking. Keep policy for encoding, line endings, symlinks, external changes, and overwrites at the app layer. Do not silently flatten links, replace inputs, or erase edits on failure. Where a command promises no overwrite, use a demonstrably safe exclusive operation or report the limitation; an existence check alone is not that guarantee.
- **Long work:** Use async `QProcess` or Qt Concurrent with a `QFutureWatcher` at the GUI boundary. Workers receive immutable inputs and return results independently of item lifetimes. Add cooperative cancellation and bounded concurrency when needed; commit each output only when complete. Decide at the app level whether close cancels, waits, or keeps jobs alive with `QEventLoopLocker`. Use status/reporting consistent with partial success.
- **Errors and logs:** Use `QLoggingCategory` and stable operation/error codes plus context. Translate at presentation time; show actionable errors near the operation and avoid logging user content. Keep diagnostics out of machine-readable stdout. No telemetry.
- **CLI:** Classify commands before constructing `QGuiApplication`. Use `QCoreApplication` where possible, or an explicitly headless GUI path for font/scene work that needs it. Keep help/version available without a display and provide `open` for explicit GUI launch where subcommands exist. Commands reuse application logic; document their exit codes (default 0 success, 1 operation failure, 2 usage error). `--json` emits a versioned result to stdout; diagnostics go to stderr. Test with no display and a hostile inherited QPA setting. Validate console behavior on Windows separately from launching the app from Explorer.
- **Localization:** Use Qt Linguist `.ts` → embedded `.qm`, with `tr()` / `qsTr()`, placeholders, plurals and contextual translations. Keep UI language separate from regional formatting. Locale selection is explicit app override, then valid Omarchy preference where enabled, then system UI preferences, then source language. Use Qt locale fallback, install/remove translators on the GUI thread, and retranslate QML and stored presentation state. Test longer text, plural forms and RTL; no translation service required.

## Integration seam

Use the system Qt theme by default; layer app theme and Omarchy inputs as described in [Design system](DESIGN_SYSTEM.md). Enable Omarchy support when compiled on Linux and selected automatically by a valid Omarchy installation/state signal or explicitly by app configuration. Give tests explicit paths and an off switch. Watch parent directories and replaceable files with debounced re-arming; handle missing, malformed and transiently absent input. Read documented Omarchy state and preferences without changing them. Do not depend on `hyprctl` or its event socket in the initial adapter; compositor rounding is independent of app control radii.

Use `QtQuick.Dialogs.FileDialog` first. Keep selection request and accepted/cancelled/failed results at an app UI/service seam; native dialogs are verified per platform, and Qt fallback is valid. Add an Omarchy-specific portal backend only if a real test proves the standard path insufficient. For other capabilities use `QClipboard`, `QDesktopServices` and window-scoped `Shortcut` / `StandardKey`; use optional notification/tray providers only when requested by an app. Expose unavailable capabilities explicitly, preserving core app behavior.

## Repository growth

```text
CMakeLists.txt, CMakePresets.json   M2: root builds Counter; later shares kit targets
examples/counter/                 M2: minimal backend, embedded module and tests
kit/core/, kit/platform/, kit/qml/ M3: reusable targets and adapters
tests/                            M3+: shared tests and tooling validation; app tests stay with apps
tools/scaffold/, templates/application/, skills/make-native-app/  M4
packaging/, .github/workflows/    M5: staged distributions and native CI
examples/{focus,markdown,image-converter}/  M6–8: generator-produced projects
```

Independent apps build the same versioned source dependency from their own checkout; see [ADR 0002](decisions/0002-source-distribution.md). Avoid template-only copies of runtime code and example-only build paths. The Counter can serve as a kit development fixture without becoming a special production template. Do not expose a public framework for every platform capability; introduce interfaces at real app/test boundaries.
