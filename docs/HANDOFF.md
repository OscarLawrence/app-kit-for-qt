# Handoff: Milestone 5.1 — Scope Alignment and Cross-Platform Verification

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `d5b460ff5bbe715fbe674cf863a2eb146fff631f`.
  This handoff is committed separately. The prepared Windows offscreen font
  fix is in that checkpoint; the prior hosted run was at `5db7275`.
- **Verified locally:** On clean `main` at `5db7275`, Counter built and passed
  3/3 CTest (16 Qt Test passes, zero skips), QML lint, stage install and
  desktop validation. Inspected mouse, keyboard and RTL captures. Scaffold
  passed 4/4 each on Python 3.14 and 3.15; the 18-file `0.1.0-git.7530b84`
  snapshot verified. `actionlint` passed with no diagnostics. Log:
  `out/logs/handoff-5db7275-baseline.log`.
- **Hosted results:** The approved
  [third run](https://github.com/OscarLawrence/app-kit/actions/runs/51603798551)
  on private `OscarLawrence/app-kit` at `5db7275` passed Linux x86-64 and
  macOS arm64. Linux passed build, CTest 2/2, lint, stage startup, Arch
  checksum, `makepkg check()` 2/2 and extracted startup. macOS passed
  provisioning with pinned aqt and Qt TaskTree, build, CTest 2/2, lint,
  stage bundle startup, CPack DMG, read-only mount, launch from the mount and
  detach after moving the SDK path. Inspected all four captures. Windows
  provisioned Qt 6.12.1, built, and passed scaffold tests and
  `starter.state` (3 passes); `starter.window` failed only on the offscreen
  Qt font-directory warning. Windows lint, stage, ZIP startup and
  installer/per-user install/launch/removal were not reached. See the
  [third run evidence](DEVELOPMENT.md#third-hosted-run-and-windows-offscreen-font-fix).
- **Prepared locally:** The generated app's `starter.window` CTest now sets
  `QT_QPA_FONTDIR` to `$ENV{WINDIR}/Fonts` on Windows. Local verification
  passed scaffold 4/4 on both Pythons, snapshot verification, and a fresh
  probe's configure, build, CTest 2/2, lint, stage check and unchanged Linux
  test environment. The Windows branch is unverified. The fix is unpushed;
  another hosted run needs approval.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 5.1 checkpoint d5b460ff5bbe715fbe674cf863a2eb146fff631f.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004 and 0005).
Check Git status and history and run the documented Counter baseline and
scaffold tests before editing.

Stay on Milestone 5.1. Hosted run 51603798551 passed Linux and macOS through
package startup and macOS DMG launch/detach. Windows provisioned Qt 6.12.1
and built, but starter.window failed on a missing offscreen font directory;
Windows lint, stage, ZIP and installer checks did not run. A QT_QPA_FONTDIR
fix is committed locally. After I approve the next run, push the reviewed
revision only to private OscarLawrence/app-kit and run the workflow for Linux
x86-64, macOS arm64 and Windows x86-64. Verify compilation, CTest, lint and
startup from stage and packages without development SDK paths. Retain Linux
Arch checksum/check/extracted startup checks, macOS bundle and mounted DMG
launch/detach, and verify Windows ZIP startup, per-user installer launch and
complete uninstall. Inspect captures, record exact run/SDK/test results and
warnings, and fix confirmed issues. Keep support claims limited to observed
results. After all checks pass, hand off Milestone 6 — Focus to a fresh
session.

Preserve the pinned kit, technical identifiers, licensing, read-only optional
Omarchy integration and the milestone protocol. Use ignored out/ or isolated
scratch for tests, logs, captures and staging. Do not change system packages
or user configuration, sign or publish, or start Focus. Record exact
verification in docs, update status and roadmap, commit the checkpoint and a
separate handoff, and provide a fresh-session prompt.
```
