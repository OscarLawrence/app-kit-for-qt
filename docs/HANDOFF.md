# Handoff: two hosted checks are pending (M16 and M14)

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. `origin/main`
  is at `cff9d37`; later commits on `main` are local until a push is approved.
  The pushed branch `m14-ios-diag` holds the latest iOS tests (`c0f8fe9`).
- **M16:** implemented and verified on Linux and the Android emulator
  ([detail](DEVELOPMENT.md#milestone-16-verification)). To close it, with
  approval, push and let `build.yml` run (Linux, macOS, Windows), then run
  `generated-ios.yml` and `reference-apps.yml`. All workflows changed and none
  has run since. **A push to any branch starts `build.yml`.**
- **M14 open:** import works on the iOS Simulator after a relaunch and after an
  export in the same process. `testExportCancelAndImport` still fails with
  "file doesn't exist" from File Provider
  ([detail](DEVELOPMENT.md#milestone-14-verification)). Two tests that separate
  the Cancel from the later typing have not run (no runner).
- **Pending M14 step:** with approval, run
  `gh workflow run reference-apps-ios.yml --ref <branch>`. `m14-ios-diag` still
  has the Python-based workflow; a branch from `main` has the same tests and the
  new one. If Cancel or typing is the trigger, fix it; otherwise ask the owner
  to close M14 with a known limitation, then remove the diagnostic `run_test`
  lines.
- **Approvals:** ask again for hosted runs and pushes in a new session.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Reference-app mobile builds lack icons and license notices.
  An untracked `graphify-out/` folder is not part of the project.
- **Local tools:** `source out/m10/android-env.sh`, then set
  `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`. Emulator AVD `counter-m10`. Ninja is
  in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Close App Kit for Qt Milestone 16 (unified tooling) on main in this repository.
Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md and docs/decisions/0021-no-python.md. Check Git status and
history and run `go test ./...` and the documented desktop baseline. Ask me to
approve the push and hosted runs in the handoff, fix what they show and record
the results. Milestone 14 stays open: ask before dispatching its iOS run. Do not
start Milestone 17. Use relative paths in tracked files; the repository is
public. Ask before pushes, hosted runs, configuration changes, signing or
publishing.
```
