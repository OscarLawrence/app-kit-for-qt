# Handoff: Milestone 11 closed for now — next is Milestone 12

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`, with `m11` merged
  in. Local `main` is unpushed; `origin/m11` holds the iOS work.
- **Milestone 11:** simulator-verified; device install, signing, archive and
  IPA/TestFlight are deferred until after Milestone 16. Hosted simulator tests
  stay in use. See [ADR 0013](decisions/0013-ios-device-work-last.md).
- **Evidence:** hosted run
  [51660520343](https://github.com/OscarLawrence/app-kit/actions/runs/51660520343)
  and the Linux and Android emulator checks in
  [re-verification](DEVELOPMENT.md#re-verification-after-merging-milestone-10-2026-12-24).
  Hosted evidence files are under `out/m11/worktree/out/hosted/`.
- **Hosted iOS runs:** `ios.yml` is manual-dispatch only and GitHub offers
  dispatch only once the file is on the default branch, which needs `main`
  pushed. Get approval before any push or run.
- **Local Android tools:** `out/m10/android-env.sh` still points
  `NAK_ANDROID_QT` at `qt/`; override it with `out/m10/qt-sdk/6.12.1`.

## Paste into a fresh session

```text
Continue App Kit on main in /home/vindao/Work/native-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and
docs/decisions/0013-ios-device-work-last.md. Check Git status and history and
run the documented desktop and scaffold baseline. Start Milestone 12: shared
adaptive QML and mobile platform services, verified on Android and in the
hosted iOS Simulator. iOS device and distribution work is deferred. Ask for
approval before pushes, hosted runs, system or user configuration changes,
signing or publishing.
```
