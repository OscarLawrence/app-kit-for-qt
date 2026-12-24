# ADR 0012: iOS target and bundle metadata

**Status:** Accepted — implementation and hosted simulator/unsigned-device
verification 2026-12-24 on branch `m11`. Simulator install/launch,
QML/SVG, seeded private settings restore, count readback after backgrounding,
resume/restart, dark appearance and an unsigned arm64 device build passed in run
[51642485106](https://github.com/OscarLawrence/app-kit/actions/runs/51642485106)
at `b1a4a0b` on `macos-15-arm64` (macOS 15.8.3, Xcode 16.4, iOS 18.5 SDK,
iPhone 17 Pro simulator). Simulator tap increment and a changed-count save
on background were not exercised (covered only by host state/entry-point
checks; the backgrounded INI still showed the seeded count 7). Device
install/launch with provisioning, signing, a reproducible Xcode archive,
IPA/TestFlight distribution and an icon asset catalog remain unverified.

**Context:** Milestone 11 added iOS builds and packaging after the Milestone
10 Android checkpoint on 2026-12-24. The Linux host has no Xcode, iOS SDK or
Qt for iOS packages. Qt 6.12.1 iOS archives are split into simulator and
device packages, and Xcode's AUTOUIC rejected the existing QML header name.

**Decision:** Treat iOS as a mobile target of the shared Counter probe, not
as a macOS variant. Select `IOS` explicitly in CMake: require Qt 6.12.1
exactly with Quick, Quick Controls and SVG; default `BUILD_TESTING` to off
and reject host tests on mobile targets; keep `nak_capture` out of mobile
builds; disable `CMAKE_AUTOUIC` because there are no `.ui` files. Counter
gets its own iOS branch with `ios_main.cpp`, `OUTPUT_NAME "Counter"` so
`CFBundleDisplayName` is `Counter`, `dev.nativeappkit.Counter`, versions,
iPhone/iPad device family and the SVG plugin, separate from desktop install
and macOS DMG rules.

The iOS entry point starts `QGuiApplication`, applies the shared
`AppIdentity` without a desktop ID, loads preferences, restores the count
from private `QSettings` storage, commits the count on each change and when
the app leaves the active state, and injects the shared theme and language.
`Counter` has an initial-count constructor (negative values clamp to zero).
QML treats `android` and `ios` as mobile: the window fills the surface, the
desktop minimum size is removed, the count control has a 48-pixel minimum
height and the keyboard hint is hidden. The window uses maximized sizing on
mobile. Desktop behavior is unchanged.

Presets use the macOS desktop Qt at `$NAK_IOS_QT/macos` as `QT_HOST_PATH`
and the split Qt for iOS packages: `ios_simulator_arm64` for the simulator
and `ios_device` for device builds. The Xcode generator is used so that
`xcodebuild` and Xcode archiving remain possible. Deployment target follows
the Qt 6.12 default (iOS 18 or later).

The hosted `ios.yml` workflow builds, installs, launches, backgrounds and
relaunches Counter on an available iPhone simulator, captures light and dark
screenshots with a seeded count, and records bundle metadata, container
files and the saved INI. A second job compiles an unsigned arm64 device
bundle and checks its architecture and plist. It does not sign, archive,
install on a device or claim a release path. Because GitHub only exposes
`workflow_dispatch` for workflows on the default branch, verification
temporarily added a push trigger for `m11`; it was removed after the
passing run, so the workflow is manual-dispatch only once merged to `main`.
The workflow pins aqt at
`4c759852b1108cc801d8e24979136b895b5155d4`, which supports Qt 6.12's split
iOS archives; the previous pin failed to find Qt 6.12.1 metadata.

**Constraints:** The Qt packages for iOS exist only for a macOS host with
Xcode 16 or later and an iOS 18 SDK. The Linux development host cannot
build, install or run them. Hosted macOS runs need approval. Device
installation, provisioning, Xcode archiving and distribution stay behind
an approved signing setup; certificates, profiles and store distribution
remain outside the repository. Counter keeps Qt's default placeholder iOS
icon and has no iOS-specific translation catalog switch, safe-area or
adaptive-navigation verification yet. Shared adaptive layouts, safe areas,
lifecycle and permission adapters remain Milestone 12.
