# Roadmap and acceptance criteria

Milestones 6–8 are sequential to feed app discoveries back into the kit
with minimal churn. Android and iOS build milestones can proceed independently
after desktop stabilization; shared mobile work follows evidence from both.
A milestone closes with verification, updated persistent docs, a Git
checkpoint and the final handoff.

## 1. Research and architecture — complete

- Inspect the installed skill, match its contents upstream, and record relevant app sources and licenses by commit.
- Inventory available and missing toolchains. Run an isolated upstream scaffold build, test, capture and staged install; distinguish observed results from proposed targets.
- Record repository boundaries, toolchain and dependency decisions, design and platform plans, and acceptance criteria through release. Create the initial repository and final handoff.

## 2. Minimal working foundation — complete

- Add CMake/CTest and presets (`dev`, `dev-make`), C++20 with target-scoped compiler options, and a working Counter with a typed C++ backend, Qt Quick Controls, embedded QML and an asset.
- Unit tests cover count changes and signal notifications; real-window tests cover module loading with no QML warnings, activation by button and keyboard, and focus. A development capture shows a visible count/control, normal and compact layout, and keyboard focus.
- Configure and build cleanly, run registered tests with zero skipped, lint QML, stage install in ignored output, and smoke the application on Omarchy x86-64. Record the SDK, exact commands, results, warnings and which runner (native or offscreen) was used. Keep other OSes unverified. No generator, portal or packaging system required.

