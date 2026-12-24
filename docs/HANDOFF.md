# Handoff: Milestone 3 complete

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `7530b84e17bbe485ea1433b0b8fa0e1554253279` (`Build the shared toolkit and theme Counter`). The following commit contains this handoff. This milestone started from `ff22ddd`, the Milestone 2 handoff.
- **Toolkit:** `kit/` builds `nak_core` (identity, paths, logging, preferences, atomic save), `nak_platform` (Qt system appearance and the optional read-only Linux Omarchy adapter), `nak_controls` / `NativeAppKit.Controls` (typed colors, metrics, `UiLanguage` and `ThemedWindow`), and `nak_capture` (explicit PNG output). Counter is the first consumer. Its tally still resets on launch. See [Design system](DESIGN_SYSTEM.md#counter-preferences) for the INI keys and [ADR 0003](decisions/0003-shared-appearance-and-language.md) for the new seams.
- **Verified:** Baseline 2/2; milestone 3/3 tests in both the normal and compiled-out Omarchy builds with no skips. Clean compiler and QML lint output; `BUILD_TESTING=OFF` links no Qt Test; staged desktop entry validates. Inspected light/dark/custom, compact/focused, large/scaled and long-text RTL captures. Staged Counter read the installed Omarchy palette on native Wayland and counted `0` → `2` with Tab and two Space presses. A second native launch honored isolated custom/light and text-scale preferences with Omarchy disabled. Both launches closed with exit 0.
- **Limits:** Ninja and Qt LinguistTools are absent. The German and Arabic `.ts` files were checked against QML but `.qm` embedding/loading still needs a Linguist-enabled build. The long-text/RTL test used a translator fixture. Optional Vulkan headers, offscreen size-hint propagation and portal app-ID registration produced known diagnostics. Other OSes, minimum SDKs, XCB, launcher registration, native pointer input, portal functionality and packaging remain unverified. [Development](DEVELOPMENT.md#milestone-3-verification) records commands, warnings and ignored artifact paths.
- **Next:** Milestone 4 — Generator and agent skill, when requested. Use the same toolkit sources and CMake targets in the vendored snapshot; keep packaging in Milestone 5.

## Paste into a fresh session

```text
Continue Native App Kit at /home/vindao/Work/native-app-kit on main. Work on
Milestone 4 — Generator and agent skill only. Milestone 3 is complete at
7530b84, followed by its handoff commit. Read AGENTS.md, README.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/ARCHITECTURE.md,
docs/DEVELOPMENT.md, docs/DESIGN_SYSTEM.md and docs/decisions/. Inspect Git
status and recent commits, then rerun the documented Counter build/tests
before editing. Use dev-make while Ninja is absent and keep scratch in out/.

Implement Milestone 4's roadmap and ADR 0002: a Python generator with safe
validation and staging, a versioned clean-source kit snapshot, and an
installable make-native-app skill. Generate two independent projects and
build/test them without access to the source kit or the network. Test skill
installation into a temporary destination. Reuse kit/ CMake sources and
the Counter integration seams; keep packaging and reference apps for their
own milestones. Record verification, review the staged diff and exclusions,
commit Milestone 4 and its final handoff, and stop.

Treat installed Omarchy files as read-only. Don't install packages, change
desktop configuration, push or publish without approval. Use ignored out/
or isolated temporary directories for tests, captures and staged installs.
```
