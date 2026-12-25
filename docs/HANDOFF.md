# Handoff: Milestone 14 in progress

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public since
  2026-12-25 ([ADR 0019](decisions/0019-app-kit-for-qt-and-public-source.md)).
- **Done:** reference apps on mobile
  ([ADR 0018](decisions/0018-reference-apps-on-mobile.md)); Android emulator,
  ARM64 phone, desktop and 3 of 5 iOS Simulator tests
  ([verification](DEVELOPMENT.md#milestone-14-verification)).
- **Open:** run `reference-apps-ios.yml` and the macOS job of
  `reference-apps.yml` (GitHub assigned no macOS runner on 2026-12-25; Windows
  passed); confirm the exported image on iOS is not empty; then close the
  milestone.
- **Approvals:** ask again for hosted runs and pushes in a new session.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Mobile builds lack icons and license notices.
- **Local tools:** `source out/m12/android/env.sh`. Emulator AVD `counter-m10`
  in `out/m10/avd` (its ignored config files were repointed to the new folder
  name). Ninja is in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Continue App Kit for Qt Milestone 14 on main in this repository. Read
AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md and docs/decisions/0018-reference-apps-on-mobile.md. Check
Git status and history and run the documented desktop and scaffold baseline.
Ask me to approve running reference-apps-ios.yml and reference-apps.yml, then
finish and close Milestone 14. Ask for approval before pushes, hosted runs,
system or user configuration changes, signing or publishing.
```
