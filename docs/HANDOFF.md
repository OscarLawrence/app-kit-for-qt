# Handoff: Milestone 4 complete

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `6fe068f1a594500a06e35c46f641f5e2a8931b3b`
  (`Add the standalone app generator and installable skill`). The following
  commit records this handoff. Milestone 4 started at `01ac288`.
- **Generator:** `python3 tools/scaffold/native-app-kit new <slug> --display-name "Name"`
  creates a standalone project with compiled QML, typed backend, tests,
  CMake staging and starter Linux CI. Use `--parent`, `--app-id` and
  `--qml-uri` to set the destination and stable identifiers. Publication uses
  a native no-overwrite rename. `install-skill --skills-dir <existing-dir>`
  installs `make-native-app` with its own generator payload.
- **Snapshot:** `tools/scaffold/snapshot/` pins `0.1.0-git.7530b84`. The ZIP
  contains 18 exact Git blobs from `kit/` and `LICENSE`; generated repositories
  contain the unpacked sources, version, commit and digests. See [ADR 0002](decisions/0002-source-distribution.md)
  and the [refresh workflow](DEVELOPMENT.md#generator-and-snapshot-workflow).
- **Verified:** Counter `dev-make` baseline 3/3 before editing; scaffold tests
  4/4 on Python 3.14 and 3.15. `lumen-board` and `atelier` built separately
  without network or access to the repository, each passing 2/2 CTest, lint,
  staged desktop validation and capture. The skill installed into temporary
  `out/` and generated Atelier without the checkout. The Atelier no-tests
  build had no Qt Test dependency. No compiler or QML warnings on the final
  generated runs; optional Vulkan headers were missing.
- **Limits:** Linux x86-64 on Qt 6.12.1 and GNU Make was verified. Ninja,
  minimum SDKs, the Debian/GitHub Actions workflow, macOS and Windows,
  generated-app native desktop launch and packaging remain unverified.
  [Milestone 4 verification](DEVELOPMENT.md#milestone-4-verification) records
  commands, warnings and ignored artifact paths.
- **Next:** Milestone 5 — Cross-platform CI and packaging, when requested.

## Paste into a fresh session

```text
Continue Native App Kit from /home/vindao/Work/native-app-kit on main. Work on
Milestone 5 — Cross-platform CI and packaging only. Milestone 4 is complete
at 6fe068f, followed by its final handoff commit. Read AGENTS.md, README.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md and ADR 0002. Check Git status and recent commits,
and rerun the documented Counter dev-make baseline before editing.

Use the generator to exercise native CI and the staged distribution paths
in the Milestone 5 roadmap. Keep the vendored toolkit pinned. Verify what
is available, record blocked or unverified platforms and tests explicitly,
review the staged diff and artifact exclusions, and commit the milestone
and final handoff separately. Leave the reference apps for later milestones.

Keep Omarchy integration read-only. Do not install system packages, change
desktop configuration, push, sign or publish without approval. Use ignored
out/ or isolated temporary directories for builds, stages and captures.
```
