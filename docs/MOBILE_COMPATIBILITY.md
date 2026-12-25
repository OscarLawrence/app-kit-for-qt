# Mobile compatibility assessment

Milestone 5.1 reviewed the existing source and desktop generator. The
recommendations below are candidates for Android and iOS. See the
[Milestone 10 Android Counter workflow](ANDROID.md) for the current
implementation and verification. Start each platform milestone with a small
native build of the existing Counter backend and Qt Quick UI.

## What can carry over

| Existing code | Expected reuse and boundary to verify |
|---|---|
| `nak_core`: `AppIdentity`, `AppPaths`, logging, `PreferenceStore` and `atomicSave` | Reuse identity, preference validation, `QLoggingCategory`, checked INI settings and atomic saves in private app storage. Ensure writable locations exist, keep cache disposable, and handle missing or full storage. `setDesktopFileName()` does not set Android or iOS package identity; set those in packaging metadata. `atomicSave(QString, ...)` is for writable filesystem paths, not a document-provider contract. |
| `nak_controls`: `Theme`, `UiLanguage` and `ThemedWindow` | Reuse color resolution, type tokens, locale selection, Qt Linguist and RTL, and the Basic palette. Confirm OS appearance changes and language/scale behavior on device. Keep `ThemedWindow` where it fits; adapt the host layout/navigation at the view boundary while retaining the typed state and shared tokens. |
| `nak_platform`: `SystemAppearance` and `OmarchyDesktop` | Try `QStyleHints::colorScheme` and the existing palette fallback on device. Keep Omarchy Linux-only; the current exact `CMAKE_SYSTEM_NAME STREQUAL "Linux"` guard excludes Android and iOS. The mobile app must start without Omarchy, XDG or any desktop service. |
| `nak_capture`, entry points and tests | Keep desktop `--capture` and CLI as development surfaces. The capture helper assumes control over the Qt backend, a renderable window and an output path. Test shared logic with Qt Test/CTest on the host; use installed-target tests and device screenshots for real mobile behavior. Avoid assuming that a cross-built test binary can run through host CTest. |

Qt Core, Gui, Qml, Quick, Quick Controls, Layouts and SVG are candidates for
the common runtime. Start with current imports and verify QML modules and
plugins in the packaged app. Use Qt Concurrent for bounded background work
within the running process, Qt Network or Qt SQL only when an app needs them,
and Qt Quick Dialogs for initial picker probes. Keep Qt Test in test builds.
Verify module availability, toolchain compatibility and license terms against
the selected Qt release and target.

## UI and lifecycle risks

- **Suspend, resume and process death:** Desktop window close and timer ticks
  do not model mobile lifecycle. Observe `QGuiApplication::applicationStateChanged`
  at the entry point; commit essential state at meaningful transitions so
  termination need not send a final signal. Reconcile from persisted state
  on cold launch and resume. Focus can compute remaining time from its
  persisted deadline, with a defined clock-change policy. Test with a fake
  clock, then on a suspended and restarted device. For conversion work,
  complete or discard each partial output safely; assume execution can stop.
  `QEventLoopLocker` does not provide an OS background entitlement.
- **Touch and adaptive navigation:** Counter and the starter assume desktop
  starting and minimum window sizes. Let the OS size the mobile window.
  Use available content width, implicit heights, wrapping and scrolling.
  Offer visible actions wherever desktop relies on shortcuts, menus, hover
  or drop. Keep stock Controls where possible and test tap, scroll and
  gesture conflicts with larger hit areas. For multi-page workflows, try
  a single stack on compact layouts and a wider split view when content fits;
  preserve navigation state across resize/orientation and integrate platform
  Back without losing unsaved work. Retain accessible labels and hardware
  keyboard focus where relevant.
- **Safe areas and scaling:** Check cutouts, status/navigation bars, gesture
  insets, rotation and split-screen. `SafeArea` and automatic
  `ApplicationWindow` content padding arrive in Qt 6.9; avoid double padding
  and check headers/footers separately. Choose a suitable mobile SDK or a
  narrowly scoped inset adapter if needed; keep the desktop Qt 6.8 floor
  unless a separate decision changes it. Use logical geometry, observe
  actual OS text scaling and test the app text-size override without clipping.
- **On-screen keyboard:** Use standard text controls and the platform input
  method. Keep the focused editor and its actions visible when the IME
  resizes or occludes the viewport; use scrolling and Qt input-method
  visibility/geometry when needed. Test landscape, composition, selection,
  dismissal and hardware-keyboard coexistence on device. A desktop offscreen
  capture cannot verify these.
- **Entry points and process launching:** The starter parses command-line
  arguments and sets a desktop icon; desktop workflows also use host paths
  and may call external executables. Keep run modes in desktop launchers,
  inject the same backend into the mobile app, and use in-process operations
  for essential features. iOS does not support `QProcess`; Android apps
  cannot assume a shell, `PATH` or desktop helpers. Try `QDesktopServices`
  for supported URL handoffs and add intent/share integration only for
  a verified workflow.

## App-owned and user-owned data

- **Sandbox storage:** Resolve private config, durable data and cache via
  `QStandardPaths`; do not assume `$HOME`, XDG paths, current directory or
  access to another app's files. Verify directory creation, backup and
  recovery behavior. Use `QSettings`/`QSaveFile` in the sandbox; avoid placing
  drafts or command results only in evictable cache.
