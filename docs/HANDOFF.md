# Handoff: Milestone 5.1 — Scope Alignment and Cross-Platform Verification

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `477f3b6900fbb368868a123d3bad64c1b8820bea`.
  This handoff is committed separately. The scope-alignment implementation
  was committed at `2532c41111615760d2dce6fd3c16b86164460d30`.
- **Verified:** On clean `main` at `3e2a14f`, Counter built and passed 3/3
  CTest, QML lint, stage and desktop validation. Inspected mouse, keyboard
  and RTL captures. Scaffold passed 4/4 each on Python 3.14 and 3.15;
  verified the 18 files in the `0.1.0-git.7530b84` snapshot.
  See the [verification record](DEVELOPMENT.md#hosted-verification-follow-up-at-3e2a14f)
  for exact commands, warnings and ignored log paths. Prior local Linux
  packaging and native Wayland verification still apply.
- **Approved destination:** [`OscarLawrence/app-kit`](https://github.com/OscarLawrence/app-kit)
  was created private and is empty. Actions is enabled and all actions are
  allowed. The earlier destination, `Vindao/app-kit`, was created private
  before the correction and received no source.
- **Blocker:** GitHub CLI authenticated as `OscarLawrence`, but personal
  billing usage reads returned HTTP 404 with a `user` scope diagnostic.
  Confirm remaining included compute or an approved budget before push.
  No remote is configured, and no hosted Linux x86-64, macOS arm64 or
  Windows x86-64 job ran. See the [run procedure and evidence checklist](PLATFORM_SUPPORT.md#hosted-verification-approval-and-repository-needed).

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 5.1 checkpoint 477f3b6900fbb368868a123d3bad64c1b8820bea.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004 and 0005).
Check Git status and history and run the documented Counter baseline and
scaffold tests before editing.

Stay on Milestone 5.1. The private OscarLawrence/app-kit repository and push
are approved. Confirm the account's remaining Actions allowance or approved
budget and check repository policy before pushing. Use only that private
repository. Run the existing workflow for Linux x86-64, macOS arm64 and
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
