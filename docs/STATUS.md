# Status

**Current checkpoint:** Milestone 2 complete (2026-12-24). Next: Milestone 3, Shared toolkit and design system, when requested.

## Completed

- Milestone 1 (`9d7d966`): documented architecture, upstream research and attribution, toolchain decisions and platform targets.
- Milestone 2: built the C++20 Counter with a typed backend injected into its embedded `NativeAppKit.Counter` QML module. Added `dev`/`dev-make` presets, Qt Test/CTest state and real-window coverage, a capture path and staged install rules.
- Verified on Omarchy Linux x86-64 (Qt 6.12.1, GCC 16.2.1, CMake 4.5.1, Make 4.4.1): clean build plus a `BUILD_TESTING=OFF` build, CTest 2/2 twice (0 skips, no QML warnings), clean QML lint and staged install with validated desktop metadata.
- Inspected normal, compact/focused and native captures. On Hyprland the staged binary rendered with OpenGL and registered the expected native Wayland window class. Tab and two Space presses took the count from 0 to 2 with visible focus; compositor close exited 0.

## Verification limits and follow-up

- CMake reported missing optional Vulkan headers; the host's default `/tmp` quota required moving build scratch files to `out/tmp`. The native Qt platform plugin logged a host-portal app-ID registration warning that did not affect this smoke. See [Development](DEVELOPMENT.md#milestone-2-verification) for commands, exact warning text and artifact paths.
- Ninja and Qt Linguist are absent. Qt 6.8 and other minimum toolchains, macOS, Windows, other Linux targets, XCB and native packaging remain unverified. Native mouse input, launcher registration and portal dialogs were not exercised.
- Milestone 3 will extract shared primitives, design tokens and optional read-only Omarchy integration. The current Counter uses a fixed Basic palette and in-memory state. The generator and distribution work remain in later milestones.
