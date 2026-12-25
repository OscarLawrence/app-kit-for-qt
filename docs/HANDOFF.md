# Handoff: Milestone 14 in progress

- **Repository:** `/home/vindao/Work/qt-app-kit`, `main`, private,
  `OscarLawrence/qt-app-kit`. The last local commit (these notes) is not pushed.
- **Done:** reference apps on mobile
  ([ADR 0018](decisions/0018-reference-apps-on-mobile.md)); Android emulator,
  ARM64 phone, desktop and 3 of 5 iOS Simulator tests
  ([verification](DEVELOPMENT.md#milestone-14-verification)).
- **Blocked:** GitHub did not start run 51757320595 (failed payments or
  spending limit). The owner has to fix billing.
- **Open:** rerun `reference-apps-ios.yml`; confirm the exported image is not
  empty (the picker showed "Zero KB"); rerun `reference-apps.yml` for the
  Markdown change; then close the milestone.
- **Approvals:** the owner approved pushing for and rerunning the iOS workflow,
  and testing on the phone, in the 2026-12-25 session. Ask again in a new one.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Mobile builds lack icons and license notices.
- **Local tools:** `source out/m12/android/env.sh`. Emulator AVD `counter-m10`
  in `out/m10/avd` (its ignored config files were repointed to the new folder
  name). Ninja is in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Continue Qt App Kit Milestone 14 on main in /home/vindao/Work/qt-app-kit. Read
AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md and docs/decisions/0018-reference-apps-on-mobile.md. Check
Git status and history and run the documented desktop and scaffold baseline.
GitHub billing is fixed. Ask me to approve pushing main and running
reference-apps-ios.yml and reference-apps.yml, then finish and close Milestone
14. Ask for approval before pushes, hosted runs, system or user configuration
changes, signing or publishing.
```
