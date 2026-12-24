# Handoff: Milestone 9 — desktop development source candidate

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. The local
  `0.1.0-dev.1` [source candidate](RELEASE_NOTES.md) uses the existing
  `0.1.0-git.7530b84` toolkit snapshot, generator and packaging.
- **Linux:** Counter, a fresh generated probe and the three standalone
  references passed their build/test/lint and stage checks. The probe and
  references passed Arch package extraction/startup. The probe was generated
  and built offline without the source checkout and launched on isolated
  Wayland. Image Converter gained keyboard batch browsing and more readable
  compact/disabled options. See [commands and results](DEVELOPMENT.md#milestone-9-verification).
- **Pending:** Native macOS arm64 bundle and DMG checks, and Windows x86-64
  stage, ZIP and NSIS checks for this candidate. `origin/main` remains at
  `0e8fa42`, the source of the previous passing probe matrix. A fresh private
  run or access to native runners needs user approval. The
  [redistribution audit](UPSTREAM_SOURCES.md#development-artifact-audit)
  records outstanding runtime notice, license and provenance evidence.
  Milestone 10 is unstarted.

## Paste into a fresh session

```text
Continue App Kit Milestone 9 in /home/vindao/Work/native-app-kit on main.
Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/RELEASE_NOTES.md, docs/DEVELOPMENT.md, docs/PLATFORM_SUPPORT.md,
docs/UPSTREAM_SOURCES.md and ADR 0010. Check Git status and history and run
the documented Counter and scaffold baseline before editing.

The Linux 0.1.0-dev.1 source-candidate checks passed. Continue the same
milestone: obtain approval for the private OscarLawrence/app-kit matrix
or use authorized native macOS arm64 and Windows x86-64 runners. Record
the exact candidate source revision, app/platform/artifact checks,
warnings, and actual runtime contents. Keep historical hosted probe
results explicitly separate. Keep system packages and user configuration
outside scope. Do not sign or publish without authorization.
Commit the verification checkpoint and separate handoff. Do not start
Milestone 10 in this session.
```
