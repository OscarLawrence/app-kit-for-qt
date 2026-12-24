# ADR 0012: iOS target and bundle metadata

**Status:** Accepted — implementation and hosted simulator/unsigned-device
verification 2026-12-24 on branch `m11`, tested at `01baa6b`. Approved run
[51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
passed both jobs: XCUITest tap increment and changed-count background save,
Arabic/RTL switch, safe areas and rotation, no unexpected keyboard, icon and
localization plist checks, home-screen icon, and an unsigned arm64 device
build with icon/localization checks. Earlier run
[51642485106](https://github.com/OscarLawrence/app-kit/actions/runs/51642485106)
at `b1a4a0b` passed simulator build/install/launch, QML/SVG, seeded count 7
restore, resume/restart and dark appearance on `macos-15-arm64` (macOS
15.8.3, Xcode 16.4, iOS 18.5 SDK, iPhone 17 Pro simulator). The passing
UI-test run used simulator runtime iOS 26.2. Real device install/launch with
provisioning, signing, a reproducible Xcode archive, IPA/TestFlight
distribution and keyboard behavior for a text input (Counter has no
editable field) remain unverified.

**Context:** Milestone 11 added iOS builds and packaging after the Milestone
10 Android checkpoint on 2026-12-24. The Linux host has no Xcode, iOS SDK or
Qt for iOS packages. Qt 6.12.1 iOS archives are split into simulator and
device packages, and Xcode's AUTOUIC rejected the existing QML header name.
Qt's iOS view controller uses the expanded client area flag for edge-to-edge
geometry and the default status bar style; without it the maximized window
left black bars and forced a light status bar. Qt's generated plist also
warned that `CFBundleLocalizations` had to be added manually.

**Decision:** Treat iOS as a mobile target of the shared Counter probe, not
as a macOS variant. Select `IOS` explicitly in CMake: require Qt 6.12.1
exactly with Quick, Quick Controls and SVG; default `BUILD_TESTING` to off
and reject host tests on mobile targets; keep `nak_capture` out of mobile
builds; disable `CMAKE_AUTOUIC` because there are no `.ui` files. Declare
`I18N_TRANSLATED_LANGUAGES de ar` in root `qt_standard_project_setup` so Qt
sets `CFBundleLocalizations` and `CFBundleDevelopmentRegion` in the generated
plist without manual edits. Counter gets its own iOS branch with
`ios_main.cpp`, `OUTPUT_NAME "Counter"` so `CFBundleDisplayName` is
`Counter`, `dev.nativeappkit.Counter`, versions, iPhone/iPad device family,
the SVG plugin and a single-size 1024×1024 opaque RGB asset catalog
(`examples/counter/ios/Assets.xcassets/AppIcon.appiconset/AppIcon-1024.png`
from `examples/counter/ios/AppIcon.svg`) with
`XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"`, all separate
from desktop install and macOS DMG rules.

The iOS entry point starts `QGuiApplication`, applies the shared
`AppIdentity` without a desktop ID, loads preferences, restores the count
from private `QSettings` storage, commits the count on each change and when
the app leaves the active state, and injects the shared theme and language.
`Counter` has an initial-count constructor (negative values clamp to zero).
QML treats `android` and `ios` as mobile: the window fills the surface, the
desktop minimum size is removed, the count control has a 48-pixel minimum
height, the keyboard hint is hidden and the Count button has
`Accessible.name`. On iOS, `Main.qml` binds the window flags to
`Qt.Window | Qt.ExpandedClientAreaHint | Qt.NoTitleBarBackgroundHint` and
keeps `Window.Maximized`, so Qt gives edge-to-edge window geometry and keeps
the default status bar style; `ThemedWindow.qml` paints its `background` with
the theme background color and the ApplicationWindow content item keeps
safe-area padding. Desktop behavior is unchanged.

Presets use the macOS desktop Qt at `$NAK_IOS_QT/macos` as `QT_HOST_PATH`
and the split Qt for iOS packages: `ios_simulator_arm64` for the simulator
and `ios_device` for device builds. The Xcode generator is used so that
`xcodebuild` and Xcode archiving remain possible. Deployment target follows
the Qt 6.12 default (iOS 18 or later).

The hosted `ios.yml` workflow builds, installs, launches, backgrounds and
relaunches Counter on an available iPhone simulator, checks the plist for
identifier, display name, versions, device family, development region,
`de`/`ar` localizations, nested `CFBundleIconName` and `Assets.car`, and
captures light/dark screenshots with a seeded count. `assetutil` records the
1024 opaque phone/pad icon renditions. A CI-only XcodeGen 2.49.1 (MIT,
SHA-256 `85a9fc411a8d0c1679093b9cd56f6cc4d6b360758eb8a0819cc730e10730f63b`)
project of type `bundle.ui-testing` with no target app drives
`XCUIApplication(bundleIdentifier: "dev.nativeappkit.Counter")` through
XCTest, because `simctl` has no tap or rotation command. It tests tap
increment with a changed-count background save, Arabic/RTL launch args,
rotation, safe-area margins and absence of keyboards/text fields, and
exports attachments even on failure. A second job compiles an unsigned arm64
device bundle and checks its architecture, plist, localizations and icon
catalog. It does not sign, archive, install on a device or claim a release
path.

XCUITest's `app.frame` stayed portrait (402×874) after simulator rotation
while the app window frame rotated (874×402) and the button frame was
702×48; the test checks rotation and margins against
`app.windows.firstMatch.frame`. XCUITest PNG screenshots keep a 1206×2622
pixel buffer with EXIF orientation metadata for landscape. Because GitHub
only exposes `workflow_dispatch` for workflows on the default branch,
verification temporarily added a push trigger for `m11` and temporarily
restricted `build.yml` to `main` so only the iOS workflow ran; both were
removed after the passing run, and the workflow is manual-dispatch only once
merged to `main`. The workflow pins aqt at
`4c759852b1108cc801d8e24979136b895b5155d4`, which supports Qt 6.12's split
iOS archives; the previous pin failed to find Qt 6.12.1 metadata.

**Constraints:** The Qt packages for iOS exist only for a macOS host with
Xcode 16 or later and an iOS 18 SDK. The Linux development host cannot
build, install or run them. Hosted macOS runs need approval. Device
installation, provisioning, Xcode archiving and distribution stay behind
an approved signing setup; certificates, profiles and store distribution
remain outside the repository. Counter's tests verify that no keyboard or
text field appears because it has no editable control; keyboard
presentation and dismissal for a text input remains unverified. Shared
adaptive layouts, lifecycle and permission adapters remain Milestone 12.
