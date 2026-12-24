# Status

**Current checkpoint:** Milestone 1 complete (2026-12-24). Next: Milestone 2, Minimal working foundation, when requested.

## Completed

- Initialized `main` at `/home/vindao/Work/native-app-kit`, the preferred vacant location. The session's original empty directory was not used.
- Inspected the local Omarchy skill and matched it against upstream; inspected all eight named application repositories and recorded commits, licenses and decisions in [Upstream sources](UPSTREAM_SOURCES.md).
- Documented C++20 / Qt 6.8+ architecture, optional Omarchy integration, source snapshot distribution, design system, platform strategy and acceptance criteria.

## Build, tests and platform evidence

There is no Native App Kit CMake project or test suite yet. `cmake --list-presets` correctly reports the missing preset file at this checkpoint. No platform is verified for Native App Kit. The throwaway upstream Counter built on Omarchy Linux x86-64 with GCC/Qt/Make, passed CTest 1/1 twice (14 Qt Test passes including setup and cleanup), captured a 960×680 image, and staged its install successfully. No real desktop portal, native packaged launch, macOS or Windows runtime was exercised.

See [Development](DEVELOPMENT.md) for exact probe commands, SDK versions, the upstream lint/runtime warnings and the screenshot's poor button contrast.

## Open work and constraints

- Ninja and Qt Linguist tools are absent locally. Start with the existing Make toolchain; Milestone 2 does not need Linguist tools. Qt 6.8 and non-Linux minimums still need real builds.
- Prove static QML module loading in the app and test binaries and verify Basic style contrast through the offscreen and native paths. The final module linking details depend on this proof.
- Native file-dialog fidelity, adapter needs, cross-platform deploy tooling and Linux portable distribution format are later evidence-based decisions.
- Patterns have been selected for reuse; no upstream implementation has been imported.
