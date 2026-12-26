# App Kit for Qt 0.2.0

A development kit that turns an application brief into a tested C++20 and Qt
Quick project. It is for people who build apps with their own Qt installation.
It is an independent project, not affiliated with The Qt Company.

Version 0.2.0 is a maintenance release. It renames one toolkit header, allows an
intermittent Qt test warning in all window tests and moves two pinned CI actions
to Node.js 24.

## Changes in 0.2.0

- **Breaking change for toolkit includes:** the header `document.h` is now
  `document_io.h`. It no longer collides with an app file named `Document.h` on
  macOS and Windows. Apps that include `document.h` must change the include
  name and update their vendored toolkit.
- All window tests and the generated template now allow the intermittent Qt
  animation timer warning `QUnifiedTimer::stopAnimationDriver: driver is not
  running`, as Image Converter already did.
- `actions/checkout` (v5.1.0) and `actions/upload-artifact` (v6.0.0) in the
  workflows now run on Node.js 24. `ilammy/msvc-dev-cmd` stays on v1.13.0
  because it has no newer release.

## Supported

- Generating desktop projects with the CLI or the `make-qt-app` skill.
- Building, testing and staging them with **Qt 6.12.1**, CMake 3.25+ and a C++20
  compiler on Linux x86-64 (verified locally and in hosted CI), and on macOS
  arm64 and Windows x86-64 (verified only on hosted runners).

Android and iOS generation is **experimental**. Other Qt versions and
architectures are untested. See the
  [support matrix](PLATFORM_SUPPORT.md#support-in-020).

## Known limitations

- **iOS Simulator:** Markdown import intermittently fails; the File Provider
  reports a missing file and the cause is unknown.
- **iOS devices:** nothing has been installed or launched on a device. There is
  no signed archive, IPA or TestFlight build.
- **Distributing your app:** no platform is cleared for public binary
  distribution by this project. Packages are unsigned. Read
  [licensing](LICENSING.md) first.
- **Accessibility:** controls have names, keyboard access and visible focus in
  tested layouts. No screen reader has been tried, and no conformance is
  claimed.
- **Desktop interaction:** macOS and Windows checks cover startup and automated
  tests, not interactive use or clean consumer machines. Native file dialogs,
  drag and drop and portals are only partly verified.
- **Translations:** only Counter has catalogs, and they are not verified.

## Installing, upgrading, removing

Download the executable for your host, `SHA256SUMS` and `notices.tar.gz` into
one directory, or run the CLI from a checkout. Check the download with
`sha256sum --check --ignore-missing SHA256SUMS` after extracting the notices, or
compare the SHA-256 by hand. On Linux and macOS, make the file executable with
`chmod +x`. The executables are not signed, so macOS and Windows may warn or
block them.

- **Skill:** `install-skill` never overwrites. To upgrade, remove the
  `make-qt-app` directory and install again. To remove it, delete the directory.
- **Generated apps:** they do not depend on the CLI and are not changed by an
  upgrade. Updating their vendored toolkit is a reviewed manual step described
  in each app's README. An app that includes `document.h` must change the
  include to `document_io.h` when it takes the 0.2.0 toolkit.
- The CLI writes only the directories you name and keeps no settings.

## Privacy

The CLI, toolkit and generated starter contain no networking or telemetry. Build
tools that you run, such as Gradle for Android, may download dependencies.
