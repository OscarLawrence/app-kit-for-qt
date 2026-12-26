# Handoff: 0.2.0 released

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public. The
  repository description is set.
- **Release:** [`v0.2.0`](https://github.com/OscarLawrence/app-kit-for-qt/releases/tag/v0.2.0)
  on `794c9db`, published 2026-12-26 and
  [verified](DEVELOPMENT.md#020-release-verification).
- **Changes in 0.2.0:** `kit/core/document.h` is now `document_io.h` (a toolkit
  API change; the snapshot and the three reference apps' vendored copies are
  `0.1.0-git.b2dae69`). Image Converter, Focus, Markdown, Counter and the
  template window tests now allow the intermittent Qt animation timer warning.
  `actions/checkout` v5.1.0 and `actions/upload-artifact` v6.0.0 use Node.js 24;
  `ilammy/msvc-dev-cmd` v1.13.0 is the latest release and still uses Node.js 20.
- **No milestone is scheduled.** The owner decides what comes next.
- **Open items:** iOS device checks (deferred from M11) and a licensing or legal
  review before any public app distribution. Hosted macOS arm64 runners had
  capacity limits during the 0.2.0 runs: a queued macOS job was cancelled after
  15 minutes and passed on rerun. The old `m11` and `m14-ios-diag` branches are
  fully merged.
- **Local tools:** Ninja is in `out/m5/ninja/usr/bin`. Go 1.26.0 for releases is
  in `out/tools/go`; set `GOROOT` to that directory, because the default Go is
  1.27.5 and `go.mod` asks for 1.26.0. Android:
  `source out/m10/android-env.sh`, then `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`.

## Fresh session

```text
Continue App Kit for Qt on main after the 0.2.0 release. Read AGENTS.md and
docs/HANDOFF.md, check Git status and history, and run the baseline. Ask me what
to work on. Ask before tagging, pushes, hosted runs, configuration changes,
signing or publishing.
```
