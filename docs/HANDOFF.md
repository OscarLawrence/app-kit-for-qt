# Handoff: Milestone 5.1 — Scope Alignment and Cross-Platform Verification

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `2532c41111615760d2dce6fd3c16b86164460d30`.
  This handoff is committed separately. Milestone 5.1 started at `d56fe67`,
  the Milestone 5 handoff after implementation checkpoint `575d87f`.
- **Completed:** App Kit vision and scope, pre-release naming plan, mobile
  compatibility assessment, and roadmap through stable release. The existing
  toolkit, generator, skill, workflow, technical identities and
  `0.1.0-git.7530b84` snapshot are intact. No reference apps or mobile
  foundation were started.
- **Verified:** Linux Counter built; CTest 3/3 (16 Qt Test passes, zero skips),
  QML lint, stage and desktop validation passed. Inspected mouse, keyboard and
  RTL screenshots. Scaffold passed 4/4 on Python 3.14 and 3.15; all 18
  snapshot files verified. Workflow lint and installed skill workflow
  comparison passed. The [verification record](DEVELOPMENT.md#milestone-51-verification)
  lists exact commands, warnings and ignored log paths. Prior Milestone 5
  local Linux packaging and native Wayland verification still apply.
- **Blocked:** No Git remote or approved private repository. `gh` is
  authenticated as `OscarLawrence` with `repo` and `workflow` scopes. The
  required labels are advertised for private repositories, but repo Actions
  policy and runner minutes still need confirmation. No hosted Linux x86-64,
  macOS arm64 or Windows x86-64 job ran. See the [run procedure and evidence
  checklist](PLATFORM_SUPPORT.md#hosted-verification-approval-and-repository-needed).
- **Decision needed:** Approve a private repo and push for hosted verification,
  or explicitly proceed to Milestone 6 with provisional support. No system
  packages or user settings were changed; nothing was pushed, signed or released.

## Paste into a fresh Codex session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 5.1 checkpoint 2532c41111615760d2dce6fd3c16b86164460d30.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and the relevant ADRs (especially 0002, 0004 and
0005). Check Git status and history and run the documented Counter baseline
and scaffold tests before editing.

Follow my explicit decision below:

- If I authorize hosted verification, stay on Milestone 5.1. Use only the
  private OWNER/REPO I approve; create it only if authorized. Confirm Actions
  policy and available runner use before pushing the approved revision. Run
  the existing workflow for Linux x86-64, macOS arm64 and Windows x86-64.
  Verify compilation, CTest, lint and startup from stage and packages without
  development SDK paths. Verify Arch check/extracted startup, macOS bundle
  and mounted DMG launch/detach, and Windows ZIP, installer startup and full
  per-user uninstall. Inspect captures, record exact run/SDK/test results and
  warnings, and fix and rerun confirmed portability issues. Keep support claims
  limited to observed results. After a successful verification closeout,
  hand off Milestone 6 — Focus to a fresh session.
- If I approve provisional support, work on Milestone 6 — Focus only. Use
  the existing generator and pinned kit. Follow the roadmap's duration,
  persistence, timing, suspend/restart, accessibility and notification
  criteria. Put state and timing in C++, keep actions available without a
  shortcut, and isolate desktop notifications. Leave hosted Linux, macOS and
  Windows unverified while the blocker persists. Do not start Markdown,
  Image Converter or mobile implementation.
- If I provide neither approval, ask whether to resolve hosted verification
  first or proceed provisionally. Do not create a repository or push source.

Preserve technical identifiers, licensing, read-only optional Omarchy
integration and the milestone protocol. Use ignored out/ or isolated scratch
for tests, logs, captures and staging. Do not change system packages or user
configuration, sign or publish. Record exact verification in docs, update
status and roadmap, commit the completed milestone and a separate handoff,
and provide a fresh-session prompt.
```
