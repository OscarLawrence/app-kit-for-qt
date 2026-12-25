# App Kit for Qt agent instructions

Before editing, read `docs/HANDOFF.md`, `docs/STATUS.md`, the active milestone in `docs/ROADMAP.md`, and the relevant architecture and decisions. Check `git status --short --branch` and `git log -5 --oneline`, then verify the baseline with the commands in `docs/DEVELOPMENT.md`. Honor the user's current milestone; work on one per session. Do not start the next milestone on your own.

## Engineering

- Build compiled native apps on C++20, Qt 6 and Qt Quick Controls. Keep startup light and local-first by default. Add networking or accounts when the app's workflow needs them. No browser runtime or default telemetry. The current implementation is desktop; preserve portable application logic without introducing mobile infrastructure before its milestone.
- C++ owns application state, persistence, I/O and work. QML owns layout, interaction and presentation. Bind `Q_PROPERTY` state with meaningful notifications; register types, inject dependencies explicitly, and keep `main` small.
- Use Qt's public APIs first. Keep OS-specific code in platform adapters and optional integrations. Omarchy is read-only and optional; no shared code may assume a Linux service is present.
- Prefer explicit CMake target sources and private, target-scoped build flags. Keep dependencies small and pinned where distributed. Keep warnings visible. Document any imported source with its commit, license and attribution before committing it.
- Test file and settings operations in temporary directories, using fakes for OS services. Check write and commit results, preserve data on failure, and keep long work off the UI thread.
- Use standard shortcut sequences, visible focus, accessibility names where required, and `tr()` / `qsTr()` for user-facing text. Check actual layouts using screenshots.

## Build and milestone closeout

Once Milestone 2 creates the presets, run `cmake --preset dev`, `cmake --build --preset dev` and `ctest --preset dev --output-on-failure --no-tests=error`. On this Omarchy host use the planned `dev-make` equivalents if Ninja is still missing. Full commands and current applicability are in `docs/DEVELOPMENT.md`.

Definition of done: normal entry points work, milestone criteria are met, builds and tests have been executed where available, relevant screenshots are inspected, and the staged diff and artifact exclusions are reviewed. Record exact commands, results, warnings and unverified platforms. Update status, roadmap, decisions and handoff, commit the milestone and the final handoff, then report the checkpoint and give a fresh-session prompt. If blocked, commit a coherent checkpoint and identify what remains for the same milestone.

Keep system packages, user configuration, remote pushes and public releases outside the task unless the user approves them. Tests, staging installs and screenshot captures must stay in the build tree or an isolated temporary directory.
