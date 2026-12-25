# Architecture

The design was accepted in Milestone 1. Milestone 2 implemented Counter,
Milestone 3 extracted its shared toolkit, and Milestone 4 made the toolkit
available to standalone projects through the generator.

App Kit for Qt extends this desktop foundation toward Android and iOS using the
same C++ state, typed QML boundary and design system. Application logic
should be usable without relying on desktop windows, CLI entry points or a
specific OS service. Keep platform-specific startup, packaging and capability
selection at the edges. Local-first applications can opt into networking
through Qt APIs as their requirements warrant. See the [scope decision](decisions/0005-app-kit-scope-and-naming.md), [ADR 0016](decisions/0016-stay-with-qt.md)
and [mobile assessment](MOBILE_COMPATIBILITY.md).

## Boundaries

| Layer | Owns | Dependency direction |
|---|---|---|
| Application logic | Models, state transitions, document and job policies, command operations | Qt and kit core; independent of QML |
| App UI and entry point | Typed backend injection, QML views, launch mode, service selection, metadata | App logic, kit core, platform and `NativeAppKit.Controls` |
| Kit core | Identity and paths, persistence primitives, diagnostics | Public Qt APIs; no knowledge of apps or desktop integrations |
| Kit platform | Qt-first services, with narrow adapters for demonstrated OS gaps | Core and platform-selected Qt modules |
| Kit QML | Design tokens, UI language, shared window and controls when reused | Public kit state, Qt Quick Controls; no app-specific policy |
| Tools and templates | Standalone project generation, fixtures, and packaging inputs | Versioned kit sources and documented CLI; no application runtime dependency |

`main` selects the launch path, sets stable identity before paths/settings are consulted, owns services and backend, and creates the QML engine last so it is destroyed first. Set organization, domain, name and version; keep the reverse-DNS bundle/desktop ID separate from display name, executable slug and QML URI. Keep IDs stable across display name changes and use a test namespace for the Counter.

Counter's app-owned `counter_module` embeds `Main.qml` and the SVG in `NativeAppKit.Counter`. `nak_controls` embeds the shared `NativeAppKit.Controls` module, which contains `ThemedWindow` and the types it consumes. The app and window test link the generated static plugins and inject `Counter`, `Theme` and `UiLanguage` as required properties before `QQmlApplicationEngine::loadFromModule`. The state test links the Counter backing target directly. `nak_core` supplies identity, paths, logging, preferences and atomic save; `nak_platform` exposes Qt system appearance and the optional Linux adapter. `nak_capture` uses public Qt Quick and the core atomic-save helper, and serves the app's capture CLI and the window tests.

Android Counter uses those same backing targets and QML modules with
`examples/counter/mobile_main.cpp`, shared with iOS. The entry point owns
checked private settings for the tally and uses Qt's activity and packaging
tooling. See [ADR 0011](decisions/0011-android-counter-build.md).

Mobile entry points share `nak::MobileAppearance` and
`nak::onLeavingForeground`. `nak_core` also reads and writes user-picked
documents, `nak_platform` supplies the system text size and bar appearance,
and the optional `nak_notifications` library posts local reminders.
`examples/mobile-probe/` exercises these with injected fakes. See
[ADR 0014](decisions/0014-mobile-platform-services.md).

`examples/focus/` is a standalone project generated in Milestone 6 from the pinned `0.1.0-git.7530b84` kit snapshot and its own kit packaging. Its app-owned `FocusTimer`, `FocusStore`, `FocusClock` and `FocusNotifier` keep duration validation, deadline reconciliation, transition policy, persistence and notification requests in C++ independent of the window. `main` injects the system clock and desktop notifier; tests inject fakes. See [ADR 0007](decisions/0007-focus-timer-clock-and-notifications.md).

`examples/markdown/` is a standalone project using the same snapshot and
packaging. Its `Document` owns the UTF-8/saved-byte contract; the desktop file
policy owns checked atomic writes and conflict detection. The editor
controller uses Qt Concurrent for file operations and consumes local paths
from an injected Qt Quick picker boundary. The display-free `check` command
uses the same byte validation under `QCoreApplication`. See
[ADR 0008](decisions/0008-markdown-document-and-desktop-writes.md).

`examples/image-converter/` uses the same snapshot and packaging. Its
`Converter` core owns deployed-plugin format reporting, option validation,
bounded resize/convert, sequential cancellable batches and atomic
non-overwriting outputs. `Backend` runs that core through Qt Concurrent for
the preview UI and progress/cancel/retry state; display-free `formats` and
`convert --json` commands reuse the same core under `QCoreApplication`. See
[ADR 0009](decisions/0009-image-converter-batch-conversion.md).

## Application services

