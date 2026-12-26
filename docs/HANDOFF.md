# Handoff: Milestone 17 is complete

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public.
  `origin/main` is at `50d5b7d`; the closeout commit is local until a push is
  approved.
- **M17:** [verified](DEVELOPMENT.md#milestone-17-verification) locally and in
  three hosted runs. Private vulnerability reporting is enabled.
- **Release 0.1.0:** ADR 0022 is accepted and `2ad80b4` passed the
  [release checks](DEVELOPMENT.md#010-release-verification). The `v0.1.0` tag
  on that commit and the files in `out/dist` and `out/notices.tar.gz` are local.
- **Next:** push the tag and publish the GitHub release (step 6 of
  [releasing](RELEASING.md)). The owner approved this; the harness permission
  check blocked the command.
- **Watch:** other window tests also fail on any Qt warning and could hit the
  animation timer message seen in Image Converter. `document.h` collides with an
  app's `Document.h` on macOS and Windows. Pinned actions target Node.js 20. The
  repository description is empty. The old `m11` and `m14-ios-diag` branches are
  fully merged.
- **Approvals:** ask again for pushes and hosted runs in a new session.
- **Local tools:** Ninja is in `out/m5/ninja/usr/bin`. Android:
  `source out/m10/android-env.sh`, then `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`.

## Fresh session

```text
Release App Kit for Qt 0.1.0 from main in this repository. Read AGENTS.md,
docs/HANDOFF.md and docs/RELEASING.md, check Git status and history, and run the
baseline. Use relative paths in tracked files. Ask before tagging, pushes,
hosted runs, configuration changes, signing or publishing.
```
