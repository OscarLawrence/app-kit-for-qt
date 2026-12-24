# Handoff: Milestone 2 complete

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `23e2317d2cd9ba6fbddc13de4cf651a426d2dba9` (`Build and verify the Counter foundation`). The following commit contains this handoff. Milestone 1 ended at `9d7d966`.
- **Foundation:** `examples/counter/` contains the C++20 state and Basic Controls UI. `counter_module` embeds the `NativeAppKit.Counter` module and SVG. The app and window test link the generated static plugin and inject a live `Counter` through the same required, typed root property. The state test links the backing target directly. The count resets on launch.
- **Verified:** Omarchy 4.6.1 x86-64, GCC 16.2.1, Qt 6.12.1, CMake 4.5.1 and GNU Make 4.4.1. Clean `dev-make` and `BUILD_TESTING=OFF` builds passed. CTest passed twice (2/2; 8 Qt Test passes including setup and cleanup, 0 skips, no warnings); QML lint and staged `.desktop` validation passed. Inspected 520×416 mouse and 320×336 keyboard-focus captures in `out/captures/`. The staged binary ran on native Hyprland Wayland with Intel OpenGL; captures showed `0` before input and `2` after Tab and two Space presses with a visible focus border. Compositor close returned app exit 0.
- **Limits:** Optional Vulkan headers were missing at configure; `TMPDIR` had to be set inside `out/` after a `/tmp` quota error. Native Qt logged a host-portal app-ID registration warning. Ninja and Linguist tools were unavailable. Minimum Qt/compiler SDKs, other platforms, native pointer input, launcher registration, portal dialogs and packaging remain unverified. [Development](DEVELOPMENT.md#milestone-2-verification) has commands, exact warning text and artifact locations. Milestone 1's upstream scaffold results are separate research evidence.
- **Next:** Milestone 3, Shared toolkit and design system. Preserve the working Counter and its tests as the first consumer. Start from the fixed Basic palette and the test-driven capture path; add reusable tokens, preferences and read-only integration at the documented seams.

## Paste into a fresh session

```text
Continue Native App Kit at /home/vindao/Work/native-app-kit on main. Work on
Milestone 3 — Shared toolkit and design system only. Milestone 2 is complete
at 23e2317 with a separate final handoff commit. Read AGENTS.md, README.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/ARCHITECTURE.md,
docs/DEVELOPMENT.md, docs/DESIGN_SYSTEM.md and docs/decisions/. Inspect Git
status and recent commits, then rerun the documented Counter baseline before
editing. Use dev-make while Ninja is absent and keep build scratch in out/
if the default /tmp quota is still a blocker. Recheck Qt Linguist tooling.

Implement Milestone 3's roadmap criteria with Counter as the first consumer:
shared identity, paths, logging, preferences and atomic save; typed design
tokens, system light/dark and custom defaults, and optional read-only Omarchy
theme/language providers. Build a reusable Qt Quick module and capture entry
point. Test temporary stores and failed writes, fake system and Omarchy
changes, disabled integration, fallback, long strings and RTL. Inspect
actual light/dark, compact/large and scaled captures. Use Qt Linguist
catalogs when added. Record exact build, offscreen and native verification
results, including tooling or SDK gaps.

Treat installed Omarchy files as read-only. Don't install packages, change
desktop configuration, push or publish without approval. Keep the generator
and packaging for later milestones. Review the diff, update the persistent
docs, commit Milestone 3 and its final handoff, and stop there.
```
