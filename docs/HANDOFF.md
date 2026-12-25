# Handoff: Milestone 14 waits for one iOS run

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. Pushed up
  to `cff9d37`; later commits are local until a push is approved.
- **M14 open:** run 51799500737 passed 4 of 5 iOS tests. The system picker
  ignores taps on the exported Markdown file
  ([detail](DEVELOPMENT.md#hosted-ios-run-51799500737)).
  `testImportAfterRelaunch` has not run (51802457584 and
  51804604834 got no runner). If it
  passes, look at what the app leaves behind before importing; if it fails,
  suspect single-file selection or the picker.
- **M15 complete:** a generated iOS app was only built and launched on the
  Simulator ([record](DEVELOPMENT.md#milestone-15-verification)).
- **Next:** with approval, dispatch `reference-apps-ios.yml`. Do not start M16.
- **Approvals:** ask again for hosted runs and pushes in a new session.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Reference-app mobile builds lack icons and license notices.
- **Local tools:** `source out/m12/android/env.sh`. Emulator AVD `counter-m10`
  in `out/m10/avd`. Ninja is in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Continue App Kit for Qt Milestone 14 on main in this repository. Read
AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md and docs/decisions/0018-reference-apps-on-mobile.md. Check
Git status and history and run the documented desktop and scaffold baseline.
With my approval, dispatch reference-apps-ios.yml, inspect logs and
screenshots including testImportAfterRelaunch, fix failures and close
Milestone 14. Do not start Milestone 16. Use relative paths in tracked files;
the repository is public. Ask before pushes, hosted runs, configuration
changes, signing or publishing.
```
