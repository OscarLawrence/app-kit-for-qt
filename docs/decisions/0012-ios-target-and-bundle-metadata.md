# ADR 0011: iOS target, bundle metadata and verification gates

**Status:** Accepted as the Milestone 11 checkpoint on 2026-12-24. Source
support is implemented and host-compile-checked; simulator and device
verification have not run.

**Decision:** Treat iOS as a mobile target of the shared Counter probe, not
as a macOS variant. Select `IOS` explicitly in CMake: require Qt 6.12.1
exactly with Quick, Quick Controls and SVG; default `BUILD_TESTING` to off
and reject host tests on mobile targets; keep `nak_capture` out of mobile
builds. Counter gets its own iOS branch with `ios_main.cpp`, an `IOS` preset
pair using the Qt for iOS toolchain files, and bundle properties separate
from desktop install and macOS DMG rules.

The iOS entry point starts `QGuiApplication`, applies the shared `AppIdentity`
without a desktop ID, loads preferences, restores the count from private
`QSettings` storage, commits the count on each change and when the app leaves
the active state, and injects the shared theme and language. QML treats
`android` and `ios` as mobile: the window fills the surface, the desktop
minimum size is removed, the count control has a 48-pixel minimum height and
the keyboard hint is hidden.

Presets use the macOS desktop Qt at `$NAK_IOS_QT/macos` as `QT_HOST_PATH`
and the split Qt for iOS packages: `ios_simulator_arm64` for the simulator
and `ios_device` for device builds. The Xcode generator is used so that
`xcodebuild` and Xcode archiving remain possible. Deployment target follows
the Qt 6.12 default (iOS 18 or later).

The manual `ios.yml` workflow builds, installs, launches, backgrounds and
relaunches Counter on an available iPhone simulator, captures screenshots
and records bundle metadata and app-container files. A second job compiles
an unsigned arm64 device bundle and checks its architecture and plist. It
does not sign, archive, install on a device or claim a release path.

**Constraints:** The Qt packages for iOS exist only for a macOS host with
Xcode 16 or later and an iOS 18 SDK. The Linux development host cannot
build, install or run them. Hosted macOS runs need approval. Device
installation, provisioning, Xcode archiving and distribution stay behind
an approved signing setup; certificates, profiles and store distribution
remain outside the repository. Counter keeps a placeholder iOS icon and has
no iOS-specific translation catalog check yet. Shared adaptive layouts,
safe areas, lifecycle and permission adapters remain Milestone 12.
