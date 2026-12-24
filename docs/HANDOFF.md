# Handoff: Milestone 13 complete on Linux

- **Repository:** `/home/vindao/Work/qt-app-kit`, `main`, private. The
  remote is `OscarLawrence/qt-app-kit` (renamed from `app-kit` on 2026-12-25;
  older run links redirect).
- **Done:** Qt App Kit name ([ADR 0017](decisions/0017-qt-app-kit-name-and-licensing-defaults.md)
  lists identifiers kept for compatibility), Qt decision
  ([ADR 0016](decisions/0016-stay-with-qt.md)), [licensing](LICENSING.md) and
  license tooling in the generator. See
  [verification](DEVELOPMENT.md#milestone-13-verification).
- **Not verified:** the changed `packaging/check.py` on Windows and macOS. It
  needs a push and a hosted run.
- **Open:** reference apps and Android/iOS lack the licensing tooling; no Qt
  source hosting, Windows/macOS debug-plugin trimming, relink kit or library
  replacement test; no legal review.
- **Needs the owner's approval:** further pushes and hosted runs; legal review.
  Ignored `out/` build trees made before the directory rename hold old absolute
  paths, so configure with `--fresh`.
- **Kit snapshot:** unchanged at `0.1.0-git.7530b84`. Milestone 14 refreshes it
  for the reference apps.
- **Local tools:** Ninja is in `out/m5/ninja/usr/bin`. `source
  out/m12/android/env.sh` sets up Android.

## Fresh session: Milestone 14

```text
Continue Qt App Kit on main in /home/vindao/Work/qt-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/LICENSING.md and
docs/decisions/0014-mobile-platform-services.md. Check Git status and history
and run the documented desktop and scaffold baseline. Start Milestone 14:
mobile validation of the reference apps, and bring their licensing files up to
the current template when refreshing the kit snapshot. The package check added
in Milestone 13 has not run on Windows or macOS; include that in the early
hosted run. Local Android tools: source out/m12/android/env.sh. Ask for
approval before pushes, hosted runs, repository renames, system or user
configuration changes, signing or publishing.
```
