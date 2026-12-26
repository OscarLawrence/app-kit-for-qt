# Handoff: Milestone 17 is complete

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public.
  `origin/main` is at `50d5b7d`; the closeout commit is local until a push is
  approved.
- **M17:** [verified](DEVELOPMENT.md#milestone-17-verification) locally and in
  three hosted runs. Private vulnerability reporting is enabled.
- **Next:** only if the owner asks, release `0.1.0` following
  [releasing](RELEASING.md). It needs the owner's decision on
  [ADR 0022](decisions/0022-first-public-release-scope.md), then approval to
  tag, push the tag and publish. Build with Go 1.26.0, as `cli.yml` did.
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