- **File selection and document access:** Keep `QUrl` through the UI boundary.
  Probe `QtQuick.Dialogs.FileDialog` for open/save, cancel and provider URLs.
  Android Storage Access Framework documents may return `content://` URIs
  and grants with limited lifetime; persist grants only where the provider
  and request allow it. iOS document-provider URLs may require
  security-scoped access and coordination during reads or writes. Verify
  location, grant lifetime, reopen and failure behavior before making a
  narrow adapter. Preserve edit/convert operations over bytes or streams;
  use a private draft and an explicit provider export where in-place editing
  or atomic replacement is unavailable. Test cancellation, grant revocation,
  failure, duplicates, and UTF-8 filenames without falling back to unsafe
  overwrite. Prefer the system document or photo picker over broad storage
  permissions where possible.
- **Permissions:** Use `QPermission` and Qt's check/request APIs where the
  selected Qt release exposes the permission. Supply corresponding Android
  manifest declarations or iOS usage strings/entitlements and use native
  APIs for capabilities Qt does not cover. Request in context, handle denial
  and later revocation, and keep unrelated functionality usable.
- **Notifications:** Keep Focus timer state independent of notifications.
  Start with foreground in-app completion; evaluate Android channels and
  notification permission, and iOS `UserNotifications` authorization and
  scheduling. Test denial and cancel/reschedule after pause/reset; verify
  duplicate suppression and actual delivery on device. Background timing,
  exact-alarm policy and OS delivery restrictions are platform decisions;
  avoid promising continuous background execution or guaranteed delivery.

## Toolchains, packaging and distribution

| Target | First build and packaging checks | Release prerequisites |
|---|---|---|
| Android | Pin compatible host Qt tools, a Qt Android kit, SDK/build tools and target API, NDK/Clang, JDK, Gradle and CMake/Ninja as required by that Qt version. Use Qt's Android deployment tooling through CMake. Start with emulator and ARM64 device APK install/launch; produce an AAB and verify its generated splits through an approved test path before claiming AAB delivery. | App ID, manifest/icon/version metadata and upgrade test; choose min/target API and ABIs; keep release/upload keys out of Git and obtain approval for store distribution and signing. |
| iOS | Use macOS with compatible Xcode, Apple SDKs/Clang and Qt for iOS; select simulator and device targets explicitly. Build and install on a simulator, then check a physical device with approved development signing/provisioning. Separate macOS DMG rules from iOS packaging: CMake `APPLE` is true on iOS too. | Bundle ID, version, entitlements, deployment minimum and upgrade test; prove archive and approved IPA/TestFlight distribution only when authorized. Keep certificates/profiles outside source control. |

The Android and iOS checkpoints added explicit mobile target handling,
minimal Counter entry points and private settings persistence; see
[ADR 0011](decisions/0011-android-counter-build.md) and
[ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md). Android
runtime checks passed in Milestone 10. iOS simulator build/install/launch,
QML/SVG, seeded private settings restore, tap increment with changed-count
background save, Arabic/RTL switch, safe areas, rotation, no unexpected
keyboard/text field, icon/localization checks, home-screen icon and an
unsigned arm64 device build passed in hosted run 51657020942 at `01baa6b`
(earlier baseline run 51642485106 at `b1a4a0b`). Counter has no editable
field, so keyboard presentation for a text input is unverified. Real device
launch, provisioning, signing, archive and IPA/TestFlight remain
unverified.

Current desktop presets, CPack generators and package smoke commands are
desktop-specific. Add target-specific inputs to the same application only
after proving the toolchain and launch path. Build a platform-specific
package around the same source, not a separate app repo per device.

**Qt licensing:** App Kit for Qt's MIT license does not cover Qt. Audit selected
Qt modules, plugins, third-party codecs/fonts and exact license versions
before redistribution. The toolkit's own static C++/QML libraries do not
require static Qt on desktop. For mobile, check the selected SDK's linkage
(especially static Qt on iOS), LGPL source, notices, relinking and installation
requirements where applicable, plus signing and store terms. A signed
store package or static build does not by itself establish compliance.
Resolve a compliant distribution route or commercial Qt terms before making
release claims. See [license policy](UPSTREAM_SOURCES.md#license-policy).

## Decisions for the desktop reference apps

- **Focus:** Keep duration validation, clock reconciliation and transition
  policy in C++. Inject the clock and notifications; make every timer action
  reachable via visible controls. Test process restart as a separate case
  from pause and resume.
- **Markdown:** Preserve a `QUrl` picker boundary and test byte/encoding and
  saved-state logic separately from local writes. Keep editor and preview
  usable individually at compact widths.
- **Image Converter:** Share conversion options and worker logic between GUI
  and CLI. Keep an Open action alongside desktop drop, and make progress,
  cancellation and partial results usable at compact widths.

Implement adapters or shared components only after a concrete app or
device test proves the need. See [mobile milestones](ROADMAP.md#10-android-builds-and-packaging--complete).

References: [Qt for Android setup](https://doc.qt.io/qt-6/android-getting-started.html),
[Qt for iOS](https://doc.qt.io/qt-6/ios.html),
[Qt SafeArea](https://doc.qt.io/qt-6/qml-qtquick-safearea.html),
[Qt permissions](https://doc.qt.io/qt-6/qpermission.html),
[Android document access](https://developer.android.com/training/data-storage/shared/documents-files),
[Apple document picker](https://developer.apple.com/documentation/uikit/uidocumentpickerviewcontroller).
