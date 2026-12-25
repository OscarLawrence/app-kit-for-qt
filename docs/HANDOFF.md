# Handoff: Milestones 14 and 15 wait for hosted iOS runs

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. The M14 and
  M15 commits of 2026-12-25 are local until a push is approved.
- **M14 open:** 4 of 5 iOS tests passed in run 51759735610; desktop run
  51759738720 passed. Markdown import on iOS failed at the system picker. The
  changed test (`pickFile`) has not run
  ([detail](DEVELOPMENT.md#hosted-runs-51759735610-and-51759738720)). Check its
  log for `pickFile: the picker stayed open`.
- **M15 open:** desktop and Android verified
  ([record](DEVELOPMENT.md#milestone-15-verification)). `generated-ios.yml`
  has never run; do not treat iOS in generated apps as working.
- **Next:** with approval, push, then dispatch `reference-apps-ios.yml` and
  `generated-ios.yml`. The failure is in a reference-app test; generated
  starters use no picker, so it does not by itself change the M15 templates.
- **Approvals:** ask again for hosted runs and pushes in a new session.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Reference-app mobile builds lack icons and license notices.
- **Local tools:** `source out/m12/android/env.sh`. Emulator AVD `counter-m10`
  in `out/m10/avd`. Ninja is in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Continue App Kit for Qt on main in this repository. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md and
docs/decisions/0020-multi-platform-generation.md. Check Git status and history
and run the documented desktop and scaffold baseline. Milestones 14 and 15
each wait for a hosted iOS Simulator run: with my approval, push and dispatch
reference-apps-ios.yml and generated-ios.yml, inspect logs and screenshots, fix
failures, and close Milestone 14 first, then 15, in separate commits. Do not
start Milestone 16. Use relative paths in tracked files; the repository is
public. Ask before pushes, hosted runs, configuration changes, signing or
publishing.
```
