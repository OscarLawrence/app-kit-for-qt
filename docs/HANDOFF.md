# Handoff: 0.1.0 released, next changes staged locally

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public.
- **Release:** [`v0.1.0`](https://github.com/OscarLawrence/app-kit-for-qt/releases/tag/v0.1.0)
  on `2ad80b4`, published 2026-12-26 and
  [verified](DEVELOPMENT.md#010-release-verification).
- **Local work after 0.1.0:** not pushed. See
  [next patch verification](DEVELOPMENT.md#changes-after-010-verification).
  - `kit/core/document.h` is now `kit/core/document_io.h`, and the snapshot and
    the three reference apps' vendored copies are refreshed to
    `0.1.0-git.b2dae69`.
  - Image Converter, Focus, Markdown, Counter and the template window tests now
    allow the intermittent Qt animation timer warning.
  - `actions/checkout` is pinned to v5.1.0 and `actions/upload-artifact` to
    v6.0.0, both on Node.js 24. `ilammy/msvc-dev-cmd` v1.13.0 is the latest
    release and still uses Node.js 20.
- **Version:** the header rename changes a toolkit API, so
  [releasing](RELEASING.md#versioning) puts it in a minor version (`0.2.0`),
  not a patch. The changelog keeps these changes under **Unreleased** until the
  owner picks the version.
- **Needs the owner:** approval to push, run hosted CI (`build.yml`, `cli.yml`,
  `reference-apps.yml`), tag and publish; a repository description (still
  empty); deciding the version (`0.2.0` by default); and, later, iOS device
  checks and licensing review.
- **Watch:** the case collision is fixed by the rename but not run on macOS or
  Windows yet. Hosted runs must repeat the reference app and template checks.
  The old `m11` and `m14-ios-diag` branches are fully merged.
- **Local tools:** Ninja is in `out/m5/ninja/usr/bin`. Android:
  `source out/m10/android-env.sh`, then `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`.

## Fresh session

```text
Continue App Kit for Qt on main after the 0.1.0 release. Read AGENTS.md and
docs/HANDOFF.md, check Git status and history, and run the baseline. Ask me what
to work on. Ask before tagging, pushes, hosted runs, configuration changes,
signing or publishing.
```
