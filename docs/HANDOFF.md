# Handoff: Milestone 9 complete — desktop development source candidate

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. The milestone
  verification checkpoint is `9c96dfb`; this final handoff is the next
  commit. `origin/main` is at `21c9a6f` (the hosted-run revision); the final
  documentation commits are local.
- **Source candidate:** `0.1.0-dev.1` uses the existing
  `0.1.0-git.7530b84` toolkit snapshot, generator and packaging. The
  [archive](RELEASE_NOTES.md) is unchanged at
  `5314d0b90ae04f63a37b197b7a2500afb9b7b821`:
  `out/release/app-kit-0.1.0-dev.1.tar.gz` (SHA-256
  `817476e0fe1aee6e59afca256153992dfa1e5f0d2713fffa5df42db762d6789a`).
  `sha256sum -c` still passed. The archive is immutable under
  [ADR 0010](decisions/0010-desktop-development-candidate.md); the fresh
  hosted run used `21c9a6f`, which differs from `5314d0b` only in
  `docs/HANDOFF.md`.
- **Linux:** Counter baseline, scaffold tests (4/4 on Python 3.15.3 and
  3.14.10), snapshot verification (18 files), fresh offline generation and
  build, stage and Arch checks for the probe and three reference apps, and a
  native Wayland probe launch passed. Image Converter gained keyboard batch
  browsing and more legible compact/disabled options. See
  [commands and results](DEVELOPMENT.md#milestone-9-verification).
- **Approved hosted retest:** private GitHub Actions
  [run 51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068)
  at `21c9a6f3e9c9a751106d55925f212425776adc0e` completed with three
  successes. The generated probe passed scaffold 4/4, Release builds, CTest
  2/2 (six Qt Test passes, zero skips), QML lint and native packaging checks:
  Linux stage/Arch extraction/startup, macOS arm64 bundle and DMG with the
  SDK path hidden, and Windows x86-64 stage/ZIP/NSIS install/launch/uninstall.
  Inspected all seven 520×360 captures. Logs, artifacts and hashes are under
  ignored `out/hosted/51631512068/` and `out/m9/final-hosted/evidence.txt`.
- **Limits:** Focus, Markdown and Image Converter were not run on macOS or
  Windows. The [redistribution audit](UPSTREAM_SOURCES.md#development-artifact-audit)
  still records outstanding runtime notice, license and provenance evidence
  for public binaries. No signing or publication took place. No system
  packages or user configuration changed. Milestone 10 is unstarted.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the Milestone 9
final handoff. Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/DEVELOPMENT.md, docs/PLATFORM_SUPPORT.md and docs/UPSTREAM_SOURCES.md.
Check Git status and history and run the documented Counter and scaffold
baseline before editing.

Milestone 9 is complete. Start Milestone 10 — Android builds and packaging:
pin a Qt Android/host SDK, NDK, JDK and Android tools; cross-build Counter from
the shared kit with a minimal mobile entry point; build an APK for emulator
and ARM64 device verification; keep desktop presets working. Follow the
roadmap acceptance criteria, record exact commands, results, warnings and
unverified targets, and update the docs and handoff. Keep system packages,
user configuration, remote pushes, signing and publishing outside scope
unless I approve them.
```
