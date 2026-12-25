# Platform support and distribution

The [generator](../README.md#start-a-standalone-app) supplies the packaging
files and the [native CI workflow](../.github/workflows/build.yml). In this
repository CI generates a probe from the pinned toolkit snapshot. In a
generated repository the same workflow builds that app directly.

For the [0.1.0-dev.1 source candidate](RELEASE_NOTES.md), current verification
is Linux x86-64 with Qt 6.12.1 locally, plus the fresh generated-probe hosted
run [51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
at `21c9a6f` on Linux x86-64, macOS arm64 and Windows x86-64. The reference
apps remain unverified on macOS and Windows; the historical fourth run
remains additional probe evidence.

For Milestone 11, the approved hosted iOS workflow run
[51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
at `01baa6b` verified the iOS Simulator interactions, icon catalog and
unsigned device build described below; earlier run
[51642485106](https://github.com/OscarLawrence/app-kit/actions/runs/51642485106)
at `b1a4a0b` verified the baseline simulator and device build. See
[hosted iOS verification](DEVELOPMENT.md#hosted-ios-verification-run-51657020942).

| Target | CI image and distribution | Verification |
|---|---|---|
| Linux x86-64 | Arch Linux `base-devel` container on `ubuntu-24.04`, rolling system Qt, GNU toolchain; staged desktop entry and Arch package | Hosted build, CTest, lint, stage and extracted package capture passed with Qt 6.12.1 in runs `51607477567` and `51631512068`. Native Wayland launch by desktop ID passed locally on Omarchy. |
| macOS arm64 | `macos-15`, Apple Clang and Qt 6.12.1 `clang_64`; deployed `.app` and unsigned DMG | Fresh candidate probe run `51631512068` passed build, CTest 2/2, lint, stage bundle startup and mounted-DMG launch/detach with the SDK path hidden. Native desktop interaction remains unverified. |
| Windows x86-64 | `windows-2022`, VS 2022 and Qt 6.12.1 `win64_msvc2022_64`; deployed ZIP and unsigned per-user NSIS installer | Fresh candidate probe run `51631512068` passed build, CTest 2/2 including `starter.window` with `QT_QPA_FONTDIR`, QML lint, stage and ZIP startup, and per-user install/launch/uninstall with app-local DLLs and a cleared launch environment. |
| macOS x86-64 | `macos-15-intel` is advertised; needs a dedicated native build and compatible SDK | Unverified and outside the current matrix. |
| Linux arm64, Windows arm64 | Native toolchain and compatible Qt/runtime when infrastructure is available | Secondary, unverified. |
| Android | [Qt 6.12.1 Android Counter](ANDROID.md), API 28 minimum, API 36 target, ARM64 and x86-64 | APK install, launch, SVG, touch, private settings, resume and restart passed on API 36 x86-64 emulator (ANGLE) and an API 34 ARM64 phone. The AAB local split install and launch passed on the emulator. |
| iOS | Qt 6.12.1 for iOS (`ios_simulator_arm64` and `ios_device`) with macOS host Qt and Xcode 16 or newer; Xcode `Counter.app` bundle with icon asset catalog | Hosted run [51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942) on `macos-15-arm64` (Xcode 16.4, SDK 18.5) at `01baa6b` passed: iPhone 17 Pro simulator (iOS 26.2) arm64 build/install/launch, QML/SVG, seeded count 7 restore, Count tap to 8 with changed-count background save (`count=8` after tap/restart), Arabic/RTL switch (mirrored mark), safe areas/rotation (landscape tap to 8), no unexpected keyboard/text field, dark appearance, icon/localization plist checks, home-screen icon, and an unsigned arm64 `iphoneos` build with icon/localization checks. Counter has no text input, so keyboard presentation for a text field remains unverified. Run [51685119507](https://github.com/OscarLawrence/app-kit/actions/runs/51685119507) at `63487ed` added the Milestone 12 [mobile probe](../examples/mobile-probe/): text keyboard, draft restore, notifications, document export/import, large text, RTL and rotation on the simulator. Device install/launch, provisioning, signing, archive, IPA/TestFlight remain unverified. |

The Focus, Markdown and Image Converter reference apps also build for Android
and passed workflow checks on the API 36 x86-64 emulator and an Android 14 ARM64
phone ([Milestone 14](DEVELOPMENT.md#milestone-14-verification)). Their iOS
Simulator builds pass Focus, draft and image export and import tests. Markdown
import intermittently fails there (File Provider reports a missing file). iOS
devices are unverified.

See [Milestone 5 verification](DEVELOPMENT.md#milestone-5-verification) for
commands, warnings and runner limitations. The [Focus reference app](DEVELOPMENT.md#milestone-6-verification)
was additionally built, tested, staged, packaged and smoke-checked on Linux
x86-64 locally; its macOS and Windows paths were not run. The
[Markdown reference app](DEVELOPMENT.md#milestone-7-verification) passed
Linux x86-64 stage and Arch package verification and used Qt's fallback file
dialogs on isolated Wayland. Its portal, macOS and Windows paths remain
unverified. The [Image Converter reference app](DEVELOPMENT.md#milestone-8-verification)
passed Linux x86-64 Debug/Release tests, stage and Arch checks, display-free
`formats`/`convert --json` and a native Hyprland smoke with system Qt image
plugins; native dialog selection, drag and drop, portal, macOS and Windows
paths remain unverified. The workflow asserts the runner
architecture, logs compiler/Qt versions, uses read-only repository permissions
and pins actions by commit. The Arch image is rolling; its package build
records installed versions in `.BUILDINFO`. See the [first hosted run](DEVELOPMENT.md#first-private-hosted-run)
for the exact compiler, SDK and artifact results.

## Hosted verification: approval and repository needed

Milestone 5.1 initially found no Git remote or matching repository. The
user subsequently authorized creating and pushing to `OscarLawrence/app-kit`.
The repository is private; `gh repo view` reports `ADMIN`, and
`gh api repos/OscarLawrence/app-kit/actions/permissions` reports
`enabled: true` and `allowed_actions: all`. GitHub lists `ubuntu-24.04`,
`macos-15` (arm64) and `windows-2022` as
[standard runners for private repositories](https://docs.github.com/en/actions/reference/runners/github-hosted-runners#standard-github-hosted-runners-for--private-repositories).
The owner confirmed expected included compute and approved private matrix
runs. `origin` tracks `OscarLawrence/app-kit`. The
[fourth run](https://github.com/OscarLawrence/app-kit/actions/runs/51607477567)
at `0e8fa42` passed every job: Linux build/tests/lint/stage/Arch checks and
startup, macOS build/tests/lint/bundle startup and mounted-DMG launch/detach
with the SDK path hidden, and Windows build/tests/lint/stage/ZIP startup plus
per-user install/launch/uninstall with app-local DLLs and a cleared launch
environment. See the
[fourth run evidence](DEVELOPMENT.md#fourth-hosted-run-and-windows-verification).
After approval, the [fifth run](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
at `21c9a6f` passed the same matrix for the current candidate probe (only
`docs/HANDOFF.md` differs from source checkpoint `5314d0b`); see the
[fifth run evidence](DEVELOPMENT.md#final-hosted-native-retest-run-51631512068).
Additional runs need approval. An empty private `Vindao/app-kit` was created
under the initial authorization before the destination changed; it received
no push and is outside this verification run.

1. Approve an existing private repository and provide its `OWNER/REPO`, or
   authorize creating a private repository such as `OscarLawrence/native-app-kit`
   and pushing the reviewed branch/history. The account must have write access
   for that branch and permission to add the workflow. A repository admin
   must allow Actions and the workflow's pinned actions, including
   `ilammy/msvc-dev-cmd`, and confirm access to standard runners and sufficient
   included minutes or approved spending.
2. After approval, create an empty repo only if needed (`gh repo create
   OWNER/REPO --private`), then check `gh repo view OWNER/REPO --json
   visibility,viewerPermission` and confirm `PRIVATE` and write/admin access.
   An admin can inspect repository settings or query `gh api
   repos/OWNER/REPO/actions/permissions` and the applicable allowed-actions
   policy. Organization rules and billing may also need admin confirmation.
3. Configure the approved URL (`git remote add origin
   https://github.com/OWNER/REPO.git`). Push the approved revision
   (`git push -u origin main` for a new empty repo). For an existing repo
   use the approved branch and do not overwrite its history. If Git has
   no working HTTPS credential helper, use `git -c credential.helper=
   -c 'credential.helper=!gh auth git-credential' push -u origin main` for
   the approved new repo. The workflow triggers on push or pull request;
   it does not have a manual dispatch trigger.
4. Find the run for the pushed SHA with `gh run list -R OWNER/REPO --workflow
   build.yml --commit SHA`, monitor it with `gh run watch RUN_ID -R OWNER/REPO
   --exit-status`, and save `gh run view RUN_ID -R OWNER/REPO --log` and
   `gh run download RUN_ID -R OWNER/REPO --dir out/hosted/RUN_ID` outputs
   under ignored `out/hosted/`. If a runner or action is blocked, record the
   exact error and required permission/image/billing action.
5. Record the run URL and SHA, actual runner images/architectures, compiler
   and Qt versions, registered CTest results (including skips), QML lint,
   warnings, package checks and inspected captures. Require these checks:

   | Job | Evidence beyond compilation, tests and lint |
   |---|---|
   | Linux x86-64 | Validate desktop metadata, render from the CMake stage, pass Arch checksum and `makepkg check()`, then extract the archive and render with distro Qt. Retain the separate local native Wayland evidence. |
   | macOS arm64 | Verify the stage bundle's plist and dependency paths, render via Cocoa without SDK paths, mount the DMG read-only, repeat the bundle/launch checks from the mount and detach successfully. |
   | Windows x86-64 | Check deployed app-local DLLs and render from stage, extracted ZIP and installed payload without SDK paths. Confirm the per-user shortcut and uninstall registration after install and removal of files, shortcut and registration after uninstall. |

    The smoke checks clear SDK environment variables. The updated macOS job
    also moves the provisioned SDK after CPack deployment and repeats the
    stage capture and mounted-DMG check with the original SDK path absent.

These are development artifact checks using capture mode and a clean process
environment. Capture mode uses software rendering; this matrix does not replace
interactive smoke tests or clean-machine release verification. Fix issues
found in native runs and record the rerun before updating support claims.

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
- **Android:** Qt's CMake deployment packages Counter's native targets,
  Qt activity and runtime as an APK or AAB. APK installation and bundle
  split installation use a separately approved local test key. See the
  [pinned workflow and production gates](ANDROID.md).
- **iOS:** Counter has an explicit `IOS` branch with `mobile_main.cpp` and its
  own `Counter.app` bundle (`OUTPUT_NAME "Counter"`, display name, reverse-DNS
  identifier and versions) separate from desktop install and macOS DMG rules.
  Presets use the macOS host Qt at `$NAK_IOS_QT/macos` with the split
  `ios_simulator_arm64` or `ios_device` toolchain. Qt's generated
  `Info.plist` and launch screen are used, with `de`/`ar` localizations from
  root `I18N_TRANSLATED_LANGUAGES`; Counter supplies a single-size 1024×1024
  opaque icon asset catalog (`AppIcon`). Hosted run 51657020942 at `01baa6b`
  passed simulator interactions, RTL, safe areas/rotation, icon catalog and
  an unsigned arm64 device build; signing, provisioning, archiving,
  IPA/TestFlight and real device install/launch remain unverified.

Clean startup verifies that a staged executable can render with the expected
QPA, QML modules and SVG plugin. Desktop identity, shortcut conventions,
theme changes, native dialogs and installer behavior still need platform
checks when applicable. Run each workflow on its named target before
claiming support.

## Before release

[Licensing](LICENSING.md#readiness-by-platform) records distribution readiness
per platform. None is currently approved for public distribution.

Record source and toolkit revisions, exact SDK/runtime and package contents.
Audit every shipped Qt module and plugin, their third-party notices and
applicable source/relinking requirements, plus the MSVC redistributable terms.
See [licensing](LICENSING.md) and [upstream sources](UPSTREAM_SOURCES.md). Supply the licenses
and any required source alongside the binaries before redistribution. Test on
clean target systems. Public macOS releases need an approved Developer ID,
notarization and stapling workflow; arm64 tooling can use ad hoc signatures for
local execution. Plan an approved Authenticode certificate and timestamping
for Windows. Keep credentials outside Git. CI artifacts are development
outputs; the workflow neither publishes a release nor uses signing credentials.
