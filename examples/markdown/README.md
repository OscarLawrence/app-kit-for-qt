# Markdown

A local Markdown editor with live Qt rendering. Open a file or start writing,
use **Find** to search the source, and switch between **Editor** and **Preview**
in a narrow window. Wider windows show both side by side. The preview renders
headings, lists, emphasis, code and other Qt-supported Markdown; raw HTML is
not executed, images are shown as alt text, and links are inert.

- Executable: `markdown`
- Application ID: `dev.nativeappkit.Markdown`
- QML module: `Markdown.App`

## Edit and save

The editor accepts local UTF-8 files up to 512 KiB, with or without a BOM.
Unchanged text saves byte-for-byte, and undoing back to the last saved text
clears the unsaved indicator. Edited files keep their BOM and use the first
line-ending style in the source (LF, CRLF or CR), so editing a mixed-ending
file normalizes its endings. New files use LF. NUL, Unicode paragraph
separators (U+2029) and invalid UTF-8 are rejected.

**Save** replaces the original atomically after checking its bytes for
external changes. A changed, missing or unreadable file blocks replacement
and keeps your edits. If you opened through a symbolic link, choose a new
filename. **Save As** creates a new file without overwriting an existing one.
On Unix the new file starts with the temporary file's owner-only permissions.
External-change detection happens at save time and is not a filesystem lock.
On New, Open or Close, choose **Save**, **Discard** or **Cancel** when prompted.
Escape and cancelled or failed picks leave the draft intact.

| Action | Common shortcut (Qt uses platform bindings) |
|---|---|
| New / Open | Ctrl+N / Ctrl+O |
| Save / Save As | Ctrl+S / Ctrl+Shift+S |
| Undo / Redo | Ctrl+Z / Ctrl+Shift+Z or Ctrl+Y |
| Find in source / Next / Previous | Ctrl+F / Enter or F3 / Shift+F3 |
| Close find or cancel the unsaved prompt | Escape |
| Close | Ctrl+W |

On Android and iOS, **Import** reads a document and **Export** writes one; there
is no Save As. Your text is kept in a private draft that survives the app being
closed by the system. An export is not atomic.

## Check a file without a display

```sh
markdown open "Field Notes.md"          # optional path; opens the GUI
markdown check --json "Field Notes.md"
```

`check` validates size and encoding against the same rules as Open. It does
not parse Markdown syntax or write the file. JSON results contain
`schemaVersion: 1`, `valid`, and `bytes` on success. Exit codes: `0` valid,
`1` unreadable or unsupported input, `2` incorrect arguments. File errors go
to stderr. The installed Windows GUI executable's console behavior is
unverified.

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
place of Ninja. Launch `out/build/dev/markdown` on Linux,
`out/build/dev/markdown.app/Contents/MacOS/markdown` on macOS, or
`out/build/dev/markdown.exe` on Windows. Use the x64 MSVC developer environment and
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
the app with `--capture out/editor.png --theme dark --size 320x360` in an
existing output directory. To capture a fixture, add `open "Field Notes.md"`.
With a deployed bundle use `-platform cocoa` on
macOS or `-platform windows` on Windows when capturing.

## Package

This app has been verified on Linux x86-64 with Qt 6.12.1. The packaging
recipes below are available for the other desktop targets; this app's
macOS and Windows builds and packages have not been verified.

The [CI workflow](.github/workflows/build.yml) uses Arch Linux x86-64 on
`ubuntu-24.04`, macOS arm64 on `macos-15`, and Windows x64 on `windows-2022`.
The macOS and Windows jobs use Qt 6.12.1. The pinned kit does not compile
with Qt 6.8.3 on those jobs. CI outputs are development artifacts.

### Linux x86-64

Linux packages use system Qt. With the stage above and GTK's `gtk-launch`,
test launcher discovery without a user install:

```sh
XDG_DATA_DIRS="$PWD/out/stage/share:/usr/local/share:/usr/share" \
  PATH="$PWD/out/stage/bin:/usr/bin:/bin" gtk-launch dev.nativeappkit.Markdown
```

On Arch, commit the source you intend to package (including the toolkit
snapshot). The helper makes a tarball from `HEAD` and writes a copied PKGBUILD
with its SHA-256 into a new directory. Run `makepkg` as a regular user with
`base-devel`, CMake, Git, and the recipe's dependencies already installed:

```sh
cmake -P packaging/check.cmake -- prepare-arch out/arch
(cd out/arch && makepkg --noconfirm)
mkdir -p out/arch-unpacked
bsdtar -xf out/arch/markdown-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
cmake -P packaging/check.cmake -- stage out/arch-unpacked/usr out/arch.png
```

The recipe runs CTest during `check()` and stages `/usr` using `DESTDIR`.
When changing version, update CMake and `pkgver` together and use the new
artifact name. Keep the emitted checksum with the exact source archive.

### macOS arm64

Use native Apple Clang and an arm64-capable Qt SDK. Qt deploys frameworks,
plugins and QML into the installed `.app`; its bundle ID is `dev.nativeappkit.Markdown`.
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
cmake -P packaging/check.cmake -- make-installer out/stage out/packages/markdown-setup.exe 0.1.0
```

The unsigned NSIS installer is per-user. It adds a Start Menu shortcut and an
uninstall entry, and leaves app settings in place on uninstall. On a
disposable Windows user only, verify installation, startup and removal with
`cmake -P packaging/check.cmake -- test-installer out/packages/markdown-setup.exe out/installer.png`.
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
