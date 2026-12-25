# Focus

A compiled, local-first focus/break timer generated from Native App Kit.
**Start** / **Resume**, **Pause** and **Reset** are visible controls and are
also available as window shortcuts. Set the focus and break durations in whole
minutes from 1 to 180. Durations and the current session are stored in
`session.ini` in the app's Qt app-config directory (for example
`~/.config/nativeappkit.dev/focus/session.ini` on Linux).

- Executable: `focus`
- Application ID: `dev.nativeappkit.Focus`
- QML module: `Focus.App`
- Shortcuts: **Ctrl+Return** start/resume, **Ctrl+P** pause, **Ctrl+R** or
  **F5** reset. Tab navigation and visible focus rings cover every control.

## Behavior

- **Start** begins the focus phase, or resumes a paused phase. **Pause** freezes
  the remaining time. **Reset** returns to an idle 25-minute focus phase while
  keeping the configured durations.
- Remaining time is computed from an injected monotonic clock and a deadline,
  not by counting timer callbacks. Delayed or missed callbacks catch up from
  elapsed time.
- When focus completes, the break starts automatically. When the break
  completes, the timer returns to an idle focus phase. A completion state is
  always shown in the app; when a desktop notification service is available,
  one notification is sent for each transition.
- Changing durations is allowed only while the timer is idle. Invalid values
  are rejected and leave the previous duration intact. Invalid or missing
  persisted values fall back to defaults (25 focus minutes, 5 break minutes).
  A failed save keeps the previous file and shows a storage error.
- While a timer is running, changing the system wall clock does not change the
  remaining time. The Linux clock uses `CLOCK_BOOTTIME`, macOS uses
  `mach_continuous_time()` and Windows uses `QueryInterruptTime()`, so suspend
  time counts as elapsed. On cold restart, a running session is reconciled
  from its persisted clock reference. If the boot identity changed (or the
  monotonic clock moved backward), the persisted wall-clock delta is used
  instead, clamped at zero so a backward clock change cannot add time. Paused
  time never elapses across suspend or restart.
- On Linux the notification adapter uses the session D-Bus
  `org.freedesktop.Notifications` service when present. Other platforms and
  systems without that service use only in-app completion. Notification
  availability is shown in the window. Notification delivery is independent of
  timer state.

## Build and run

Use CMake 3.25+, a C++20 compiler, Qt 6.12.1 (Quick, Quick Controls, SVG
including its image plugin, DBus on Linux, and Qt Test for tests), and Ninja or
GNU Make. Point `CMAKE_PREFIX_PATH` at your SDK in an ignored
`CMakeUserPresets.json` if Qt is not on CMake's default search path. With the
SDK installed, configure and build can run offline and do not require a
separate Native App Kit checkout.

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
cmake --build --preset dev --target all_qmllint
```

Use `dev-make` in all commands and output paths if GNU Make is available in
place of Ninja. Launch `out/build/dev/focus` on Linux,
`out/build/dev/focus.app/Contents/MacOS/focus` on macOS, or
`out/build/dev/focus.exe` on Windows. Use the x64 MSVC developer environment and
matching Qt SDK on Windows; put its `bin` on `PATH` when developing. Configure
with `-DBUILD_TESTING=OFF` if you do not need Qt Test.

The state test uses an injected fake clock and fake notifier. It covers
duration validation and persistence, invalid state fallback, save failure,
start/pause/reset, delayed callbacks, suspend-sized gaps, focus/break
transitions, notification delivery once per transition, cold restart
(separately from pause/resume), reboot reconciliation, wall-clock changes and
an unavailable notifier. The window test loads the compiled QML module and
exercises visible controls, shortcuts, focus, theme changes, duration controls
and in-app completion.

## Capture and stage a release build

```sh
cmake --preset package
cmake --build --preset package
ctest --preset package --output-on-failure --no-tests=error
cmake --install out/build/package --prefix out/stage
cmake -P packaging/check.cmake -- stage out/stage out/stage.png
```

The smoke command starts the staged app
with only system paths and checks UI rendering. It uses offscreen QPA on Linux
and native Cocoa or Windows QPA on the other platforms. For development, run
the app with `--capture out/starter.png --theme dark --size 320x420` in an
existing output directory. Capture mode starts from clean idle state and uses
the in-app completion path. With a deployed bundle use `-platform cocoa` on
macOS or `-platform windows` on Windows when capturing.

## Package

The [CI workflow](.github/workflows/build.yml) uses Arch Linux x86-64 on
`ubuntu-24.04`, macOS arm64 on `macos-15`, and Windows x64 on `windows-2022`.
The macOS and Windows jobs use Qt 6.12.1. The pinned kit does not compile
with Qt 6.8.3 on those jobs. CI outputs are development artifacts.

### Linux x86-64

Linux packages use system Qt. With the stage above and GTK's `gtk-launch`,
test launcher discovery without a user install:

```sh
XDG_DATA_DIRS="$PWD/out/stage/share:/usr/local/share:/usr/share" \
  PATH="$PWD/out/stage/bin:/usr/bin:/bin" gtk-launch dev.nativeappkit.Focus
