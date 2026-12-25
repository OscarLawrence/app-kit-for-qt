# Handoff: Milestone 16 is complete; one Milestone 14 run is pending

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. `origin/main`
  is at `553f8d6`; the closeout commit is local until a push is approved.
- **M16:** complete ([detail](DEVELOPMENT.md#milestone-16-verification)). Before
  a release, run the cross-compiled macOS and Windows CLI executables.
- **Next:** Milestone 17 (public release readiness), only when the owner asks.
- **M14 open:** import works on the iOS Simulator after a relaunch and after an
  export in the same process. `testExportCancelAndImport` still fails with
  "file doesn't exist" from File Provider
  ([detail](DEVELOPMENT.md#milestone-14-verification)). Two tests that separate
  the Cancel from the later typing have not run (no runner).
- **Pending M14 step:** with approval, run
  `gh workflow run reference-apps-ios.yml --ref main`. It is the first run of
  that workflow without Python. If Cancel or typing is the trigger, fix it;
  otherwise ask the owner to close M14 with a known limitation, then remove the
  diagnostic `run_test` lines. The old `m14-ios-diag` branch is no longer needed.
- **Approvals:** ask again for hosted runs and pushes in a new session. A push
  to any branch starts `build.yml` unless the head commit says `[skip ci]`.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Reference-app mobile builds lack icons and license notices.
  An untracked `graphify-out/` folder is not part of the project.
- **Local tools:** `source out/m10/android-env.sh`, then set
  `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`. Emulator AVD `counter-m10`. Ninja is
  in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Close App Kit for Qt Milestone 14 on main in this repository. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md and docs/DEVELOPMENT.md.
Check Git status and history and run `go test ./...` and the documented desktop
baseline. Ask me before dispatching the pending iOS run in the handoff. Do not
start Milestone 17. Use relative paths in tracked files; the repository is
public. Ask before pushes, hosted runs, configuration changes, signing or
publishing.
```
