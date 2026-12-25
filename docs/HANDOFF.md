# Handoff: Milestone 14 in progress

- **Repository:** `/home/vindao/Work/qt-app-kit`, `main`, private,
  `OscarLawrence/qt-app-kit`. The last local commits (iOS tests and these notes)
  are not pushed.
- **Done:** snapshot `0.1.0-git.9fc5180` and licensing files in the reference
  apps; mobile entry points and workflows
  ([ADR 0018](decisions/0018-reference-apps-on-mobile.md)); Android emulator
  checks ([verification](DEVELOPMENT.md#milestone-14-verification)).
- **Open:** run `.github/workflows/reference-apps-ios.yml` and fix what it
  finds (never run, so expect test or app fixes); inspect its screenshots;
  physical-phone evidence or a recorded deferral; then close the milestone.
- **Needs the owner's approval:** pushing, the iOS run (paid macOS minutes) and
  installing on the attached phone. Both were asked and not answered. The
  earlier approval covered only the macOS/Windows desktop workflow.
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
Ask me to approve pushing main and dispatching reference-apps-ios.yml, and
whether to test on the attached phone. Ask for approval before pushes, hosted
runs, system or user configuration changes, signing or publishing.
```