See [Milestone 2 verification](DEVELOPMENT.md#milestone-2-verification) for the offscreen and native results.

## 3. Shared toolkit and design system — complete

- Extract reusable identity, paths, logging and preference/atomic save primitives; consume them from Counter. Implement typed token state, native system light/dark, custom theme defaults and optional Linux Omarchy theme and language providers.
- Introduce a reusable Qt Quick module with a themed window and only components justified by actual reuse; use Qt Linguist catalogs when added. Keep bindings typed and avoid Linux-specific dependencies on other platforms. Test both enabled integration and disabled generic paths.
- Check settings and file outcomes in temporary stores, including failure that leaves the original intact. Test fake system and Omarchy changes, palette degradation/fallback, directory replacement, long strings and RTL. Inspect screenshots in light and dark, compact and larger layouts, and scaled text/DPI. Use a reusable capture entry point with errors and explicit outputs.

See [Milestone 3 verification](DEVELOPMENT.md#milestone-3-verification) for results, including the host's Qt Linguist limitation.

## 4. Generator and agent skill — complete

- Implement `app-kit-for-qt new <slug> --display-name ...` with standard-library Python. Validate safe paths, Windows-reserved names and separate slug/ID/URI inputs; escape display strings for each output format. Stage generation before publishing the directory and refuse to overwrite existing projects. Test rejection/cleanup and valid Unicode/path cases.
- Create the versioned vendored snapshot workflow and a functioning template with C++ backend, compiled QML, metadata, icon placeholder, notices, README, AGENTS, CMake/presets, tests, and minimal CI/install configuration. Refine distribution formats in M5. Generate two separate projects and configure/build/test without the source kit available or network access during build.
- Provide an installable `make-qt-app` skill and docs that point to the generator, tests, capture and packaging commands; cover requirements through local install on request. Test the skill's installation into a temporary destination without touching global configuration.

See [Milestone 4 verification](DEVELOPMENT.md#milestone-4-verification) for the
two isolated builds, installed skill check and platform limits.

## 5. Cross-platform CI and packaging — complete

- Build/test generated applications and stage distributions on native Linux x86-64, macOS arm64 and Windows x86-64 runners; add macOS Intel where a viable SDK and runner are available. See [platform plan](PLATFORM_SUPPORT.md).
- Exercise Linux staged desktop registration and Arch PKGBUILD, macOS bundle/unsigned DMG, and Windows deployment/unsigned installer. Test application startup from staged artifacts with no developer Qt paths. Capture toolchain information, warnings and exact results; label infrastructure-blocked or unrun targets as unverified. Document signing/notarization and license prerequisites before release.

Linux x86-64 stage and package startup passed locally and in hosted CI;
native desktop launch passed locally. macOS arm64 build, tests, bundle startup
and mounted-DMG launch/detach passed in hosted CI. Windows x86-64 passed
hosted build, CTest 2/2, QML lint, staged startup, ZIP startup and per-user
installer install/launch/uninstall with Qt 6.12.1. See
[verification](DEVELOPMENT.md#milestone-5-verification) and the
[fourth hosted run](DEVELOPMENT.md#fourth-hosted-run-and-windows-verification).

## 5.1. Scope alignment and cross-platform verification — complete

- Adopt App Kit as the project name and record the native desktop/mobile
  scope, compatibility constraints and [pre-release naming plan](decisions/0005-app-kit-scope-and-naming.md).
- Verify the Counter and generator baseline, review the workflow and package
  checks, and record actual results. Four runs on private
  `OscarLawrence/app-kit` exercised the matrix. The fourth run at `0e8fa42`
  passed Linux x86-64, macOS arm64 and Windows x86-64 through build, tests,
  lint, stage and package startup, macOS mounted-DMG launch/detach with the
  SDK path hidden, and Windows ZIP and per-user installer
  install/launch/uninstall. The `QT_QPA_FONTDIR` fix is committed and
  hosted-verified.
- Record [mobile compatibility risks](MOBILE_COMPATIBILITY.md) without
  implementing mobile infrastructure. The hosted verification gate is closed;
  Milestone 6 — Focus can start in a fresh session.

## 6. Focus reference application — complete

- Generate the app from M4 and use kit packaging. Cover duration validation and persistence, focus/break transitions, start/pause/reset shortcuts and accessible controls, theme behavior, notifications where available and in-app completion otherwise.
- A fake clock covers suspend-sized gaps, delayed ticks and pause/resume. Derive remaining time from a deadline/elapsed source rather than counting ticks; check real suspend on an available target and document behavior on clock changes. Use a suspend-inclusive clock or a reconciled deadline, not an assumption that all monotonic clocks advance during suspend. Test notification delivery once per transition using a fake, and smoke native behavior where possible.
- Keep clock and state transitions independent of the window and notifications. Exercise cold restart and make timer actions reachable without keyboard shortcuts.

Generated `examples/focus/` with the pinned `0.1.0-git.7530b84` snapshot and
kit packaging. App-owned C++ implements validation, checked persistence,
suspend-inclusive deadline reconciliation, transitions and injected
clock/notifier seams; QML provides visible controls, shortcuts, focus,
accessible names, theme/disabled states and in-app completion. Debug and
Release CTest passed 2/2 (16 state and 7 window passes, zero skips), QML lint,
staged capture, isolated Arch `makepkg check()` and package capture passed, and
a native Wayland smoke observed a real D-Bus focus-completion notification and
exited 0. macOS arm64, Windows x86-64 and mobile remain unverified for Focus.
See [Milestone 6 verification](DEVELOPMENT.md#milestone-6-verification) and
[ADR 0007](decisions/0007-focus-timer-clock-and-notifications.md).

## 7. Markdown reference application — complete

- Generate, test and package a file-open/save editor with Qt file selection, editing and undo/redo, native Markdown rendering (`QTextDocument` or Qt Quick), and find/shortcut support. Do not fetch remote preview assets. Add a display-free validation/export command where useful.
- Test file bytes across round trips, saved-state comparison after undo, failed save and external-change handling, unsaved dismissal, and non-ASCII paths. Run UI tests with a picker fake; inspect editor and preview at compact widths and verify actual dialogs on available platforms.
- Keep document logic separate from the desktop write policy. Keep picker URLs at the boundary and support a usable compact editor/preview layout.

Generated `examples/markdown/` with the pinned snapshot and kit packaging.
The app implements the local UTF-8 editor, safe saves and conflict handling,
split and compact native preview, undo/redo, search and display-free `check`.
Linux x86-64 Debug and Release CTest passed 2/2 (12 state and 8 window passes,
zero skips), as did QML lint, stage and Arch checks. Inspected populated and
empty, compact and split, light and dark, scaled, find, confirmation and error
captures. The staged app accepted an Open and Save As through Qt's real
fallback dialogs on isolated Wayland; the source remained byte-identical and
the non-ASCII copy matched the expected edit. See
[verification](DEVELOPMENT.md#milestone-7-verification) and
[ADR 0008](decisions/0008-markdown-document-and-desktop-writes.md).

## 8. Image Converter reference application — complete

- Generate, test and package a drop/open preview, resize and convert tool with Qt image readers/writers. Report available formats from deployed plugins and verify output from both GUI and display-free CLI (`--json`).
- Background batch conversion has bounded work, progress and cancellation. Test mixed inputs, invalid options and corrupt images, cancellation and retry, input/output aliasing and existing destinations. Preserve originals and report partial results consistently. Inspect preview and progress states and smoke the installed tool.
- Keep conversion independent of CLI arguments, drag and drop, and external executables. Provide an accessible open action and compact progress UI.

Generated `examples/image-converter/` with the pinned `0.1.0-git.7530b84`
snapshot and kit packaging. The app-owned `Converter` core lists deployed
reader/writer formats, validates options, resizes without upscaling, bounds
inputs and runs sequential cancellable batches with atomic non-overwriting
outputs and per-item results. `Backend` runs the same core through Qt
Concurrent for the accessible Open/drop preview UI, progress, cancellation
and retry. Display-free `formats` and `convert --json` reuse the core. Linux
x86-64 Debug and Release CTest passed 2/2 (12 state and 8 window passes, zero
skips), as did QML lint, stage and Arch checks, the no-Omarchy build and a
native Wayland smoke. Inspected preview, progress, cancel/retry, partial,
compact and stage captures. See
[verification](DEVELOPMENT.md#milestone-8-verification) and
[ADR 0009](decisions/0009-image-converter-batch-conversion.md).

## 9. Desktop stabilization and development release — complete

- Review generated and reference applications for accessibility, clean entry points, performance, data and settings compatibility, and duplication/API complexity. Verify a fresh independent project from the release payload and retest all claimed platforms/artifact types.
- Audit attribution, bundled SDK/plugins and redistribution terms; verify docs and artifact provenance. Record known limitations, define compatibility boundaries and prepare release notes/versioned sources. Publish or sign only with user authorization and verified credentials/processes.

The [0.1.0-dev.1 source candidate](RELEASE_NOTES.md) has Linux verification
for stages and Arch packages, a fresh offline-generated project and a
native Wayland launch. The approved private hosted run
[51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
at `21c9a6f` passed Linux x86-64, macOS arm64 and Windows x86-64 for a fresh
generated probe with the candidate's toolkit, generator and workflow (only
`docs/HANDOFF.md` differs from source checkpoint `5314d0b`); this covered
native macOS bundle/DMG and Windows stage/ZIP/NSIS checks. The
[M9 audit](UPSTREAM_SOURCES.md#development-artifact-audit) records attribution
and outstanding gaps for public binary redistribution. Focus, Markdown and
Image Converter remain verified on Linux x86-64 only. No signing or
publication took place. See
[M9 verification](DEVELOPMENT.md#milestone-9-verification). Milestone 10 may
start in a fresh session.

## 10. Android builds and packaging — complete

- After M9, pin a Qt Android/host SDK, NDK, JDK and Android tools. Cross-build
  Counter from the shared kit with a minimal mobile entry point; build an APK
  for emulator and ARM64 device. Verify install, cold launch, QML/SVG,
  private settings persistence, resume and restart. Keep desktop presets
  working.
- Produce an AAB, record toolchain, API/ABI coverage and package contents,
  and verify split installation through an approved path. Document the
  production signing and update gates separately.

The [pinned Qt 6.12.1 workflow](ANDROID.md) built the two-ABI APK and AAB.
The debug APK passed install, cold launch, QML/SVG, touch, app-private
settings, resume and restart on an API 36 x86-64 emulator with ANGLE and
an API 34 ARM64 phone. Local AAB base, ABI, density and language splits
installed and launched on the emulator. Both Linux desktop presets and
the scaffold baseline passed. See
[commands, warnings and limits](DEVELOPMENT.md#milestone-10-verification).

## 11. iOS builds and packaging — simulator verified, device work deferred

- After M9, pin compatible Xcode, SDK and Qt for iOS. Use the same probe
  backend and kit. Separate iOS bundle/target metadata from the macOS DMG
  path. Verify simulator build, install, QML/SVG, private settings and resume.
- Verify a device build and launch with approved development provisioning,
  and confirm a reproducible Xcode archive with the chosen IDs/entitlements.
  Record simulator versus device evidence and any signing/distribution blocker.

The Milestone 11 work on branch `m11` adds explicit `IOS` handling alongside
Android, `ios_main.cpp` with checked private settings and background commit,
iOS bundle properties, an opaque 1024×1024 icon asset catalog, Xcode presets
for the split Qt 6.12.1 packages, an XcodeGen UI-test project and a hosted
macOS workflow. Approved hosted runs 51642485106 at `b1a4a0b` and 51657020942
at `01baa6b` passed simulator and unsigned device jobs. The later run verified
tap increment to 8, changed-count background save, restart, Arabic/RTL
switch, safe areas, rotation, no unexpected keyboard/text field,
icon/localization metadata, home-screen icon and the unsigned arm64 device
build with icon/localization checks. Linux desktop, scaffold and snapshot
checks also passed. Not done: real device install/launch with approved
provisioning, signed reproducible Xcode archive, IPA/TestFlight distribution,
and keyboard behavior for a text input (Counter has no editable field). See
the [Milestone 11 verification](DEVELOPMENT.md#milestone-11-verification-in-progress)
and [ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md).

Device and distribution checks are deferred until Milestone 17; see
[ADR 0013](decisions/0013-ios-device-work-last.md).

## 12. Shared adaptive QML and mobile platform services — complete

- After M10 and the M11 simulator checks, use real workflows to extract only shared reflow,
  navigation and touch behavior. Verify safe areas, font scaling, rotation,
  keyboard and RTL on Android and the iOS Simulator; keep desktop focus and
  shortcuts.
- Probe Qt first for lifecycle, picker and permissions. Add narrow adapters
  only for confirmed document access and notification gaps. Test resume/kill,
  grant denial, cancellation and failed output with fakes, on an Android
  device and in the iOS Simulator.

Implemented with a [mobile probe](../examples/mobile-probe/) and
[ADR 0014](decisions/0014-mobile-platform-services.md); see
[verification](DEVELOPMENT.md#milestone-12-verification).
iOS device verification is deferred by
[ADR 0013](decisions/0013-ios-device-work-last.md).

## 12.1. Licensing and framework evaluation — complete

- Audit Qt modules, plugins and dependencies, assess LGPL obligations per
  target, evaluate release automation and alternative frameworks, and record
  a recommendation. No migration, purchase or removal.

See [ADR 0015](decisions/0015-framework-licensing.md) (proposed) and the
[Qt licensing audit](QT_LICENSING_AUDIT.md). Legal questions remain open.

## 12.2. Focus framework comparison — cancelled

The [comparison plan](FOCUS_COMPARISON.md) is kept as a record.
[ADR 0016](decisions/0016-stay-with-qt.md) keeps Qt.

## 13. Realignment and licensing compliance — complete

No public release happens before this closes.

- **13.1 Decision and name.** Record the framework decision, adopt the Qt App
  Kit name, keep compatible identifiers, and update scope and roadmap.
- **13.2 Inventory and documentation.** Inventory the kit's license, template
  and asset redistribution rights, Qt modules, dependencies and platform SDK
  pieces, separating build-only from shipped. Write developer-facing
  [licensing](LICENSING.md) with per-platform readiness and open questions.
- **13.3 Compliance tooling.** Generated apps get their own license choice,
  Qt notices and texts, an inventory with SBOM and a release check. Verify
  against a built Linux package.
- Acceptance: a freshly generated app builds, tests and packages; the check
  passes on its package and fails on seeded violations; unverified platforms
  and unresolved legal questions are listed.

See [verification](DEVELOPMENT.md#milestone-13-verification). The package
check passed on Linux, Windows and macOS in hosted run 51690485233. Carried forward: reference apps and mobile targets get the licensing
tooling with the M14 snapshot work; source hosting, payload trimming, relink
material and legal review belong to M17.

## 14. Mobile validation of reference apps — complete with a known limitation

Android emulator, ARM64 phone and desktop results are recorded in
[verification](DEVELOPMENT.md#milestone-14-verification), including the hosted
macOS and Windows desktop runs. Closed by the owner (2026-12-26) with one known
limitation: Markdown import on the iOS Simulator intermittently fails.

- After M12, run the packaged Focus, Markdown and Image Converter workflows
  on Android and the iOS Simulator. Build and test the three apps on hosted
  macOS and Windows early in this milestone. Verify Focus resume/restart and notification rules;
  Markdown drafts and document import/export; Image Converter source access,
  cancellation and export. Verify no data loss on interruption or permission
  failure, inspect compact/expanded layouts, and record device/OS evidence
  per app. Retest desktop workflows.

## 15. Multi-platform application generation — complete

Desktop, Android and a launch on the iOS Simulator are
[verified](DEVELOPMENT.md#milestone-15-verification). Started and closed before
M14, with the owner's approval to start early. iOS interaction and device
behaviour are not verified. See
[ADR 0020](decisions/0020-multi-platform-generation.md).

- After M14, offer explicit platform choices with the existing desktop
  default. Share one pinned kit and the same app logic across selected targets;
  add only the relevant packaging, presets and platform prerequisites.
- Build and package an independent multi-platform project from the installed
  skill without the source checkout. Verify existing desktop generation,
  compatibility, and host/target test entry points.

## 16. Unified tooling — complete

[Verified](DEVELOPMENT.md#milestone-16-verification) on Linux, the Android
emulator and hosted macOS, Windows and iOS Simulator, without Python
([ADR 0021](decisions/0021-no-python.md)). The cross-compiled macOS and Windows
CLI executables still need a run before a release.

- Deliver the [standalone Go CLI](decisions/0006-standalone-go-cli.md) for project generation and skill installation, with embedded templates and a pinned kit snapshot. Verify both operations from the distributed executable without Python or the source checkout.
- After M15, make generator, build/test and package guidance consistent
  across platforms. Reuse CMake presets, CTest and native toolchains. Expose
  target requirements and actionable missing-SDK diagnostics; keep credentials
  separate and hosted runners optional for local work.
- Verify the same documented brief-to-project workflow from a clean checkout
  and the installed skill, including supported offline builds when SDKs are
  already available. Preserve existing entry points.

## 17. Public release readiness — complete

[Verified](DEVELOPMENT.md#milestone-17-verification) locally and on hosted
Linux, macOS and Windows. Version `0.1.0` was released on 2026-12-26 with the
scope in [ADR 0022](decisions/0022-first-public-release-scope.md). A maintenance
release, `0.2.0`, followed the same day. iOS device checks stay open because no
device support is claimed.

The first stable public version may support fewer distribution targets than the
kit can build.

- After M16, verify clean-environment installation and generation,
  reproducible build and release procedures, CI, and the completed reference
  apps with the current kit snapshot. Check fresh installation, upgrade,
  removal where applicable, accessibility and failure behavior.
- Publish a platform support matrix and known limitations. Before claiming iOS
  device support, complete the deferred M11 device launch, signed archive and
  IPA/TestFlight checks.
- Review licensing, dependency and asset provenance, security and privacy.
  Remove secrets and machine-specific assumptions, and review the repository
  and its Git history for accidental disclosures.
- Complete the public README, getting-started and contributor documentation,
  and versioning and changelog conventions.
- Publish, sign or make the repository public only with the owner's
  authorization.
