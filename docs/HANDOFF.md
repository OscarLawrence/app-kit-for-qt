# Handoff: Milestone 17 in progress

- **Repository:** `main` of `OscarLawrence/app-kit-for-qt`, public.
  `origin/main` is at `47dc269`; later commits are local.
- **Done:** local [verification](DEVELOPMENT.md#milestone-17-verification-in-progress),
  changelog, release notes, releasing, contributing and security documents,
  support matrix, `cli.yml`, and fixes for checkout line endings, the skill
  upgrade hint and two Image Converter defects.
- **Next, each needing approval:** push `main` (starts `build.yml`); run
  `cli.yml` and `reference-apps.yml`; enable GitHub private vulnerability
  reporting (currently off, `SECURITY.md` relies on it); then follow
  [releasing](RELEASING.md). Close the milestone after the hosted runs pass.
- **Owner decisions:** version and scope
  ([ADR 0022](decisions/0022-first-public-release-scope.md)). Old home paths and
  the commit email stay in history unless a rewrite is requested.
- **Watch:** other window tests also fail on any Qt warning and could hit the
  same animation timer message. `document.h` collides with an app's
  `Document.h` on macOS and Windows. The repository description is empty. The
  old `m11` and `m14-ios-diag` branches are fully merged.
- **Local tools:** Ninja is in `out/m5/ninja/usr/bin`. Android:
  `source out/m10/android-env.sh`, then `NAK_ANDROID_QT="$work/qt-sdk/6.12.1"`.

## Fresh session

```text
Continue App Kit for Qt Milestone 17 on main in this repository. Read
AGENTS.md and docs/HANDOFF.md, check Git status and history, and run the
baseline. Use relative paths in tracked files. Ask before pushes, hosted runs,
configuration changes, signing or publishing.
```
