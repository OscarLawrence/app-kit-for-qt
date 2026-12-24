# Handoff: Milestone 5.1 complete — ready for Milestone 6 (Focus)

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `6eb61bc` ("Record fourth hosted run and complete
  Milestone 5.1"). This handoff is committed separately. The verified
  hosted revision is `0e8fa42`; `origin/main` is at `0e8fa42`. The checkpoint
  and this handoff are local and not pushed. Ask before pushing them.
- **Local baseline:** On clean `main` at `0e8fa42`, Counter built and passed
  3/3 CTest (`counter.state` 4, `counter.window` 5 and `kit.toolkit` 7 Qt
  Test passes; 16 total, zero skips), QML lint, stage install and
  `desktop-file-validate`. Inspected `normal-mouse.png`,
  `compact-keyboard.png` and `compact-rtl-long.png`. Scaffold passed 4/4 on
  Python 3.15.3 and 3.14.10; the 18-file `0.1.0-git.7530b84` snapshot
  verified; `actionlint` v1.7.11 passed. Log:
  `out/logs/handoff-0e8fa42-baseline.log`.
- **Hosted results:** After confirming private `OscarLawrence/app-kit`,
  `ADMIN` access and Actions enabled with all actions allowed, the approved
  `0e8fa42` revision was pushed. The
  [fourth hosted run](https://github.com/OscarLawrence/app-kit/actions/runs/51607477567)
  passed all three jobs. Logs, the run JSON, per-job step logs and artifacts
  are under `out/hosted/51607477567/`.
  - **Linux x86-64:** Arch container on `ubuntu-24.04` image
    `20261129.29.1`, GCC 16.2.1, CMake 4.5.2, Ninja 1.13.2, Qt 6.12.1.
    Scaffold 4/4; Release build; CTest 2/2 (3 passes each, zero skips); QML
    lint; stage desktop validation and 520×360 capture; Arch source SHA-256
    validation; `makepkg check()` 2/2 with no skips; extraction and
    extracted-package startup/capture passed.
  - **macOS arm64:** `macos-15` image `20261215.0602.1`, macOS 15.8.3,
    Apple Clang 17.0.0, CMake 4.5.1, Ninja 1.13.2, Qt 6.12.1 from pinned aqt
    `3.3.1.dev79` with `qttasktree`. Scaffold 4/4; build; CTest 2/2 (3 passes
    each, zero skips); QML lint; plist and `otool -L` checks (only
    `@loader_path`, `/usr/lib/` and `/System/Library/`); stage-bundle
    Cocoa capture; CPack DMG creation; moved `out/qt` to `out/qt-hidden`;
    repeated stage capture; mounted the DMG read-only, checked plist and
    dependencies, launched from the mount, and detached (`disk5 ejected`).
  - **Windows x86-64:** `windows-2022` image `20261213.394.1`, MSVC
    19.44.35230.0, CMake 3.31.6, Ninja 1.13.2, Qt 6.12.1
    `win64_msvc2022_64` from pinned aqt `3.3.1.dev79` with `qttasktree`, NSIS
    v3.10. Scaffold 4/4; Qt provisioning; all 91 build steps; CTest 2/2
    (`starter.state` 3 passes, `starter.window` 3 passes, zero skips) with
    `QT_QPA_FONTDIR=C:/Windows/Fonts` and no `QFontDatabase` warning; QML
    lint; stage capture with app-local `Qt6Core.dll`, `Qt6Qml.dll`,
    `Qt6Svg.dll` and `vcruntime140.dll` checks; CPack ZIP startup; NSIS
    installer build; silent per-user install with shortcut and uninstall
    registration checks; installed-payload capture; silent uninstall with
    removal of payload directory, shortcut and uninstall key. Smoke runs
    cleared the launch `PATH` to `System32`, kept only `SYSTEMROOT`, `WINDIR`,
    `LOCALAPPDATA`, `APPDATA` and `USERPROFILE`, and used deployed app-local
    DLLs; the provisioned SDK directory remained at
    `D:/a/app-kit/app-kit/out/qt` on the runner.
  - Inspected all seven hosted captures (Linux stage/arch, macOS stage/DMG,
    Windows stage/ZIP/installer); each showed the mark, `Packaging Probe`,
    `Inactive` and the Toggle control. Warnings were limited to optional
    Vulkan header misses, Linux container provisioning notices, the allowed
    macOS offscreen font-alias warning, Windows windeployqt skip notices and
    LF-to-CRLF notices, and Node 20/24 action deprecations. No compiler, QML
    or package failure appeared. See
    [fourth run evidence](DEVELOPMENT.md#fourth-hosted-run-and-windows-verification).
- **Remaining limits:** Qt LinguistTools and Ninja are absent on this host.
  German and Arabic `.qm` builds and catalog loading remain unverified; the
  RTL test used a translator fixture. Configure still reports missing optional
  Vulkan headers. Hosted smoke checks use capture mode and clean process
  environments, not interactive desktop sessions or clean-machine release
  checks. Windows did not move the provisioned SDK directory, although SDK
  variables were cleared from the launch environment. Signing, notarization,
  public releases, macOS x86-64, Linux/Windows arm64, Android and iOS remain
  unverified or unstarted. Milestone 6 — Focus has not started.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 5.1 completion checkpoint 6eb61bc.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004 and 0005).
Check Git status and history and run the documented Counter baseline and
scaffold tests before editing.

Start Milestone 6 — Focus only. Milestone 5.1 is complete: the fourth hosted
run at 0e8fa42 passed Linux x86-64, macOS arm64 and Windows x86-64 through
build, CTest, lint, staged/package startup, macOS mounted-DMG launch/detach
with the SDK path hidden, and Windows ZIP plus per-user
install/launch/uninstall. The documentation checkpoint and handoff are local
and unpushed; ask before pushing or running hosted CI.

Generate the Focus app from the Milestone 4 generator and use kit packaging.
Cover duration validation and persistence, focus/break transitions,
start/pause/reset shortcuts and accessible controls, theme behavior,
notifications where available and in-app completion otherwise. Keep duration
validation, clock reconciliation and transition policy in C++; inject the
clock and notifications; make every timer action reachable through visible
controls without keyboard shortcuts. Derive remaining time from a
deadline/elapsed source rather than counting ticks, use a suspend-inclusive
clock or reconciled deadline, document clock-change behavior, and test
suspend-sized gaps, delayed ticks and pause/resume with a fake clock. Test
notification delivery once per transition with a fake, exercise cold restart
separately from pause/resume, and smoke native behavior where possible.
Inspect layouts and captures, record exact commands, results and warnings,
and keep support claims limited to observed results.

Preserve the pinned kit, technical identifiers, licensing, read-only optional
Omarchy integration and the milestone protocol. Use ignored out/ or isolated
scratch for tests, logs, captures and staging. Do not change system packages
or user configuration, sign or publish. Update verification docs, status,
roadmap and decisions, commit the milestone checkpoint and a separate handoff,
and provide a fresh-session prompt.
```
