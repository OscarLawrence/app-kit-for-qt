# image-converter

A compiled, local-first image preview, resize and conversion tool. Add local
images with **Open**, drag and drop, or `open PATH...`. Choose an output format
from the deployed Qt image plugins, set quality and optional maximum width or
height (preserving aspect ratio and never upscaling), and choose an output
folder or keep files next to their sources. The first image appears in a
preview. Tab to the input list and use Up/Down to browse a batch. Convert runs
a bounded background batch with progress, Cancel and Retry. Outputs are
written to a temporary sibling and committed with an atomic
non-overwriting rename. Existing destinations, symbolic links and paths that
would replace an input are refused; originals are never changed.

- Executable: `image-converter`
- Application ID: `dev.nativeappkit.ImageConverter`
- QML module: `ImageConverter.App`

## Android and iOS

Picked images are copied into private storage and converted there. **Export** on
a finished row writes one result where you choose. Originals are only read.
**Clear** removes the private copies, including results not yet exported.

## Command line

Commands reuse the same converter core under `QCoreApplication` and do not
need a display. Diagnostics go to stderr. Exit codes are 0 for success, 1 for
operation failure or partial results, and 2 for usage errors.

```sh
image-converter formats [--json]
image-converter convert --format png [--quality 0-100] [--width PX] [--height PX] \
  [--output-dir DIR] [--json] INPUT...
```

`--json` emits a versioned result (`schemaVersion` 1) to stdout. `formats`
reports the readable and writable formats from the deployed plugins. `convert`
reports each item, including failed or cancelled items, and partial counts.

## Build and run

Use CMake 3.25+, a C++20 compiler, Qt 6.12.1 (Quick, Quick Controls, Quick
Dialogs, Concurrent, SVG including its image plugin, and Qt Test for tests),
and Ninja or GNU Make. Point
`CMAKE_PREFIX_PATH` at your SDK in an ignored `CMakeUserPresets.json` if Qt is
not on CMake's default search path. With the SDK installed, configure and build
can run offline and do not require a separate Native App Kit checkout.

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
cmake --build --preset dev --target all_qmllint
```

Use `dev-make` in all commands and output paths if GNU Make is available in
place of Ninja. Launch `out/build/dev/image-converter` on Linux,
`out/build/dev/image-converter.app/Contents/MacOS/image-converter` on macOS, or
`out/build/dev/image-converter.exe` on Windows. Use the x64 MSVC developer environment and
matching Qt SDK on Windows; put its `bin` on `PATH` when developing. Configure
with `-DBUILD_TESTING=OFF` if you do not need Qt Test.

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
existing output directory. With a deployed bundle use `-platform cocoa` on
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
  PATH="$PWD/out/stage/bin:/usr/bin:/bin" gtk-launch dev.nativeappkit.ImageConverter
```

On Arch, commit the source you intend to package (including the toolkit
snapshot). The helper makes a tarball from `HEAD` and writes a copied PKGBUILD
with its SHA-256 into a new directory. Run `makepkg` as a regular user with
`base-devel`, CMake, Git, and the recipe's dependencies already installed:

```sh
cmake -P packaging/check.cmake -- prepare-arch out/arch
(cd out/arch && makepkg --noconfirm)
mkdir -p out/arch-unpacked
bsdtar -xf out/arch/image-converter-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
cmake -P packaging/check.cmake -- stage out/arch-unpacked/usr out/arch.png
```

The recipe runs CTest during `check()` and stages `/usr` using `DESTDIR`.
When changing version, update CMake and `pkgver` together and use the new
artifact name. Keep the emitted checksum with the exact source archive.

### macOS arm64

Use native Apple Clang and an arm64-capable Qt SDK. Qt deploys frameworks,
plugins and QML into the installed `.app`; its bundle ID is `dev.nativeappkit.ImageConverter`.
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
cmake -P packaging/check.cmake -- make-installer out/stage out/packages/image-converter-setup.exe 0.1.0
```

The unsigned NSIS installer is per-user. It adds a Start Menu shortcut and an
uninstall entry, and leaves app settings in place on uninstall. On a
disposable Windows user only, verify installation, startup and removal with
`cmake -P packaging/check.cmake -- test-installer out/packages/image-converter-setup.exe out/installer.png`.
This temporarily writes to the user profile and registry.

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
