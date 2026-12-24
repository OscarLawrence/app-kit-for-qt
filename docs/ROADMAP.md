# Roadmap and acceptance criteria

Dependencies flow in order. Milestones 6–8 are kept sequential to feed app discoveries back into the kit with minimal churn. A milestone closes with verification, updated persistent docs, a Git checkpoint and the final handoff.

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

- Implement `native-app-kit new <slug> --display-name ...` with standard-library Python. Validate safe paths, Windows-reserved names and separate slug/ID/URI inputs; escape display strings for each output format. Stage generation before publishing the directory and refuse to overwrite existing projects. Test rejection/cleanup and valid Unicode/path cases.
- Create the versioned vendored snapshot workflow and a functioning template with C++ backend, compiled QML, metadata, icon placeholder, notices, README, AGENTS, CMake/presets, tests, and minimal CI/install configuration. Refine distribution formats in M5. Generate two separate projects and configure/build/test without the source kit available or network access during build.
- Provide an installable `make-native-app` skill and docs that point to the generator, tests, capture and packaging commands; cover requirements through local install on request. Test the skill's installation into a temporary destination without touching global configuration.

See [Milestone 4 verification](DEVELOPMENT.md#milestone-4-verification) for the
two isolated builds, installed skill check and platform limits.

## 5. Cross-platform CI and packaging — implemented; hosted verification pending

- Build/test generated applications and stage distributions on native Linux x86-64, macOS arm64 and Windows x86-64 runners; add macOS Intel where a viable SDK and runner are available. See [platform plan](PLATFORM_SUPPORT.md).
- Exercise Linux staged desktop registration and Arch PKGBUILD, macOS bundle/unsigned DMG, and Windows deployment/unsigned installer. Test application startup from staged artifacts with no developer Qt paths. Capture toolchain information, warnings and exact results; label infrastructure-blocked or unrun targets as unverified. Document signing/notarization and license prerequisites before release.

Linux x86-64 stage, package and native desktop launch passed locally. The
three native CI jobs are defined and linted; macOS/Windows execution and
hosted Linux remain unverified. No remote or authorized runner was available.
See [verification](DEVELOPMENT.md#milestone-5-verification).

## 6. Focus — planned

- Generate the app from M4 and use kit packaging. Cover duration validation and persistence, focus/break transitions, start/pause/reset shortcuts and accessible controls, theme behavior, notifications where available and in-app completion otherwise.
- A fake clock covers suspend-sized gaps, delayed ticks and pause/resume. Derive remaining time from a deadline/elapsed source rather than counting ticks; check real suspend on an available target and document behavior on clock changes. Use a suspend-inclusive clock or a reconciled deadline, not an assumption that all monotonic clocks advance during suspend. Test notification delivery once per transition using a fake, and smoke native behavior where possible.

## 7. Markdown — planned

- Generate, test and package a file-open/save editor with Qt file selection, editing and undo/redo, native Markdown rendering (`QTextDocument` or Qt Quick), and find/shortcut support. Do not fetch remote preview assets. Add a display-free validation/export command where useful.
- Test file bytes across round trips, saved-state comparison after undo, failed save and external-change handling, unsaved dismissal, and non-ASCII paths. Run UI tests with a picker fake; inspect editor and preview at compact widths and verify actual dialogs on available platforms.

## 8. Image Converter — planned

- Generate, test and package a drop/open preview, resize and convert tool with Qt image readers/writers. Report available formats from deployed plugins and verify output from both GUI and display-free CLI (`--json`).
- Background batch conversion has bounded work, progress and cancellation. Test mixed inputs, invalid options and corrupt images, cancellation and retry, input/output aliasing and existing destinations. Preserve originals and report partial results consistently. Inspect preview and progress states and smoke the installed tool.

## 9. Stabilization and release — planned

- Review generated and reference applications for accessibility, clean entry points, performance, data and settings compatibility, and duplication/API complexity. Verify a fresh independent project from the release payload and retest all claimed platforms/artifact types.
- Audit attribution, bundled SDK/plugins and redistribution terms; verify docs and artifact provenance. Record known limitations, define compatibility boundaries and prepare release notes/versioned sources. Publish or sign only with user authorization and verified credentials/processes.
