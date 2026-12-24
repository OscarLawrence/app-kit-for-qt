# Platform support and distribution

The [generator](../README.md#start-a-standalone-app) supplies the packaging
files and the [native CI workflow](../.github/workflows/build.yml). In this
repository CI generates a probe from the pinned toolkit snapshot. In a
generated repository the same workflow builds that app directly.

| Target | CI image and distribution | Verification |
|---|---|---|
| Linux x86-64 | Arch Linux `base-devel` container on `ubuntu-24.04`, rolling system Qt, GNU toolchain; staged desktop entry and Arch package | Release app (Make and Ninja), tests, CMake stage, `makepkg`, extracted artifact and native Wayland launch by desktop ID passed locally on Omarchy with Qt 6.12.1. Hosted container unverified. |
| macOS arm64 | `macos-15`, Apple Clang and Qt 6.8.3 `clang_64`; deployed `.app` and unsigned DMG | Workflow and packaging implemented; native build, bundle, mount and launch unrun. |
| Windows x86-64 | `windows-2022`, VS 2022 and Qt 6.8.3 `win64_msvc2022_64`; deployed ZIP and unsigned per-user NSIS installer | NSIS template cross-compiled with a fixture on Linux. Native MSVC build, deployment, ZIP launch and installed launch/removal unrun. |
| macOS x86-64 | `macos-15-intel` is advertised; needs a dedicated native build and compatible SDK | Unverified and outside the current matrix. |
| Linux arm64, Windows arm64 | Native toolchain and compatible Qt/runtime when infrastructure is available | Secondary, unverified. |

See [Milestone 5 verification](DEVELOPMENT.md#milestone-5-verification) for
commands, warnings and runner limitations. The workflow asserts the runner
architecture, logs compiler/Qt versions, uses read-only repository permissions
and pins actions by commit. The Arch image is rolling; its package build
records installed versions in `.BUILDINFO`. Qt 6.8.3 on macOS and Windows is
the current CI input, not a release SDK recommendation.

## Packaging paths

- **Linux:** CMake installs via `GNUInstallDirs`, using the reverse-DNS desktop
  ID and hicolor icon. `gtk-launch` can discover a stage via `XDG_DATA_DIRS` and
  `PATH`. The generated Arch recipe pins an exact `git archive` of the app
  (including its vendored kit) by SHA-256, runs `check()` and stages `/usr`
  with `DESTDIR`. It depends on distro Qt; optional Qt Wayland enables native
  Wayland. AppImage and Flatpak are deferred.
- **macOS:** `MACOSX_BUNDLE`, a versioned plist and `.icns` define the bundle.
  Bundle IDs use hyphens in place of underscores to fit Apple's identifier
  syntax. Qt deploys its frameworks, plugins and QML through the CMake install
  script. CPack DragNDrop makes a DMG; the check mounts it read-only and
  launches the Cocoa app with SDK paths absent.
- **Windows:** The GUI executable has an icon and version resource. Qt
  stages DLLs, plugins and QML; CMake stages the app-local MSVC runtime.
  CPack creates the ZIP and NSIS wraps that same CMake stage in a per-user
  installer with a Start Menu shortcut and uninstall entry. The hosted check
  exercises the stage, extracted ZIP and installed payload in a disposable
  user and verifies removal of the files and registration. The GUI subsystem
  may suppress console output; verify PowerShell stdout/stderr separately when
  an app gains a user-facing CLI.

Clean startup verifies that a staged executable can render with the expected
QPA, QML modules and SVG plugin. Desktop identity, shortcut conventions,
theme changes, native dialogs and installer behavior still need platform
checks when applicable. Run each workflow on its named target before
claiming support.

## Before release

Record source and toolkit revisions, exact SDK/runtime and package contents.
Audit every shipped Qt module and plugin, their third-party notices and
applicable source/relinking requirements, plus the MSVC redistributable terms.
See [upstream sources and licensing](UPSTREAM_SOURCES.md). Supply the licenses
and any required source alongside the binaries before redistribution. Test on
clean target systems. Public macOS releases need an approved Developer ID,
notarization and stapling workflow; arm64 tooling can use ad hoc signatures for
local execution. Plan an approved Authenticode certificate and timestamping
for Windows. Keep credentials outside Git. CI artifacts are development
outputs; the workflow neither publishes a release nor uses signing credentials.
