# Handoff: Milestone 11 in progress — iOS simulator interactions and icon verified

- **Repository:** `/home/vindao/Work/native-app-kit`. `main` is at `084fc5b`
  (the Milestone 10 Android checkpoint handoff; implementation `d510e12`).
  This work is committed on branch `m11`, based on `084fc5b`, in isolated
  worktree `out/m11/worktree`. `main` itself is unchanged and unpushed
  relative to `origin/main`; `m11` is pushed to `origin/m11` (final docs
  commit follows tested `01baa6b`).
- **Android (inherited from `main`):** The `android` preset, `ANDROID.md`
  and Counter's Android branch remain intact. SDK provisioning is still
  blocked by mirror timeouts; APK/AAB and emulator or ARM64 phone
  verification have not run. The user approved a disposable debug key in
  `out/m10/`; see the Android details in the [verification
  notes](DEVELOPMENT.md#milestone-10-verification) and `out/m10/`.
- **iOS implemented:** explicit `IOS` handling in root CMake (Qt 6.12.1 exact
  for mobile, host tests off and rejected on mobile), `nak_capture` off for
  Android/iOS, `CMAKE_AUTOUIC OFF`, root `I18N_TRANSLATED_LANGUAGES de ar`,
  Counter's `ios_main.cpp` entry point with checked private `QSettings`
  persistence and commit on leaving the active state, `Counter(int)`
  restored count (negative clamps to zero), mobile layout in `Main.qml`,
  iOS edge-to-edge flags `Qt.Window | Qt.ExpandedClientAreaHint |
  Qt.NoTitleBarBackgroundHint`, themed window background in
  `ThemedWindow.qml`, `Accessible.name` on the Count button, iOS
  `Counter.app` bundle (`OUTPUT_NAME "Counter"`, `dev.nativeappkit.Counter`,
  versions, iPhone/iPad family, SVG plugin), a single-size 1024×1024 opaque
  RGB iOS icon asset catalog (`examples/counter/ios/AppIcon.svg` and
  `Assets.xcassets`) with `ASSETCATALOG_COMPILER_APPICON_NAME AppIcon`,
  Xcode presets `ios-simulator` and `ios-device`, an XcodeGen UI-test
  project (`examples/counter/tests/ios/`), hosted `.github/workflows/ios.yml`,
  and [ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md).
- **Verified on Linux x86-64 with Qt 6.12.1 (final source `01baa6b`):** fresh
  `dev-make` build, CTest 3/3 (`counter.state` 5, `counter.window` 5,
  `kit.toolkit` 7 passes; 17 total, zero skips), QML lint, install and
  `desktop-file-validate`; captures in
  `out/m11-session2/final/captures/` are byte-identical to the baseline
  (`normal-mouse.png`, `compact-keyboard.png`, `compact-rtl-long.png`).
  Scaffold passed 4/4 on Python 3.15.3 and 3.14.10; snapshot verified 18
  files at `0.1.0-git.7530b84`. A forced-`IOS` host configure/build of
  `counter` compiled `ios_main.cpp` and linked `Counter` against host Qt;
  configure reported optional Vulkan misses and the local LinguistTools
  note only, with no I18N language-code warning. Logs:
  `out/logs/m11-s2-final-*.log` and `out/logs/m11-s2-host-ios-*.log`.
- **Verified on approved hosted macOS (run
  [51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
  at `01baa6b`; runner `macos-15-arm64` image `20261215.0602`, macOS 15.8.3,
  Xcode 16.4 build 16F6, SDK 18.5 build 22F76, simulator iPhone 17 Pro
  `364BE462-64FB-4DF8-8207-68405537E436` on iOS 26.2):** both jobs passed.
  The simulator job verified arm64 `Counter.app`, plist checks
  (`CFBundleLocalizations: ['de', 'ar']`, `CFBundleDevelopmentRegion` `en`,
  nested `CFBundleIconName` `AppIcon`, `Assets.car`, `Counter`,
  `dev.nativeappkit.Counter`, 0.1.0, iPhone/iPad, iOS 18 minimum),
  `assetutil` phone/pad 1024 opaque icon renditions, install/launch/
  background/restart/dark checks, and three XCUITests: Count tap changed
  the label to 8 with `count=8` in the INI after tap and restart; Arabic
  launch showed `العدّاد` and `أضف واحدًا` with the cyan mark mirrored from
  x=75 to x=1041; landscape rotation gave an 874×402 window with the
  702×48 Count button inside safe margins, landscape tap to 8 and
  `count=8` in the INI. Tests asserted zero keyboards/text fields (Counter
  has no editable field). The home-screen screenshot contains the 188×188
  cyan app icon at (649,573). The device job verified unsigned `iphoneos`
  arm64 build with the same icon/localization plist and `assetutil` checks.
  Evidence: `out/hosted/51657020942/` in the worktree and logs under
  `out/logs/m11-s2-run5.log`. Earlier run
  [51642485106](https://github.com/OscarLawrence/app-kit/actions/runs/51642485106)
  at `b1a4a0b` remains the baseline simulator/device evidence.
- **Hosted iterations fixed before the final run:** 51652233788 at `461ac8d`
  built and compiled the icon catalog but checked the wrong root
  `CFBundleIconName` plist key; fixed in `920cbf5`. 51652790264 at `920cbf5`
  passed the device job and failed UI-project generation because XcodeGen's
  archive was unzipped twice; fixed in `b5c4cb7`. 51653635169 and
  51655793263 at `36f8a77` passed tap/RTL and exposed that XCUITest
  `app.frame` stays portrait (402×874) while the app window rotates
  (874×402) and the screenshot buffer stays 1206×2622 with EXIF orientation
  8; fixed in `01baa6b` by checking the window frame, then 51657020942
  passed. XcodeGen 2.49.1 is downloaded and SHA-256 checked in CI only
  (MIT; not vendored).
- **Not verified, and the remaining Milestone 11 work:** real device install
  and launch with approved provisioning; a signed reproducible Xcode
  archive; IPA/TestFlight distribution; and keyboard presentation/dismissal
  for a text input (Counter has no editable field). Signing, credentials,
  store distribution, system packages and user configuration stay outside
  scope unless approved. Do not mark Milestone 11 complete without device
  and archive evidence.
- **Workflow trigger note:** GitHub exposes `workflow_dispatch` only after
  the workflow file reaches the default branch. Verification temporarily
  added `push: branches: [m11]` to `ios.yml` and temporarily restricted
  `build.yml` to `main` so only the iOS workflow ran; both triggers were
  restored before the final docs commit. The workflow is now
  manual-dispatch only. The final docs-only push uses `[skip ci]` to avoid
  starting the desktop build, per the CI rule.
- **Branch commits:** `41e4e52` iOS source support; `6bdfb43` push trigger;
  `10243c9` aqt pin; `fee9c37` AUTOUIC; `b1a4a0b` display name and restore
  checks; `461ac8d` simulator interaction/RTL/rotation/icon checks;
  `920cbf5` nested icon plist key; `b5c4cb7` XcodeGen unzip path;
  `36f8a77` always-export attachments and rotation diagnostics; `01baa6b`
  window-frame rotation checks; followed by the docs-only evidence commit.
  The code in the docs commit differs from tested `01baa6b` only in docs
  and restored workflow triggers.
- **Next steps:** merge `m11` into `main` after review, or continue on `m11`
  after approved Apple developer provisioning to verify device install/launch
  and a signed Xcode archive, then record exact results. Do not mark
  Milestone 11 complete without device and archive evidence. The Android and
  iOS branches share guarded CMake, preset, Counter and QML files; review
  both when merging.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on branch `m11` (worktree
`out/m11/worktree`) for Milestone 11 in progress, based on main at `084fc5b`
with the Milestone 10 Android checkpoint included. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and
docs/decisions/0012-ios-target-and-bundle-metadata.md. Check Git status and
history and run the documented Counter baseline before editing.

Milestone 11 passed hosted run 51657020942 at `01baa6b`: iOS Simulator
build/install/launch, seeded count 7 restore, Count tap to 8 and changed-count
background save (`count=8` after tap and restart), Arabic/RTL switch, safe
areas, rotation, no unexpected keyboard/text field, icon/localization plist
checks, home-screen icon, and an unsigned arm64 device build with
icon/localization checks. Earlier run 51642485106 at `b1a4a0b` passed the
baseline simulator/device checks. Linux desktop CTest, QML lint, install,
scaffold, snapshot and forced-`IOS` compile passed on the final source.
Remaining: real device install and launch with approved provisioning, signed
reproducible Xcode archive, IPA/TestFlight distribution, and keyboard
behavior for a text input (Counter has no editable field). The Linux host has
no Xcode/iOS SDK; ask for approval before pushes, hosted runs, provisioning,
credentials or distribution, and keep signing, system packages and user
configuration outside scope unless approved. Update docs and handoff with
exact results, and do not mark Milestone 11 complete without device and
archive evidence. The `ios.yml` workflow is manual-dispatch only; dispatch
works after merge to `main` or with a temporary branch trigger, and follow
the CI rule to run only the workflow the change needs. Keep inherited
Milestone 10 Android work intact.
```
