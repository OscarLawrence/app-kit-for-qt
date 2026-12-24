# Status

**Current checkpoint:** Milestone 5 implementation checkpoint (2026-12-24).
Local Linux packaging is verified; hosted Linux, macOS and Windows runs are pending.

## Completed

- Milestone 1 (`9d7d966`): documented architecture, upstream research and attribution, toolchain decisions and platform targets.
- Milestone 2 (`23e2317`): built the C++20 Counter with a typed backend and embedded QML. Added developer presets, offscreen tests, layout captures and a staged Wayland smoke.
- Milestone 3: Counter consumes the shared identity, paths, logging, preferences, themed window and capture runner. The kit supplies typed light/dark/custom tokens and optional read-only Omarchy theme and language inputs.
- On Omarchy x86-64 with Qt 6.12.1, clean `dev-make`, compiled-out Omarchy and `BUILD_TESTING=OFF` builds passed. CTest passed 3/3 with and without the adapter, with no skips or QML warnings. QML lint and staged desktop validation passed. Inspected compact, large, scaled, focused and RTL captures; native Wayland launches verified Auto appearance and isolated preference overrides.
- Milestone 4: `native-app-kit new` stages standalone projects and publishes without overwriting existing paths. The verified source snapshot is `0.1.0-git.7530b84`. `install-skill` adds the self-contained `make-native-app` skill to a specified skills directory.
- Two new projects built and tested independently without network or access to the kit repository. Each passed 2/2 CTest entries, QML lint, staged desktop validation and its offscreen capture. The temporarily installed skill generated one of them. The generator's four input, snapshot, cleanup and installation test cases passed on Python 3.14 and 3.15. See [Milestone 4 verification](DEVELOPMENT.md#milestone-4-verification).
- Milestone 5: generated apps include native Linux x86-64, macOS arm64 and Windows x86-64 CI, an Arch PKGBUILD with a pinned source tarball, a deployed macOS bundle/DMG, and a deployed Windows ZIP/unsigned per-user NSIS installer. The toolkit snapshot remains `0.1.0-git.7530b84`.
- The generated Packaging Probe passed Release builds with Make and Ninja, tests, QML lint, staged startup, Arch checksum/build/check/package, extracted package startup and isolated native Wayland launch by desktop ID. The workflow passed `actionlint`; NSIS compiled a fixture installer on Linux. See [Milestone 5 verification](DEVELOPMENT.md#milestone-5-verification).

## Verification limits and follow-up

- Ninja and Qt LinguistTools were absent. German and Arabic `.ts` files were checked against the QML strings and placeholders; `.qm` builds and actual catalog loading still need verification on a Linguist-enabled Qt kit. The long-text/RTL test used a Qt translator fixture.
- Configure reported missing optional Vulkan headers. The offscreen RTL test emitted two platform size-hint warnings, and native Qt logged portal app-ID registration warnings. See [Development](DEVELOPMENT.md#milestone-3-verification) for exact commands, warning text and artifact paths.
- Minimum SDKs, hosted Arch CI, macOS and Windows native packages and generator publication paths, other architectures, XCB, native pointer input and portal behavior remain unverified. This checkout has no Git remote and no authorized macOS or Windows runner.
