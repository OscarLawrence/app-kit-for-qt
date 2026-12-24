# Handoff: Milestone 1 complete

- **Repository:** `/home/vindao/Work/native-app-kit`
- **Branch:** `main`
- **Architecture checkpoint:** `1c1363269485f8553f8643c46ee7a1b9192ce049` (`Document Native App Kit architecture and research`). The following handoff commit contains this file; use `git log -2 --oneline` to identify both.
- **Completed:** Milestone 1, Research and architecture. The installed skill matches pinned upstream content; eight Omarchy apps were reviewed and their revisions, relevant paths and licenses recorded. The repository has an architecture, platform plan, design-system baseline and acceptance criteria for all nine milestones.
- **Decisions:** C++20, Qt 6.8+ and CMake 3.25+; compiled QML modules with explicitly injected typed C++ backends; Qt Quick Controls Basic; optional, read-only Omarchy integration; versioned source snapshots in generated apps; MIT for kit work and separate review of Qt redistribution.
- **Actual verification:** In isolated `/tmp/opencode` storage, the upstream Counter built, passed CTest 1/1 twice (14 Qt Test passes including test setup and cleanup, zero failures or skips), and staged an install. Read a 960×680 screenshot showing `1 press` and a nearly invisible Count button under software rendering. `qmllint` reported the upstream `layoutDirection` type warning, and verbose CTest reported one missing-config warning from `qtengine.configwatcher`. See [Development](DEVELOPMENT.md) for exact commands. Native App Kit has no presets, executable or tests at this checkpoint, and all kit targets are unverified.
- **Next build/test commands:** Once implemented, `cmake --preset dev-make`, `cmake --build --preset dev-make`, `ctest --preset dev-make --output-on-failure --no-tests=error`, `cmake --build --preset dev-make --target all_qmllint`, `cmake --install out/build/dev-make --prefix out/stage/counter`. Use `dev` and `out/build/dev` where Ninja is available. Record the actual screenshot/smoke commands with the results.
- **Open items:** Local Qt is 6.12.1, so the 6.8 floor needs separate verification. Ninja and Linguist tools are absent; Make and Qt Test are available. Confirm static QML module linking in both binaries and Basic-style contrast. Defer native dialog adapter selection and package format evaluation until platform evidence is available.
- **Exact next milestone:** Milestone 2, Minimal working foundation, when the user initiates it.

## Paste into a fresh Codex session

```text
Continue Native App Kit at /home/vindao/Work/native-app-kit on main. Work on
Milestone 2 — Minimal working foundation only. Milestone 1 is complete and
documented. Start by reading AGENTS.md, README.md, docs/HANDOFF.md,
docs/STATUS.md, docs/ROADMAP.md, docs/ARCHITECTURE.md, docs/DEVELOPMENT.md,
docs/DESIGN_SYSTEM.md and docs/decisions/. Inspect Git status and recent commits,
then verify the baseline and available toolchains before editing. The expected
baseline is documentation-only, with no CMake presets or project tests yet.
Milestone 1's upstream scaffold results are research evidence, not kit results.

Implement the C++20/Qt Quick Counter foundation and the Milestone 2 acceptance
criteria in docs/ROADMAP.md. Use explicit CMake targets and presets, typed C++
state injected into an embedded QML module, and a focusable Qt Quick Controls
interface. Exercise the same module in offscreen Qt Test/CTest tests. Build
with the local Make preset if Ninja is absent, lint the QML, inspect actual
screenshots and stage the install in ignored output. Smoke the app on Omarchy
and report exactly what ran, including any unavailable native desktop checks.

Treat installed Omarchy files as read-only. Do not install system packages,
change desktop configuration, push or publish without approval. Keep the
generator, shared platform integrations and distribution work for later
milestones. Review the diff, update the persistent status and handoff, commit
the milestone and final handoff, report results and provide a self-contained
startup prompt for Milestone 3. Stop after Milestone 2.
```