- **Persistence:** `QStandardPaths` supplies app-local data, config, cache and state; use `QSettings` for validated preferences and check `sync()` / status at persistence boundaries. Store user documents at user-selected locations. Use SQLite through Qt SQL only for an app that needs it. Introduce a revision or a migration when a persistent format evolves.
- **Documents and files:** Pass `QUrl` through the UI boundary; check local-file semantics before operating on paths. Use `QSaveFile` with direct-write fallback disabled, check the full write and commit, and only update the saved snapshot after success. This gives atomic replacement on supported filesystems, not universal crash durability or conflict locking. Keep policy for encoding, line endings, symlinks, external changes, and overwrites at the app layer. Do not silently flatten links, replace inputs, or erase edits on failure. Where a command promises no overwrite, use a demonstrably safe exclusive operation or report the limitation; an existence check alone is not that guarantee.
- **Long work:** Prefer in-process Qt APIs, using Qt Concurrent with a `QFutureWatcher` at the GUI boundary when helpful. Keep external commands behind optional platform-specific entry points using async `QProcess` where supported. Workers receive immutable inputs and return results independently of item lifetimes. Add cooperative cancellation and bounded concurrency when needed; commit each output only when complete. Decide at the app level whether closing a desktop window cancels, waits, or keeps jobs alive with `QEventLoopLocker`. This does not guarantee mobile background execution. Use status/reporting consistent with partial success.
- **Errors and logs:** Use `QLoggingCategory` and stable operation/error codes plus context. Translate at presentation time; show actionable errors near the operation and avoid logging user content. Keep diagnostics out of machine-readable stdout. No telemetry.
- **Desktop CLI:** Classify commands before constructing `QGuiApplication`. Use `QCoreApplication` where possible, or an explicitly headless GUI path for font/scene work that needs it. Keep help/version available without a display and provide `open` for explicit GUI launch where subcommands exist. Commands reuse application logic; document their exit codes (default 0 success, 1 operation failure, 2 usage error). `--json` emits a versioned result to stdout; diagnostics go to stderr. Test with no display and a hostile inherited QPA setting. Validate console behavior on Windows separately from launching the app from Explorer.
- **Localization:** Use Qt Linguist `.ts` → embedded `.qm`, with `tr()` / `qsTr()`, placeholders, plurals and contextual translations. Keep UI language separate from regional formatting. Locale selection is explicit app override, then valid Omarchy preference where enabled, then system UI preferences, then source language. Use Qt locale fallback, install/remove translators on the GUI thread, and retranslate QML and stored presentation state. Test longer text, plural forms and RTL; no translation service required.

## Integration seam

Start with Qt's system appearance and layer app theme and Omarchy inputs as described in [Design system](DESIGN_SYSTEM.md). `SystemAppearance` relays Qt style-hint and application palette changes; Counter and Focus feed the resulting scheme and optional desktop input into the theme resolver. On Linux, `OmarchyDesktop` accepts explicit file paths and a runtime off switch; the adapter can also be excluded with `-DNAK_WITH_OMARCHY=OFF`. It reads small state and preference files and re-arms file and directory watches after debounced changes. Missing and malformed input use generic defaults. The adapter needs only Qt APIs; compositor rounding is independent of app control radii.

Use `QtQuick.Dialogs.FileDialog` first. Keep selection request and accepted/cancelled/failed results at an app UI/service seam; native dialogs are verified per platform, and Qt fallback is valid. Add an Omarchy-specific portal backend only if a real test proves the standard path insufficient. For other capabilities use `QClipboard`, `QDesktopServices` and window-scoped `Shortcut` / `StandardKey`; use optional notification/tray providers only when requested by an app. Focus supplies its own app-owned Linux freedesktop notification adapter through an injected seam; the kit contains no notification service. Expose unavailable capabilities explicitly, preserving core app behavior.

## Repository growth

```text
CMakeLists.txt, CMakePresets.json   M2: root builds Counter; later shares kit targets
examples/counter/                 M2: minimal backend, embedded module and tests
kit/core/, kit/platform/, kit/qml/ M3: reusable targets and adapters
tests/                            M3+: shared tests and tooling validation; app tests stay with apps
tools/scaffold/, templates/application/, skills/make-qt-app/  M4
templates/application/packaging/, .github/workflows/  M5: staged distributions and native CI
examples/focus/                    M6: generated Focus reference app and kit packaging
examples/{markdown,image-converter}/  M7–8: generator-produced projects
```

Independent apps build the same versioned source dependency from their own checkout; see [ADR 0002](decisions/0002-source-distribution.md). The starter owns its backend, QML, metadata and entry point. Its CMake builds the vendored `kit/` subdirectory and uses the same toolkit targets as Counter. Neither the App Kit CLI nor Git is needed to build a generated app. Avoid template-only copies of runtime code and example-only build paths. Counter serves as a kit development fixture. Do not expose a public framework for every platform capability; introduce interfaces at real app/test boundaries.
