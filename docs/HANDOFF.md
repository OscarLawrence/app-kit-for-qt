# Handoff: Milestone 9 — desktop development source candidate

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. The local
  `0.1.0-dev.1` [source candidate](RELEASE_NOTES.md) uses the existing
  `0.1.0-git.7530b84` toolkit snapshot, generator and packaging.
- **Source checkpoint:** `5314d0b90ae04f63a37b197b7a2500afb9b7b821`.
  Archive: `out/release/app-kit-0.1.0-dev.1.tar.gz`, with `.sha256` and
  `.source-commit` sidecars. SHA-256:
  `817476e0fe1aee6e59afca256153992dfa1e5f0d2713fffa5df42db762d6789a`.
  `sha256sum -c` passed, `git get-tar-commit-id` matched the source revision,
  and all 236 archived files matched their Git blobs. The final archive's
  installed skill regenerated the same probe sources byte-for-byte; the
  isolated offline build, CTest 2/2 (six Qt Test passes, no skips), QML lint,
  stage install and capture passed again (`out/m9/final/isolated.log`).
  The final stage PNG matched the inspected preflight PNG byte-for-byte.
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

The Linux 0.1.0-dev.1 checks passed at source checkpoint 5314d0b. Continue the same
milestone: obtain approval for the private OscarLawrence/app-kit matrix
or use authorized native macOS arm64 and Windows x86-64 runners. Record
the exact candidate source revision, app/platform/artifact checks,
warnings, and actual runtime contents. Keep historical hosted probe
results explicitly separate. Keep system packages and user configuration
outside scope. Do not sign or publish without authorization.
Commit the verification checkpoint and separate handoff. Do not start
Milestone 10 in this session.
```
