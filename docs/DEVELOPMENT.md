# Development and verification

Links to runs under `OscarLawrence/app-kit` point to an earlier private
repository and are not publicly readable.

## App Kit desktop workflow

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
cmake --build --preset dev --target all_qmllint
cmake --install out/build/dev --prefix out/stage/counter
```

Use `dev-make` and `out/build/dev-make` if Ninja is missing. The build requires Qt Quick and Quick Controls, Qt Test when `BUILD_TESTING=ON`, and the Qt SVG image format plugin at runtime for the embedded mark. The staged executable (`out/stage/counter/bin/counter` on Linux) uses the system Qt runtime. Keep `CMakeUserPresets.json` available for per-machine options. On macOS/Windows use the matching Qt SDK paths (e.g. `CMAKE_PREFIX_PATH` in a user preset) and a native compiler environment. Multi-config builds must name the configuration for build/test/install. Install into `out/` by default; only install into a real user prefix at the user's request.

Register tests with CTest and keep `BUILD_TESTING=OFF` viable without Qt Test as a runtime dependency. Separate core and GUI tests when their application initialization differs. Use temporary paths and explicit `QSettings` test storage, rather than relying solely on `HOME` redirection (especially for Windows registry/macOS native preferences). Keep true headless CLI tests separate from UI tests using Qt offscreen. UI tests load the actual module, collect QML warnings, use `QSignalSpy` for notification assertions and `QTest` for key/click events. Prefer readiness conditions (`QTRY_*`) over fixed sleeps, with bounded timeouts. Review visual output separately. Record the command, environment, counts, warnings, failures and screenshots inspected in status/handoff.

## Generator and snapshot workflow

- The CLI is Go (`cmd/app-kit-for-qt`; templates and snapshot embedded by `assets.go`). `go test ./...` covers it and the generated CMake helpers, and needs CMake. `tools/scaffold/app-kit-for-qt` builds and runs it from the checkout; `tools/build-cli.sh [output] [version]` builds the distributable executables into `out/dist`.
- `app-kit-for-qt new <slug> --display-name ... [--parent PATH] [--app-id ID] [--qml-uri URI] [--license proprietary|mit] [--copyright-holder NAME]` (`tools/scaffold/native-app-kit` still forwards to it) writes under an existing parent (default: current directory). Use lowercase ASCII letters/digits and single hyphens for the slug, starting with a letter. App IDs use at least three dot-separated identifiers and QML URIs at least two; use ASCII letters, digits and underscores and start each segment with a letter. Both default to a namespace plus the slug with hyphens replaced by underscores (`dev.nativeappkit` and `App`, respectively). Set explicit IDs and URIs when the defaults are unsuitable. Windows device names and Qt/kit module namespaces are rejected. The display name is single-line Unicode with no control characters or surrounding whitespace.
- Generation and skill installation stage in a private sibling directory, then publish with an exclusive directory rename (Linux `renameat2`/`RENAME_NOREPLACE`, macOS `renamex_np`/`RENAME_EXCL`, Windows rename). They fail safely if that operation is unavailable on the filesystem/platform. Use `install-skill --skills-dir PATH` against an existing skills directory. The resulting skill can run without this checkout.
- Refresh the archive from a clean Git checkout with `go run ./cmd/pack-snapshot --ref <full-commit-or-release-tag> --version <version>`. Optionally pass `--source <clean-checkout>` to read a separate checkout while writing the payload here. Pin the version and confirm the resolved commit, review changes to `kit/` and `LICENSE` at the source revision, and run `tools/scaffold/app-kit-for-qt verify-snapshot` before committing `tools/scaffold/snapshot/{kit.zip,manifest.json}`. Commit the archive and its manifest together. An interrupted refresh with mismatched files fails verification; rerun the packer. Test the payload from a new generated project before replacing an app's entire vendored directory in a reviewed change.

## Changes after 0.1.0 verification

2026-12-26, Omarchy x86-64, Go 1.27.5, Qt 6.12.1, Ninja from
`out/m5/ninja/usr/bin`. Local only; nothing was pushed or run on hosted
runners. Commits `b2dae69` (source) and the snapshot update that follows it.

- **Baseline:** `go test ./...` passed, and the desktop `dev` configure, build
  and CTest 4/4 passed.
- **Source change:** renamed `kit/core/document.h`/`.cpp` to `document_io.h`/
  `.cpp` and updated kit, tests, mobile probe and Markdown/Image Converter
  includes and `kit/CMakeLists.txt`. Added the Qt animation timer warning
  `QUnifiedTimer::stopAnimationDriver: driver is not running` to the
  `failOnWarning` allowlists in Counter, Focus, Markdown and the template.
  Updated `actions/checkout` to v5.1.0 and `actions/upload-artifact` to v6.0.0
  (both `node24` per their `action.yml`); `actions/setup-go` v7.1.0 already uses
  `node24`, and `ilammy/msvc-dev-cmd` v1.13.0 is the latest release and still
  uses `node20`.
- **After the change:** `go test ./...` passed; `dev` configure, build, CTest
  4/4 passed; `go run ./cmd/pack-snapshot --ref b2dae69f... --version
  0.1.0-git.b2dae69` wrote 33 files and `verify-snapshot` verified them. A new
  generated project built and passed CTest 2/2. The three reference apps'
  vendored kit was replaced from the snapshot, and each `package` preset
  configure, build and CTest 2/2 passed; every window test also passed 10 of 10
  repeated runs (Focus, Markdown, Image Converter). Vendored manifests and
  files match the snapshot digest for all three apps.
- **Not verified:** the header collision fix on a case-insensitive file system
  (macOS, Windows), the action updates (hosted runners), QML lint and screenshots
  (no QML or UI change), and any Windows/macOS/Android/iOS build.
- **Owner decisions:** the owner approved the push, hosted runs, version `0.2.0`
  (because the header rename changes a toolkit API), tag and publish, and the
  repository description. See [0.2.0 release verification](#020-release-verification).

## 0.2.0 release verification

2026-12-26, Omarchy x86-64, release commit `794c9db`.

- **Release checks** on `794c9db`: `go test ./...`, `verify-snapshot` (33 files
  at `0.1.0-git.b2dae69`), `dev` configure, build, CTest 4/4, `all_qmllint`
  and install passed without warnings. Focus, Markdown and Image Converter
  passed the `package` preset, CTest 2/2, `all_qmllint`, install and stage
  check.
- **Hosted runs** on `794c9db`, approved, all passed:
  [`build.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/52004498065),
  [`cli.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/52004529997)
  and
  [`reference-apps.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/52004533083).
  The first `cli.yml` and `reference-apps.yml` attempts lost their macOS arm64
  jobs to hosted runner capacity limits and were cancelled in the queue without
  a runner; the repeated jobs passed. With Go 1.26.0 the three `cli.yml` hosts
  gave identical checksums. Warnings: MSVC C4702 in Qt headers and
  `qmltooling` debugging plugins in the Windows package. No Node.js 20
  deprecation warning appeared.
- **Tagged build:** `tools/build-cli.sh out/dist v0.2.0` with Go 1.26.0 gave
  identical files from the checkout and a fresh clone of the tag.
