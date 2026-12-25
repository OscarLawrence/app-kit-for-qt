# Handoff: start Milestone 16; one Milestone 14 run is pending

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. `origin/main`
  is at `cff9d37`; later commits on `main` are local until a push is approved.
  The pushed branch `m14-ios-diag` holds the latest iOS tests (`c0f8fe9`).
- **Active:** Milestone 16. The owner chose on 2026-12-25 to continue while M14
  waits for a hosted runner.
- **M14 open:** import works on the iOS Simulator after a relaunch and after an
  export in the same process. `testExportCancelAndImport` still fails with
  "file doesn't exist" from File Provider
  ([detail](DEVELOPMENT.md#milestone-14-verification)). Two tests that separate
  the Cancel from the later typing have not run (no runner).
- **Pending M14 step:** later, with approval, run
  `gh workflow run reference-apps-ios.yml --ref m14-ios-diag`. If Cancel or
  typing is the trigger, fix it; otherwise ask the owner to close M14 with a
  known limitation, then remove the diagnostic `run_test` lines.
- **Approvals:** ask again for hosted runs and pushes in a new session.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Reference-app mobile builds lack icons and license notices.
  An untracked `graphify-out/` folder is not part of the project.
- **Local tools:** `source out/m12/android/env.sh`. Emulator AVD `counter-m10`
  in `out/m10/avd`. Ninja is in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Start App Kit for Qt Milestone 16 (unified tooling) on main in this repository.
Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md and docs/decisions/0006-standalone-go-cli.md. Check Git
status and history and run the documented desktop and scaffold baseline.
Plan the milestone, then implement it. Milestone 14 stays open: its pending
hosted iOS run is described in the handoff; ask me before dispatching it and do
not wait on it. Do not start Milestone 17. Use relative paths in tracked files;
the repository is public. Ask before pushes, hosted runs, configuration
changes, signing or publishing.
```
