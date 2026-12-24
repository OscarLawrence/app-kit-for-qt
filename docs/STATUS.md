# Status

**Current checkpoint:** Milestone 3 complete (2026-12-24). Next: Milestone 4, Generator and agent skill, when requested.

## Completed

- Milestone 1 (`9d7d966`): documented architecture, upstream research and attribution, toolchain decisions and platform targets.
- Milestone 2 (`23e2317`): built the C++20 Counter with a typed backend and embedded QML. Added developer presets, offscreen tests, layout captures and a staged Wayland smoke.
- Milestone 3: Counter consumes the shared identity, paths, logging, preferences, themed window and capture runner. The kit supplies typed light/dark/custom tokens and optional read-only Omarchy theme and language inputs.
- On Omarchy x86-64 with Qt 6.12.1, clean `dev-make`, compiled-out Omarchy and `BUILD_TESTING=OFF` builds passed. CTest passed 3/3 with and without the adapter, with no skips or QML warnings. QML lint and staged desktop validation passed. Inspected compact, large, scaled, focused and RTL captures; native Wayland launches verified Auto appearance and isolated preference overrides.

## Verification limits and follow-up

- Ninja and Qt LinguistTools were absent. German and Arabic `.ts` files were checked against the QML strings and placeholders; `.qm` builds and actual catalog loading still need verification on a Linguist-enabled Qt kit. The long-text/RTL test used a Qt translator fixture.
- Configure reported missing optional Vulkan headers. The offscreen RTL test emitted two platform size-hint warnings, and native Qt logged portal app-ID registration warnings. See [Development](DEVELOPMENT.md#milestone-3-verification) for exact commands, warning text and artifact paths.
- Minimum SDKs, macOS, Windows, other Linux targets, XCB, launcher registration, native pointer input, portal behavior and packaging remain unverified.