- **Published:** the
  [GitHub release](https://github.com/OscarLawrence/app-kit-for-qt/releases/tag/v0.2.0)
  has the three executables, `SHA256SUMS` and `notices.tar.gz`. The downloaded
  files match the checksums; the Linux executable reported `v0.2.0` and passed
  `verify-snapshot`. The downloaded macOS and Windows files were not run. The
  repository description is set.

## 0.1.0 release verification

2026-12-26, Omarchy x86-64, release commit `2ad80b4`.

- **Fresh clone** of `f243f3e`, before the release document edits:
  `go test ./...`, `verify-snapshot`, `dev` configure, build, CTest 4/4, lint
  and install passed without warnings. Focus, Markdown and Image Converter
  passed the `package` preset, CTest 2/2, lint, install and stage check; their
  captures were inspected. `go test ./...` passed again after the edits.
- **Hosted runs** on `2ad80b4`, approved, all passed:
  [`build.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51924094858),
  [`cli.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51924094238)
  and
  [`reference-apps.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51924096489).
  With Go 1.26.0 the three hosts and a local build gave identical checksums.
  One Focus state test is skipped on Windows (Unix directory permissions).
  Warnings: MSVC C4702 in Qt headers, `qmltooling` debugging plugins in Windows
  packages, Node.js deprecation and CRLF notices. All 22 captures were inspected.
- **Tagged build:** `tools/build-cli.sh out/dist v0.1.0` with Go 1.26.0 gave
  identical files from the checkout and a fresh clone of the tag.
- **Published:** the
  [GitHub release](https://github.com/OscarLawrence/app-kit-for-qt/releases/tag/v0.1.0)
  has the three executables, `SHA256SUMS` and `notices.tar.gz`. The downloaded
  files match the checksums; the Linux executable reported `v0.1.0` and passed
  `verify-snapshot`. The downloaded macOS and Windows files were not run.

## Milestone 17 verification

2026-12-26, Omarchy x86-64, Go 1.27.5, CMake 4.5.1, Qt 6.12.1, Ninja 1.13.2 from
`out/m5/ninja/usr/bin`. Nothing was pushed, run on hosted runners, signed or
published during the local work below; the approved hosted runs followed.

- **Baseline** before editing: `go test ./...`; `dev` fresh configure, clean
  build, CTest 4/4, lint and install passed.
- **Final source:** `go test ./...`; `dev` and `dev-make` fresh configure, clean
  build, CTest 4/4, lint and install passed without warnings.
- **Clean environment:** the built Linux CLI in `bwrap` with home and checkout
  hidden and no network: skill install, `doctor`, `new` (MIT, named holder),
  `dev` and `package` builds, CTest 2/2, lint, stage check, `--release` license
  check, then skill removal and reinstall. The README getting-started commands
  passed from a fresh clone.
- **Reproducibility:** `tools/build-cli.sh` gave identical checksums from two
  clones, including one configured to convert to CRLF. Same host and Go
  toolchain only; `cli.yml` compares hosts and has not run.
- **Reference apps:** vendored kit matches the snapshot; `package` preset,
  lint and stage check passed for all three. Focus and Markdown CTest 2/2.
  Image Converter failed 4 of 100 window-test runs on a Qt animation timer
  warning; after allowing that exact message, 0 of 200.
- **Screenshots** inspected: probe, Focus, Markdown and Image Converter in
  light, dark and compact layouts. The compact format box clipped its text and
  was widened; rebuilt, tested and inspected.
- **Workflows:** `actionlint` 1.7.11 passed.
- **Disclosure review:** pattern search of all history found no private keys,
  access tokens or credential files. History does contain the owner's commit
  email and old local home paths. No networking code in the kit, templates or
  CLI.

Not verified: any macOS or Windows run of these changes, an Android or iOS
build or a screen reader.

### Hosted runs 51870320617, 51870354922 and 51870357650

Approved push of `50d5b7d` and manual runs; all passed. The owner also approved
enabling GitHub private vulnerability reporting, which the API reports enabled.

- [`build.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51870320617):
  Linux x86-64, macOS arm64 and Windows x86-64 passed `go test`, a generated
  probe's build, tests, lint and stage check, and the Arch, DMG, ZIP and
  installer checks.
- [`cli.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51870354922):
  with Go 1.26.0, all three hosts built identical checksums for the three
  executables, and each ran its own: `version`, `verify-snapshot`, skill install
  and `new`.
- [`reference-apps.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51870357650):
  the three apps passed on macOS and Windows, CTest 2/2 each. One Focus state
  test is skipped on Windows because it needs Unix directory permissions.

Warnings: MSVC C4702 inside Qt headers; 12 `qmltooling` debugging plugins in
Windows packages; Node.js deprecation notices from the pinned actions; and Git
CRLF notices when the Windows job commits the generated probe. All 22 captures
were inspected.

## Milestone 16 verification

2026-12-25, Omarchy x86-64, Go 1.27.5, CMake 4.5.1, Qt 6.12.1, Ninja from
`out/m5/ninja/usr/bin`. Evidence is in ignored `out/m16/`.

The baseline before editing passed: `dev` CTest 4/4, lint, install, Python
scaffold 9/9 and 33 snapshot files. Before the Python generator was removed, 20
accepted and rejected invocations gave byte-identical projects and the same
success or failure from both implementations. The CMake license check and the
Python one produced the same SBOM for one staged starter, apart from ordering
and the document digest.

Final source: `go test ./...` passed, also from a fresh clone. `dev` and
`dev-make` fresh configure, clean build, CTest 4/4, `all_qmllint` and install
passed without compiler warnings. The three reference apps passed the `package`
preset, CTest 2/2, lint, stage capture and license check with the CMake helpers.
No tracked `.py` file remains. `actionlint` 1.7.11 passed all workflows.

**Isolated run.** The Linux executable from `tools/build-cli.sh`, in a `bwrap`
sandbox with the checkout and Python hidden and no network: installed the skill;
from the installed copy ran `doctor` and `new`; then `dev` and `package` builds,
CTest 2/2, lint, stage capture, license check including `--release` (MIT, named
holder), and an Arch package with its own check and capture. All passed with no
warnings. The capture was inspected.

**Android.** A `desktop,android` project built its debug APK with only loopback
networking, using the existing Gradle cache, and passed `platforms/smoke.cmake`
on the API 36 x86-64 emulator. The screenshot was inspected.

The isolated runs found two `doctor` errors, both fixed: Arch keeps `qtpaths`
outside `PATH`, and `JAVA_TOOL_OPTIONS` output hid the `javac` version.

**Not verified** after the hosted runs below: the macOS and Windows executables
that `tools/build-cli.sh` cross-compiles have not been run (the CLI ran there
only when built on the runner); `ios.yml` and `reference-apps-ios.yml` have not
run since their Python steps were replaced; the reference apps have no new
Android builds.

### Hosted run 51854059576

Approved push of `e960592`; `build.yml` failed.

- **Linux:** `go test` failed because `go build` could not read Git metadata in
  the container checkout. The test and the checkout script now pass
  `-buildvcs=false`.
- **Windows:** `go test` passed, including the generated license check. Build,
  CTest 2/2 and lint of the probe passed, then `check.cmake stage` timed out
  waiting for a rendered window. The likely cause is that CMake starts children
  with a hidden window; the app is now started through PowerShell. This fix has
  not run on Windows.
- **macOS:** no hosted runner was assigned.

### Hosted runs 51857394223, 51858022394 and 51858026621

Approved, all at `553f8d6`, all passed.

- [`build.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51857394223):
  Linux x86-64, macOS arm64 and Windows x86-64 ran `go test`, generated a probe
  with the CLI, and passed build, CTest, lint and the CMake stage check, plus
  the Arch, DMG, ZIP and installer checks. This confirms the Windows launch fix.
- [`generated-ios.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51858022394):
  installed the skill, generated from the installed executable, built for the
  iOS Simulator and passed `smoke.cmake`.
- [`reference-apps.yml`](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51858026621):
  the three reference apps passed on macOS and Windows with the CMake checks.

The captures from all three runs were inspected.

## Milestone 13 verification

2026-12-25, Omarchy x86-64, CMake 4.5.1, Qt 6.12.1, Ninja from
`out/m5/ninja/usr/bin`. Evidence is in ignored `out/m13/`. The baseline before
editing passed (`dev-make` CTest 4/4, scaffold 4/4, 18 snapshot files).

Final source, `dev-make` and `dev`: fresh configure, clean build, CTest 4/4,
`all_qmllint` and install passed with no compiler warnings. Scaffold 7/7 on
Python 3.15.3 and 3.14.10; `native-app-kit verify-snapshot` (the legacy name)
verified 18 files.

Generated probes under `out/m13/`, using the generated README commands:

| Check | Result |
|---|---|
| `package` preset, CTest, `all_qmllint` | CTest 2/2, no warnings |
| Stage, `check.py stage`, `licenses.py check --sbom` | Passed; 12 files, SBOM written |
| `--release` with the placeholder holder | Failed as intended |
| `--release`, MIT with a named holder | Passed |
| Arch `prepare-arch` and `makepkg` (runs CTest and the check) | Passed; extracted package: 13 files, notices present, capture rendered |
| Seeded `Qt6VirtualKeyboard.dll` in an extracted package | Failed as intended |

The classifier was also run over the 111-file Windows ZIP listing retained
from hosted run 51631512068. It first left `qml/NativeAppKit/Controls/qmldir`
unknown; after the fix all files are classified. That ZIP has 12 `qmltooling`
plugins, which `--release` would reject. This used file names only.

Not run locally: Windows and macOS (see the hosted runs below), Android or iOS builds (no sources they use changed), and a third-party
SPDX validator. The linked-library list comes from `ldd` and omits runtime QML
plugins.

### Hosted runs 51689763609 and 51690485233

Approved pushes to the renamed `OscarLawrence/app-kit-for-qt`. Run
[51689763609](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51689763609)
passed Linux and Windows and failed macOS: the check did not recognise Qt's QML
plugins, deployed flat in `Contents/PlugIns/`. They are now recognised when a
bundled Qt `qmldir` declares them. Run
[51690485233](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51690485233)
at `cf3ee91` passed all three jobs, including stage, DMG, ZIP and installer
checks on the generated probe. Windows warned about 12 `qmltooling` plugins;
macOS had no warnings. `--release` was not run on either.

## Milestone 12 verification

2026-12-24, Omarchy x86-64, GCC 16.2.1, CMake 4.5.1, Qt 6.12.1, on `main`
from `af6be41`. Local evidence is in ignored `out/m12/`. The baseline before
editing passed: `dev-make` CTest 3/3, lint, stage, scaffold 4/4 on Python
3.15.3 and 3.14.10, and 18 snapshot files.

### Desktop

For `dev-make` and `dev` (Ninja from `out/m5/ninja`):

```sh
cmake --preset <preset> --fresh
cmake --build --preset <preset> --clean-first --parallel 4
env -u DISPLAY -u WAYLAND_DISPLAY QT_FORCE_STDERR_LOGGING=1 \
  COUNTER_CAPTURE_DIR=out/m12/final/<preset> \
  ctest --preset <preset> -V --output-on-failure --no-tests=error
cmake --build --preset <preset> --target all_qmllint
cmake --install out/build/<preset> --prefix out/m12/final/stage/<preset>
```

Both passed CTest 4/4 (`counter.state` 5, `counter.window` 5, `probe` 8,
`kit.toolkit` 8; zero skips) and lint; the Counter desktop entry validated.
The three Counter captures are byte-identical to the baseline. The two
offscreen `propagateSizeHints()` warnings recurred. Probe captures at 720×480
and 360×640 were inspected. Scaffold 4/4 on both Pythons, `verify-snapshot`,
a `NAK_WITH_OMARCHY=OFF`/no-tests build and a forced-`IOS` host build of
`counter` passed. The host has no LinguistTools, so desktop probe catalogs
were not built. `ios.yml` run blocks passed `bash -n`; `actionlint` is not
installed.

### Android emulator

API 36 x86-64, `swangle`, the isolated `counter-m10` AVD, debug APK signed
with the disposable local key. Release APK and AAB for both apps built for
`arm64-v8a` and `x86_64`; APKs passed 16 KiB `zipalign`; Android
`all_qmllint` passed.

| Check (probe) | Result |
|---|---|
| Keyboard | Cursor stays above it; first Back closes it. Needed the physical-pixel conversion. `show_ime_with_hard_keyboard` was set on the AVD. |
| Resume/kill | Draft restored after `am kill` in a new process. A word still being composed was saved on Home after the input-method commit fix. |
| Permission | Both answers from a fresh install: deny leaves the note usable; allow schedules. |
| Reminder | Delivered about ten seconds later with the process killed. |
| Export/import | SAF export (229 bytes), then overwrite of the same document with 9 bytes, exact content; import read it back. Picker cancel reported. |
| Layout | Compact tabs, two panes in landscape, font scale 2.0 (capped 1.75), dark, German, Arabic/RTL mirroring. |
| Back | Returns from the second pane, closes from the first (host test; on device from the first). |
| Counter | Two taps, `count=2` saved, relaunch. |

Light-theme navigation-button icons render white on this emulator image even
with `LIGHT_NAVIGATION_BARS` set; its system Settings app does the same.

### Hosted iOS run 51677068106

Approved manual run
[51677068106](https://github.com/OscarLawrence/app-kit/actions/runs/51677068106)
at `d32dcbe`. `ios-device-build` passed: the kit's `.mm` files and the probe
compiled for `iphoneos`, unsigned. `ios-simulator` built both apps and passed
Counter's install/launch checks and three XCUITests; inspected launch, dark,
Arabic/RTL and landscape captures. The job then failed generating the probe
test project, because the workflow did not create its output folder. **No
probe UI test ran.** The folder and an earlier probe launch capture were added
to `ios.yml` afterwards; that change has not run. Evidence is under
`out/hosted/51677068106/`.

### Hosted iOS run 51679430892

Approved Simulator-only run
[51679430892](https://github.com/OscarLawrence/app-kit/actions/runs/51679430892)
at `efaa4eb`. Counter passed again. The probe ran on iOS for the first time:
`testRightToLeftAndRotation` passed and four tests failed, so the job failed.
Screenshots show both permission prompts handled, the denied and scheduled
states, and the reminder banner. Two causes: the status labels, empty at start,
were missing from the iOS accessibility tree; and XCTest `typeText` found no
keyboard focus in Qt's text input (a keyboard introduction also covered one
run). Afterwards the labels became hidden while empty and the tests tap
on-screen keys. Neither change has run on iOS. Keyboard reveal, draft restore,
export and import are still unverified there. After the change, dev-make CTest
passed 4/4 and `all_qmllint` passed.

### Hosted iOS run 51682507757

Approved Simulator-only run
[51682507757](https://github.com/OscarLawrence/app-kit/actions/runs/51682507757)
at `6ccefee`. Counter passed. Probe: keyboard entry and draft restore, the
allowed background reminder and RTL/rotation passed; status labels are now
accessible. Denial worked and export reported success, but two tests failed in
the system picker: the save view has no Cancel button and the open view starts
on an empty Recents list. Inspected screenshots also showed two defects. The
window stayed panned up under the keyboard, hiding the tabs, because the page
measured the keyboard from a rectangle that Qt shifts by its own pan. The
export was named `Untitled`, since only Android set a default name. Afterwards
`AdaptivePage` measures from the keyboard height on iOS and keeps 24 points
below the cursor, iOS sets the same default name, and the tests navigate the
picker and check that import restores the exported text. None of this has run
on iOS. Desktop dev-make CTest passed 4/4 and `all_qmllint` passed. On the
phone, after 30 returns the cursor stayed above the keyboard with the tabs in
place.

### Hosted iOS run 51685119507

Approved Simulator-only run
[51685119507](https://github.com/OscarLawrence/app-kit/actions/runs/51685119507)
at `63487ed` passed: Counter's three UI tests and all five probe tests
(keyboard and draft restore after termination, denied reminders with a
cancelled export, a reminder delivered in the background, export and import
round trip, RTL with rotation). Inspected screenshots show the tabs and status
bar in place with the keyboard open, the export named `note` (10 bytes) and the
imported text restored, plus large text, RTL and two-pane landscape. The device
build was skipped; it last passed at `d32dcbe`, and only QML and UI tests
changed since.

Closeout at the same code: scaffold tests 4/4 on both Python versions,
`verify-snapshot` 18 files and the `android` release preset build passed.

### ARM64 phone

Fire 6, API 34, German, dark mode, font scale 1.0, three-button navigation;
debug probe from the Milestone 12 source. Passed: layout and system bars,
keyboard with the cursor kept visible, draft saved and restored after `am kill`,
permission denial and grant, a reminder delivered with the process gone, export
(53 bytes), overwrite of that file with 4 bytes, import with the replace
confirmation, picker cancel. Saving under an existing name created
`name (1).txt`; choosing the existing file asked to replace it. The test files
were removed. Not exercised: saving a half-composed word on leaving (this
keyboard committed at once).

With the owner's approval the phone's dark mode, font scale and rotation and
the probe's language were then changed and restored. Light theme (dark
navigation icons, so the white icons seen on the emulator are specific to that
image), font scale 2.0 in portrait and landscape, the two-pane landscape layout
and Arabic/RTL in both orientations passed on inspected screenshots.
Evidence is under `out/m12/phone/`.

Not verified: API 28–29, third-party or cloud document
providers, grant revocation and failed export on a device (host fakes only),
and reminders across reboot.

## Milestone 11 verification (in progress)

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, GCC 16.2.1, CMake 4.5.1,
GNU Make 4.4.1 and Qt 6.12.1 on local branch `m11`, based on `084fc5b`
(Milestone 10 handoff), plus two approved hosted macOS runs. The Android
checkpoint is included and its guards are preserved. Local evidence is under
ignored `out/logs/m11-s2-final-*.log`, `out/logs/m11-s2-host-ios-*.log` and
`out/m11-session2/final/` in the worktree; hosted evidence is under ignored
`out/hosted/51657020942/` and `out/hosted/51642485106/` in the worktree
(older copy under repository `out/m11/final-hosted/evidence.txt`).

- iOS source support: root CMake treats `ANDROID` and `IOS` together as
  mobile targets, requires Qt 6.12.1 exactly with Quick, Quick Controls and
  SVG there, defaults `BUILD_TESTING` to off and rejects host tests on
  mobile targets. `nak_capture` is skipped on both mobile platforms. Counter
  has an explicit `IOS` branch using `ios_main.cpp`, `OUTPUT_NAME "Counter"`,
  bundle name/identifier/version, `XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY
  "1,2"` and `XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"`,
  imports the SVG plugin and compiles the single-size 1024×1024 opaque RGB
  `examples/counter/ios/Assets.xcassets/AppIcon.appiconset/AppIcon-1024.png`
  catalog generated from `examples/counter/ios/AppIcon.svg`. `CMAKE_AUTOUIC`
  is off because the project has no `.ui` files and Xcode's AUTOUIC treated
  `kit/qml/ui_language.h` as a generated UI header. `ios_main.cpp` restores
  the count from private INI storage, commits on each change and on leaving
  the active state, and injects the shared theme and language. `Counter`
  has an initial-count constructor (negative values clamp to zero);
  `Main.qml` treats Android and iOS as mobile, sets
  `Qt.Window | Qt.ExpandedClientAreaHint | Qt.NoTitleBarBackgroundHint` on iOS
  so Qt gives edge-to-edge geometry and the default status bar style, and
  gives the Count button `Accessible.name`. `ThemedWindow.qml` paints its
  `background` with the theme background color. Root
  `qt_standard_project_setup` declares `I18N_TRANSLATED_LANGUAGES de ar`, so
  Qt writes `CFBundleLocalizations` into `Info.plist` without the earlier
  manual-plist warnings. Root presets keep `android` and add `ios-simulator`
  and `ios-device` Xcode presets using `$NAK_IOS_QT/macos` as `QT_HOST_PATH`
  and the split Qt 6.12.1 iOS packages at `$NAK_IOS_QT/ios_simulator_arm64`
  and `$NAK_IOS_QT/ios_device`. See
  [ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md).
- Linux host verification on final source `01baa6b` (desktop source matches
  tested `461ac8d`):

  ```sh
  cd out/m11/worktree
  mkdir -p out/m11-session2/final/{captures,tmp,stage}
  export TMPDIR="$PWD/out/m11-session2/final/tmp"
  unset QML_IMPORT_PATH QML2_IMPORT_PATH
  cmake --preset dev-make --fresh
  cmake --build --preset dev-make --clean-first --parallel 3
  env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
    QT_FORCE_STDERR_LOGGING=1 \
    COUNTER_CAPTURE_DIR="$PWD/out/m11-session2/final/captures" \
    ctest --preset dev-make -V --output-on-failure --no-tests=error
  cmake --build --preset dev-make --target all_qmllint
  cmake --install out/build/dev-make --prefix out/m11-session2/final/stage
  desktop-file-validate \
    out/m11-session2/final/stage/share/applications/dev.nativeappkit.Counter.desktop
  python3 tests/scaffold_tests.py -v
  /usr/bin/python3 tests/scaffold_tests.py -v
  python3 tools/scaffold/native-app-kit verify-snapshot
  cmake -S . -B out/build/host-ios-smoke-s2 -G 'Unix Makefiles' \
    -DIOS=ON -DBUILD_TESTING=OFF
  cmake --build out/build/host-ios-smoke-s2 --target counter --parallel 3
  ```

  All commands exited 0. Fresh `dev-make` configure reported only the two
  optional `WrapVulkanHeaders` misses and the local
  `Qt LinguistTools unavailable: Counter builds with source strings` note;
  no compiler or QML diagnostics and no I18N language-code warning. CTest
  passed 3/3 (`counter.state` 5 passes, `counter.window` 5 and
  `kit.toolkit` 7; 17 total, zero skips). QML lint, install and
  `desktop-file-validate` passed. The regenerated captures
  (`normal-mouse.png`, `compact-keyboard.png`, `compact-rtl-long.png`) are
  byte-identical to the baseline captures (SHA-256 `1063c50b…`, `5dd06f9b…`,
  `6eb1f72b…`). Scaffold passed 4/4 on Python 3.15.3 and 3.14.10;
  `verify-snapshot` verified all 18 files at `0.1.0-git.7530b84`. The
  forced-`IOS` host build compiled `ios_main.cpp` and linked `Counter`
  against host Qt; it is a syntax/compile check, not an iOS build. Logs:
  `out/logs/m11-s2-final-{configure,build,test,lint,install,desktop,scaffold,scaffold-314,snapshot}.log`
  and `out/logs/m11-s2-host-ios-{configure,build}.log`; captures:
  `out/m11-session2/final/captures/`.

### Hosted iOS verification (run 51657020942)

Approved private run [51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
at `01baa6bb24c1510801dfd883801abf1f56879dfb` (branch `m11`) completed with
both jobs successful on `macos-15-arm64` image `20261215.0602`: macOS
15.8.3 (24H241), Xcode 16.4 (16F6), iPhoneOS/iPhoneSimulator 18.5 SDK
(22F76), and iPhone 17 Pro simulator `364BE462-64FB-4DF8-8207-68405537E436`
on runtime iOS 26.2. The workflow pinned aqt
`4c759852b1108cc801d8e24979136b895b5155d4`, Qt 6.12.1 macOS desktop
`clang_64`, `ios_simulator_arm64` and `ios_device`, and CI-only XcodeGen
2.49.1 (MIT, `https://github.com/yonaskolb/XcodeGen/releases/download/2.49.1/xcodegen.zip`,
SHA-256 `85a9fc411a8d0c1679093b9cd56f6cc4d6b360758eb8a0819cc730e10730f63b`;
downloaded into ignored `out/tools/`, not vendored). Commands used:
temporary `push: branches: [m11]` trigger in `.github/workflows/ios.yml` and
temporary restriction of `build.yml` to `main` so only iOS ran,
`git push origin m11`, `gh run list --branch m11`, `gh run watch
51657020942 --exit-status`, `gh run view 51657020942 --log
>out/logs/m11-s2-run5.log` and `gh run download 51657020942
-D out/hosted/51657020942`. Both temporary workflow triggers were restored
before the docs commit.

| Job | Result |
|---|---|
| `ios-simulator` | Passed all steps. `Counter.app` built for arm64 and plist checks passed: `CFBundleLocalizations: ['de', 'ar']`, `CFBundleDevelopmentRegion` `en`, nested `CFBundleIcons.CFBundlePrimaryIcon.CFBundleIconName` `AppIcon`, `Assets.car` present, `CFBundleIdentifier` `dev.nativeappkit.Counter`, display/executable/name `Counter`, version `0.1.0`, iPhone/iPad family, minimum iOS 18. `assetutil` listed phone and pad `AppIcon` 1024×1024 opaque RGB renditions from `AppIcon-1024.png`. Seeded `count=7`, installed, launched, backgrounded/relaunched, and UI tests ran through the XcodeGen `bundle.ui-testing` project (`CounterUITests`, no target app, `CODE_SIGNING_ALLOWED=NO`). Install/launch/background/restart/dark checks and all three XCUITests passed. Artifacts include `ios-info.plist.txt`, `ios-icon-assets.txt`, `ios-app-contents.txt`, `ios-simulator-arch.txt`, `ios-counter-ini*.txt`, `ios-uitest-*.log`, `ios-simulator-*.png` and XCUITest attachment screenshots. |
| `ios-device-build` | Passed all steps. Unsigned arm64 `Counter.app` built for `iphoneos` with `-DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED=NO`; plist platform `iPhoneOS`, bundle id/display name/version, iPhone/iPad family, minimum iOS 18, `CFBundleLocalizations: ['de', 'ar']`, `CFBundleDevelopmentRegion` `en`, nested `CFBundleIconName` `AppIcon`, `Assets.car`; `assetutil` listed phone/pad 1024 opaque icon renditions. No device install, signing, archiving or launch. |

Simulator UI test evidence (`out/hosted/51657020942/ios-simulator/`):

- `testTapIncrementAndBackgroundSave` passed with `Total count: 7`, the
  `Count` button visible and hittable, and zero keyboards/text fields. Tapping
  Count showed `Total count: 8`; `ios-counter-ini-after-tap.txt` and
  `ios-counter-ini-restart.txt` both contained `count=8` (seed was `count=7`).
  `ios-tapped-count-8.png` OCR shows `Total count` and `8`;
  `ios-home-screen.png` (1206×2622) contains the cyan app icon component
  (188×188 at 649,573), showing the home-screen icon.
- `testSystemLanguageRtl` passed. English launch showed `Counter` and `Count`
  hittable; relaunch with `-AppleLanguages (ar)` and `-AppleLocale ar_SA`
  showed `العدّاد` and `أضف واحدًا` (both hittable), zero keyboards, and the
  cyan mark moved from x=75 to x=1041 in the 1206-wide capture, confirming
  RTL mirroring. Captures: `ios-language-en.png`, `ios-rtl-ar.png`.
- `testRotationSafeAreaAndKeyboard` passed. Rotating to `landscapeLeft`
  changed the app window frame to 874×402 and the Count button frame to
  702×48 at (86,309); the button stayed hittable inside the window with
  left/right margins above 8 and bottom margin `402 - 357 = 45 > 8`, and zero
  keyboards/text fields. Tapping Count in landscape showed `Total count: 8`;
  `ios-counter-ini-rotation.txt` contained `count=8`.
  `ios-landscape-safe-area.png` is the XCUITest attachment (1206×2622 pixels
  with EXIF orientation 8; auto-orient renders 2622×1206 and OCR shows
  `Counter`, `Total count`, `7`). XCUITest's `app.frame` stayed portrait
  (402×874) after rotation while the window and button frames rotated, so
  the test checks rotation and margins against `app.windows.firstMatch.frame`.
- Counter has no editable fields; the tests assert zero keyboards and zero
  text fields on launch, after taps, in RTL and in landscape (no on-screen
  keyboard can appear). Keyboard presentation/dismissal for a text control
  is not exercised.
- All attachments were exported with `xcrun xcresulttool export attachments`
  in an `if: always()` step; the YAML and every run block passed Ruby YAML
  parsing and `bash -n` locally.

Warnings and notes in the passing run: No CMake I18N
`Failed to resolve language code` warnings (root `I18N_TRANSLATED_LANGUAGES`
fixed them). The device configure emitted a Qt package CMake warning that
`Qt6QmlAssetDownloaderPrivate` was not found because `Qt6TaskTree` was
missing; Xcode emitted libtool empty-archive warnings for Qt QML resource
libraries. GitHub reported Node.js 20 action deprecation annotations and a
macOS arm64 capacity notice. No compiler or linker errors.

Iterations before the passing run (all on branch `m11`, each pushed only the
iOS workflow):

- [51652233788](https://github.com/OscarLawrence/app-kit/actions/runs/51652233788)
  at `461ac8d`: builds and icon compilation succeeded; both jobs failed my
  new plist check because `CFBundleIconName` lives under
  `CFBundleIcons.CFBundlePrimaryIcon`. Fixed in `920cbf5`; run
  [51652790264](https://github.com/OscarLawrence/app-kit/actions/runs/51652790264)
  passed the device job and failed UI-project generation because the
  XcodeGen archive was unzipped twice. Fixed in `b5c4cb7`.
- [51653635169](https://github.com/OscarLawrence/app-kit/actions/runs/51653635169)
  at `b5c4cb7`: tap and RTL tests passed; rotation timed out waiting for
  `app.frame` to become landscape. Run
  [51655793263](https://github.com/OscarLawrence/app-kit/actions/runs/51655793263)
  at `36f8a77` exported attachments and logged `app.frame` 402×874 beside a
  landscape 874×402 window frame; the PNG buffer stayed 1206×2622 with EXIF
  orientation 8. Fixed in `01baa6b` with window-frame assertions, and
  51657020942 passed.

### Hosted iOS verification (run 51642485106)

Earlier approved private run [51642485106](https://github.com/OscarLawrence/app-kit/actions/runs/51642485106)
at `b1a4a0b2c0c7a3d511e5af7cb22de0fecd779379` (branch `m11`) completed with
two successes on runner `macos-15-arm64` image `20261215.0602.1`: macOS
15.8.3 (24H241), Xcode 16.4 (build 16F6) and the iPhoneOS/iPhoneSimulator
18.5 SDK (22F76). The workflow pinned aqt
`4c759852b1108cc801d8e24979136b895b5155d4` and installed Qt 6.12.1 macOS
desktop `clang_64`, `ios_simulator_arm64` and `ios_device` under `out/qt`.
Logs, run JSON and downloaded artifacts are under `out/hosted/51642485106/`;
artifact hashes and metadata are in `out/m11/final-hosted/evidence.txt`.

| Job | Result |
|---|---|
| `ios-simulator` | Configured with the `ios-simulator` Xcode preset and built `Counter.app` for arm64. Plist checks passed: `dev.nativeappkit.Counter`, display/executable/name `Counter`, short and bundle version `0.1.0`, iPhone and iPad family, minimum iOS 18. Installed on the available iPhone 17 Pro simulator (`364BE462-64FB-4DF8-8207-68405537E436`), seeded `Library/Preferences/Native App Kit/counter/counter.ini` with `count=7`, launched, sent to background by opening Preferences, resumed, terminated and cold-restarted, then captured in dark appearance. Logs and artifacts: `ios-info.plist.txt`, `ios-simulator-arch.txt` (`arm64`), `ios-container-files.txt`, `ios-counter-ini.txt` (`count=7`), and four 1206×2622 PNG captures. |
| `ios-device-build` | Configured with the `ios-device` preset and `-DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED=NO`, built unsigned `Counter.app`; binary architecture `arm64`; plist platform `iPhoneOS`, bundle id and display name `Counter`, version `0.1.0`, iPhone/iPad family, minimum iOS 18. Artifacts: `ios-device-arch.txt`, `ios-device-info.plist.txt`. No install, signing, archiving or launch. |

Inspected all four captures (`ios-simulator-launch.png`, `resume.png`,
`restart.png`, `dark.png`): each shows the SVG mark, `Counter` heading,
`Total count`, count `7`, the `Count` button and no desktop keyboard hint.
The first three use the light palette; `dark.png` uses the dark tokens.
Launch and cold-restart captures show count 7 restored from the seeded
private file; after backgrounding the file still contained `count=7` (the
seed value, so the readback alone does not prove a new write). Simulator
tap increment and background commit of a changed count were not exercised.
Warnings and notes were only libtool empty-archive warnings for Qt QML
resource libraries, Node 20 action annotations and a macOS arm64 capacity
notice. No compiler or linker error.

Earlier iOS runs found and fixed three issues:

- [51639596315](https://github.com/OscarLawrence/app-kit/actions/runs/51639596315)
  at `6bdfb43`: both jobs failed during Qt provisioning. The pinned aqt
  revision `7e5a5c3d95cf962cfc2f36c86ffa0d2c07f1a0d4` did not know Qt 6.12's
  split iOS archives and requested
  `ios/qt6_6121/qt6_6121/Updates.xml`. Pinned the newer aqt revision that
  supports `ios_simulator_arm64` and `ios_device`.
- [51640442456](https://github.com/OscarLawrence/app-kit/actions/runs/51640442456)
  at `10243c9`: both Xcode builds failed in AutoUic because
  `kit/qml/ui_language.h` looked like a generated UI header; disabled
  AUTOUIC and widened the nested `.app` search.
- [51641222756](https://github.com/OscarLawrence/app-kit/actions/runs/51641222756)
  at `fee9c37`: both jobs passed, but the plist showed display name
  `counter` and only count 0 persistence. Set the iOS product name to
  `Counter`, seeded count 7, added background-save, restart and dark checks,
  and verified the result in run 51642485106.

The earlier pushes to `m11` also triggered the `Build, test and package`
workflow for the generated desktop probe; this review followed the CI rule by
restricting `build.yml` temporarily and running only `ios.yml`, then
restoring both workflow triggers. The workflow is manual-dispatch only after
this docs commit; dispatch works after merge to `main` or with a temporary
branch trigger.

Not verified and remaining Milestone 11 work: real device install and launch
with approved provisioning, a signed reproducible Xcode archive,
IPA/TestFlight distribution, and keyboard presentation/dismissal for a text
input (Counter has no editable field). Device provisioning, signing
credentials and store distribution remain outside scope unless approved.
Do not mark Milestone 11 complete without device and archive evidence.

### Re-verification after merging Milestone 10 (2026-12-24)

`main` at `0b0d9a9` (Milestone 10 complete) was merged into `m11`. The
conflicts were the root CMake AUTOUIC comment and the status, platform and
handoff documents. On the merged tree, on the Linux host:

- `dev-make --fresh` build, CTest 3/3, `all_qmllint`, stage install and
  `desktop-file-validate` passed (`out/logs/m11-s3-merged-desktop.log`).
- `python3 tests/scaffold_tests.py -v` (3.15.3) and the `/usr/bin/python3`
  run (3.14.10) passed 4/4; `verify-snapshot` verified 18 files.
- `android --fresh` built the APK and AAB, and `out/build/android-smoke` the
  debug APK, using `out/m10/qt-sdk/6.12.1` and Ninja from `out/m5/ninja`
  (`out/logs/m11-s3-android.log`).
- The debug APK on the API 36 x86-64 emulator (headless, read-only AVD,
  `swangle`) passed install, cold launch, two taps to 2, hot resume in the
  same process, `count=2` in `files/settings/counter.ini`, force-stop/cold
  restart showing 2, and dark appearance. Captures are under
  `out/m11-s3-android/`. The ARM64 phone, the AAB split install and the
  German catalog were not rechecked.
- A forced-`IOS` host build (`-DIOS=ON`) compiled `ios_main.cpp` and linked
  `Counter`.
- Approved hosted run [51660520343](https://github.com/OscarLawrence/app-kit/actions/runs/51660520343) at `b8cccbd` (merged tree plus
  temporary triggers) passed both iOS jobs on `macos-15-arm64` image
  `20261215.0602.1` with Xcode 16.4: the three XCUITests (tap and background
  save, Arabic/RTL, rotation and safe areas) and the unsigned arm64 device
  build. Saved counts were 7 seeded and 8 after tap, restart and rotation.
  Simulator screenshots were inspected. Evidence is under
  `out/hosted/51660520343/`. The desktop workflow was not run.

## Milestone 10 verification

Started on clean `main` at `d6598cc` (ahead of `origin/main` by two)
on Linux x86-64, GCC 16.2.1, system Qt 6.12.1, CMake 4.5.1 and GNU Make
4.4.1. All local outputs are in ignored `out/m10/` and `out/build/`.

### Desktop baseline and retest

Before editing, ran:

```sh
mkdir -p out/m10/baseline/{captures,tmp}
export TMPDIR="$PWD/out/m10/baseline/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/m10/baseline/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/m10/baseline/stage
desktop-file-validate out/m10/baseline/stage/share/applications/dev.nativeappkit.Counter.desktop
python3 tests/scaffold_tests.py -v
/usr/bin/python3 tests/scaffold_tests.py -v
python3 tools/scaffold/native-app-kit verify-snapshot
```

Configure, build, CTest 3/3 (16 Qt Test passes, zero skips), QML lint,
staging and desktop metadata validation passed. Inspected
`normal-mouse.png`, `compact-keyboard.png` and `compact-rtl-long.png`: the
SVG, count, focus outline and RTL layout were visible. Scaffold passed 4/4
on Python 3.15.3 and 3.14.10; all 18 files at `0.1.0-git.7530b84` verified.
Logs: `out/m10/baseline/{counter,scaffold}.log`.

After editing, repeated configure, build, CTest and lint with `dev-make`
and `dev` (`PATH="$PWD/out/m5/ninja/usr/bin:$PATH"`, Ninja 1.13.2), using
`out/m10/desktop` and `out/m10/ninja` as the evidence directories. Also ran
staged install and desktop metadata validation in both directories.
Both passed CTest 3/3 (16 Qt Test passes, zero skips); their three
captures matched the pre-edit captures byte-for-byte. The existing two
optional `WrapVulkanHeaders` misses, missing LinguistTools and two offscreen
`propagateSizeHints()` warnings recurred. There were no compiler or QML
diagnostics. Repeated the scaffold commands with the same results
(`out/m10/scaffold-final.log`).

`bash out/m10/host-entry-smoke.sh` also built `android_main.cpp` as a Linux
native executable in an isolated source copy (Make, `BUILD_TESTING=OFF`,
`NAK_WITH_OMARCHY=OFF`). It mapped on a private headless Sway compositor,
received Tab and two Space inputs from `wtype`, wrote `[General]` / `count=2`
to the isolated XDG config directory, and rendered count 2 again in a new
process after `SIGKILL`. Inspected `out/m10/host-entry/{cold,restarted}.png`.
The first attempt's window readiness check did not match Sway's JSON
formatting; a `jq` predicate for the actual process ID fixed the check.
Sway reported missing `swaybg`; the app logs were empty. This exercised the
entry point and restart behavior on Linux.

### Android provisioning

The [pinned workflow](ANDROID.md) defines the toolchain, debug test path,
API and ABI choices and release gates. This host has readable and writable
`/dev/kvm`. Verified the downloaded Platform Tools archive against the
Google repository catalog (`sha1sum -c`) and ran
`out/m10/sdk/platform-tools/adb version`: 37.0.4-17106620.

The Qt 6.12.1 Linux host, ARM64 and x86-64 archives were located with
`aqtinstall` `3.3.1.dev79`. The three `aqt install-qt` commands from the
workflow were run with `-k -d "$PWD"` in separate download directories.
`ftp.fau.de` returned `Read timed out` for host ICU, ARM64 Qt Tools and
x86-64 Qt Declarative. A retry with `-c "$PWD/out/m10/aqt.ini"` (15 s
connection, 180 s response) and `--base
https://mirror.accum.se/mirror/qt.io/qtproject/` returned `IncompleteRead`
for target archives. Resumable archive acquisition is under `out/m10/`;
the initial and retry logs are `qt-{host,arm64,x86}*.log`.

With `NAK_ANDROID_QT="$PWD/out/m10/qt/6.12.1"`,
`ANDROID_SDK_ROOT="$PWD/out/m10/sdk"` and the extracted Ninja on `PATH`,
`cmake --preset android -B out/m10/configure-preflight --fresh` failed
because `android_arm64_v8a/lib/cmake/Qt6/qt.toolchain.cmake` was still
missing. CMake also printed the consequent Ninja/compiler diagnostics
(`out/m10/configure-preflight.log`).

### Android native build and emulator boot

The resumable downloads verified the complete Qt archive set against Qt's
SHA-256 files; `out/m10/extract-qt-verified.py` extracted the archives to
`out/m10/qt-sdk/6.12.1/` and ran aqt's relocation for the three kits. NDK
r30, the SDK platform/tools, the emulator, AOSP image and bundletool matched
the catalog digests in [the toolchain lock](ANDROID.md). The NDK `clang++`
reported Clang 21.0.0 (r574158c). Verified Gradle 9.5.1 against the SHA-256
in Qt's wrapper and put the ZIP in the isolated wrapper cache.

```sh
source out/m10/android-env.sh
export NAK_ANDROID_QT="$work/qt-sdk/6.12.1"
cmake --preset android --fresh
cmake --build --preset android --target counter_prepare_apk_dir --parallel 3
cmake --build --preset android --target all_qmllint --parallel 3
```

The first build exposed Qt's AutoUIC interpreting the C++ `ui_language.h`
as generated from `language.ui`; this Qt Quick project disables AutoUIC.
The next build exposed the need for the Android entry point to link directly
to `Qt6::Qml`. Both changes were applied and the desktop `dev` and `dev-make`
configure/build/CTest 3/3/QML lint retest passed (`desktop-uic-retest.log`).
Android linked `libcounter_arm64-v8a.so` and `libcounter_x86_64.so`;
NDK `llvm-readelf -h` verified ELF64 AArch64 and x86-64 shared objects.
`android-counter-deployment-settings.json` recorded both ABIs, API 28/36/36
(minimum/target/compile) and Build Tools 37.0.0. The Qt Android platform
and SVG image plugins were in the native stage for both ABIs. Android QML
lint passed. Qt's secondary configure reported unused
`QT_USE_ANDROID_TARGET_BUILD_DIR` on the fresh configure. Logs:
`out/m10/cross-build{,-r2,-r3}.log`, `native-stage.log`, `android-lint.log`.

The default Android build initially reached APK creation and failed with
`JAVA_HOME is set to an invalid directory` while the pinned JDK was still
downloading. The native stage target exited 0 independently of Gradle.

`out/m10/sdk/emulator/emulator -accel-check` reported usable KVM v12.
`bash out/m10/emulator-smoke.sh` created an isolated AVD against API 36
revision 2, launched with `-port 5564 -no-window -no-snapshot -no-audio
-gpu swiftshader -accel on`, and used a private `adb` server on port 5038.
The guest reached `sys.boot_completed=1`, reported SDK `36` and ABI
`x86_64`, and shut down cleanly. The emulator logged its metrics opt-out
notice, non-ext4 Quickboot disablement, missing initial update timestamp,
and protected range and shutdown Wi-Fi diagnostics (`emulator-boot.log`).
No app was installed in this boot check.

### Android packages and app smoke

The complete Azul archive matched its catalog SHA-256; `java -version`
reported Zulu 21.48.17, OpenJDK `21.0.10+7-LTS`. With the isolated environment
and Qt SDK above, ran:

```sh
cmake --build --preset android --target apk --parallel 3
cmake --build --preset android --target aab --parallel 3
cmake --preset android -B out/build/android-smoke --fresh -DQT_ANDROID_DEPLOYMENT_TYPE=DEBUG
cmake --build out/build/android-smoke --target apk --parallel 3
bash out/m10/inspect-packages.sh
```

Gradle 9.5.1 and AGP 9.2.1 built the three artifacts below, retained in
`out/m10/packages/`. The first AAB copy step matched multiple Gradle
intermediates and both build variants; the workflow now selects
`build/outputs/bundle/release/android-build-release.aab`. AGP warned that
the `package` namespace attribute in Qt's source manifest is ignored,
and the Android secondary configure reported unused
`QT_USE_ANDROID_TARGET_BUILD_DIR`. The final package identity was correct.
Logs: `out/m10/{package-android,debug-apk,package-inventory,release-signatures}.log`.

| Artifact | Bytes | SHA-256 |
|---|---:|---|
| `counter-unsigned.apk` | 90,082,213 | `ad6f8be8f54445da072aed7fa64226d98f9ef7360b3dbfdfe02f4cba6d842082` |
| `counter-unsigned.aab` | 33,523,404 | `c6231d849dc3fc85e28ab5ce7e00232ca15fa04ab24400359bb43858f003838e` |
| `counter-debug.apk` | 91,433,816 | `8e62b5d67c8e1c1762177f99827f69073932d005b6b9d148925d23794c98d678` |

`unzip -tq`, `aapt2 dump badging`, `bundletool validate` and
`bundletool dump manifest --module=base` passed. The packages identify
`dev.nativeappkit.Counter` v0.1.0/code 1 (minimum API 28, target/compile
API 36). The APK and AAB layouts carry both native ABIs, Qt Core/Gui/QML/
Quick/Controls/SVG, QML plugins, the Qt Android activity/platform plugin
and the SVG image plugin. Exact inventories are the `*.contents` files
beside the packages. Qt's generated manifest declares network state,
internet and legacy external-storage permissions; Counter uses its private
settings directory and has no app networking or external-storage workflow.
`zipalign -c -P 16 4` passed against the unsigned APK. `apksigner verify`
rejected the unsigned APK and verified the locally debug-signed APK;
`jarsigner -verify` reported the release AAB unsigned.

Ran `bash out/m10/test-counter-emulator.sh` and
`NAK_TEST_GPU=swangle bash out/m10/test-counter-emulator.sh` against the
isolated AVD (1,080×2,340, 420 dpi, API 36 x86-64, private adb server port
5038). The first `-gpu swiftshader` run installed and persisted normally
but showed triangle clipping on the SVG, panel and button. The same
packages rendered correctly using `-gpu swangle` (ANGLE on Mesa Vulkan)
without app changes. Inspected the cold, tapped, resumed, restarted and
AAB split captures under `out/m10/emulator-counter-swangle/`.

ADB streamed the debug APK successfully, then `am start -W` cold-launched
`org.qtproject.qt.android.bindings.QtActivity`. `uiautomator dump` exposed the
Count button bounds; two `input tap` actions advanced the tally from 0 to 2.
`run-as dev.nativeappkit.Counter find . -name counter.ini` located
`./files/settings/counter.ini`, and reading it returned `count=2`. Home and
relaunch preserved PID 1831 and count 2; `am force-stop` and `am start -W`
created PID 2194 and rendered count 2 from disk. The AAB local path built
`.apks` with bundletool 1.18.3 and the approved disposable debug key, then
`bundletool install-apks --device-id=emulator-5564` installed the base,
English, `x86_64` and `xxhdpi` splits. The split build cold-launched with the
complete SVG and count 0 on a fresh install. Counter emitted no QML, loader
or settings errors. Android logged an ashmem deprecation, the expected
task-to-front notice on resume, and a debugger message on the release
split. Evidence: `out/m10/counter-emulator-swangle.log`, `*.png` and
process-filtered logs. The first bundletool run extracted temporary splits
in the system temp directory; passing `-Djava.io.tmpdir` moved the rerun under `out/m10/tmp/`.

### Physical ARM64 phone

With the user's USB authorization, ran `bash out/m10/test-counter-phone.sh
"$serial"` against the only authorized physical adb target on the private
server at port 5039. The Fire 6 reported Android 14 (API 34) and
`arm64-v8a,armeabi-v7a,armeabi`; `dumpsys package dev.nativeappkit.Counter`
confirmed `primaryCpuAbi=arm64-v8a` and no secondary ABI. `adb install`
streamed the same debug APK used by the emulator; `am start -W` returned a
cold launch in 1,958 ms. The first UI automation lookup assumed the English
Count label; the phone correctly loaded the German catalog and exposed
`Weiterzählen` as the accessibility name. Re-ran the script with
`NAK_PHONE_CONTINUE=1` and the German button name, keeping the installed
fixture.

Tapped twice, confirmed `./files/settings/counter.ini` contained `count=2`,
and verified Home/resume kept PID 17946. Force-stop/relaunch changed it to
18498 (698 ms cold sample) and rendered count 2. Inspected the cold, tapped,
resumed and restarted 720×1,436 app-area captures under
`out/m10/phone-counter/`; the dark palette, complete SVG and translated
labels rendered correctly on hardware. The process logs contained no QML,
loader or settings errors. Command output:
`out/m10/counter-phone-{test,retry,abi}.log`. Removed the scratch XML from
the phone, closed the private adb server and left the debug app installed.

One physical ARM64 device (API 34) and one x86-64 emulator (API 36, ANGLE)
are verified. API 28 and other device/API combinations, physical ARM64
splits, Play delivery and production signed updates remain unverified.

After the device checks, reran `cmake --preset <preset>`, `cmake --build
--preset <preset> --parallel 3`, `ctest --preset <preset> -V
--output-on-failure --no-tests=error`, `cmake --build --preset <preset>
--target all_qmllint` and staged install/`desktop-file-validate` for
`dev-make` and `dev`. Both passed 3/3 tests (16 Qt Test passes each, no
skips). Repeated both scaffold suites (4/4 each), verified all 18 files, and
rechecked the unchanged Milestone 9 archive SHA-256. Logs:
`out/m10/final-{desktop,scaffold}.log`.

The user approved a disposable debug key under `out/m10/` for the
emulator, phone and local AAB split installation. No production signing,
publishing, push, system packages or user configuration changes.

## Milestone 9 verification

Linux x86-64 on Omarchy 4.6.1, GCC 16.2.1, Qt 6.12.1, CMake 4.5.1,
GNU Make 4.4.1 and Ninja 1.13.2 (existing extraction at
`out/m5/ninja/usr/bin`). Started clean at `9af3b55`. All evidence is under
ignored `out/m9/` except the versioned source candidate (`out/release/`).

- Ran the [documented Counter baseline](#milestone-6-verification) with
  `COUNTER_CAPTURE_DIR="$PWD/out/m9/baseline"` and stage
  `out/m9/baseline/stage`: clean `dev-make` build, CTest 3/3 (16 Qt Test
  passes, no skips), QML lint, install and `desktop-file-validate` passed.
  Inspected normal, compact keyboard and compact RTL captures. Scaffold
  passed 4/4 with both Python 3.15.3 and 3.14.10; `verify-snapshot` passed all
  18 files, and the archive contents matched the original Git blobs and all
  three vendors (`source-provenance.log`).
- Ran `cmake --preset package`, `cmake --build --preset package --parallel 3`,
  `ctest --preset package -V --output-on-failure --no-tests=error`,
  `cmake --build --preset package --target all_qmllint`,
  `cmake --install out/build/package --prefix "$dest/stage"` and
  `python3 packaging/check.py stage "$dest/stage" "$dest/stage.png"`
  for all standalone references, with isolated HOME, TMPDIR and XDG paths.

  | Reference | CTest (Qt Test passes including setup/cleanup) | Inspected captures |
  |---|---|---|
  | Focus | 2/2 (16 state, 7 window) | Compact focus, dark completion, extracted stage |
  | Markdown | 2/2 (12 state, 8 window) | Light split, compact Find, conflict, extracted stage |
  | Image Converter | 2/2 (12 state, 9 window) | Compact keyboard focus on row 12, compact bounds of 20,000, dark progress with legible disabled options, partial failure, extracted stage |

  Zero skips. An initial one-Tab expectation in the Image Converter regression
  failed; the final test checks the actual tab chain and verifies that Down
  can scroll to the last row. Used the final layout test capture
  `image-converter/captures/compact-keyboard-files.png` to verify the outline.
  Existing Focus tests exercised persisted durations and cold restart;
  Markdown exercised byte preservation, undo and conflict handling; Image
  Converter exercised preserved originals, cancellation/retry and no-overwrite.
- For each reference and the probe, created an isolated standalone Git
  checkout, committed the app inputs, and ran
  `python3 packaging/check.py prepare-arch out/arch`,
  `(cd out/arch && MAKEFLAGS=-j3 makepkg --noconfirm)`,
  `bsdtar -xf out/arch/<app>-0.1.0-1-x86_64.pkg.tar.zst -C out/unpacked` and
  `python3 packaging/check.py stage out/unpacked/usr <capture.png>`.
  The first Image Converter scratch copy put files at incorrect paths;
  recreated it with tar extraction stripping the two path components.
  The four final source checksums, `makepkg check()` runs (2/2 each),
  extractions and 520×360 startup captures passed. Also repeated startup
  from the archived M5.1 Linux package using the current system Qt.
- Created a source preflight with the
  [versioned archive command](RELEASE_NOTES.md#produce-the-local-source-archive)
  at `9af3b55`. Installed the skill from the extracted archive with
  `python3 tools/scaffold/native-app-kit install-skill --skills-dir "$skills"`.
  In a `bwrap --unshare-net` namespace exposing the OS tools, installed skill
  and project output, generated `release-probe` with
  `new release-probe --display-name "Release Probe" --app-id org.example.ReleaseProbe
  --qml-uri Release.Probe --parent /projects`. The generated workflow matched
  the repository workflow. Built in a second `bwrap --unshare-net` namespace
  exposing only the system SDK/tools, Ninja, fonts and generated project;
  no source archive, skill bundle or kit checkout was available. Ran the
  same package preset/build/CTest/lint/install/stage commands above. Both
  tests passed (six Qt Test passes, zero skips); inspected stage and Arch
  captures. See the [final hosted retest](#final-hosted-native-retest-run-51631512068)
  for archive provenance.
- Launched the staged probe via `gtk-launch org.example.ReleaseProbe` on
  private headless Sway with `QT_QPA_PLATFORM=wayland`,
  `WLR_BACKENDS=headless`, `WLR_RENDERER=pixman` and
  `WLR_LIBINPUT_NO_DEVICES=1`. One sample took 282 ms from activation to the
  app ID appearing in `swaymsg -t get_tree -r` with `shell: xdg_shell`.
  Used `wtype` for Tab and Space, `grim` for `wayland/probe.png` (inspected
  Active and visible focus) and `swaymsg '[app_id="org.example.ReleaseProbe"]'
  kill` to close it. The host logged missing `swaybg`; Qt logged one
  unexpected `wl_keyboard.leave` during virtual keyboard input.
- With no display and `QT_QPA_PLATFORM=invalid`, staged `--help` and
  `--version` passed for all five binaries; Markdown `check --json` accepted
  a 36-byte CRLF fixture and Image Converter `formats --json` reported
  22 readable/17 writable formats. `convert --json --format webp --width 200
  --quality 80 --output-dir <dir> <input.png>` produced 200×138 WebP and
  `cmp` confirmed the original was unchanged. One local sample of
  `--capture … --size 520x360` through PNG save took 80–100 ms per binary.
  This measures an empty software-rendered window on this host, not cold
  startup on clean machines or throughput on large inputs.

The typical optional `WrapVulkanHeaders` and missing Counter LinguistTools
diagnostics recurred. Counter RTL and Focus offscreen runs emitted the
expected `This plugin does not support propagateSizeHints()` warnings.
The final builds and lint had no compiler or QML diagnostics. See
`out/m9/{baseline.log,scaffold.log,probe/isolated.log,probe/arch.log}`,
the app `retest*.log` and `arch*.log`, and `entry-points/`.

### Final hosted native retest (run 51631512068)

Resumed on clean `main` at `21c9a6f` after the user approved the remaining
Milestone 9 actions. Compared with source candidate `5314d0b`, only
`docs/HANDOFF.md` differs; the generator, toolkit snapshot, workflow and
reference app sources are identical. The source archive remains unchanged
at `5314d0b90ae04f63a37b197b7a2500afb9b7b821`; `sha256sum -c` still passed
(`817476e0fe1aee6e59afca256153992dfa1e5f0d2713fffa5df42db762d6789a`).

Before editing, reran the Counter baseline into
`out/m9/final-baseline/{captures,stage}`: fresh `dev-make`, build, CTest
3/3 (`counter.state` 4, `counter.window` 5, `kit.toolkit` 7 Qt Test passes;
16 total, zero skips), `all_qmllint`, install and `desktop-file-validate`
passed. Scaffold passed 4/4 on Python 3.15.3 and 3.14.10, and
`verify-snapshot` verified all 18 files at `0.1.0-git.7530b84`. Logs:
`out/m9/final-baseline/{baseline,scaffold}.log`.

Rechecked `origin` (`https://github.com/OscarLawrence/app-kit.git`),
`gh repo view OscarLawrence/app-kit` (`PRIVATE`, `ADMIN`) and
`gh api repos/OscarLawrence/app-kit/actions/permissions` (`enabled: true`,
`allowed_actions: all`) before pushing `21c9a6f` (`0e8fa42..21c9a6f`) to the
private repository. GitHub Actions
[run 51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
completed with three successes. The workflow generated a `packaging-probe`
from the same pinned snapshot on each runner. Logs, the run JSON, per-job
logs and downloaded artifacts are under `out/hosted/51631512068/`
(`run.log`, `run.json`, `jobs.txt`, per-job `*.log` and `*.clean.log`,
`artifacts/`); downloaded artifact hashes and the Windows ZIP listing are in
`out/m9/final-hosted/evidence.txt`.

| Job and runner image | Toolchain | Result |
|---|---|---|
| Linux x86-64, `ubuntu-24.04` image `20261129.29.1`, Arch `base-devel` container | GCC 16.2.1, CMake 4.5.2, Ninja 1.13.2, Qt 6.12.1 (`qt6-base 6.12.1-2`, `qt6-declarative 6.12.1-1`, `qt6-svg 6.12.1-1`) | Scaffold 4/4. Release build, CTest 2/2 (`starter.state` and `starter.window`, 3 Qt Test passes each, zero skips), QML lint, stage desktop validation and 520×360 stage capture passed. Arch source SHA-256 validation passed, `makepkg check()` passed 2/2 with no skips, archive extraction and extracted-package startup/capture passed. |
| macOS arm64, `macos-15` image `20261215.0602.1`, macOS 15.8.3 (24H241) | Apple Clang 17.0.0, CMake 4.5.1, Ninja 1.13.2, Qt 6.12.1 from pinned aqt `3.3.1.dev79` with `qttasktree` | Scaffold 4/4. Configure found Qt TaskTree and built. CTest 2/2 (3 passes each, zero skips). QML lint, install, `plutil -lint` and `otool -L` (only `@loader_path`, `/usr/lib/` and `/System/Library/` dependencies) and clean Cocoa stage-bundle capture passed. CPack made `packaging-probe-0.1.0-macOS-arm64.dmg` (37,096,747 bytes). After moving `out/qt` to `out/qt-hidden`, stage capture was repeated; the DMG mounted read-only (`disk5`), plist and dependency checks passed, the mounted app rendered a capture, and `hdiutil detach` reported `disk5 ejected`. |
| Windows x86-64, `windows-2022` image `20261213.394.1`, Windows Server 2022 `10.0.20348` | MSVC 19.44.35230.0 (toolset 14.44.35207), CMake 3.31.6, Ninja 1.13.2, Qt 6.12.1 `win64_msvc2022_64` from pinned aqt `3.3.1.dev79` with `qttasktree`, NSIS v3.10 | Scaffold 4/4. Qt provisioning, configure and all 91 build steps passed. CTest 2/2: `starter.state` passed (3 passes) and `starter.window` passed (3 passes, zero skips) with `QT_QPA_FONTDIR` and no font warning. QML lint, install and stage capture passed; the stage check verified app-local `Qt6Core.dll`, `Qt6Qml.dll`, `Qt6Svg.dll` and `vcruntime140.dll` and app/vendor notices. CPack made `packaging-probe-0.1.0-win64.zip` (38,167,731 bytes); the extracted ZIP rendered a capture. NSIS built `packaging-probe-0.1.0-win64-setup.exe` (26,309,183 bytes). The per-user check installed silently under `%LOCALAPPDATA%\Programs\org.example.Packaging_Probe`, verified the Start Menu shortcut and uninstall registry entry, rendered a capture from the installed payload, then ran the silent uninstaller and confirmed removal of the payload directory, shortcut and uninstall key. Smoke runs cleared the launch `PATH` to `System32`, kept only `SYSTEMROOT`, `WINDIR`, `LOCALAPPDATA`, `APPDATA` and `USERPROFILE`, and used the deployed app-local Qt and MSVC DLLs; the provisioned SDK directory still existed at `D:/a/app-kit/app-kit/out/qt` on the runner. |

Warnings and diagnostics: Linux logged the optional Vulkan header misses
(twice per configure), the container `journal-nocow.conf` `/etc/` tmpfiles
notice and Node 20/24 action annotations; it reported no compiler or QML
diagnostics. macOS logged the allowed one-time offscreen font-alias warning
(`Populating font family aliases took 88 ms. Replace uses of missing font
family "Sans Serif"...`), the Node action deprecation annotations and a
macOS arm64 capacity queue notice; configure reported no TaskTree or
CMP0156 warnings. Windows logged the optional Vulkan header misses,
windeployqt's skipped `qopensslbackend.dll` and system `icuuc.dll` notices,
Git LF-to-CRLF notices from staging the generated repo, and Node
deprecations. No Linux, macOS or Windows compiler/QML/package failures
appeared.

Downloaded artifacts: `linux-x86_64` (`stage.png`, `arch.png`,
`packaging-probe-0.1.0-1-x86_64.pkg.tar.zst`, 129,005 bytes),
`macos-arm64` (`stage.png`, `dmg.png`, DMG 37,096,747 bytes) and
`windows-x86_64` (`stage.png`, `zip.png`, `installer.png`, ZIP 38,167,731
bytes, setup EXE 26,309,183 bytes). Inspected all seven 520×360 captures
(Linux stage/arch, macOS stage/DMG, Windows stage/ZIP/installer); each showed
the mark, `Packaging Probe`, `Inactive` and the Toggle control. The Linux,
macOS and Windows captures within each job had identical SHA-256 digests.

### Stabilization review and limits

The starter and Counter rely on stock controls with visible keyboard focus.
Focus also exposes all timer actions without shortcuts; Markdown keeps
file/edit paths and a safe initial Cancel action visible. Screen readers,
larger type with long translated labels, native pointer interaction and
XCB were not exercised in this pass. Image Converter uses a simple
whole-list model for each progress update; large batches warrant profiling
before adding a row model. Markdown bounds/debounces preview but still
does the final render on the GUI thread. The two file-oriented tools keep
headless commands separate from GUI initialization and run file saves or
conversions in workers. No extra shared launcher or controls API was needed.

The [historical matrix](#fourth-hosted-run-and-windows-verification) and
the [final hosted retest](#final-hosted-native-retest-run-51631512068)
covered macOS arm64 and Windows x86-64 for the generated probe. They used
the generator, workflow and pinned snapshot of the candidate. Focus,
Markdown and Image Converter remain verified on Linux x86-64 only; their
application-specific native limits from the earlier milestones remain.
Reviewed [runtime inventory and redistribution gaps](UPSTREAM_SOURCES.md#development-artifact-audit).
No signing or publication took place. The private repository push of
`21c9a6f` was the only remote action, for the approved hosted run; no system
packages or user configuration changed.

## Milestone 8 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, GCC 16.2.1, CMake 4.5.1,
GNU Make 4.4.1 and Qt 6.12.1. Started on clean `main` at `b23b624`, the
handoff after Milestone 7 checkpoint `a3e92cd`. Ninja and Qt LinguistTools
were absent from the default `PATH`; the release package preset used the
existing `../../out/m5/ninja/usr/bin/ninja` extraction (1.13.2). All output
and temporary data stayed under ignored `out/` directories.

Before editing, ran the Counter baseline with capture directory
`out/captures/m8-baseline` and install prefix `out/stage/counter-m8-baseline`:
fresh `dev-make`, clean build, 3/3 CTest (`counter.state`, `counter.window`,
`kit.toolkit`; 16 Qt Test passes, zero skips), `all_qmllint`, staged install
and `desktop-file-validate` passed. Configure reported the two optional
`WrapVulkanHeaders` misses and missing LinguistTools. Inspected
`normal-mouse.png`, `compact-keyboard.png` and `compact-rtl-long.png`.
`python3 tests/scaffold_tests.py -v` and `/usr/bin/python3 tests/scaffold_tests.py -v`
passed 4/4 each (Python 3.15.3 and 3.14.10). `verify-snapshot` verified all
18 files at `0.1.0-git.7530b84`. Logs: `out/logs/m8-baseline.log`,
`out/logs/m8-scaffold.log`.

```sh
python3 tools/scaffold/native-app-kit new image-converter --display-name "Image Converter" \
  --app-id dev.nativeappkit.ImageConverter --qml-uri ImageConverter.App --parent examples
```

The generated `examples/image-converter/` keeps the unchanged pinned snapshot
and kit packaging; `third_party/native-app-kit/` matched the Markdown copy and
manifest byte-for-byte. App-specific conversion and UI decisions are recorded
in [ADR 0009](decisions/0009-image-converter-batch-conversion.md).

### Image Converter build, tests and captures

From `examples/image-converter/`:

```sh
mkdir -p out/{tmp,logs,captures,captures-release,captures-cli,stage}
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 IMAGE_CONVERTER_CAPTURE_DIR="$PWD/out/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --build --preset dev-make --clean-first --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 IMAGE_CONVERTER_CAPTURE_DIR="$PWD/out/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint

export PATH="$PWD/../../out/m5/ninja/usr/bin:$PATH"
cmake --preset package --fresh
cmake --build --preset package --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 IMAGE_CONVERTER_CAPTURE_DIR="$PWD/out/captures-release" \
  ctest --preset package -V --output-on-failure --no-tests=error
cmake --build --preset package --target all_qmllint
cmake --install out/build/package --prefix out/stage
python3 packaging/check.py stage out/stage out/stage.png

cmake -S . -B out/build/no-omarchy -G 'Unix Makefiles' -DNAK_WITH_OMARCHY=OFF -DBUILD_TESTING=OFF
cmake --build out/build/no-omarchy --parallel 3
ldd out/build/no-omarchy/image-converter
```

Debug and Release passed 2/2 CTest (`image-converter.state`: 12,
`image-converter.window`: 8 passes including setup/cleanup; zero skips) and
QML lint. The final clean Debug compile, lint and suites had no compiler or
QML warnings and no diagnostics; configure reported only the two optional
`WrapVulkanHeaders` misses. State tests cover format reporting and ordering,
option validation (unknown format, quality, bounds, missing output folder,
file instead of folder), bounded dimensions, format output names, resize with
aspect preservation and no upscaling, existing-destination and same-path
refusal, symlink destination refusal, missing/corrupt/mixed inputs with
preserved originals, cancellation after the first item with skipped results
and successful retry of only unfinished inputs, and display-free
`formats --json` / `convert --json` output, partial failure exit 1 and usage
errors exit 2 under `QT_QPA_PLATFORM=invalid` with no display. Window tests
drive the compiled module with a real Qt picker rejection and adapter calls,
checking preview load and info, dark-theme live update, immediate busy/progress
UI, resize conversion and preserved source, existing-destination failure and
Retry, corrupt-input preview placeholder and partial summary, progress bar
during a batch, Cancel with skipped results and successful Retry, compact
Files/Preview switching, visible controls within 320 pixels and the real
`FileDialog`/`FolderDialog` objects.

The staged kit check passed desktop metadata, notices and the 520×360 capture.
Inspected the Debug and Release captures: `preview-light.png` (preview and
split layout), `progress-dark.png` (Cancel, progress bar fill and per-item
Converting/Done states), `complete-dark.png` (summary, Done detail and
preview), `partial.png` (failed corrupt row, done row, Retry and unavailable
preview), `retried-dark.png`, and 320×420 `compact-files.png` and
`compact-preview.png`. Compact SpinBoxes originally clipped values; 100-pixel
compact widths fixed that, and preview reloads after theme/layout changes
were removed by a fixed 1024-pixel preview source size. Inspected
`out/stage.png` (520×360, disabled Convert readable, empty hint and preview
pane). Logs: `out/logs/m8-debug-final.log`, `out/logs/m8-release.log` and
`out/logs/m8-test.log`.

### Image Converter CLI, package and smoke

With no display and `QT_QPA_PLATFORM=invalid`, the staged binary ran:

```sh
unset DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE
export QT_QPA_PLATFORM=invalid QT_FORCE_STDERR_LOGGING=1
c=out/stage/bin/image-converter
"$c" formats --json
"$c" convert --json --format webp --width 200 --quality 80 --output-dir out/captures-cli out/captures-cli/input.png
"$c" formats
```

All commands exited 0 with empty stderr. `formats --json` reported 22 readable
and 17 writable deployed-plugin formats including `png`, `jpeg`/`jpg` and
`webp`; `convert --json` produced `input.webp` (200×138 by aspect fit) with
schema version 1 and the original PNG stayed byte-identical (input copied from
`out/stage.png`). Logs: `out/logs/m8-cli.log` and `out/logs/m8-cli.err`.

The no-Omarchy/no-tests build passed; `ldd` listed system Qt including
Concurrent, Gui, Core and QuickDialogs2, with no Qt6Test. A native Hyprland
smoke launched the staged binary with isolated XDG directories,
`QT_QPA_PLATFORM=wayland` and a fixture PNG: `hyprctl clients -j` showed class
`dev.nativeappkit.ImageConverter`, title `Image Converter`, `xwayland: false`
and mapped true; `grim` captured `native.png` (populated list and preview of
the fixture), and compositor close terminated the process. The app log had
only Qt's portal app-ID registration warning. Evidence:
`examples/image-converter/out/native.CCqccy/`.

Copied the app without `out/` to a standalone temporary Git checkout
(`examples/image-converter/out/m8-arch.tN6fvl/image-converter`), committed the
package inputs there and ran the generated workflow locally:

```sh
python3 packaging/check.py prepare-arch out/arch
mkdir -p out/arch/{home,tmp} out/arch-unpacked
(cd out/arch && HOME="$PWD/home" TMPDIR="$PWD/tmp" MAKEFLAGS=-j3 makepkg --noconfirm)
bsdtar -xf out/arch/image-converter-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
python3 packaging/check.py stage out/arch-unpacked/usr out/arch.png
ldd out/arch-unpacked/usr/bin/image-converter
```

Checksum, `makepkg check()` (CTest 2/2), package creation
(`image-converter-0.1.0-1-x86_64.pkg.tar.zst`, 282,794 bytes), extraction and
extracted stage/capture passed; `ldd` resolved system Qt with no Qt6Test.
Logs: `examples/image-converter/out/logs/m8-arch-{makepkg,stage}.log`; capture
`examples/image-converter/out/arch.png`.

### Milestone 8 limits

Image Converter was verified only on Linux x86-64 with Qt 6.12.1 using system
Qt image plugins. The real dialog was opened and rejected offscreen; native
Wayland dialog selection, drag and drop from a compositor, XCB, macOS,
Windows, mobile, translation catalogs and hosted CI were not run. The
synthetic progress/cancellation test uses local files and a 4-image batch;
real very large inputs and other plugins remain unverified. No packages were
installed, no user configuration was changed, and there was no push, signing
or publication.

## Milestone 7 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, GCC 16.2.1, CMake 4.5.1,
GNU Make 4.4.1 and Qt 6.12.1. Started on clean `main` at `7c46549`, the
handoff after checkpoint `54f3e34`. On the default `PATH`, Ninja and Qt
LinguistTools were absent. All output and temporary data stayed in `out/`.

Before editing, ran the [Milestone 6 Counter baseline](#milestone-6-verification)
with `COUNTER_CAPTURE_DIR="$PWD/out/captures/m7-baseline"` and install prefix
`out/stage/counter-m7-baseline`: fresh `dev-make`, clean build, 3/3 CTest
(4 state, 5 window and 7 kit Qt Test passes, zero skips), QML lint, staged
install and `desktop-file-validate` passed. Configure reported two optional
`WrapVulkanHeaders` misses and missing LinguistTools. The two expected
offscreen RTL `propagateSizeHints()` warnings recurred. Inspected
`normal-mouse.png`, `compact-keyboard.png` and `compact-rtl-long.png`: counts,
focus and wrapped Arabic were visible. `python3 tests/scaffold_tests.py -v`
and `/usr/bin/python3 tests/scaffold_tests.py -v` passed 4/4 each (Python
3.15.3 and 3.14.10). `python3 tools/scaffold/native-app-kit verify-snapshot`
verified all 18 files at `0.1.0-git.7530b84`. Logs: `out/logs/m7-baseline.log`
and `out/logs/m7-scaffold.log`.

```sh
python3 tools/scaffold/native-app-kit new markdown --display-name Markdown \
  --app-id dev.nativeappkit.Markdown --qml-uri Markdown.App --parent examples
```

In the generated project, the vendored manifest matched the scaffold manifest
and all 18 vendored files matched their ZIP members byte-for-byte. The app
uses the original kit packaging; app-specific file and preview decisions
are recorded in [ADR 0008](decisions/0008-markdown-document-and-desktop-writes.md).

### Markdown build, tests and captures

From `examples/markdown/`:

```sh
mkdir -p out/{tmp,logs,captures,captures-release,captures-cli}
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 MARKDOWN_CAPTURE_DIR="$PWD/out/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint

export PATH="$PWD/../../out/m5/ninja/usr/bin:$PATH"
ninja --version # 1.13.2, previously extracted, no system install
cmake --preset package --fresh
cmake --build --preset package --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 MARKDOWN_CAPTURE_DIR="$PWD/out/captures-release" \
  ctest --preset package -V --output-on-failure --no-tests=error
cmake --build --preset package --target all_qmllint
cmake --install out/build/package --prefix out/stage
python3 packaging/check.py stage out/stage out/stage.png

cmake -S . -B out/build/no-omarchy -G 'Unix Makefiles' -DNAK_WITH_OMARCHY=OFF -DBUILD_TESTING=OFF
cmake --build out/build/no-omarchy --parallel 3
ldd out/build/no-omarchy/markdown
```

Debug and Release passed 2/2 CTest (`markdown.state`: 12, `markdown.window`:
8; totals include setup/cleanup, zero skips) and QML lint. Final compile,
lint and offscreen suites had no diagnostics; configure reported optional
Vulkan header misses. State tests verify original and edited bytes for LF,
CRLF, CR, mixed endings, BOM, Unicode and no trailing newline; rejected
inputs; missing, changed and symlink destinations; and JSON/exit codes with
no display and `QT_QPA_PLATFORM=invalid`. The window tests drive the compiled
module with a picker fake, checking dirty-state transitions after undo/redo,
failed save, external changes and new-path recovery, cancel/discard/save
dismissal, failed open, nonlocal URLs, source find, compact switching and
resource stripping. A separate window case opens and rejects the actual Qt
fallback picker offscreen. The no-Omarchy/no-tests build passed, `ldd` had
no Qt Test dependency, and its `check --json` accepted the fixture.

The staged kit check passed metadata, notices and capture. Inspected the
520×360 stage window and the final captures under `out/captures-release/`:
normal light split (headings, emphasis, list, quote and code), 320-pixel
editor, preview and find (highlighted source match), dark unsaved dialog
(initial Cancel focus), and the conflict banner with the preserved draft.
Compact controls originally clipped at 320 pixels. Content-width buttons
and moving history actions into the File menu at large type fixed the
clipping. With the synthetic `out/captures-cli/field-notes.md` fixture, ran:

```sh
unset DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE
export QT_QPA_PLATFORM=invalid QT_FORCE_STDERR_LOGGING=1
c=out/stage/bin/markdown
"$c" check --json out/captures-cli/field-notes.md
"$c" --version
"$c" open out/captures-cli/field-notes.md --capture out/captures-cli/dark-split.png --theme dark --size 960x640
"$c" open out/captures-cli/field-notes.md --capture out/captures-cli/dark-compact-scaled.png --theme dark --size 320x480 --text-scale 1.75
```

The commands exited 0 with no diagnostics. `check` returned
`{"bytes":142,"schemaVersion":1,"valid":true}`. Inspected both populated dark
captures; at 1.75× the filename elides and the visible toolbar and view
switcher fit. Logs are `out/logs/m7-{debug-build,debug-test,lint,release,release-final,cli,no-omarchy*}.log`
inside the app.

### Markdown Arch package and Wayland dialogs

Copied the app without `out/` into a standalone temporary Git checkout
(`out/m7-arch.FhyFc1/markdown` from the kit root). Committed the package
inputs there and ran the generated workflow locally:

```sh
python3 packaging/check.py prepare-arch out/arch
mkdir -p out/arch/{home,tmp} out/arch-unpacked
(cd out/arch && HOME="$PWD/home" TMPDIR="$PWD/tmp" MAKEFLAGS=-j3 makepkg --noconfirm)
bsdtar -xf out/arch/markdown-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
python3 packaging/check.py stage out/arch-unpacked/usr out/arch.png
ldd out/arch-unpacked/usr/bin/markdown
```

Checksum, build, `makepkg check()` (2/2), package (263,103 bytes), extraction
and extracted stage/capture passed. `ldd` resolved system Qt without Qt Test.
Inspected the 520×360 extracted-package capture. Configure reported two
optional Vulkan header misses. Logs: `examples/markdown/out/logs/m7-arch-{makepkg,stage}.log`.

The staged binary mapped and closed on Hyprland with `QT_QPA_PLATFORM=wayland`,
class `dev.nativeappkit.Markdown`, `xwayland: false`, and isolated HOME/XDG
folders (`examples/markdown/out/native.JGrCPV/`). Compositor close returned
0. Keyboard focus stayed with another window in that session, so no keys
were sent there. With the inherited `qtengine` platform theme, the isolated
home logged `QFSFileEngine::open: No file name specified` and
`qtengine.configwatcher: No config file path available, config watching disabled`.

Exercised the actual Qt file dialogs on an isolated Sway Wayland compositor
with `WLR_BACKENDS=headless WLR_RENDERER=pixman WLR_LIBINPUT_NO_DEVICES=1`,
private HOME/XDG directories, `QT_QPA_PLATFORM=wayland` and no session bus
or Qt platform-theme override. Invoked `bash out/smoke-dialogs.sh` (scratch
script under the app's `out/`): `sway -c "$work/sway.conf"` with
`output HEADLESS-1 resolution 960x640` and `seat seat0 fallback true`,
then the staged app from the fixture directory. `swaymsg -t get_tree -r`
confirmed the app PID, ID and `xdg_shell`. With that private Wayland socket:

```sh
wtype -M ctrl -s 150 -k o -s 150 -m ctrl
wtype -s 150 -k Return -s 200
wtype -M ctrl -s 150 -k End -m ctrl -s 80 -k Return -s 80 'Wayland round trip.'
wtype -M ctrl -M shift -s 150 -k s -s 150 -m shift -m ctrl
wtype -s 150 -k Tab -s 120 -M ctrl -k a -m ctrl -s 80 '航海 # copy.md' -s 150
wtype -s 150 -k Return -s 250
cmp out/captures-cli/field-notes.md "$work/home/field-notes.md"
{ cat out/captures-cli/field-notes.md; printf '\nWayland round trip.'; } >"$work/expected.md"
cmp "$work/expected.md" "$work/home/航海 # copy.md"
wtype -M ctrl -s 150 -k o -m ctrl -s 200 -k Escape -s 150
wtype -M ctrl -s 150 -k w -m ctrl
```

Open loaded the fixture, Save As refused the existing filename, and entering
the new name in the filename field produced the expected 162 bytes with mode
600. The original stayed byte-identical. An earlier save without a typed
extension produced an extensionless file on this Qt fallback, so the verified
`.md` run entered the full name. Escape cancelled a subsequent Open and the
app closed with exit 0. Inspected `open-dialog.png`, `opened.png`,
`save-dialog.png`, `save-entered.png`, `save-result.png` and `saved.png`
under `examples/markdown/out/dialogs.4KbqkK/`, captured with `grim`. The
fallback's selected file row had weak contrast; the dialog title, filename
field and action controls were legible. Qt Wayland emitted 13 instances of
`Ignoring unexpected wl_keyboard.leave event. wl_surface argument does not match the current focus This is most likely a compositor bug`
during virtual keyboard use. Sway reported missing `swaybg`; the compositor
and dialogs still worked. No QML warnings. Evidence: `app.log`, `sway.log`,
`main-window.json`, `opened-tree.json`, `save-evidence.log` and the captures.

Markdown support is verified for Linux x86-64 with Qt 6.12.1. The Qt fallback
was verified; system portal dialogs, XCB, macOS, Windows, mobile, desktop
translation catalogs and hosted CI were not run for Markdown. No packages
were installed, no user configuration was changed, and there was no push,
signing or publication.

## Milestone 6 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, GCC 16.2.1, CMake 4.5.1,
GNU Make 4.4.1 and Qt 6.12.1, with Python 3.15.3 and 3.14.10. Ninja and Qt
LinguistTools were absent. Started on clean `main` at `c127e47` (ahead of
`origin/main` by two commits, local and unpushed). All test, log, capture,
staging and package output stayed under ignored `out/` directories.

Before editing, ran the documented Counter baseline with capture directory
`out/captures/m6-baseline` and stage `out/stage/counter-m6-baseline`:

```sh
mkdir -p out/tmp out/logs out/captures/m6-baseline
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/captures/m6-baseline" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage/counter-m6-baseline
desktop-file-validate out/stage/counter-m6-baseline/share/applications/dev.nativeappkit.Counter.desktop
python3 tests/scaffold_tests.py -v
/usr/bin/python3 tests/scaffold_tests.py -v
python3 tools/scaffold/native-app-kit verify-snapshot
```

Counter passed the clean build, 3/3 CTest (`counter.state` 4,
`counter.window` 5 and `kit.toolkit` 7 Qt Test passes; 16 total, zero skips),
`all_qmllint`, staged install and desktop metadata validation. Configure
reported the two optional `WrapVulkanHeaders` misses and missing
LinguistTools; the RTL test logged the two expected
`propagateSizeHints()` warnings. No compiler or QML diagnostics. Inspected
`normal-mouse.png` (count 1), `compact-keyboard.png` (count 2 with amber
focus) and `compact-rtl-long.png` (mirrored header and wrapped Arabic).
Scaffold passed 4/4 on Python 3.15.3 and 3.14.10, and `verify-snapshot`
verified all 18 files at `0.1.0-git.7530b84`. Logs: `out/logs/m6-baseline.log`,
`out/logs/m6-scaffold.log`, `out/logs/m6-scaffold-314.log` and
`out/logs/m6-snapshot.log`.

### Focus generation and app implementation

Generated the Focus reference project with the Milestone 4 generator:

```sh
python3 tools/scaffold/native-app-kit new focus --display-name "Focus" \
  --app-id dev.nativeappkit.Focus --qml-uri Focus.App --parent examples
```

The generator wrote `examples/focus/` with the unchanged pinned snapshot
`0.1.0-git.7530b84`. Its vendored manifest still matched all 18 files. The
app-owned C++ contains `FocusClock` (injected monotonic/wall clock and boot
identity), `FocusNotifier` (injected availability/delivery seam),
`FocusStore` (checked INI validation and atomic saves) and `FocusTimer`
(deadline-based state machine, transitions, duration validation and
once-per-transition notifications). `SystemClock` uses `CLOCK_BOOTTIME` on
Linux, `mach_continuous_time()` on macOS and `QueryInterruptTime()` on
Windows; the Linux notification provider uses Qt DBus when
`org.freedesktop.Notifications` is registered. The QML view uses the kit
`ThemedWindow`, visible Start/Resume, Pause and Reset buttons, duration
SpinBoxes, window shortcuts, focus rings, accessible names, explicit readable
disabled palettes and in-app completion text. The timer, store, clock and
notification logic do not depend on the window.

### Focus tests and layout captures

From `examples/focus/`:

```sh
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --parallel 3
mkdir -p out/captures
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 FOCUS_CAPTURE_DIR="$PWD/out/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
```

CTest passed 2/2: `starter.state` 16 passes and `starter.window` 7 passes
(including setup/cleanup; zero skips). `all_qmllint` passed with no
compiler/QML diagnostics. Configure reported only the optional
`WrapVulkanHeaders` miss. Window tests logged the expected offscreen
`This plugin does not support propagateSizeHints()` warning; their
`failOnWarning` policy allows only that exact platform warning (and the
documented macOS font-alias warning), and the QML engine warning spy reported
zero QML warnings. The state fake-clock/fake-notifier tests cover:

- default durations, 1–180 minute validation, idle-only editing, invalid
  persisted fields and garbage files falling back safely, and checked saves
  where a failed write leaves the original file intact and surfaces an error;
- start/pause/reset, suspend-sized gaps, delayed callbacks and pause/resume
  during a two-hour gap;
- focus-to-break and break-to-idle transitions, overflow into the next phase,
  and exactly one notification request per transition with no duplicates on
  repeated reconciliation;
- cold restart separately from pause/resume, including a completed deadline
  during downtime, a paused state that does not elapse across a long gap, a
  reboot boot-ID change reconciled by wall time clamped at zero, and
  wall-clock jumps backward/forward that do not affect a running session;
- an unavailable notifier that still emits the completion/in-app state and
  sends no notification.

The window tests load the compiled `Focus.App` module and verify visible
controls, Tab focus and visual focus, Start/Pause/Reset mouse actions,
shortcuts, duration SpinBox bounds/updates and error state, live light/dark
theme color changes, in-app completion text, and one notification per
transition. Inspected `normal-running.png`, `compact-focus.png`,
`compact-running.png`, `compact-paused.png` and `completion.png` under
`examples/focus/out/captures/` (and the final Release captures under
`examples/focus/out/captures-release/`). During development, captures showed
disabled accent-filled controls with weak contrast and a clipped 1.5× SpinBox
value; explicit disabled palettes and scaled SpinBox widths fixed both, and
the final captures were re-inspected. Reset uses `Ctrl+R` or `F5` because the
offscreen `StandardKey.Refresh` binding only exposed `F5`. Logs:
`examples/focus/out/logs/m6-focus-build*.log`,
`m6-focus-tests*.log` and `m6-focus-tests-final.log`.

### Release build, kit stage smoke and captures

```sh
cmake --preset dev-make --fresh -DCMAKE_BUILD_TYPE=Release
cmake --build --preset dev-make --parallel 3
mkdir -p out/captures-release out/captures-cli
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 FOCUS_CAPTURE_DIR="$PWD/out/captures-release" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage
python3 packaging/check.py stage out/stage out/captures-cli/stage.png
c=out/stage/bin/focus
for spec in "light:560x420:light" "dark:560x420:dark" "light-compact:320x420:light"; do
  IFS=: read -r name size theme <<<"$spec"
  env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
    QT_QPA_PLATFORM=invalid QT_FORCE_STDERR_LOGGING=1 "$c" \
    --capture "out/captures-cli/$name.png" --size "$size" --theme "$theme"
done
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_QPA_PLATFORM=invalid QT_FORCE_STDERR_LOGGING=1 "$c" \
  --capture out/captures-cli/dark-scale.png --size 760x560 --theme dark --text-scale 1.5
```

Release passed 2/2 CTest (16 and 7 passes, zero skips), QML lint, install
and `packaging/check.py stage` (desktop metadata, license notices and a
520×360 capture). An initial stage smoke failed with exit 2 because the
window minimum height was 389 px; margins, panel padding, type and control
heights were tightened so 520×360 succeeds. All CLI captures exited 0 and
logged one expected `propagateSizeHints()` warning each. Inspected
`stage.png` (520×360), `light.png` and `dark.png` (560×420),
`light-compact.png` (320×420 with wrapped footer) and `dark-scale.png`
(760×560 at text scale 1.5 with full SpinBox values). The Release app also
built with `-DNAK_WITH_OMARCHY=OFF -DBUILD_TESTING=OFF` (`out/build/no-omarchy`);
its `ldd` listed system Qt including Qt6DBus and no Qt6Test. Logs:
`examples/focus/out/logs/m6-focus-release*.log`,
`m6-focus-no-omarchy.log` and `m6-capture-*.log`. Ninja was unavailable, so
the generated `package` preset and hosted Focus CI were not run.

### Focus Arch package and native Wayland smoke

Because `examples/focus` is inside the kit repository, copied its source
(without `out/`) to an isolated standalone Git checkout at
`out/m6-focus-arch/focus` and ran the generated packaging helper:

```sh
python3 packaging/check.py prepare-arch out/arch
mkdir -p out/arch/{home,tmp} out/arch-unpacked
(cd out/arch && HOME="$PWD/home" TMPDIR="$PWD/tmp" MAKEFLAGS=-j3 makepkg --noconfirm)
bsdtar -xf out/arch/focus-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
python3 packaging/check.py stage out/arch-unpacked/usr out/arch.png
ldd out/arch-unpacked/usr/bin/focus
```

`makepkg` validated the source checksum, built the Release app and passed
`check()` CTest 2/2 (16 and 7 passes, zero skips). It produced
`focus-0.1.0-1-x86_64.pkg.tar.zst` (254,044 bytes). Extracted package stage
validation and capture passed; `ldd` resolved system Qt including Qt6DBus and
listed no Qt6Test. Inspected `out/arch.png` (520×360 light idle). The package
build reported the optional Vulkan header miss and the extracted-package
smoke logged one expected `propagateSizeHints()` warning. Logs:
`out/logs/m6-focus-arch-{makepkg,stage,ldd}.log`.

Native Wayland smoke used isolated XDG directories under
`examples/focus/out/native/` and a fixture `session.ini` with focus and break
durations of 1 minute. Launched the staged binary (`QT_QPA_PLATFORM=wayland`,
no SDK overrides), focused the compositor window class `dev.nativeappkit.Focus`
(the compositor tiled it to 2048×1280), and used `wtype` for `Ctrl+Return`,
`Ctrl+P` and `Ctrl+R`. A `dbus-monitor` watcher for
`org.freedesktop.Notifications.Notify` recorded exactly one method call with
app `Focus` (ID `dev.nativeappkit.Focus`), summary `Focus complete` and body
`Time for a break.`. Inspected `native-idle.png` (Omarchy palette, `01:00`,
`System notifications: on`), `native-running.png` (`Focus · Running`,
`00:59`), `native-completion.png` (break running at `00:59`,
`Focus complete. Break started.`), `native-paused.png` (`Break · Paused`,
`00:58`, Resume) and `native-reset.png` (idle `01:00`). The persisted state
after reset was idle with both durations 1 minute. Closing through the
compositor returned exit 0. The app log had only Qt's `C` to `C.UTF-8`
locale notice; the base capture smoke had no QML warnings. Evidence:
`examples/focus/out/native/{app.log,notify-monitor.log,native-*.png}` and
`config/nativeappkit.dev/focus/session.ini`.

### Milestone 6 limits

Focus was verified only on Linux x86-64 with Qt 6.12.1. Its macOS arm64 and
Windows x86-64 clock/notification branches, generated packaging workflow and
hosted CI were not run; those platform branches are unverified. Real visual
notification presentation was not observed beyond the D-Bus `Notify` call to
the registered session service, and the native break-completion transition
was not waited for (fake-clock tests cover it). Android and iOS remain
unstarted. Focus has no translation catalogs yet (it uses `qsTr()`/`tr()`),
keeps the generated placeholder icon and preserves the pinned kit snapshot,
IDs, MIT notices and optional read-only Omarchy integration. No system
packages or user configuration were changed, and nothing was pushed.

## Milestone 5.1 verification

Started on clean `main` at `d56fe67`, the handoff following implementation
commit `575d87fc3fd840cc598e7c4e473c437943682c63`. Host: Omarchy 4.6.1
x86-64, GCC 16.2.1, CMake 4.5.1, GNU Make 4.4.1 and Qt 6.12.1. Ninja
was not on `PATH`. Ran this baseline before editing:

```sh
mkdir -p out/tmp out/logs out/captures/m5.1-baseline
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/captures/m5.1-baseline" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage/counter-m5.1-baseline
desktop-file-validate out/stage/counter-m5.1-baseline/share/applications/dev.nativeappkit.Counter.desktop
python3 tests/scaffold_tests.py -v
/usr/bin/python3 tests/scaffold_tests.py -v
python3 tools/scaffold/native-app-kit verify-snapshot
```

- Counter clean build, 3/3 CTest (`counter.state`, `counter.window`, and
  `kit.toolkit`; 16 Qt Test passes including setup/cleanup, zero skips),
  `all_qmllint`, staged install and desktop metadata validation passed.
  Configure reported two missing optional `WrapVulkanHeaders` diagnostics
  and missing Qt LinguistTools. Offscreen RTL emitted two expected `This
  plugin does not support propagateSizeHints()` warnings. No compiler or
  QML diagnostics. Inspected `normal-mouse.png` (count 1),
  `compact-keyboard.png` (count 2 and amber focus outline) and
  `compact-rtl-long.png` (mirrored header and readable wrapped Arabic).
  Log: `out/logs/m5.1-baseline.log`.
- Scaffold passed 4/4 on Python 3.15.3 and 3.14.10; the pinned snapshot
  verified all 18 files at `0.1.0-git.7530b84`. Log: `out/logs/m5.1-scaffold.log`.
- Reviewed the CI matrix, CMake deployment, Arch recipe, DMG and ZIP checks
  and NSIS install/uninstall path. Ran the M5 `actionlint` command below
  again (v1.7.11, using the existing Go caches). An initial `GOPROXY=off`
  invocation stopped at the module deprecation lookup; the normal retry
  passed without lint diagnostics. Installed the skill into
  `out/m5.1-workflow.mSg3im/skills`, generated a probe with its bundled
  CLI and verified the resulting workflow matched the repository workflow
  byte-for-byte (`cmp`). Log: `out/logs/m5.1-workflow.log`.
- `git remote -v` returned no entries; `gh auth status` and
  `gh api user --jq .login` confirmed GitHub access. An account repository
  listing and direct `gh repo view` lookups for `OscarLawrence/native-app-kit`
  and `OscarLawrence/app-kit` found no accessible match. The [private-runner
  procedure](PLATFORM_SUPPORT.md#hosted-verification-approval-and-repository-needed)
  records the approval, permissions and evidence required. No run IDs or
  hosted results exist for this checkpoint. The prior local Linux packaging
  verification below remains the packaging evidence.

### Hosted verification follow-up at `3e2a14f`

Reran the baseline above on clean `main` before editing, with capture
directory `out/captures/handoff-3e2a14f` and install prefix
`out/stage/counter-handoff-3e2a14f`. Counter passed the clean build, 3/3
CTest (16 Qt Test passes, zero skips), QML lint, install and desktop
metadata validation. The two optional Vulkan diagnostics, missing
LinguistTools and two offscreen RTL size-hint warnings recurred. Inspected
all three PNGs. Scaffold passed 4/4 each on Python 3.15.3 and 3.14.10;
`verify-snapshot` passed all 18 files at `0.1.0-git.7530b84`. Logs:
`out/logs/handoff-3e2a14f-{counter,scaffold}.log`.

Created the approved private `OscarLawrence/app-kit` with `gh repo create
OscarLawrence/app-kit --private`. `gh repo view` confirmed `PRIVATE`, `ADMIN`
and an empty repository. Its repository Actions permission API confirmed
Actions enabled and all actions allowed. Both
`gh api 'users/OscarLawrence/settings/billing/usage/summary?product=Actions'`
and `gh api users/OscarLawrence/settings/billing/actions` returned HTTP 404
with a `user` scope diagnostic. No native jobs or artifact checks ran at
that checkpoint.

### First private hosted run

The owner confirmed expected included compute and approved one run. After
rechecking private visibility and Actions policy, pushed local `main` at
`a6abf34c5a066ed9a102f98628efe680e7388eb6` to the approved private repo.
GitHub Actions [run 51600536560](https://github.com/OscarLawrence/app-kit/actions/runs/51600536560)
completed with one success and two failures. The workflow generated a
Packaging Probe with the same `0.1.0-git.7530b84` snapshot on all runners.

| Job and runner image | Toolchain | Result |
|---|---|---|
| Linux x86-64, `ubuntu-24.04` image `20261129.29.1`, Arch `base-devel` container | GCC 16.2.1, CMake 4.5.2, Ninja 1.13.2, Qt 6.12.1 | Release build, CTest 2/2 (six Qt Test passes, no skips), QML lint, stage and clean capture passed. Arch source SHA-256, `makepkg check()` (2/2), archive extraction, desktop entry checks and clean startup with system Qt passed. |
| macOS arm64, `macos-15` image `20261215.0602.1`, macOS 15.8.3 | Apple Clang 17.0.0, CMake 4.5.1, Ninja 1.13.2, Qt 6.8.3 | Configure passed. Generated `nak_controls_qmltyperegistrations.cpp` failed: `base 'Theme' is marked 'final'`. CTest, lint, stage startup, DMG creation, mount, launch and detach were not reached. |
| Windows x86-64, `windows-2022` image `20261213.394.1` | MSVC 19.44.35230.0, CMake 3.31.6, Ninja 1.13.2, Qt 6.8.3, NSIS 3.10 | Configure passed. Generated registration failed with MSVC C3246: `cannot inherit from 'nak::Theme' as it has been declared as 'final'`. CTest, lint, stage startup, ZIP startup, and per-user installer launch/removal were not reached. |

Downloaded the log and artifacts:

```sh
repo=OscarLawrence/app-kit
run=51600536560
gh run watch "$run" -R "$repo" --exit-status
gh run view "$run" -R "$repo" --log >"out/hosted/$run/run.log"
gh run download "$run" -R "$repo" --dir "out/hosted/$run/artifacts"
```

`watch` exited 1 for the failed matrix; log and download succeeded. Both
520×360 Linux captures (`stage.png`, `arch.png`) show the full mark, title,
Inactive status and Toggle button. Only the Linux artifact was uploaded.
Linux logged optional Vulkan header misses and container package-provisioning
diagnostics (`python ... up to date`, uninitialized `/etc/` from tmpfiles).
macOS logged CMake CMP0156 deprecation warnings. Windows logged optional
Vulkan header misses and Git LF-to-CRLF notices. GitHub forced pinned Node 20
actions to run with Node 24 and logged Node deprecations. No QML warnings
were reported by the successful Linux smoke.

### Prepared SDK change

Qt 6.8.3 attempts to create a wrapper subclass for the default-constructible
`Theme` despite `QML_UNCREATABLE`. Qt 6.12.1 checks the marker before selecting
a default constructor. Pinned the non-Linux CI jobs to Qt 6.12.1, matching the
successful Linux SDK, and checked Qt's repository metadata for the exact
`clang_64` and `win64_msvc2022_64` package names. The macOS job now moves the
SDK after CPack deployment and repeats stage startup before the mounted-DMG
check. The kit source and snapshot are unchanged.

`actionlint` 1.7.11 passed. `python3 tests/scaffold_tests.py -v` and
`/usr/bin/python3 tests/scaffold_tests.py -v` passed 4/4 each, and
`python3 tools/scaffold/native-app-kit verify-snapshot` passed all 18 files.
Installed the skill into `out/hosted/51600536560/template.jow0Um`, generated
a probe using `make-native-app/bundle/tools/scaffold/native-app-kit`,
and `cmp` confirmed the emitted workflow matches the root workflow.
In that probe, `cmake --preset dev-make --fresh`, `cmake --build --preset
dev-make --parallel 3`, `ctest --preset dev-make -V --output-on-failure
--no-tests=error`, `cmake --build --preset dev-make --target all_qmllint`,
`cmake --install out/build/dev-make --prefix out/stage` and
`python3 packaging/check.py stage out/stage out/stage.png` passed. CTest:
2/2 (six Qt Test passes, no skips). Two optional Vulkan header misses;
inspected the 520×360 stage capture. Log: probe `out/local-verify.log`.
The updated native jobs first ran in the rerun below.

### Qt 6.12.1 hosted rerun

After approval, rechecked private visibility and Actions policy and pushed
`4dee9be70f1e46db8030b24723609a94a3c2fe2b`. The
[second run](https://github.com/OscarLawrence/app-kit/actions/runs/51602091291)
used the same runner images and pinned kit as the first run. Collected the log
and artifacts with the same commands and the new run ID under
`out/hosted/51602091291/`; `watch` exited 1.

- **Linux:** GCC 16.2.1, CMake 4.5.2, Ninja 1.13.2, Qt 6.12.1.
  Build, CTest 2/2 (six Qt Test passes, no skips), lint, stage and clean
  startup passed, as did Arch SHA-256, `makepkg check()` (2/2 with no
  skips), extraction and clean startup. Inspected both 520×360 captures;
  each showed the mark, title, Inactive status and Toggle button. Optional
  Vulkan, container provision and Node diagnostics recurred.
- **macOS:** macOS 15.8.3, Apple Clang 17.0.0, CMake 4.5.1, Ninja
  1.13.2, Qt 6.12.1. Configuration warned that `Qt6QmlAssetDownloaderPrivate`
  could not find `Qt6TaskTree`. Native compilation passed. CTest passed
  1/2: `starter.state` had three Qt Test passes and `starter.window` two
  passes and one failure, zero skips. The offscreen Qt warning was
  `Populating font family aliases took 87 ms. Replace uses of missing font
  family "Sans Serif" with one that exists to avoid this cost.` The test's
  warning policy failed on it. Lint, stage and DMG checks did not run.
- **Windows:** The `windows-2022` x64 job initialized MSVC, but aqt 3.3.0
  looked for `qt6_6121/qt6_6121/Updates.xml` and exited 1 before configure.
  Qt's repository publishes the MSVC metadata at
  `qt6_6121/qt6_6121_msvc2022_64/Updates.xml`. Build, CTest, lint, stage,
  ZIP and per-user installer launch/removal did not run.

The follow-up pins [aqtinstall's Windows repository fix](https://github.com/miurahr/aqtinstall/commit/7e5a5c3d95cf962cfc2f36c86ffa0d2c07f1a0d4)
for CI provisioning, requests `qttasktree`, and exempts only the observed
font-alias warning from the macOS offscreen test's fail-on-warning policy.
Installed that aqt revision in an isolated venv. Both
`python -m aqt install-qt windows desktop 6.12.1 win64_msvc2022_64
--modules qttasktree --dry-run` and its `mac desktop 6.12.1 clang_64`
equivalent resolved the intended base SDK and TaskTree packages. A local
Qt check confirmed the test's warning pattern accepts the observed
diagnostic and still matches an unrelated warning for failure.

`actionlint` 1.7.11, both Python scaffold suites (4/4 each) and snapshot
verification passed. A newly generated probe emitted the root workflow
byte-for-byte and passed the `dev-make` build, CTest 2/2 (six Qt Test passes,
no skips), lint, staged install and `packaging/check.py stage` checks.
Only the two optional Vulkan diagnostics appeared. See
`out/hosted/51602091291/packaging-probe/out/local-verify.log` and the aqt
dry-run logs in the run directory. The updated native jobs have not run.

### Third hosted run and Windows offscreen font fix

Started on clean `main` at `5db7275` on Omarchy 4.6.1 x86-64, GCC 16.2.1,
CMake 4.5.1, GNU Make 4.4.1 and Qt 6.12.1, with Python 3.15.3 and 3.14.10.
Ran the baseline from `docs/DEVELOPMENT.md` with capture directory
`out/captures/handoff-5db7275` and install prefix
`out/stage/counter-handoff-5db7275`: fresh `dev-make`, clean build, 3/3 CTest
(`counter.state` 4, `counter.window` 5 and `kit.toolkit` 7 Qt Test passes;
16 total, zero skips), `all_qmllint`, install and `desktop-file-validate`
passed. Configure reported the two optional `WrapVulkanHeaders` misses and
missing LinguistTools; the RTL test logged the two expected
`propagateSizeHints()` warnings. No compiler or QML diagnostics. Inspected
`normal-mouse.png` (count 1), `compact-keyboard.png` (count 2 with amber
focus) and `compact-rtl-long.png` (mirrored header and wrapped Arabic).
Scaffold passed 4/4 on Python 3.15.3 and 3.14.10, and `verify-snapshot`
verified all 18 files at `0.1.0-git.7530b84`. `actionlint` v1.7.11 exited 0
with no diagnostics on the workflow. Logs:
`out/logs/handoff-5db7275-baseline.log`.

Rechecked `gh repo view OscarLawrence/app-kit` (`PRIVATE`, `ADMIN`),
`gh api repos/OscarLawrence/app-kit/actions/permissions` (`enabled: true`,
`allowed_actions: all`) and `origin`. Pushed reviewed `main` from `4dee9be` to
`5db7275` after approval. GitHub Actions
[run 51603798551](https://github.com/OscarLawrence/app-kit/actions/runs/51603798551)
completed with two successes and one failure. Generated a `packaging-probe`
from the same snapshot on every runner. `gh run download` needed `TMPDIR`
inside ignored `out/tmp` because the host `/tmp` quota was full; logs and
artifacts are under `out/hosted/51603798551/` (`run.log`, per-job logs and
`artifacts/`).

| Job and runner image | Toolchain | Result |
|---|---|---|
| Linux x86-64, `ubuntu-24.04` image `20261129.29.1`, Arch `base-devel` container | GCC 16.2.1, CMake 4.5.2, Ninja 1.13.2, Qt 6.12.1 | Scaffold 4/4. Release build, CTest 2/2 (`starter.state` and `starter.window`, 3 Qt Test passes each, zero skips), QML lint, stage desktop validation and clean capture passed. Arch source SHA-256 passed, `makepkg check()` passed 2/2 with no skips, extraction and clean extracted-package capture passed. |
| macOS arm64, `macos-15` image `20261215.0602.1`, macOS 15.8.3 | Apple Clang 17.0.0, CMake 4.5.1, Ninja 1.13.2, Qt 6.12.1 from pinned aqt `3.3.1.dev79` with `qttasktree` | Scaffold 4/4. Configure found Qt TaskTree and built; CTest 2/2 (3 passes each, zero skips). QML lint, install and clean stage-bundle Cocoa capture passed. CPack made `packaging-probe-0.1.0-macOS-arm64.dmg`; `plutil` passed and `otool -L` listed only deployed `@loader_path` Qt frameworks and OS libraries. After moving `out/qt` to `out/qt-hidden`, stage capture, read-only DMG mount, plist/dependency checks, launch from the mount and `hdiutil detach` (`disk5 ejected`) passed. |
| Windows x86-64, `windows-2022` image `20261213.394.1` | MSVC 19.44.35230.0, CMake 3.31.6, Ninja 1.13.2, Qt 6.12.1 `win64_msvc2022_64` from pinned aqt `3.3.1.dev79` with `qttasktree`; NSIS 3.10 | Scaffold 4/4. Qt provisioning and configure passed; all 91 build steps linked. CTest passed 1/2: `starter.state` passed (3 passes), `starter.window` had 2 passes and 1 failure, zero skips, failing on the offscreen Qt font warning. Lint, install/stage, ZIP, installer creation, per-user install/launch/removal and artifact upload did not run. |

Warnings and diagnostics: Linux logged the optional Vulkan header misses
twice per configure, container `journal-nocow.conf` `/etc/` and package
`python ... up to date` provisioning notices, and Node 20/24 action and
upload-script deprecations. macOS logged the allowed one-time offscreen
`Populating font family aliases took 76 ms. Replace uses of missing font
family "Sans Serif"...` warning and Node action deprecations; configure did
not repeat the previous `Qt6TaskTree` or CMP0156 warnings. Windows logged the
optional Vulkan header misses, a Git LF-to-CRLF notice from staging the
generated repo, and Node deprecations. No Linux or macOS compiler/QML
diagnostics appeared. Windows failed with:
`QFontDatabase: Cannot find font directory D:/a/app-kit/app-kit/out/qt/6.12.1/msvc2022_64/lib/fonts.`
and Qt's note that it no longer ships fonts, raised by the offscreen QPA
plugin during `starter.window`; the test's warning policy failed it. There
was no Windows artifact.

Downloaded artifacts: `linux-x86_64` (`stage.png`, `arch.png`,
`packaging-probe-0.1.0-1-x86_64.pkg.tar.zst`) and `macos-arm64` (`stage.png`,
`dmg.png`, `packaging-probe-0.1.0-macOS-arm64.dmg`, 37,096,758 bytes).
Inspected all four 520×360 captures; each showed the mark, `Packaging Probe`,
`Inactive` and the Toggle control.

Prepared locally: when `WIN32`, the generated app's `starter.window` CTest
environment now sets `QT_QPA_FONTDIR` to `$ENV{WINDIR}/Fonts` (fallback
`C:/Windows/Fonts`). Qt's Windows offscreen plugin uses FreeType and reads
that directory (or the absent Qt `lib/fonts`), so this should remove the
diagnostic and use real text metrics. Local verification: scaffold tests passed
4/4 on Python 3.15.3 and 3.14.10, snapshot verification passed all 18 files,
and a fresh probe at `out/m5.1-winfont.MGPStk/` passed configure, build,
CTest 2/2 (3 passes each, zero skips), lint, install and stage check; its
Linux test environment remained unchanged. Log:
`out/logs/m5.1-winfont-local.log`. The Windows branch is unverified and the
change is unpushed; another hosted run needs approval.

### Fourth hosted run and Windows verification

Started on clean `main` at `0e8fa42` (the `QT_QPA_FONTDIR` fix is in
`d5b460f`; the previous handoff is `0e8fa42`) on Omarchy 4.6.1 x86-64
(kernel `7.3.10-5-omarchy`), GCC 16.2.1, CMake 4.5.1, GNU Make 4.4.1 and Qt
6.12.1, with Python 3.15.3 and 3.14.10. Ninja was not on `PATH`. `/tmp` was
full at session start; after clearing temporary browser caches, all test,
log, capture and staging files stayed under ignored `out/` with
`TMPDIR="$PWD/out/tmp"`. Ran the baseline from `docs/DEVELOPMENT.md` with
capture directory `out/captures/handoff-0e8fa42` and install prefix
`out/stage/counter-handoff-0e8fa42`: fresh `dev-make`, clean build, 3/3 CTest
(`counter.state` 4, `counter.window` 5 and `kit.toolkit` 7 Qt Test passes;
16 total, zero skips), `all_qmllint`, install and `desktop-file-validate`
passed. Configure reported the two optional `WrapVulkanHeaders` misses and
missing LinguistTools; the RTL test logged the two expected
`propagateSizeHints()` warnings. No compiler or QML diagnostics. Inspected
`normal-mouse.png` (count 1), `compact-keyboard.png` (count 2 with amber
focus) and `compact-rtl-long.png` (mirrored header and wrapped Arabic).
Scaffold passed 4/4 on Python 3.15.3 and 3.14.10, and `verify-snapshot`
verified all 18 files at `0.1.0-git.7530b84`. `actionlint` v1.7.11 exited 0
with no diagnostics on the workflow. Log:
`out/logs/handoff-0e8fa42-baseline.log`.

Rechecked `origin` (`https://github.com/OscarLawrence/app-kit.git`),
`gh repo view OscarLawrence/app-kit` (`PRIVATE`, `ADMIN`) and
`gh api repos/OscarLawrence/app-kit/actions/permissions` (`enabled: true`,
`allowed_actions: all`) before pushing the approved `0e8fa42` revision to
private `OscarLawrence/app-kit`. GitHub Actions
[run 51607477567](https://github.com/OscarLawrence/app-kit/actions/runs/51607477567)
completed with three successes. Generated a `packaging-probe` with the same
pinned snapshot on every runner. Logs, the run JSON, per-job step logs and
downloaded artifacts are under `out/hosted/51607477567/` (`run.log`,
`run.json`, `linux-x86_64.log`, `macos-arm64.log`, `windows-x86_64.log`,
`steps/`, `artifacts/`).

| Job and runner image | Toolchain | Result |
|---|---|---|
| Linux x86-64, `ubuntu-24.04` image `20261129.29.1`, Arch `base-devel` container | GCC 16.2.1, CMake 4.5.2, Ninja 1.13.2, Qt 6.12.1 (`qt6-base 6.12.1-2`, `qt6-declarative 6.12.1-1`, `qt6-svg 6.12.1-1`) | Scaffold 4/4. Release build, CTest 2/2 (`starter.state` and `starter.window`, 3 Qt Test passes each, zero skips), QML lint, stage desktop validation and 520×360 stage capture passed. Arch source SHA-256 validation passed, `makepkg check()` passed 2/2 with no skips, archive extraction and extracted-package startup/capture passed. |
| macOS arm64, `macos-15` image `20261215.0602.1`, macOS 15.8.3 | Apple Clang 17.0.0, CMake 4.5.1, Ninja 1.13.2, Qt 6.12.1 from pinned aqt `3.3.1.dev79` with `qttasktree` | Scaffold 4/4. Configure found Qt TaskTree and built; CTest 2/2 (3 passes each, zero skips). QML lint, install, `plutil -lint` and `otool -L` (only `@loader_path`, `/usr/lib/` and `/System/Library/` dependencies), and clean Cocoa stage-bundle capture passed. CPack made `packaging-probe-0.1.0-macOS-arm64.dmg` (37,096,728 bytes). After moving `out/qt` to `out/qt-hidden`, stage capture was repeated; the DMG mounted read-only (disk5), plist and dependency checks passed, the mounted app rendered a capture, and `hdiutil detach` reported `disk5 ejected`. |
| Windows x86-64, `windows-2022` image `20261213.394.1` | MSVC 19.44.35230.0, CMake 3.31.6, Ninja 1.13.2, Qt 6.12.1 `win64_msvc2022_64` from pinned aqt `3.3.1.dev79` with `qttasktree`, NSIS v3.10 | Scaffold 4/4. Qt provisioning, configure and all 91 build steps passed. CTest 2/2: `starter.state` passed (3 passes) and `starter.window` passed (3 passes, zero skips) with the generated test environment `QT_QPA_FONTDIR=C:/Windows/Fonts` and no `QFontDatabase` warning. QML lint, install and stage capture passed; the stage check verified app-local `Qt6Core.dll`, `Qt6Qml.dll`, `Qt6Svg.dll` and `vcruntime140.dll`. CPack made `packaging-probe-0.1.0-win64.zip` (38,167,733 bytes); the extracted ZIP rendered a capture. NSIS built `packaging-probe-0.1.0-win64-setup.exe` (26,309,630 bytes). The per-user check installed silently under `%LOCALAPPDATA%\Programs\org.example.Packaging_Probe`, verified the Start Menu shortcut and uninstall registry entry, rendered a capture from the installed payload, then ran the silent uninstaller and confirmed removal of the payload directory, shortcut and uninstall key. Smoke runs cleared the launch `PATH` to `System32`, kept only `SYSTEMROOT`, `WINDIR`, `LOCALAPPDATA`, `APPDATA` and `USERPROFILE`, and used the deployed app-local Qt and MSVC DLLs; the provisioned SDK directory still existed at `D:/a/app-kit/app-kit/out/qt` on the runner. |

Warnings and diagnostics: Linux logged the optional Vulkan header misses
(including twice per configure during package build), the container
`journal-nocow.conf` `/etc/` tmpfiles notice and Node 20/24 action
annotations; it reported no compiler or QML diagnostics. macOS logged the
allowed one-time offscreen font-alias warning
(`Populating font family aliases took 76 ms. Replace uses of missing font
family "Sans Serif"...`), the Node action deprecation annotations and a
macOS arm64 capacity queue notice; configure no longer reported TaskTree or
CMP0156 warnings. Windows logged the optional Vulkan header misses, CMake's
expected `CMAKE_HAVE_LIBC_PTHREAD` failure on MSVC, windeployqt's skipped
`qopensslbackend.dll` and system `icuuc.dll` notices, Git LF-to-CRLF notices
from staging the generated repo, and Node deprecations. No Linux, macOS or
Windows compiler/QML/package failures appeared.

Downloaded artifacts: `linux-x86_64` (`stage.png`, `arch.png`,
`packaging-probe-0.1.0-1-x86_64.pkg.tar.zst`, 129,002 bytes),
`macos-arm64` (`stage.png`, `dmg.png`, DMG 37,096,728 bytes) and
`windows-x86_64` (`stage.png`, `zip.png`, `installer.png`, ZIP 38,167,733
bytes, setup EXE 26,309,630 bytes). Inspected all seven 520×360 captures
(Linux stage/arch, macOS stage/DMG, Windows stage/ZIP/installer); each showed
the mark, `Packaging Probe`, `Inactive` and the Toggle control. The full
artifact download first stalled and partly extracted; retried per artifact
with `TMPDIR` inside `out/tmp`.

## Milestone 5 verification

Host: Omarchy 4.6.1 x86-64, GCC 16.2.1, CMake 4.5.1, GNU Make 4.4.1,
Qt 6.12.1 (base, declarative, SVG and Wayland), pacman/makepkg 7.1.0.
Started on clean `main` at `20a92c1`. Before editing, ran the
[fresh Counter `dev-make` baseline](#build-and-tests) through
`desktop-file-validate`, with `COUNTER_CAPTURE_DIR="$PWD/out/captures/m5-baseline"`
and stage `out/stage/counter-m5-baseline`. Build, 3/3 tests, lint, install
and desktop validation passed. Inspected mouse/keyboard captures; the mark,
count, hints and focused control were visible. As before, configure reported
two missing optional `WrapVulkanHeaders` diagnostics and missing LinguistTools;
the RTL test logged the two expected `propagateSizeHints()` warnings.
Log: `out/logs/m5-baseline.log`.

### Generated Linux build and Arch distribution

From the kit root:

```sh
python3 tests/scaffold_tests.py -v
/usr/bin/python3 tests/scaffold_tests.py -v
python3 tools/scaffold/native-app-kit verify-snapshot
export TMPDIR="$PWD/out/tmp"
probe=$(mktemp -d "$PWD/out/m5/final.XXXXXX")
python3 tools/scaffold/native-app-kit new packaging-probe \
  --display-name 'Packaging Probe' --app-id org.example.Packaging_Probe --parent "$probe"
cd "$probe/packaging-probe"
git init -q
git add .
git -c user.name=CI -c user.email=ci@example.invalid commit -qm 'Generate packaging probe'

cmake --preset dev-make --fresh -DCMAKE_BUILD_TYPE=Release
cmake --build --preset dev-make --parallel 3
ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage
python3 packaging/check.py stage out/stage out/stage.png
python3 packaging/check.py prepare-arch out/arch
mkdir -p out/arch/{home,tmp} out/arch-unpacked
(cd out/arch && HOME="$PWD/home" TMPDIR="$PWD/tmp" MAKEFLAGS=-j3 makepkg --noconfirm)
bsdtar -xf out/arch/packaging-probe-0.1.0-1-x86_64.pkg.tar.zst -C out/arch-unpacked
python3 packaging/check.py stage out/arch-unpacked/usr out/arch.png
ldd out/arch-unpacked/usr/bin/packaging-probe
```

Scaffold tests passed 4/4 on Python 3.15.3 and 3.14.10; the installed skill
supplied the same packaging inputs. The 18 snapshot files verified at
`0.1.0-git.7530b84`. The generated Release app passed 2/2 CTest entries
(six Qt Test passes including setup and cleanup, zero skips), QML lint and
stage startup. `makepkg` checked the source SHA-256, passed 2/2 in `check()`
and produced one `packaging-probe-0.1.0-1-x86_64.pkg.tar.zst`. The stage
and extracted package passed desktop validation and rendered 520×360
captures with a clean environment (`PATH=/usr/bin:/bin`, temporary home,
no Qt import/plugin or loader overrides). `ldd` resolved Qt from `/usr/lib`
and listed no Qt Test library. The inspected capture showed the SVG mark,
title, initial status and full Toggle control. Both configure runs reported
the two optional Vulkan diagnostics; no compiler, QML, or packaging warnings.
Log: `out/logs/m5-linux-final.log`; files: `out/m5/final.rx0Vzi/packaging-probe/out/`.

The same generated flow also passed with the CI `package` preset. Used
Ninja 1.13.2 from `ninja-1.13.2-3-x86_64.pkg.tar.zst`: `url=$(pacman -Spdd ninja)`,
`curl -fsSL "$url" -o "out/m5/ninja/${url##*/}"`, then
`bsdtar -xf "out/m5/ninja/${url##*/}" -C out/m5/ninja usr/bin/ninja` and
`export PATH="$PWD/out/m5/ninja/usr/bin:$PATH"` from the kit root.
Generated a fresh probe under `out/m5/ninja-probe.EVFu7c/` and repeated the
commands above with `cmake --preset package`, `cmake --build --preset package`,
`ctest --preset package` and `cmake --install out/build/package` in place of
the Make variants. 2/2 CTest, QML lint, stage smoke, Arch `check()` (2/2) and
extracted artifact smoke passed with the same optional Vulkan diagnostics.
Inspected the staged capture. Log: `out/logs/m5-ninja.log`.

With the Arch archive extracted above, registered and launched it in an
isolated XDG environment:

```sh
stage="$PWD/out/arch-unpacked/usr"
work="$PWD/out/native"
mkdir -p "$work"/{config,data,cache,state}
update-desktop-database "$stage/share/applications"
env -i HOME="$HOME" XDG_CONFIG_HOME="$work/config" XDG_DATA_HOME="$work/data" \
  XDG_CACHE_HOME="$work/cache" XDG_STATE_HOME="$work/state" XDG_DATA_DIRS="$stage/share:/usr/share" \
  PATH="$stage/bin:/usr/bin:/bin" XDG_RUNTIME_DIR="$XDG_RUNTIME_DIR" WAYLAND_DISPLAY="$WAYLAND_DISPLAY" \
  DBUS_SESSION_BUS_ADDRESS="$DBUS_SESSION_BUS_ADDRESS" QT_QPA_PLATFORM=wayland QT_FORCE_STDERR_LOGGING=1 \
  QSG_INFO=1 gtk-launch org.example.Packaging_Probe
```

`hyprctl -j clients` showed a native Wayland window (`xwayland: false`) and
class `org.example.Packaging_Probe`; `readlink /proc/<pid>/exe` matched the
extracted executable. Used `grim -g` with the window geometry before and after
`wtype -k Tab -k space`, then closed that window by its address using
`hyprctl dispatch "hl.dsp.window.close({ window = \"address:$address\" })"` (`ok`).
The 1256×1537 Wayland capture showed the native dark Omarchy palette, keyboard
focus and status `Active`. Qt reported the default `C` locale from the clean
environment and switched to `C.UTF-8`; native OpenGL used Intel Mesa 4.6.
Log: `out/logs/m5-native.log`; XDG directories, client JSON and captures
are under the generated app's `out/native/`.

### Other packaging and runner checks

- `GOCACHE="$PWD/out/m5/go-cache" GOMODCACHE="$PWD/out/m5/go-mod" TMPDIR="$PWD/out/tmp" go run github.com/rhysd/actionlint/cmd/actionlint@v1.7.11 -color=false .github/workflows/build.yml` exited 0 with no lint diagnostics.
- Compared the generated workflow to the root workflow with `cmp` (identical).
  `git diff --cached --check` passed, `git ls-files 'out/**' 'build/**'
  'stage/**' 'dist/**'` returned no paths, and `git check-ignore -v` reported
  the kit and generated `out/` rules for logs, captures and packages. Neither
  the vendored snapshot nor the toolkit/Counter sources changed.
- Compiled the generated NSIS script with Debian NSIS 3.11 extracted under
  `out/m5/nsis.PBPNFv/root` (no install), from the app's `packaging/windows/`:
  `NSISDIR="$work/root/usr/share/nsis" "$work/root/usr/bin/makensis" -NOCONFIG "-DSTAGE=$work/stage" "-DOUTPUT=$work/fixture-setup.exe" -DVERSION=0.1.0 installer.nsi`.
  The input was an inert `stage/bin/fixture.txt`. Exit 0; `file` identified a
  Nullsoft GUI PE32 self-extracting archive. This tests the NSIS script and
  icon, not Windows deployment or installation. Log: `out/logs/m5-nsis.log`.
- Checked the published runner labels and Qt 6.8.3 desktop repositories for
  `clang_64` and `win64_msvc2022_64`. This checkout has no Git remote and
  neither a macOS nor Windows runner. The hosted matrix, macOS CMake bundle
  deployment/DMG mount and Cocoa startup, and Windows MSVC build, ZIP stage,
  installer launch and uninstall remain unrun. See [platform support](PLATFORM_SUPPORT.md)
  for the CI commands and release prerequisites.

## Milestone 4 verification

Host: Omarchy 4.6.1 x86-64, GCC 16.2.1, Qt 6.12.1, CMake 4.5.1 and GNU Make 4.4.1.
Before editing, clean `main` at `01ac288` passed the
[Milestone 3 baseline commands](#build-and-tests) with `COUNTER_CAPTURE_DIR`
set to `out/captures/m4-baseline` and staging at `out/stage/counter-m4-baseline`:
fresh `dev-make`, clean build, 3/3 tests, QML lint, staged install and
`desktop-file-validate`. Both normal/compact Counter captures were inspected.
The inherited optional Vulkan/Linguist diagnostics and two offscreen RTL
size-hint warnings remain; see `out/logs/m4-baseline.log`.

The checked-in snapshot is `0.1.0-git.7530b84` (18 files from commit
`7530b84e17bbe485ea1433b0b8fa0e1554253279`). Packing with
`--source <clean-checkout> --ref 7530b84 --version 0.1.0-git.7530b84` twice
produced identical ZIP and manifest SHA-256s; packing from the dirty working
tree failed as intended. `python3 tests/scaffold_tests.py -v` and
`/usr/bin/python3 tests/scaffold_tests.py -v` each passed 4/4 (Python 3.15.3 and
3.14.10): invalid input, Unicode/escaping, manifest contents, existing and
racing destinations, broken symlinks, installed skill and cleanup after a
failed render or corrupted payload.

### Independent projects

Generated `lumen-board` with default ID and URI under `first/Projects Ω/`.
Installed the skill into a temporary `skills/` directory and generated `atelier`
using its bundled CLI inside a network/filesystem namespace with the source
checkout absent. `atelier` used `--app-id org.example.Atelier --qml-uri
Example.Atelier`, the display name `Atelier "Été" < & \ 雪`, and a parent
directory `second/More projects/`.

Each project ran the commands below inside its own Bubblewrap sandbox:
`--unshare-net --unshare-pid --unshare-ipc --new-session`, `--clearenv`,
read-only binds for `/usr` and `/etc/fonts`, the merged-`/usr` symlinks
`/bin`, `/lib` and `/lib64`, a private `/proc` and `/dev`, and only that project
bound writable. `PATH=/usr/bin`, `LANG=C.UTF-8` and `QT_FORCE_STDERR_LOGGING=1`
were set; `HOME`, `TMPDIR` and `XDG_RUNTIME_DIR` were under the project's
`out/`. The source and skill paths were absent; the network namespace ID
differed from the host and `/proc/net/route` had no routes.

```sh
# lumen-board: integration=ON, desktop=dev.nativeappkit.lumen_board, theme=dark, size=320x280
# atelier: integration=OFF, desktop=org.example.Atelier, theme=light, size=560x380
cmake --preset dev-make --fresh -DNAK_WITH_OMARCHY="$integration"
cmake --build --preset dev-make --parallel 3
ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage
desktop-file-validate "out/stage/share/applications/$desktop.desktop"
QT_QPA_PLATFORM=invalid "out/stage/bin/$slug" \
    --capture "out/$slug.png" --theme "$theme" --size "$size"
QT_QPA_PLATFORM=invalid "out/stage/bin/$slug" --version
```

Both projects passed 2/2 CTest entries (6 Qt Test passes each including setup
and cleanup; zero skips). The compiled module loaded without QML warnings and
the window test verified Tab focus, Space activation and updated status. The
builds, `all_qmllint` and desktop metadata validation passed without warnings
other than two missing optional `WrapVulkanHeaders` diagnostics per configure.
Staged executables returned `0.1.0` and captured successfully. Inspected
the 320×280 dark Lumen Board and 560×380 light Atelier images: the mark, name,
status and control were legible; Atelier rendered the quotes, `<`, `&`,
backslash and `雪` as plain text. Logs are `out/logs/m4-{lumen-board,atelier}.log`;
screenshots and staged files are in each project under
`out/m4/probe.YuX3zK/`. Snapshot entries were also compared byte-for-byte
with their source Git blobs.

In the Atelier sandbox, `cmake -S . -B out/build/no-tests -G "Unix Makefiles"
-DBUILD_TESTING=OFF -DNAK_WITH_OMARCHY=OFF` and
`cmake --build out/build/no-tests --parallel 3` also passed;
`ldd out/build/no-tests/atelier` showed no Qt Test dependency.

Verification covers Qt 6.12.1, Linux x86-64, GNU Make and extant host Qt
libraries. The Ninja preset and generated Debian/GitHub Actions workflow
were not run. Minimum SDKs, macOS and Windows builds and publication
primitives, native renderer/launcher behavior for the starter, and distributable
packages remain unverified. Neither dependency installation nor desktop
configuration changes were needed.

## Milestone 3 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, Hyprland 0.57.2, GCC 16.2.1, Qt 6.12.1, CMake 4.5.1 and GNU Make 4.4.1. Before editing, clean `main` at `ff22ddd` passed the Milestone 2 fresh `dev-make` configure, clean build, offscreen suite (2/2; 8 Qt Test passes, no warnings), `all_qmllint`, staged install and desktop entry validation. Inspected both baseline captures in `out/captures/baseline/`.

### Build and tests

```sh
mkdir -p out/tmp out/logs out/captures/m3
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/captures/m3" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage/counter-m3
desktop-file-validate out/stage/counter-m3/share/applications/dev.nativeappkit.Counter.desktop

cmake -S . -B out/build/m3-generic -G 'Unix Makefiles' -DNAK_WITH_OMARCHY=OFF -DBUILD_TESTING=ON
cmake --build out/build/m3-generic --parallel 2
ctest --test-dir out/build/m3-generic -V --output-on-failure --no-tests=error
cmake -S . -B out/build/m3-no-tests -G 'Unix Makefiles' -DBUILD_TESTING=OFF
cmake --build out/build/m3-no-tests --parallel 2
ldd out/build/m3-no-tests/examples/counter/counter
```

- Normal and compiled-out builds passed all 3 CTest entries (16 and 15 Qt Test passes including setup and cleanup, respectively; no failures or skips). Temporary-store tests checked validation, write failures and original bytes; palette tests checked live token changes, source precedence, contrast degradation and fallback. The Omarchy fixture exercised absent state, aliases, atomic writes, a directory-to-symlink swap, updates to the target, language removal and a disabled watcher. Window tests verified mouse, keyboard, focus and live theme/RTL reflow with a long Arabic fixture translation.
- Compiler output, `all_qmllint`, QML runtime and desktop metadata validation were clean. Qt offscreen QPA logged `This plugin does not support propagateSizeHints()` twice in the live RTL test when the translated minimum height changed; the test allows that exact platform warning and asserts that wrapping fits. CMake reported `Could NOT find WrapVulkanHeaders (missing: Vulkan_INCLUDE_DIR)` twice and `Qt LinguistTools unavailable: Counter builds with source strings`. The no-tests executable did not link Qt Test.
- Qt Linguist and Ninja were absent. Parsed both `.ts` files with Python's `xml.etree.ElementTree` and matched all five QML sources and `%1` placeholders in each. Real `.qm` compilation, embedding and catalog loading remain unverified here; when LinguistTools is available, `counter.window` also checks the embedded German (including `de-AT` fallback) and Arabic catalogs. Other platforms, minimum SDKs, XCB, native pointer input, portal functionality and launcher registration were not exercised.

### Explicit capture runner

Run the staged executable with `--capture` and an existing destination directory. It selects offscreen/software rendering before starting Qt, ignores installed user preferences, waits for an exposed window and a ready mark, and writes PNG atomically. Use `--size WIDTHxHEIGHT` (logical pixels), `--theme light|dark|custom`, `--text-scale` or `--language` for fixtures. Qt's `QT_SCALE_FACTOR` separately controls display scale. Expect exit 0 on success, 1 on rendering or output failure, and 2 for invalid options or dimensions below the window minimum.

```sh
unset DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE QML_IMPORT_PATH QML2_IMPORT_PATH
export QT_QPA_PLATFORM=invalid QT_FORCE_STDERR_LOGGING=1
c=out/stage/counter-m3/bin/counter
for theme in light dark custom; do
  "$c" --capture "out/captures/m3/$theme.png" --size 320x336 --theme "$theme"
done
QT_SCALE_FACTOR=1.5 "$c" --capture out/captures/m3/light-large-scaled.png \
  --size 760x560 --theme light --text-scale 1.5
"$c" --version
"$c" --help
"$c" --capture out/captures/m3/missing-parent/test.png   # exit 1, missing directory
"$c" --capture out/captures/m3/invalid-size.png --size 200x200  # exit 2, no PNG
```

Inspected the three 320×336 captures, the 1140×840 scaled light capture, the 520×416 mouse capture showing `1`, and the 320×336 keyboard capture showing `2` with an amber focus outline. The 320×514 RTL fixture showed the mark and title mirrored and three lines of readable Arabic hint text at 1.5× type scale. Headers, tally, button and hints were visible without clipping in these captures.

### Native Wayland smoke

Used the [native smoke procedure below](#native-wayland-smoke) with the staged `out/stage/counter-m3/bin/counter`, `XDG_CACHE_HOME="$PWD/out/native-cache-m3"` and `out/logs/m3-native.log`. `hyprctl -j activewindow` confirmed the PID, class `dev.nativeappkit.Counter`, `xwayland: false`, and a 1005×608 logical tile at 1.25×. The inspected 1256×760 `native-auto.png` and `native-auto-keyboard.png` used the installed palette's dark surfaces and orange accent. Tab and two Space presses took the count from `0` to `2` with visible focus. The app used Intel Mesa OpenGL 4.6 and exited 0 after compositor close. Qt logged the same app-ID registration warning as Milestone 2.

A second launch used `XDG_CONFIG_HOME="$PWD/out/m3-preference-fixture"` and `QT_QPA_PLATFORMTHEME=` with a fixture `Native App Kit/counter/preferences.ini` (`theme=custom`, `textScale=1.5`, `omarchy=false`, `language=en` in the sections documented in [Design system](DESIGN_SYSTEM.md#counter-preferences)). The inspected 616×760 `native-preferences.png` showed the custom purple accent and larger text. Compositor close returned exit 0; Qt logged `Failed to register with host portal` (`org.freedesktop.portal.Error.Failed`: `Could not register app ID: App info not found for 'dev.nativeappkit.Counter'`). Live Omarchy changes were exercised only in temporary tests. Captures, fixture, stage and logs are ignored under `out/`.

## Milestone 2 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, Hyprland 0.57.2 (`0.57.2-12.1`), GCC 16.2.1, CMake 4.5.1, GNU Make 4.4.1 and Qt 6.12.1 (base, declarative, SVG and Wayland). Ninja and Qt Linguist were absent. At clean `main` checkpoint `9d7d966`, `cmake --list-presets` and `cmake --preset dev-make` reported the missing `CMakePresets.json`; `ctest --show-only --no-tests=error` listed 0 tests. That checkout contained documentation only.

Final build, tests, capture and install commands, from the repository root:

```sh
mkdir -p out/tmp out/logs out/captures
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 4
ctest --preset dev-make --output-on-failure --no-tests=error
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage/counter
desktop-file-validate out/stage/counter/share/applications/dev.nativeappkit.Counter.desktop
cmake -S . -B out/build/no-tests -G "Unix Makefiles" -DBUILD_TESTING=OFF
cmake --build out/build/no-tests --parallel 4
ldd out/stage/counter/bin/counter
```

- The first build hit the host `/tmp` quota. With `TMPDIR` in `out/`, the clean build and the `BUILD_TESTING=OFF` build succeeded without compiler warnings. Both configure runs reported `Could NOT find WrapVulkanHeaders (missing: Vulkan_INCLUDE_DIR)` twice; OpenGL was available. The staged binary linked system Qt libraries and had no Qt Test dependency.
- Both CTest runs passed 2/2 (`counter.state`, `counter.window`); verbose totals were 8 Qt Test passes including setup and cleanup, zero failures or skips, and no Qt or QML warnings. The window test used the offscreen QPA plugin and software rendering. `all_qmllint` completed without diagnostics. The capture directory must exist; a failed image grab or write fails the test.
- Inspected `out/captures/normal-mouse.png` (520×416, count `1` after a click) and `out/captures/compact-keyboard.png` (320×336, count `2` after Tab and two Space presses). The mark, count, button and keyboard hint were legible with no clipping; the compact capture showed the amber focus border. Enlarging the native window prompted a layout fix to keep the count grouped with its label.
- Staged `bin/counter`, the reverse-DNS desktop entry, hicolor SVG and MIT license under `out/stage/counter/`. `desktop-file-validate` returned success without diagnostics.

### Native Wayland smoke

The staged binary ran in the existing Omarchy session with its inherited `QT_QPA_PLATFORMTHEME=qtengine`. Launch and capture commands (assign `geometry` and `address` from `hyprctl` only after confirming the focused window belongs to the new `pid`):

```sh
unset QML_IMPORT_PATH QML2_IMPORT_PATH QT_QUICK_BACKEND QSG_RHI_BACKEND QT_PLUGIN_PATH LD_LIBRARY_PATH
QT_QPA_PLATFORM=wayland QT_FORCE_STDERR_LOGGING=1 QSG_INFO=1 XDG_CACHE_HOME="$PWD/out/native-cache" \
  "$PWD/out/stage/counter/bin/counter" >out/logs/native.log 2>&1 &
pid=$!
hyprctl -j activewindow
# After the window maps, verify the PID, class and xwayland fields.
active=$(hyprctl -j activewindow)
address=$(jq -r '.address' <<<"$active")
geometry=$(jq -r '"\(.at[0]),\(.at[1]) \(.size[0])x\(.size[1])"' <<<"$active")
grim -g "$geometry" out/captures/native-initial.png
wtype -k Tab -k space -k space
# Allow the updated frame to be presented.
grim -g "$geometry" out/captures/native-keyboard.png
hyprctl dispatch "hl.dsp.window.close({ window = \"address:$address\" })"
wait "$pid"
```

Hyprland reported title `Counter`, class `dev.nativeappkit.Counter`, `xwayland: false`, and a 1005×608 logical tile at 1.25× display scale on the final run. The two inspected 1256×760 PNGs show count `0` before input and `2` with visible keyboard focus after input. Qt used the threaded scene graph and Intel Mesa OpenGL 4.6. The close dispatch returned `ok` and the app exited 0. The Qt platform plugin logged `Failed to register with host portal` (`org.freedesktop.portal.Error.Failed`: `Could not register app ID: Connection already associated with an application ID`); no QML warnings appeared.

Mouse activation was covered by the offscreen test; native pointer input, launcher registration, real portal dialogs, packaged execution, XCB, the Qt 6.8 / minimum compiler versions, Ninja and other OS/architecture targets were not exercised. Light/dark switching, catalogs/RTL and shared theming are Milestone 3 work. Logs, images and staged files are local ignored output.

## Milestone 1 research baseline

Observed toolchain: Omarchy 4.6.1 (package `4.6.1-1`), Linux x86-64, GCC 16.2.1, Clang 23.1.5, CMake 4.5.1, GNU Make 4.4.1, Qt 6.12.1 (`qt6-base`, `qt6-declarative`, `qt6-svg`, `qt6-wayland`), Python 3.15.3 on PATH and `/usr/bin/python3` 3.14.10. Qt Test, D-Bus CMake metadata, offscreen/Wayland/XCB plugins and `qmllint` available. Ninja and `qt6-tools` (Linguist tooling, including `lrelease`) absent. No package installation is needed for the planned Milestone 2 Make build; add tooling only with approval if later needed.

Research was done with throwaway temporary directories. To reproduce the isolated upstream probe, use a fresh temp directory and the inspected local skill (match its content against the commit in [Upstream sources](UPSTREAM_SOURCES.md)):

```sh
probe=$(mktemp -d)
mkdir "$probe/starter" "$probe/home" "$probe/runtime"
chmod 700 "$probe/runtime"
cd "$probe/starter"
export HOME="$probe/home" XDG_CONFIG_HOME="$probe/home/config"
export XDG_STATE_HOME="$probe/home/state" XDG_DATA_HOME="$probe/home/data"
export XDG_RUNTIME_DIR="$probe/runtime" QT_QUICK_BACKEND=software LANG=C.UTF-8
unset DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE QT_QPA_PLATFORMTHEME
"$OMARCHY_PATH"/default/agents/skills/omarchy-make-app/scaffold research-counter 'Research Counter' --no-build
bin/build
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure --no-tests=error
QT_QPA_PLATFORM=offscreen ctest --test-dir build -V --no-tests=error
/usr/lib/qt6/bin/qmllint --unqualified disable src/*.qml
QT_QPA_PLATFORM=offscreen OMARCHY_LOOK_SCREENSHOT="$probe/starter.png" \
  OMARCHY_LOOK_KEYS=Space timeout 15s ./build/research-counter
file "$probe/starter.png"
cmake --install build --prefix "$probe/staged"
```

Results: upstream scaffold generated 20 files, built successfully using Make, and CTest passed twice (1/1; verbose run reported 14 Qt Test passes including setup and cleanup, zero failures or skips). Verbose output included a `qtengine.configwatcher` missing-config warning from the isolated home. Upstream `qmllint` returned success with its documented `QQmlApplication.layoutDirection` warning. Capture produced a 960×680 PNG, inspected directly: the label showed `1 press` and the Count control had black text with no discernible filled background in the offscreen software run. Install staged the binary, desktop entry, SVG icon and license under the temporary prefix. This probe exercised no real external portal or native desktop window and no other OS. The temporary snapshots, logs and image are not repository inputs.

## Milestone 12.1 verification

Documentation-only milestone, 2026-12-24, Omarchy x86-64, Qt 6.12.1, on
`main` at `5b5c556` (Milestone 12, in progress). Another session committed
that revision while this audit was running; the baseline below was repeated
on it in a separate build directory.

```sh
cmake -S . -B out/m12.1/build -DCMAKE_BUILD_TYPE=Debug
cmake --build out/m12.1/build -j"$(nproc)"
ctest --test-dir out/m12.1/build --output-on-failure --no-tests=error
cmake --build out/m12.1/build --target all_qmllint
python3 tests/scaffold_tests.py
python3 tools/scaffold/native-app-kit verify-snapshot
```

Build and CTest 4/4 passed, scaffold 4/4 on the default `python3`, and the
snapshot verified 18 files. The build, test and lint log contained no
"warning" line. No app code changed in this milestone, so no screenshots,
staging or package checks were run.

Payload findings came from `ldd`, existing APK and hosted-run listings and
the Qt SBOMs; see the [audit](QT_LICENSING_AUDIT.md#evidence-used). No
Android, iOS, macOS or Windows build was run for this milestone. Flutter,
Avalonia and Slint were evaluated from documentation only. The gnu.org
license page timed out; license text came from Qt's LGPL page and the locally
installed GPLv3.

## Milestone 15 verification

2026-12-25, Omarchy x86-64, Qt 6.12.1, Ninja from `out/m5/ninja/usr/bin`. The
baseline before editing passed: `dev-make` and `dev` CTest 4/4, `all_qmllint`,
install, scaffold 7/7 on Python 3.15.3 and 3.14, 33 snapshot files. The
snapshot is unchanged.

Scaffold tests are now 9/9. Default output differs from the previous generator
only in `app/Main.qml`. A project generated by a freshly installed skill
(`--platforms desktop,android,ios`, a display name with quotes, markup and CJK)
outside the checkout gave:

| Check | Result |
|---|---|
| `dev` and `package`, without network (`unshare -rn`) | CTest 2/2 each, `all_qmllint`, stage, license check passed |
| Arch `prepare-arch`, `makepkg`, extracted package | CTest 2/2 and capture passed |
| `android-debug` APK, `android` APK and AAB | Built for both ABIs; 16 KiB `zipalign` and `bundletool validate` passed; `all_qmllint` passed |
| APK contents | Exact label, placeholder icon, notice texts, SVG plugins |
| `smoke.py android`, API 36 x86-64 emulator | Launched; touch, resume in the same process, dark landscape at font scale 2.0 |
| Seeded QML reference error and missing type | `smoke.py` failed both times |
| Host build with `-DIOS=ON` | Compiled. Checks syntax only, not iOS |

The first Android build failed because the mobile entry point did not link the
app module; fixed. Qt's default manifest adds `INTERNET`,
`ACCESS_NETWORK_STATE` and external-storage permissions.

Hosted run
[51802460332](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51802460332)
at `f17efef` then generated `sample-tool` from the installed skill
(`--platforms desktop,ios`), built it for the iOS Simulator and passed
`smoke.py ios`. The inspected capture shows the icon mark, name, status and
button inside the safe areas; the bundle holds the notices, ID
`dev.nativeappkit.sample-tool` and the slug as display name. It checks launch
only: no touch, rotation or resume. Evidence: `out/hosted/51802460332/`.

Not run: iOS interaction tests or device builds, a physical phone, release
signing, and Windows or macOS builds of the changed starter view.

## Milestone 14 verification

### Closeout: hosted iOS run 51860750610

2026-12-25, `47dc269`, macOS 15.8.3, Xcode 16.4, Qt 6.12.1. This was the first
run of `reference-apps-ios.yml` without Python. All three apps built and 6 of 8
tests passed: both Focus tests, Markdown draft restore, Image Converter (the
export matched the private result) and the two diagnostics, import after a
cancelled export and after later typing in the same process.

- `testImportAfterRelaunch` failed. The picker listed the 13-byte
  `Untitled.md`, ignored two taps on it, and File Provider logged `-1005 The
  file doesn't exist`. This test neither cancels nor types after exporting, and
  it had passed before. Cancel and typing are therefore not needed to trigger
  the failure, which is intermittent. The cause is unknown.
- `testExportCancelAndImport` failed before importing. The video shows the save
  picker still open after the tap on Cancel. "Not exported" was found behind it,
  and the next tap on Export could not reach the button. The test now also
  waits for Save to disappear; **that change has not run**.

The end-state and layout screenshots and frames of the cancel video were
inspected. The `focus-reminder` screenshot shows the home screen without the
banner, although the test found the notification. Evidence is in ignored
`out/hosted/51860750610/`. `go test ./...` and the `dev` configure, build,
CTest 4/4, `all_qmllint` and install passed on Omarchy before the run.

**Known limitation, accepted by the owner (2026-12-26):** on the iOS Simulator,
Markdown import intermittently fails: the picker stays open and File Provider
reports that the listed file does not exist. It has not been tried on an iOS
device. The unused diagnostic tests were removed with the closeout; they are in
Git history.

### Hosted iOS runs 51817185865 and 51829268565

Run 51817185865 at `cff9d37` passed 4 of 6. `testImportAfterRelaunch` failed
at export, before importing: the previous test's `Untitled.md` was still
there, and after Replace the picker was still spinning, with only the old file
left, in `.Trash`. The workflow now clears exports before each test.

Run 51829268565 at `96dd7b0` (branch `m14-ios-diag`) passed
`testImportAfterRelaunch` on the unchanged app, so Markdown import works on the
Simulator in a new process. It also passed with multiple selection, with a
Markdown-only filter and over an existing file (Replace), so the hang above
did not recur. `testExportCancelAndImport` failed again. The tap registers, but
File Provider answers `-1005 The file doesn't exist` for the listed item and
the picker reports an empty selection. No passing test logged this. The cause
is unknown, and it has not been tried on a device.

Run 51842439581 at `63dc46b` showed that import also works after an export in
the same process, immediately or 60 seconds later, and after a cancelled export
followed by a relaunch. `testExportCancelAndImport` still failed with the same
error. One Focus test, which had passed in the three earlier runs of the day,
failed because XCTest could not terminate the app.

Run 51846828914 at `c0f8fe9` got no hosted macOS runner, so the separate cancel
and edit tests have not run.

Run [51802457584](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51802457584)
at `f17efef` was cancelled with no hosted macOS runner, so
`testImportAfterRelaunch` has still not run. Run 51804604834 at `cff9d37` was
cancelled the same way.

### Hosted iOS run 51799500737

At `e68370c`, finished 2026-12-25: four passed,
`testExportCancelAndImport` failed again. The picker ignored a tap on the
thumbnail and then a second one, so the earlier explanation (a tap on the file
name) was wrong. The image export again matched its private result. Qt 6.12.1
only forwards what `UIDocumentPickerViewController` reports, and the source
shows no cause. The passing image import differs in using multiple selection
and in following a relaunch. `testImportAfterRelaunch` was added to separate
app state from the picker itself; **it has not run**.

[Generated app run 51799503383](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51799503383)
was cancelled because no hosted macOS runner picked it up. No step ran.

### Hosted runs 51759735610 and 51759738720

Both at `014aeb6`, finished 2026-12-25. Desktop run
[51759738720](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51759738720)
passed on macOS arm64 and Windows x86-64. iOS Simulator run
[51759735610](https://github.com/OscarLawrence/app-kit-for-qt/actions/runs/51759735610)
passed four of five tests: both Focus tests, Markdown draft restore and Image
Converter. The exported image matched the private result by SHA-256, which is
not the empty-file digest; the app listed it at 3.01 MiB.

`testExportCancelAndImport` failed in its import step. Cancelled and completed
export worked (10-byte `Untitled.md`, label `Exported`). Tapping that file in
the open picker did nothing: the picker stayed open, the cell was not selected
and the edited draft was unchanged. The tap was at the cell centre, about where
the file name begins. The test now taps the thumbnail and logs a second tap if
one is needed. **That explanation and change are unverified**, so Markdown
import on iOS is not proven. Evidence is in ignored `out/hosted/51759735610/`.

In progress, 2026-12-25, Omarchy x86-64, Qt 6.12.1. The kit snapshot in the
three apps is `0.1.0-git.9fc5180` (33 files, all matching their manifests).
Each app also received the current licensing files.

### Desktop

- Kit: `cmake --preset dev-make --fresh`, build, CTest 4/4, `all_qmllint`, no
  warnings. `python3 tests/scaffold_tests.py` 7/7.
  `python3 tools/scaffold/app-kit-for-qt verify-snapshot` passed.
- Each app: package preset configured fresh, clean build, CTest 2/2,
  `all_qmllint`, stage, `packaging/check.py` and `licenses.py --sbom`.
- Hosted `reference-apps.yml` (macOS arm64 and Windows x86-64):
  - 51698221266: macOS passed; Windows failed (Focus needed `mincore`, Image
    Converter could not rename an open file, a test assumed Unix paths).
  - 51700008679: macOS passed; Windows Image Converter still failed, because
    the image writer kept the file open.
  - 51701845781: both failed to build Markdown: its `Document.h` shadowed the
    kit's `document.h` on file systems that ignore case.
  - 51751181917 at `bd409e2`: all three apps passed build, CTest, lint, stage,
    CPack and package checks on both platforms.
- The Windows license check warns about Qt's `qmltooling` debugging plugins,
  as recorded for Milestone 13.

### Android emulator

API 36 x86-64, 1080×2340, ANGLE; debug APKs from each app's `android` preset.
Screenshots are in the ignored `out/m14/`.

| App | Passed |
|---|---|
| Focus | Permission allow, deny and later grant; countdown resumes; exact alarms (window 0) deliver focus and break notifications in the background; pause and reset cancel them; force-stop drops them and reopening schedules them again. |
| Markdown | Import; keyboard layout; draft restored after force-stop; export with exact bytes, original unchanged; cancelled export keeps the draft as "Not exported"; unsaved-changes prompt on Import. |
| Image Converter | Pick, convert, export; session restored after force-stop. |

All three were inspected in portrait, in landscape (two panes where the app has
them) and at font scale 1.6 in the dark theme. Fixed from screenshots: invisible
disabled stepper arrows, a clipped format name and a clipped second max-size
stepper at large text.

Not exercised on the emulator: cancelling a running batch and interrupting a
conversion (host tests cover both), export write failure, right-to-left,
reboot, TalkBack.

### Physical phone

Android 14, ARM64, 720×1612, used in landscape with a German system language
and dark theme. The same debug APKs (arm64-v8a and x86_64).

| App | Passed |
|---|---|
| Focus | Permission allow; exact alarms deliver both notifications in the background; force-stop and reopen schedules them again; pause cancels them. |
| Markdown | Import; draft restored after force-stop as "Not exported"; cancelled export; export with the edited text, original unchanged. |
| Image Converter | Pick, convert, export with identical bytes, source unchanged; session restored after force-stop. |

In landscape the Android keyboard opens its full-screen text field over the
Markdown editor. The apps were uninstalled and the test files removed.

### iOS Simulator

`reference-apps-ios.yml` runs `tests/ios-reference/` on a hosted macOS runner.
Run 51754999528 built all three apps and passed 3 of 5 tests:

| Test | Result |
|---|---|
| Focus: reminder in the background, running state resumes | Passed |
| Focus: denial, paused state resumes, landscape | Passed |
| Markdown: draft survives termination, landscape | Passed |
| Markdown: cancel, export, import | Failed: the edit menu stayed open while typing and swallowed the Export tap. |
| Image Converter: convert, restore, export, import | Failed in the test: the multi-file picker was not confirmed with Open. Conversion, restore and export passed before that. |

The menu now closes on typing (checked on the Android emulator, desktop tests
pass), the test confirms the picker, and the workflow compares exported image
bytes. Run 51757320595 with these fixes **did not start**: GitHub reported
failed account payments or a spending limit. The fixes are unverified on iOS.

The first run's picker listed the exported image as "Zero KB". The app had read
the file back and reported it exported; the new byte comparison has not run, so
this is open.

After the repository became public, runs 51759735610 (iOS) and 51759738720
(desktop) were started and their macOS jobs retried once. Windows passed with
the Markdown fix and the rename. No macOS job ran: "not acquired by Runner of
type hosted even after multiple attempts". The Markdown fix was not rerun on
the phone.

### Not verified

The two tests above on iOS, iOS devices, and on the phone portrait layout and
large text.
