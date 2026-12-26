# Status

**Current checkpoint:** Version `0.1.0` was released on 2026-12-26
([release](https://github.com/OscarLawrence/app-kit-for-qt/releases/tag/v0.1.0),
[verification](DEVELOPMENT.md#010-release-verification)). Milestone 17 is
complete.

After 0.1.0, local unpushed work moves the kit document header to
`document_io.h`, allows the Qt animation timer warning in all window tests and
the template, refreshes the snapshot to `0.1.0-git.b2dae69` with the three
reference apps' vendored copies, and updates two pinned actions to Node.js 24.
See [changes after 0.1.0](DEVELOPMENT.md#changes-after-010-verification) and
[handoff](HANDOFF.md). Pushing, hosted runs and the release version need the
owner's approval.

Milestone 16: the generator and skill installer are a Go CLI with a `doctor`
command, generated apps use CMake scripts for package checks, and no Python
remains ([ADR 0021](decisions/0021-no-python.md)). Verified on Linux, the
Android emulator and hosted macOS, Windows and iOS Simulator
([verification](DEVELOPMENT.md#milestone-16-verification)). Sections below that
mention Python record earlier milestones.

Milestone 15: `new --platforms` adds Android and iOS to the desktop project
([ADR 0020](decisions/0020-multi-platform-generation.md)). Desktop and Android
passed, and a generated app built and launched on the iOS Simulator
([verification](DEVELOPMENT.md#milestone-15-verification)).

Milestone 14: the reference apps passed on the Android emulator, an ARM64 phone
and hosted macOS and Windows. The owner closed it with a known limitation: on
the iOS Simulator, Markdown import intermittently fails, cause unknown
([verification](DEVELOPMENT.md#milestone-14-verification)).

Milestone 13 (realignment and licensing compliance) is
complete (2026-12-25). The project is now App Kit for Qt, stays with Qt
([ADR 0016](decisions/0016-stay-with-qt.md)), and generated desktop apps carry
their own license, Qt notices and a release check
([licensing](LICENSING.md)). The package check
passed on Linux, Windows and macOS in hosted CI. No platform is approved for public distribution. See
[verification](DEVELOPMENT.md#milestone-13-verification).

Milestone 12 is complete (2026-12-25): verified on the
desktop, the Android emulator, an ARM64 phone and the hosted iOS Simulator. iOS
device work remains deferred. Shared mobile QML and services, a
[mobile probe](../examples/mobile-probe/) and
[ADR 0014](decisions/0014-mobile-platform-services.md) were added. See
[verification](DEVELOPMENT.md#milestone-12-verification).

Milestone 12.1 (licensing and framework evaluation) is complete
(2026-12-24): [ADR 0015](decisions/0015-framework-licensing.md) was proposed then,
Qt remains the implementation and no migration started. Qt has no
demonstrated LGPL-compliant path for proprietary iOS distribution; Android
needs legal review. See
[verification](DEVELOPMENT.md#milestone-121-verification).

Milestone 10 complete — Counter APK and AAB built
for ARM64 and x86-64. APK install, QML/SVG, touch, private settings, resume
and restart passed on the API 36 x86-64 emulator using ANGLE and on the
physical API 34 ARM64 phone. AAB splits installed and launched on the
emulator. See the [Android workflow](ANDROID.md) and
[verification](DEVELOPMENT.md#milestone-10-verification).

Milestone 11 is closed as simulator-verified, with device and distribution
work deferred by [ADR 0013](decisions/0013-ios-device-work-last.md)
(2026-12-24). Counter has
an explicit iOS branch with `ios_main.cpp` checked private settings and
background commit, `Counter` bundle metadata, Xcode presets for the split
Qt 6.12.1 packages, an iOS icon asset catalog and a hosted macOS workflow.
Approved run
[51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
at `01baa6b` passed both jobs: iOS Simulator arm64 build, install, cold
launch, QML/SVG, seeded count 7 restore, tap increment to 8, background save
of the changed count, restart/resume, Arabic/RTL switch, safe areas,
rotation, no unexpected keyboard, icon/localization plist checks, plus an
unsigned arm64 device build with icon and localization checks. Earlier run
51642485106 at `b1a4a0b` covered the baseline simulator and device build.
Linux desktop build/tests/lint/install, scaffold and snapshot passed on the
final source. Device install/launch with provisioning, a signed reproducible
Xcode archive, IPA/TestFlight distribution and keyboard presentation for a
text input (Counter has no editable field) remain unverified. See the
[iOS verification](DEVELOPMENT.md#milestone-11-verification-in-progress) and
[ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md).

`m11` now includes completed Milestone 10. The merged tree passed the desktop,
scaffold, snapshot, forced-`IOS` host and Android emulator checks in
[re-verification](DEVELOPMENT.md#re-verification-after-merging-milestone-10-2026-12-24);
hosted iOS run
[51660520343](https://github.com/OscarLawrence/app-kit/actions/runs/51660520343) also passed on the merged tree.

Milestone 9 completed the `0.1.0-dev.1` desktop development source candidate
(2026-12-24). Linux x86-64 passed the Counter
baseline, fresh offline generation and build, stage and Arch checks for the
probe and three reference apps, and a Wayland probe launch by desktop ID.
Image Converter gained keyboard batch browsing and more legible option
controls. The approved private hosted run
[51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
at `21c9a6f` passed all three jobs for a fresh generated probe, including
native macOS arm64 bundle/DMG checks and Windows x86-64 stage/ZIP/NSIS
checks. Only `docs/HANDOFF.md` differs between `21c9a6f` and the candidate
source checkpoint `5314d0b`; the source archive is unchanged. See
[release notes](RELEASE_NOTES.md) and
[Milestone 9 verification](DEVELOPMENT.md#milestone-9-verification).

Milestone 8's `examples/image-converter/` uses the Milestone 4
generator, pinned `0.1.0-git.7530b84` snapshot and kit packaging. It provides
drop/open preview, resize, quality and format conversion with deployed Qt
plugins, bounded background batches with progress, cancellation and retry,
atomic non-overwriting outputs, and display-free `formats`/`convert --json`
commands. Milestone 5.1's
[fourth private hosted run](https://github.com/OscarLawrence/app-kit/actions/runs/51607477567)
at `0e8fa42` remains the historical hosted verification; Milestone 9's
[fifth private hosted run](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
at `21c9a6f` passed the same matrix for the current candidate. There has
been no hosted run for Focus, Markdown or Image Converter.

Focus and Markdown were generated with the earlier Python generator.

## Completed

- Milestone 1 (`9d7d966`): documented architecture, upstream research and attribution, toolchain decisions and platform targets.
- Milestone 2 (`23e2317`): built the C++20 Counter with a typed backend and embedded QML. Added developer presets, offscreen tests, layout captures and a staged Wayland smoke.
- Milestone 3: Counter consumes the shared identity, paths, logging, preferences, themed window and capture runner. The kit supplies typed light/dark/custom tokens and optional read-only Omarchy theme and language inputs.
- On Omarchy x86-64 with Qt 6.12.1, clean `dev-make`, compiled-out Omarchy and `BUILD_TESTING=OFF` builds passed. CTest passed 3/3 with and without the adapter, with no skips or QML warnings. QML lint and staged desktop validation passed. Inspected compact, large, scaled, focused and RTL captures; native Wayland launches verified Auto appearance and isolated preference overrides.
- Milestone 4: `native-app-kit new` stages standalone projects and publishes without overwriting existing paths. The verified source snapshot is `0.1.0-git.7530b84`. `install-skill` adds the self-contained `make-native-app` skill to a specified skills directory.
- Two new projects built and tested independently without network or access to the kit repository. Each passed 2/2 CTest entries, QML lint, staged desktop validation and its offscreen capture. The temporarily installed skill generated one of them. The generator's four input, snapshot, cleanup and installation test cases passed on Python 3.14 and 3.15. See [Milestone 4 verification](DEVELOPMENT.md#milestone-4-verification).
- Milestone 5: generated apps include native Linux x86-64, macOS arm64 and Windows x86-64 CI, an Arch PKGBUILD with a pinned source tarball, a deployed macOS bundle/DMG, and a deployed Windows ZIP/unsigned per-user NSIS installer. The toolkit snapshot remains `0.1.0-git.7530b84`.
- The generated Packaging Probe passed Release builds with Make and Ninja, tests, QML lint, staged startup, Arch checksum/build/check/package, extracted package startup and isolated native Wayland launch by desktop ID. The workflow passed `actionlint`; NSIS compiled a fixture installer on Linux. See [Milestone 5 verification](DEVELOPMENT.md#milestone-5-verification).
- Milestone 5.1: adopted App Kit for the native desktop/mobile product,
  kept technical identifiers stable, documented a pre-release naming plan
  and added evidence-based [mobile milestones](ROADMAP.md#10-android-builds-and-packaging--complete).
  The [mobile compatibility assessment](MOBILE_COMPATIBILITY.md) identifies
  reusable code and the likely lifecycle, interaction, data, toolchain and
  distribution gaps. No mobile implementation or target verification.
- Reproduced the Counter baseline (3/3 CTest), QML lint, staged install and
  metadata validation; inspected three screenshots. Scaffold passed 4/4 on
  both Python 3.14 and 3.15, snapshot verification passed, and the installed
  skill emitted a byte-identical workflow that passed `actionlint`. See
  [Milestone 5.1 verification](DEVELOPMENT.md#milestone-51-verification).
- Milestone 6: generated `examples/focus/` from the Milestone 4 generator and
  kept its kit packaging and pinned snapshot unchanged. Debug and Release
  CTest passed 2/2 (`starter.state` 16 and `starter.window` 7 Qt Test passes;
  zero skips), QML lint passed, and the staged Linux smoke validated desktop
  metadata, notices and a 520×360 capture. Inspected compact, normal, light,
  dark, scaled and completion captures and fixed disabled-control contrast and
  scaled SpinBox width. An isolated standalone Arch package build passed
  `makepkg check()` CTest 2/2 and extracted-package capture; an
  Omarchy-disabled/`BUILD_TESTING=OFF` build also passed. A native Wayland
  1-minute smoke exercised shortcuts, live countdown, focus completion and
  in-app status, observed one real D-Bus `Notify` call for focus completion,
  and exited 0. See [Milestone 6 verification](DEVELOPMENT.md#milestone-6-verification).
- Milestone 7: Linux x86-64 Debug and Release passed CTest 2/2 (12 state and
  8 window passes, zero skips), QML lint, kit stage and isolated Arch package
  checks, and an Omarchy-disabled/no-tests build. Inspected editor, preview,
  find, error, dismissal and scaled captures. The staged Wayland app opened
  a fixture through Qt's real fallback dialog and used Save As to create a
  non-ASCII filename with the exact edited bytes; the original was unchanged.
  See [Milestone 7 verification](DEVELOPMENT.md#milestone-7-verification).
- Milestone 8: Linux x86-64 Debug and Release passed CTest 2/2 (12 state and
  8 window passes, zero skips), QML lint, kit stage and isolated Arch package
  checks, and an Omarchy-disabled/no-tests build. Inspected preview, progress,
  cancellation/retry, partial-failure, compact and 520×360 stage captures.
  Display-free `formats --json` reported deployed-plugin formats and
  `convert --json` produced resized WebP from a PNG with the original
  unchanged. A staged native Hyprland launch mapped the fixture preview and
  closed cleanly. See
  [Milestone 8 verification](DEVELOPMENT.md#milestone-8-verification) and
  [ADR 0009](decisions/0009-image-converter-batch-conversion.md).
- Four private hosted runs exercised the generated packaging probe on all
  three matrix targets. The [fourth run](https://github.com/OscarLawrence/app-kit/actions/runs/51607477567)
  at `0e8fa42` passed every job. Linux passed scaffold 4/4, Release build,
  CTest 2/2 (3 passes each, zero skips), QML lint, stage desktop validation
  and capture, Arch source SHA-256 validation, `makepkg check()` 2/2 with no
  skips, extraction and extracted startup. macOS arm64 passed scaffold 4/4,
  Qt 6.12.1 provisioning with pinned aqt and TaskTree, build, CTest 2/2, QML
  lint, plist and `otool` checks, stage-bundle capture with the SDK path
  moved away, CPack DMG creation, read-only mount, launch from the mount and
  detach. Windows x86-64 passed scaffold 4/4, Qt provisioning, build, CTest
  2/2 including `starter.window` with `QT_QPA_FONTDIR` (zero skips), QML
  lint, stage capture with app-local DLL checks, ZIP startup, NSIS installer
  build, per-user install with shortcut/registration checks, installed-payload
  capture and complete silent uninstall. Inspected all seven captures. See the
  [fourth run evidence](DEVELOPMENT.md#fourth-hosted-run-and-windows-verification).
- Milestone 9: local `0.1.0-dev.1` source candidate verified on Linux x86-64,
  then the approved [fifth private hosted run](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
  at `21c9a6f` passed Linux x86-64, macOS arm64 and Windows x86-64 for a fresh
  generated probe with the same toolkit, generator and workflow as candidate
  `5314d0b` (only `docs/HANDOFF.md` differs). Re-ran the local Counter
  baseline (3/3, 16 Qt Test passes, zero skips), scaffold 4/4 on Python 3.15.3
  and 3.14.10, and snapshot verification (18 files). The hosted jobs passed
  scaffold 4/4, Release build, CTest 2/2 (6 Qt Test passes each, zero skips),
  QML lint, Linux stage/Arch checks, macOS bundle/DMG checks with the SDK
  hidden, and Windows stage/ZIP/NSIS install/launch/uninstall checks. Inspected
  all seven 520×360 captures. See
  [Milestone 9 verification](DEVELOPMENT.md#milestone-9-verification).
- Milestone 10: Qt 6.12.1, NDK r30 and JDK 21 built Counter APK and AAB
  for `arm64-v8a` and `x86_64`, with API 28 minimum and API 36 target.
  Verified package identity, contents, 16 KiB APK ZIP alignment and Android
  QML lint. Both desktop presets passed CTest 3/3, QML lint and staging;
  scaffold passed 4/4 on both Python versions and all 18 snapshot files
  verified. Inspected Android APK cold, touch, resume and restart captures
  on the emulator and phone, plus the emulator split build. See
  [Milestone 10 verification](DEVELOPMENT.md#milestone-10-verification).

## In progress

- Milestone 11 (iOS, device work deferred): implemented. Approved hosted run
  [51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
  at `01baa6b` passed both jobs on `macos-15-arm64` (Xcode 16.4, SDK 18.5,
  iPhone 17 Pro simulator iOS 26.2). `ios-simulator` passed arm64
  build/install/launch, seeded count 7 restore, Count tap to 8 with
  `count=8` in the INI after tap and restart, XCUITest RTL switch (Arabic
  title/button, mirrored mark), safe areas/rotation (window 874×402, button
  inside margins, landscape tap to 8, `count=8` in the INI), no unexpected
  keyboard or text field, and icon/localization plist checks
  (`CFBundleLocalizations` `de`/`ar`, `CFBundleDevelopmentRegion` `en`,
  nested `CFBundleIconName` `AppIcon`, `Assets.car`, 1024 opaque phone/pad
  icon; home-screen icon present). `ios-device-build` passed unsigned
  `iphoneos` arm64 build with the same icon/localization checks. Linux host
  checks on the final source passed: desktop CTest 3/3 (17 Qt Test passes,
  zero skips), byte-identical layout captures, QML lint, install,
  desktop-file validation, scaffold 4/4 on Python 3.15.3 and 3.14.10,
  snapshot 18 files and forced-`IOS` compile. Remaining: real device install
  and launch with approved provisioning, signed reproducible Xcode archive,
  IPA/TestFlight distribution, and keyboard behavior for a text input
  (Counter has no editable field); see
  [hosted iOS verification](DEVELOPMENT.md#hosted-ios-verification-run-51657020942).

## Verification limits and follow-up

- Counter Android was verified on API 36 x86-64 using emulator ANGLE and
  API 34 physical ARM64. Direct emulator SwiftShader showed triangle
  clipping with the same packages. API 28, other API/device combinations,
  physical ARM64 splits, Play delivery and production-signed upgrades
  remain unverified. The Android
  reference apps remain unverified.
- iOS was verified on approved hosted macOS simulators with XCUITest and
  with unsigned device builds (runs 51657020942 at `01baa6b` and 51642485106
  at `b1a4a0b`). The Linux host has no Xcode, iOS SDK or Qt for iOS packages.
  Simulator run 51657020942 verified tap increment, changed-count background
  save (`count=8`), restart, Arabic/RTL switch, safe areas, rotation, no
  unexpected keyboard/text field, icon catalog and home-screen icon.
  `app.frame` stayed portrait after rotation, so rotation is checked against
  the app window frame; the XCUITest PNG buffer stays 1206×2622 with EXIF
  orientation metadata. Counter has no editable field, so keyboard
  presentation/dismissal for a text control was not exercised. Device install
  and launch, provisioning, signing, reproducible archive, IPA/TestFlight
  distribution remain unverified; they need an approved Apple developer
  setup. The temporary `m11` push trigger and the temporary `build.yml`
  restriction were restored before the final docs commit; the committed
  `ios.yml` workflow is manual-dispatch only and can be dispatched after
  merge to `main` (or with a temporary branch trigger).

- Ninja and Qt LinguistTools were absent from the default host toolchain.
  Markdown's package preset used the Ninja binary already extracted under
  `out/m5/ninja`. Counter's German and Arabic `.ts` files were checked against
  the QML strings and placeholders; `.qm` builds and catalog loading still
  need verification. The long-text/RTL test used a Qt translator fixture.
- Configure reported missing optional Vulkan headers. The offscreen RTL test emitted two platform size-hint warnings, and native Qt logged portal app-ID registration warnings. See [Development](DEVELOPMENT.md#milestone-3-verification) for exact commands, warning text and artifact paths.
- Hosted verification is complete on Linux x86-64, macOS arm64 and Windows
  x86-64 with the pinned `0.1.0-git.7530b84` snapshot, including run
  `51631512068` for the `0.1.0-dev.1` candidate source. The Windows launch
  environment clears SDK variables and uses deployed app-local DLLs, but the
  provisioned SDK directory remained on the runner; macOS also moves the SDK
  directory. The package smoke checks use capture mode and clean process
  environments, not interactive desktop sessions or clean-machine release
  checks. Additional hosted runs need approval; see the
  [private-repository procedure](PLATFORM_SUPPORT.md#hosted-verification-approval-and-repository-needed).
- Focus was verified only on Linux x86-64 with Qt 6.12.1. Its macOS arm64 and
  Windows x86-64 clock/notification branches, generated packaging workflow
  and hosted CI were not run. Real notification presentation was not observed
  beyond the D-Bus `Notify` call, and the native break-completion transition
  was covered only by fake-clock tests. Focus has no translation catalogs yet
  and keeps the generated placeholder icon.
- Markdown was verified only on Linux x86-64 with Qt 6.12.1. System portal
  file selection, macOS, Windows (including console output), mobile and
  translations are unverified. It retains the generated placeholder icon.
- Image Converter was verified only on Linux x86-64 with Qt 6.12.1 and system
  Qt image plugins. Native Wayland dialog selection and drag and drop from a
  compositor, XCB, macOS, Windows, mobile and translations are unverified. It
  retains the generated placeholder icon. Output names use the source base
  name plus the new extension, so existing destinations are refused rather
  than overwritten.
- Minimum SDKs, native generator publication on macOS and Windows, other
  architectures, XCB and native pointer input remain unverified. The
  [runtime inventory](UPSTREAM_SOURCES.md#development-artifact-audit) and
  outstanding binary redistribution requirements are separate from the
  development source candidate.
