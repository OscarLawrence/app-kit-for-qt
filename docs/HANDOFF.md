# Handoff: Milestone 11 in progress — iOS simulator and unsigned device build verified

- **Repository:** `/home/vindao/Work/native-app-kit`. `main` is at `084fc5b`
  (the Milestone 10 Android checkpoint handoff; implementation `d510e12`).
  This work is committed on branch `m11`, based on `084fc5b`, in isolated
  worktree `out/m11/worktree`. `main` itself is unchanged and unpushed
  relative to `origin/main`; `m11` is pushed to `origin/m11` (docs-only evidence
  commit after tested `b1a4a0b`).
- **Android (inherited from `main`):** The `android` preset, `ANDROID.md`
  and Counter's Android branch remain intact. SDK provisioning is still
  blocked by mirror timeouts; APK/AAB and emulator or ARM64 phone
  verification have not run. The user approved a disposable debug key in
  `out/m10/`; see the Android details in the [verification
  notes](DEVELOPMENT.md#milestone-10-verification) and `out/m10/`.
- **iOS implemented:** explicit `IOS` handling in root CMake (Qt 6.12.1 exact
  for mobile, host tests off and rejected on mobile), `nak_capture` off for
  Android/iOS, `CMAKE_AUTOUIC OFF` (Xcode treated `ui_language.h` as a UI
  header), Counter's `ios_main.cpp` entry point with checked private
  `QSettings` persistence and commit on leaving the active state,
  `Counter(int)` restored count (negative clamps to zero), mobile layout in
  `Main.qml`, iOS `Counter.app` bundle (`OUTPUT_NAME "Counter"`,
  `dev.nativeappkit.Counter`, versions, iPhone/iPad family, SVG plugin),
  Xcode presets `ios-simulator` and `ios-device` for `$NAK_IOS_QT/macos` +
  `$NAK_IOS_QT/ios_simulator_arm64` or `$NAK_IOS_QT/ios_device`,
  [ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md), and hosted
  `.github/workflows/ios.yml`.
- **Verified on Linux x86-64 with Qt 6.12.1 (final code `b1a4a0b`):** fresh
  `dev-make` build, CTest 3/3 (`counter.state` 5, `counter.window` 5,
  `kit.toolkit` 7 passes; 17 total, zero skips), QML lint, install and
  `desktop-file-validate`; inspected `m11-final2/normal-mouse.png`,
  `compact-keyboard.png` and `compact-rtl-long.png`. Scaffold passed 4/4 on
  Python 3.15.3 and 3.14.10; snapshot verified 18 files at
  `0.1.0-git.7530b84`. A forced-`IOS` host configure/build of `counter`
  compiled `ios_main.cpp` and linked `Counter` against host Qt. Configure
  reported only optional Vulkan header misses; no compiler or QML
  diagnostics. Logs: `out/m11/worktree/out/logs/m11-final2-*.log`;
  captures: `out/m11/worktree/out/captures/m11-final2/`.
- **Verified on approved hosted macOS (run
  [51642485106](https://github.com/OscarLawrence/app-kit/actions/runs/51642485106)
  at `b1a4a0b`, runner `macos-15-arm64` image `20261215.0602.1`, macOS
  15.8.3, Xcode 16.4 build 16F6, SDK 18.5 build 22F76):** both jobs passed.
  `ios-simulator`: arm64 `Counter.app` built with Xcode, plist verified
  (`Counter`, `dev.nativeappkit.Counter`, 0.1.0, iPhone/iPad, iOS 18
  minimum), installed on iPhone 17 Pro simulator
  `364BE462-64FB-4DF8-8207-68405537E436`, seeded private
  `Library/Preferences/Native App Kit/counter/counter.ini` with `count=7`,
  launched, backgrounded, resumed, terminated and cold-restarted; the INI
  still had `count=7` after backgrounding (same as the seed, so count readback
  alone does not prove a new write); inspected four 1206×2622
  screenshots (light launch, resume, restart, dark) showing the SVG mark,
  `Counter`, `Total count`, 7, `Count` button and no desktop keyboard hint;
  dark capture uses dark palette. `ios-device-build`: unsigned `iphoneos`
  arm64 `Counter.app` with matching 18.5 SDK plist. Only libtool
  empty-archive warnings for Qt QML resource libraries, Node 20 action
  annotations and a macOS capacity notice appeared. Evidence:
  `out/hosted/51642485106/` and `out/m11/final-hosted/evidence.txt`.
- **Hosted failures fixed before the final run:** run 51639596315 at
  `6bdfb43` failed provisioning because the old aqt pin lacked Qt 6.12
  split iOS archives; pinned `4c759852b1108cc801d8e24979136b895b5155d4`.
  Run 51640442456 at `10243c9` failed Xcode AUTOUIC on
  `kit/qml/ui_language.h`; set `CMAKE_AUTOUIC OFF` and widened nested `.app`
  search. Run 51641222756 at `fee9c37` passed but showed lowercase
  `counter`; set iOS `OUTPUT_NAME "Counter"` and added seeded count/dark
  checks, verified in 51642485106. Desktop `Build, test and package` also
  passed on the `m11` pushes at `b1a4a0b` (run 51642485146).
- **Not verified, and the remaining Milestone 11 work:** simulator
  touch/tap increment and background commit of a changed count (covered only
  by host state tests/entry-point compile, not observed on simulator); iOS
  language/RTL switching, on-screen keyboard, safe areas and rotation; real
  device install and launch with approved
  provisioning; a signed reproducible Xcode archive; IPA/TestFlight
  distribution; and an iOS icon asset catalog (Qt placeholder icon is
  used). Signing, credentials, store distribution, system packages and user
  configuration stay outside scope unless approved.
- **Workflow trigger note:** GitHub exposes `workflow_dispatch` only after
  the workflow file reaches the default branch. Verification temporarily
  added a `push: branches: [m11]` trigger, which ran the passing workflow;
  that trigger was removed before this docs commit. The workflow is now
  manual-dispatch only and can be dispatched after merge to `main`, or with
  a temporary branch trigger if more branch-only iOS verification is needed.
- **Branch commits:** `41e4e52` iOS source support; `6bdfb43` push trigger;
  `10243c9` aqt pin; `fee9c37` AUTOUIC; `b1a4a0b` display name and restore
  checks; followed by the docs-only evidence commit. The code in the docs
  commit differs from tested `b1a4a0b` by no source files.
- **Next steps:** merge `m11` into `main` after review, or continue on `m11`
  after approved Apple developer provisioning to verify device install/launch
  and a signed Xcode archive and record exact results. Do not mark Milestone 11 complete without
  device and archive evidence. The Android and iOS branches share guarded
  CMake, preset, Counter and QML files; review both when merging.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on branch `m11` (worktree
`out/m11/worktree`) for Milestone 11 in progress, based on main at `084fc5b`
with the Milestone 10 Android checkpoint included. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and
docs/decisions/0012-ios-target-and-bundle-metadata.md. Check Git status and
history and run the documented Counter baseline before editing.

Milestone 11 already passed hosted run 51642485106 at `b1a4a0b`: iOS
Simulator build/install/launch, QML/SVG, seeded count 7 restore, count 7
readback after backgrounding, resume/restart, dark appearance and an
unsigned arm64 device build.
Remaining: simulator tap increment and background save of a changed count,
iOS language/RTL switch, safe areas/rotation/keyboard, device install and
launch with approved
provisioning, signed reproducible Xcode archive, IPA/TestFlight and an iOS
icon asset catalog. The Linux host has no Xcode/iOS SDK; ask for approval
before pushes, hosted runs, provisioning, credentials or distribution, and
keep signing, system packages and user configuration outside scope unless
approved. Update docs and handoff with exact results, and do not mark
Milestone 11 complete without device and archive evidence. The `ios.yml`
workflow is manual-dispatch only; dispatch works after merge to `main` or
with a temporary branch trigger. Keep inherited Milestone 10 Android work
intact.
```
