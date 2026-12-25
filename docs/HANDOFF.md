# Handoff: Milestones 14 and 15 wait for hosted iOS runs

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. Pushed up
  to `e68370c`; later commits are local until a push is approved.
- **M14 open:** run 51799500737 passed 4 of 5 iOS tests. The system picker
  ignores taps on the exported Markdown file
  ([detail](DEVELOPMENT.md#hosted-ios-run-51799500737)). The new
  `testImportAfterRelaunch` has not run. If it passes, look at what the app
  leaves behind before importing (keyboard, dialog); if it fails, the problem
  is single-file selection or the picker.
- **M15 open:** desktop and Android verified
  ([record](DEVELOPMENT.md#milestone-15-verification)). `generated-ios.yml`
  has never run (51799503383 got no runner); iOS in generated apps is unproven.
- **Next:** with approval, push, then dispatch `reference-apps-ios.yml` and
  `generated-ios.yml`. Generated starters use no picker, so the M14 failure
  does not by itself change the M15 templates.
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
