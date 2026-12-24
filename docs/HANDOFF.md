# Handoff: Milestone 6 complete — ready for Milestone 7 (Markdown)

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `54f3e34` ("Add Focus reference app and complete
  Milestone 6"). This handoff is committed separately. `origin/main` is at
  `0e8fa42`; the checkpoint and handoff are local and not pushed. Ask before
  pushing or running hosted CI.
- **Tooling direction:** The [standalone Go CLI](decisions/0006-standalone-go-cli.md)
  is planned for Milestone 15. Milestone 6 used the existing Python generator.
- **Local baseline:** On clean `main` at `c127e47`, Counter built and passed
  3/3 CTest (`counter.state` 4, `counter.window` 5 and `kit.toolkit` 7 Qt Test
  passes; 16 total, zero skips), QML lint, stage install and
  `desktop-file-validate`. Inspected `normal-mouse.png`,
  `compact-keyboard.png` and `compact-rtl-long.png`. Scaffold passed 4/4 on
  Python 3.15.3 and 3.14.10; the 18-file `0.1.0-git.7530b84` snapshot
  verified. Logs are under `out/logs/` (`m6-baseline.log`,
  `m6-scaffold*.log`, `m6-snapshot.log`).
- **Focus implementation:** `examples/focus/` was generated with
  `native-app-kit new focus --display-name "Focus"
  --app-id dev.nativeappkit.Focus --qml-uri Focus.App --parent examples`.
  Its vendored snapshot and kit packaging are unchanged
  (`0.1.0-git.7530b84`, 18 files). App-owned C++ has `FocusClock`
  (suspend-inclusive `CLOCK_BOOTTIME` on Linux, `mach_continuous_time()` on
  macOS, `QueryInterruptTime()` on Windows, injectable fake), `FocusNotifier`
  (injectable availability/delivery), `FocusStore` (validated INI, checked
  atomic saves, invalid fallback) and `FocusTimer` (1–180 minute validation,
  deadline/elapsed remaining time, focus/break transitions, one notification
  per transition, cold-restart reconciliation with boot-token and wall-clock
  fallback). `main` injects `SystemClock` and the Linux Qt DBus
  `org.freedesktop.Notifications` provider. QML provides visible
  Start/Resume, Pause and Reset buttons, duration SpinBoxes, shortcuts
  (`Ctrl+Return`, `Ctrl+P`, `Ctrl+R` or `F5`), focus rings, accessible names,
  light/dark/Omarchy theme behavior, readable disabled palettes and in-app
  completion. See [ADR 0007](decisions/0007-focus-timer-clock-and-notifications.md).
- **Focus verification:** Debug and Release CTest passed 2/2
  (`starter.state` 16 and `starter.window` 7 passes, zero skips), QML lint
  passed, and kit `packaging/check.py stage` passed desktop metadata, notices
  and a 520×360 capture. Inspected compact/normal, light/dark, 1.5× scale,
  focus, running, paused and completion captures; fixed weak disabled-control
  contrast and clipped 1.5× SpinBox width. An isolated standalone Arch build
  passed SHA-256/`makepkg check()` CTest 2/2, produced
  `focus-0.1.0-1-x86_64.pkg.tar.zst` (254,044 bytes), passed extracted-package
  capture and had no Qt6Test linkage. An Omarchy-disabled/`BUILD_TESTING=OFF`
  build passed. Native Wayland 1-minute smoke with isolated XDG directories
  exercised shortcuts, countdown from 01:00, focus completion, in-app
  "Focus complete. Break started.", pause/resume and reset; a
  `dbus-monitor` watcher observed exactly one real
  `org.freedesktop.Notifications.Notify` call (`Focus complete` /
  `Time for a break.`), and compositor close returned exit 0. Evidence:
  [Milestone 6 verification](DEVELOPMENT.md#milestone-6-verification),
  `examples/focus/out/` and `out/logs/`.
- **Remaining limits:** Focus was verified only on Linux x86-64 with Qt
  6.12.1. Its macOS arm64 and Windows x86-64 clock/notification branches,
  generated packaging workflow and hosted CI were not run. Real visual
  notification presentation and native break completion were not separately
  observed (fake-clock tests cover every transition). Ninja and Qt
  LinguistTools were absent locally; Focus has no catalogs yet and uses
  `qsTr()`/`tr()` strings. The generated placeholder icon remains. Android,
  iOS, other architectures, signing and public releases remain unstarted or
  unverified. Milestone 7 — Markdown has not started.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 6 completion checkpoint 54f3e34.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004, 0005 and
0007).
Check Git status and history and run the documented Counter baseline and
scaffold tests before editing.

Start Milestone 7 — Markdown only. Milestone 6 is complete: examples/focus was
generated from the Milestone 4 generator with the pinned 0.1.0-git.7530b84 kit
snapshot and kit packaging; Linux x86-64 Debug/Release tests, QML lint,
staged capture, isolated Arch package build/check/capture, Omarchy-disabled
build and native Wayland smoke passed, with one real D-Bus focus-completion
notification observed. The checkpoint and handoff are local and unpushed;
ask before pushing or running hosted CI. The standalone Go CLI decision is
planned for Milestone 15, not Milestone 7.

Generate the Markdown app from the Milestone 4 generator and use kit packaging.
Cover a file-open/save editor with Qt file selection, editing and undo/redo,
native Markdown rendering (QTextDocument or Qt Quick), and find/shortcut
support. Do not fetch remote preview assets. Add a display-free
validation/export command where useful. Keep document logic separate from the
desktop write policy, keep picker URLs at the boundary, and support a usable
compact editor/preview layout. Test file bytes across round trips, saved-state
comparison after undo, failed save and external-change handling, unsaved
dismissal and non-ASCII paths. Run UI tests with a picker fake, inspect editor
and preview layouts and states, record exact commands, results and warnings,
and keep support claims limited to observed results.

Preserve the pinned kit, technical identifiers, licensing, read-only optional
Omarchy integration and the milestone protocol. Use ignored out/ or isolated
scratch for tests, logs, captures and staging. Do not change system packages
or user configuration, sign or publish. Update verification docs, status,
roadmap and decisions, commit the milestone checkpoint and a separate handoff,
and provide a fresh-session prompt.
```
