# Handoff: Milestone 5.1 — Scope Alignment and Cross-Platform Verification

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `1aa1b4a670826d94ba699b64a2aaf2a6c62d56af`.
  This handoff is committed separately. The scope-alignment implementation
  was committed at `2532c41111615760d2dce6fd3c16b86164460d30`.
- **Verified:** On clean `main` at `3e2a14f`, Counter built and passed 3/3
  CTest, QML lint, stage and desktop validation. Inspected mouse, keyboard
  and RTL captures. Scaffold passed 4/4 each on Python 3.14 and 3.15;
  verified the 18 files in the `0.1.0-git.7530b84` snapshot.
  See the [verification record](DEVELOPMENT.md#hosted-verification-follow-up-at-3e2a14f)
  for exact commands, warnings and ignored log paths. Prior local Linux
  packaging and native Wayland verification still apply.
- **Hosted results:** Linux passed through extracted Arch package startup
  on both approved runs on private
  [`OscarLawrence/app-kit`](https://github.com/OscarLawrence/app-kit).
  The [Qt 6.12.1 run](https://github.com/OscarLawrence/app-kit/actions/runs/51602091291)
  at `4dee9be` compiled on macOS arm64, then stopped at CTest 1/2 due to
  an offscreen font diagnostic. Windows x86-64 stopped before compiling
  because the installer used the old Qt repository path. DMG, ZIP and
  Windows install/launch/removal were not reached. See the
  [verification record](DEVELOPMENT.md#qt-6121-hosted-rerun).
- **Prepared locally:** Pinned the aqtinstall fix for the split Windows SDK
  path, added Qt TaskTree to provisioning, and allowed the one observed
  macOS offscreen font diagnostic in the window test. Both SDK dry runs,
  workflow lint, scaffold, snapshot and the local generated-app probe
  passed. The changes are unpushed; another matrix run needs approval.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 5.1 checkpoint 1aa1b4a670826d94ba699b64a2aaf2a6c62d56af.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004 and 0005).
Check Git status and history and run the documented Counter baseline and
scaffold tests before editing.

Stay on Milestone 5.1. Both runs verified Linux; the Qt 6.12.1 run compiled
on macOS but failed its window test, and Windows did not provision its SDK.
The fixes are committed locally. After I approve the next run, push the
reviewed revision only to private OscarLawrence/app-kit and run the workflow
for Linux x86-64, macOS arm64 and
Windows x86-64. Verify compilation, CTest, lint and startup from stage and
packages without development SDK paths. Verify Arch check/extracted startup,
macOS bundle and mounted DMG launch/detach, and Windows ZIP, installer startup
and full per-user uninstall. Inspect captures, record exact run/SDK/test
results and warnings, and fix and rerun confirmed portability issues.
Keep support claims limited to observed results. After a successful
verification closeout, hand off Milestone 6 — Focus to a fresh session.

Preserve the pinned kit, technical identifiers, licensing, read-only
optional Omarchy integration and the milestone protocol. Use ignored out/
or isolated scratch for tests, logs, captures and staging. Do not change
system packages or user configuration, sign or publish. Record exact
verification in docs, update status and roadmap, commit the checkpoint and
a separate handoff, and provide a fresh-session prompt.
```
