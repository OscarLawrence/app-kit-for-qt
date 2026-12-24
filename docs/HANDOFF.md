# Handoff: Milestone 11 in progress — iOS

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `m11` in worktree
  `out/m11/worktree`. `main` at `0b0d9a9` (Milestone 10 complete) is merged
  into `m11`. The merge is local and unpushed; `origin/m11` is at `c2a65ba`.
  `main` has not been changed.
- **iOS implemented:** guarded CMake, `ios_main.cpp` with checked private
  settings, mobile layout, bundle metadata, icon catalog, `ios-simulator` and
  `ios-device` presets, XcodeGen UI tests and the manual `ios.yml` workflow.
  See [ADR 0012](decisions/0012-ios-target-and-bundle-metadata.md).
- **iOS evidence:** hosted run
  [51657020942](https://github.com/OscarLawrence/app-kit/actions/runs/51657020942)
  at `01baa6b` passed simulator interaction, RTL, rotation, safe-area and icon
  checks and an unsigned arm64 device build. It predates the merge. Details are
  in [hosted verification](DEVELOPMENT.md#hosted-ios-verification-run-51657020942).
- **Merged tree:** desktop CTest 3/3, lint and stage, scaffold 4/4 on both
  Pythons, snapshot 18 files, forced-`IOS` host compile, Android APK/AAB
  builds and an emulator smoke passed. See
  [re-verification and limits](DEVELOPMENT.md#re-verification-after-merging-milestone-10-2026-12-24).
- **Local Android tools:** `out/m10/android-env.sh` in the main checkout still
  points `NAK_ANDROID_QT` at `qt/`; override it with
  `out/m10/qt-sdk/6.12.1`, and set `repo` to the main checkout when building
  from a worktree.
- **Remaining for Milestone 11:** real device install and launch with approved
  provisioning, a signed reproducible Xcode archive, IPA/TestFlight
  distribution, and keyboard behavior for a text input (Counter has no
  editable field). The Linux host has no Xcode or iOS SDK. Do not mark the
  milestone complete without device and archive evidence.
- **Next steps:** review and merge `m11` into `main`, or provide an approved
  Apple developer setup and a Mac for the device and archive checks. A hosted
  run of the merged source needs approval to push.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on branch `m11` (worktree
`out/m11/worktree`), Milestone 11 in progress, with completed Milestone 10
merged in. Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md, docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and
docs/decisions/0012-ios-target-and-bundle-metadata.md. Check Git status and
history and run the documented Counter baseline before editing. Remaining:
real device install and launch, signed reproducible Xcode archive,
IPA/TestFlight distribution and keyboard behavior for a text input. Ask for
approval before pushes, hosted runs, provisioning, credentials or
distribution. Run only the CI workflow the change needs. Do not mark
Milestone 11 complete without device and archive evidence.
```
