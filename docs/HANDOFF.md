# Handoff: Milestone 11 checkpoint — iOS source support, not yet verified

- **Repository:** `/home/vindao/Work/native-app-kit`. `main` is at `084fc5b`
  (the Milestone 10 Android checkpoint handoff; implementation `d510e12`).
  This checkpoint is committed on local branch `m11`, rebased onto
  `084fc5b`, in isolated worktree `out/m11/worktree`. `main` itself is
  unchanged by this checkpoint.
- **Android (inherited from `main`):** The `android` preset, `ANDROID.md`
  and Counter's Android branch remain intact. SDK provisioning is still
  blocked by mirror timeouts; APK/AAB and emulator or ARM64 phone
  verification have not run. The user approved a disposable debug key in
  `out/m10/`; see the Android details in the [verification
  notes](DEVELOPMENT.md#milestone-10-verification) and `out/m10/`.
- **iOS prepared:** explicit `IOS` handling in root CMake (Qt 6.12.1 exact
  for mobile, host tests off and rejected on mobile), `nak_capture` off for
  Android/iOS, Counter's `ios_main.cpp` entry point with checked private
  `QSettings` persistence and commit on leaving the active state,
  `Counter(int)` restored count (negative clamps to zero), mobile layout in
  `Main.qml`, iOS bundle properties (display name, `dev.nativeappkit.Counter`,
  versions, iPhone/iPad family, SVG plugin) separate from desktop install,
  Xcode presets `ios-simulator` and `ios-device` for `$NAK_IOS_QT/macos` +
  `$NAK_IOS_QT/ios_simulator_arm64` or `$NAK_IOS_QT/ios_device`,
  [ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md), and manual
  `.github/workflows/ios.yml`.
- **Verified on Linux x86-64 with Qt 6.12.1:** baseline and post-rebase
  `dev-make` builds, CTest 3/3 (`counter.state` 5, `counter.window` 5,
  `kit.toolkit` 7 passes; 17 total, zero skips), QML lint, install and
  `desktop-file-validate`. Inspected `normal-mouse`, `compact-keyboard` and
  `compact-rtl-long` captures. Scaffold passed 4/4 on Python 3.15.3 and
  3.14.10; snapshot verified 18 files at `0.1.0-git.7530b84`. A
  forced-`IOS` host configure/build of `counter` compiled `ios_main.cpp`
  and linked against host Qt. Configure reports only the optional Vulkan
  header misses; no compiler or QML diagnostics. Evidence:
  `out/m11/worktree/out/logs/` and `out/m11/worktree/out/captures/m11-final/`.
- **Not verified, and the remaining Milestone 11 work:** real Xcode configure
  and build, simulator install, cold launch, QML/SVG rendering, private
  settings persistence, background/resume and cold restart, device build and
  launch, Xcode archive, and signing. There is no iPhone icon asset catalog.
  The Linux host has no macOS/Xcode SDK or Qt for iOS. The prepared manual
  workflow has not run and needs approval to push/dispatch; device
  provisioning and signing need an approved Apple developer setup. Device
  launch, archive and updates stay behind those gates.
- **Next steps:** either run the prepared workflow on approved hosted macOS,
  inspect its screenshots and logs, fix findings and add assertions for
  non-zero persisted count, or run the same commands on a macOS host with
  Xcode 16+/iOS 18 SDK and Qt 6.12.1 (`aqt install-qt mac desktop 6.12.1
  clang_64 -O out/qt`, `aqt install-qt mac ios 6.12.1 ios_simulator_arm64 -O
  out/qt`, `export NAK_IOS_QT="$PWD/out/qt/6.12.1"`, `cmake --preset
  ios-simulator`, `cmake --build --preset ios-simulator`, then `simctl`
  install/launch/capture). Do not mark Milestone 11 complete until simulator
  and device evidence is recorded. The Android and iOS branches now share
  `main`'s guarded CMake, preset, Counter and QML files; review both when
  merging.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on branch `m11` (worktree
`out/m11/worktree`) at the Milestone 11 checkpoint, based on main at `084fc5b`
with the Milestone 10 Android checkpoint included. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and
docs/decisions/0012-ios-target-and-bundle-metadata.md. Check Git status and
history and run the documented Counter baseline before editing.

Milestone 11 is in progress: iOS source support, presets and a manual
macOS workflow are prepared, and desktop plus forced-`IOS` host checks passed.
Finish Milestone 11 by running the iOS Simulator build/install/launch,
QML/SVG, private settings persistence and resume/restart checks, then a
device build and launch with approved provisioning and a reproducible Xcode
archive. The Linux host has no Xcode/iOS SDK; ask for approval before any
hosted macOS push/run, and keep signing, credentials, store distribution and
system packages outside scope unless approved. Record exact commands,
results, warnings and blockers, update the docs and handoff, and do not mark
Milestone 11 complete without device evidence. Keep the inherited Milestone
10 Android work intact; continue it separately on main if asked.
```