```

On Arch, commit the source you intend to package (including the toolkit
snapshot). Because this project lives inside the kit repository, run the Arch
helper from a standalone copy of this directory when packaging. The helper
makes a tarball from `HEAD` and writes a copied PKGBUILD with its SHA-256 into a
new directory. Run `makepkg` as a regular user with `base-devel`, CMake, Git,
and the recipe's dependencies already installed:

```sh
cmake -P packaging/check.cmake -- prepare-arch out/arch
(cd out/arch && makepkg --noconfirm)
mkdir -p out/arch-unpacked
bsdtar -xf out/arch/focus-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
cmake -P packaging/check.cmake -- stage out/arch-unpacked/usr out/arch.png
```

The recipe runs CTest during `check()` and stages `/usr` using `DESTDIR`.
When changing version, update CMake and `pkgver` together and use the new
artifact name. Keep the emitted checksum with the exact source archive.

### macOS arm64

Use native Apple Clang and an arm64-capable Qt SDK. Qt deploys frameworks,
plugins and QML into the installed `.app`; its bundle ID is `dev.nativeappkit.Focus`.
CPack uses `hdiutil` through DragNDrop to create a DMG:

```sh
cpack --config out/build/package/CPackConfig.cmake -B out/packages
cmake -P packaging/check.cmake -- dmg out/packages/*.dmg out/dmg.png
```

This mounts the DMG read-only under `out/`, runs the contained app, and
detaches it. Use a graphical session for the Cocoa launch. Development images
have no Developer ID signature or notarization.

### Windows x86-64

Qt deploys DLLs, plugins and QML; CMake adds the app-local MSVC runtime.
Use NSIS 3 with `makensis` on `PATH`. In PowerShell, with a fresh package
output directory:

```powershell
cpack --config out/build/package/CPackConfig.cmake -B out/packages
$zip = (Get-ChildItem out/packages/*.zip).FullName
cmake -P packaging/check.cmake -- zip $zip out/zip.png
cmake -P packaging/check.cmake -- make-installer out/stage out/packages/focus-setup.exe 0.1.0
```

The unsigned NSIS installer is per-user. It adds a Start Menu shortcut and an
uninstall entry, and leaves app settings in place on uninstall. On a
disposable Windows user only, verify installation, startup and removal with
`cmake -P packaging/check.cmake -- test-installer out/packages/focus-setup.exe out/installer.png`.
This temporarily writes to the user profile and registry.

## Android and iOS

Start asks for notification permission once. The ends of focus and break are
then delivered by the system while the app is in the background; without
permission the timer still works and says notifications are unavailable.
Pause and Reset cancel pending reminders. Reminders do not survive a reboot or
force-stop until the app is opened again. Android uses exact alarms; see
[ADR 0018](../../docs/decisions/0018-reference-apps-on-mobile.md) for the
Google Play restriction.

## Verification status

Focus was built, tested, linted, staged and smoke-checked on Omarchy Linux
x86-64 with GCC 16.2.1, CMake 4.5.1, GNU Make 4.4.1 and Qt 6.12.1. State
tests passed 16/16 and window tests passed 7/7 (including setup/cleanup, zero
skips). The pinned kit snapshot is `0.1.0-git.7530b84` and was not changed.
Linux stage and Arch package smoke checks passed (see the kit's development
notes). A native Wayland smoke observed one D-Bus `Notify` call for focus
completion; visual notification presentation, macOS, Windows and device/mobile
behavior were not verified. The generated placeholder icon is unchanged.

## Mobile builds

The CMake presets `android`, `ios-simulator` and `ios-device` use the split Qt
packages described in the kit's Android and iOS notes. These builds use default
icons, are unsigned development builds and do not yet carry the license notices
that the desktop packages do. See `THIRD_PARTY.md` and `licensing/` for those.

## Before redistribution

Replace the placeholder SVG, ICO and ICNS consistently. Verify the licenses
and source/notice obligations for the exact Qt and third-party binaries in
your build (including the redistributable MSVC DLLs). See
[notices](THIRD_PARTY.md). For public macOS distribution, plan Developer ID
signing, notarization and stapling. Plan Authenticode signing and timestamping
for Windows. Check install, launch, desktop identity and removal on a clean
target system; CI smoke is a startup check.

## Toolkit

`third_party/native-app-kit/manifest.json` pins the vendored version, Git commit,
archive digest and individual source digests. Update it deliberately with the
matching source tree from a newly generated sibling project and review the
vendor diff; keep changes to this app outside the vendor directory.

On Linux, Auto appearance can read Omarchy theme/language when present. Build
with `-DNAK_WITH_OMARCHY=OFF` to omit the adapter, or set `omarchy=false` in the
`[integration]` section of the app's `preferences.ini` in its Qt app-config
directory. The adapter only reads and watches desktop state.

## Notifications and attribution

The app-owned Linux notification adapter uses Qt DBus to call
`org.freedesktop.Notifications.Notify` when the session service is registered.
It contains no copied Folio or other upstream source; only the pattern of
optional desktop notification was considered. The timer, store, clock adapter
and notification seam are original app code under the project's MIT license.
