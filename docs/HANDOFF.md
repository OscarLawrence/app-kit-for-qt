# Handoff: Milestones 14 and 16 are complete

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. `origin/main`
  is at `47dc269`; the M14 closeout commits are local until a push is approved.
- **M14:** closed by the owner with a known limitation: Markdown import on the
  iOS Simulator intermittently fails
  ([detail](DEVELOPMENT.md#milestone-14-verification)). Not tried on a device.
- **Next:** Milestone 17 (public release readiness), only when the owner asks.
  Before a release, run the cross-compiled macOS and Windows CLI executables
  and decide how the release notes state the limitation above.
- **Unverified:** the Cancel wait added to `testExportCancelAndImport` and the
  workflow without its diagnostic tests have not run.
- **Approvals:** ask again for hosted runs and pushes in a new session. A push
  to any branch starts `build.yml` unless the head commit says `[skip ci]`.
- **Watch:** the kit's `document.h` collides with an app's `Document.h` on
  macOS and Windows. Reference-app mobile builds lack icons and license notices.
  An untracked `graphify-out/` folder is not part of the project. The old
  `m14-ios-diag` branch is no longer needed.
- **Local tools:** `source out/m10/android-env.sh`, then set
  `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`. Emulator AVD `counter-m10`. Ninja is
  in `out/m5/ninja/usr/bin`.

## Fresh session

```text
Start App Kit for Qt Milestone 17 (public release readiness) on main in this
repository. Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md
and docs/DEVELOPMENT.md. Check Git status and history, then run `go test ./...`
and the documented desktop baseline. Use relative paths in tracked files; the
repository is public. Ask before pushes, hosted runs, configuration changes,
signing or publishing.
```
