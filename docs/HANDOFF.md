# Handoff: Milestone 5 implementation checkpoint

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `575d87fc3fd840cc598e7c4e473c437943682c63`
  (`Add native CI and packaging for generated apps`). The following commit
  records this handoff. Milestone 5 started at `20a92c1`.
- **Implementation:** The generator and installed skill ship the same native
  CI workflow for Linux x86-64, macOS arm64 and Windows x86-64. Generated apps
  include the `package` preset, package startup checks, source-pinned Arch
  PKGBUILD, macOS bundle and unsigned DMG, and Windows deployed ZIP and
  unsigned per-user NSIS installer. The toolkit remains pinned at
  `0.1.0-git.7530b84`; the Counter and toolkit sources are unchanged.
- **Verified:** Pre-edit Counter `dev-make` baseline 3/3, scaffold tests 4/4
  on Python 3.14 and 3.15, generated Linux Release tests 2/2 on Make and
  Ninja, lint, clean-environment staging and package startup, Arch
  `makepkg check()` 2/2, and isolated `gtk-launch` by desktop ID from the
  extracted package on native Wayland. Inspected staged and native captures.
  `actionlint` passed; NSIS cross-compiled a fixture installer on Linux.
- **Pending:** This checkout has no Git remote and no authorized macOS or
  Windows runner. The hosted Linux job, macOS arm64 bundle and DMG
  start, and Windows x86-64 deploy/install/start/uninstall remain unverified.
  macOS Intel is outside the current matrix. See [exact verification and
  logs](DEVELOPMENT.md#milestone-5-verification), [platform support](PLATFORM_SUPPORT.md)
  and [ADR 0004](decisions/0004-native-development-packaging.md).
- **Scope:** Artifacts and optional tool extracts are under ignored `out/`.
  No system packages or desktop configuration were changed. No push, signing
  or publication. Reference apps are untouched.

## Paste into a fresh session

```text
Continue Native App Kit from /home/vindao/Work/native-app-kit on main at the
Milestone 5 handoff following 575d87f. Resume Milestone 5 hosted verification
only when authorized runners are available. Read AGENTS.md, README.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md and ADRs 0002 and 0004. Check Git status and recent
commits, then rerun the documented Counter baseline before editing.

Run the existing workflow for a generated probe on Linux x86-64, macOS
arm64 and Windows x86-64. Verify the packaged startups without SDK paths
and Windows uninstall, resolve any runner issues, and record exact results.
Keep the toolkit snapshot pinned and Omarchy integration read-only. Keep
verification in out/ or isolated scratch. Do not install system packages,
change desktop settings, push, sign, publish or start reference apps without
approval. Commit verification and handoff separately.
```
