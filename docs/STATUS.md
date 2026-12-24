# Status

**Current checkpoint:** Milestone 5.1 — Scope Alignment and Cross-Platform
Verification (2026-12-24). Scope and mobile assessment are complete.
The [third private hosted run](https://github.com/OscarLawrence/app-kit/actions/runs/51603798551)
at `5db7275` verified Linux x86-64 and macOS arm64 through staged and
packaged startup, including mounted-DMG launch/detach with the SDK path
hidden. Windows x86-64 provisioned Qt 6.12.1 and built, then stopped at
`starter.window` because the offscreen plugin could not find a font
directory. A `QT_QPA_FONTDIR` fix for the generated app is prepared and
verified locally; another hosted run needs approval.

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
  and added evidence-based [mobile milestones](ROADMAP.md#10-android-builds-and-packaging--planned).
  The [mobile compatibility assessment](MOBILE_COMPATIBILITY.md) identifies
  reusable code and the likely lifecycle, interaction, data, toolchain and
  distribution gaps. No mobile implementation or target verification.
- Reproduced the Counter baseline (3/3 CTest), QML lint, staged install and
  metadata validation; inspected three screenshots. Scaffold passed 4/4 on
  both Python 3.14 and 3.15, snapshot verification passed, and the installed
  skill emitted a byte-identical workflow that passed `actionlint`. See
  [Milestone 5.1 verification](DEVELOPMENT.md#milestone-51-verification).
- Hosted Arch Linux passed build, CTest 2/2, QML lint, staged startup,
  source checksum, package `check()` 2/2 and extracted startup. Both
  captures were inspected. See the [hosted evidence](DEVELOPMENT.md#first-private-hosted-run).
- Hosted macOS arm64 passed scaffold tests 4/4, Qt 6.12.1 provisioning with
  the pinned aqt revision and Qt TaskTree, build, CTest 2/2, QML lint, stage
  bundle startup, CPack DMG creation, read-only mount, launch from the mount
  and detach after the SDK path was moved. Inspected stage and DMG captures.
  Hosted Windows x86-64 passed scaffold tests 4/4, Qt 6.12.1 provisioning
  including TaskTree, configure, build and `starter.state` (3 passes);
  `starter.window` failed only on the missing-font-directory diagnostic.
  Lint, stage, ZIP startup and installer install/launch/removal were not
  reached. See the [third run evidence](DEVELOPMENT.md#third-hosted-run-and-windows-offscreen-font-fix).

## Verification limits and follow-up

- Ninja and Qt LinguistTools were absent. German and Arabic `.ts` files were checked against the QML strings and placeholders; `.qm` builds and actual catalog loading still need verification on a Linguist-enabled Qt kit. The long-text/RTL test used a Qt translator fixture.
- Configure reported missing optional Vulkan headers. The offscreen RTL test emitted two platform size-hint warnings, and native Qt logged portal app-ID registration warnings. See [Development](DEVELOPMENT.md#milestone-3-verification) for exact commands, warning text and artifact paths.
- `origin` points to the approved private `OscarLawrence/app-kit`. The first
  two runs failed in generated QML type registration on macOS/Windows or at
  Windows SDK provisioning. The third passed Linux and macOS, including
  macOS bundle and mounted-DMG checks. Windows failed its offscreen window
  test on a missing font directory; stage, ZIP and installer checks remain
  unverified. The prepared template fix sets `QT_QPA_FONTDIR` to the Windows
  system font directory for that CTest entry and passed local generated-app
  checks; its Windows branch is unverified. The
  [private-repository procedure](PLATFORM_SUPPORT.md#hosted-verification-approval-and-repository-needed)
  covers the next run and required evidence. Ask before triggering it.
- Minimum SDKs, native generator publication on macOS and Windows, other
  architectures, XCB, native pointer input and portal behavior remain
  unverified. Finish hosted verification under Milestone 5.1. Focus and the
  other reference apps have not started.
