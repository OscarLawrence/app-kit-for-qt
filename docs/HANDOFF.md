# Handoff: 0.1.0 is released

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public.
  `origin/main` is at `2ad80b4`; the release records are local until a push is
  approved.
- **Release:** [`v0.1.0`](https://github.com/OscarLawrence/app-kit-for-qt/releases/tag/v0.1.0)
  on `2ad80b4`, published 2026-12-26 and
  [verified](DEVELOPMENT.md#010-release-verification).
- **Next:** no work is scheduled. Fixes go into a new patch version
  ([releasing](RELEASING.md#fixing-a-bad-release)).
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
Continue App Kit for Qt on main after the 0.1.0 release. Read AGENTS.md and
docs/HANDOFF.md, check Git status and history, and run the baseline. Ask me what
to work on. Ask before tagging, pushes, hosted runs, configuration changes,
signing or publishing.
```
