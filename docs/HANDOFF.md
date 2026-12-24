# Handoff: Milestone 7 complete — ready for Milestone 8 (Image Converter)

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `a3e92cd` ("Add Markdown reference app and complete
  Milestone 7"). This handoff is committed separately. `origin/main` is at
  `0e8fa42`; the Markdown checkpoint and handoff are local and unpushed.
  Ask before pushing or running hosted CI.
- **Tooling direction:** The [standalone Go CLI](decisions/0006-standalone-go-cli.md)
  remains planned for Milestone 15. Reference apps use the Python generator.
- **Before-edit baseline:** Started clean at `7c46549`. Counter passed the
  clean `dev-make` build, CTest 3/3 (16 QTest passes, zero skips), QML lint,
  CMake stage and desktop-file validation. Inspected the normal, compact
  keyboard and compact RTL captures. Scaffold passed 4/4 each on Python
  3.15.3 and 3.14.10; all 18 files in the pinned snapshot verified.
- **Markdown implementation:** `examples/markdown/` was generated with
  `native-app-kit new markdown --display-name Markdown
  --app-id dev.nativeappkit.Markdown --qml-uri Markdown.App --parent examples`.
  The pinned `0.1.0-git.7530b84` vendor files and notices are unchanged.
  `Document` owns UTF-8 validation, original bytes and saved-state comparison;
  `DesktopFiles` handles bounded reads, optimistic revision checks and atomic
  saves. Background I/O keeps the Qt Quick editor responsive. The Qt
  `FileDialog` boundary validates local picker URLs, and the window supports
  undo/redo, wraparound find, unsaved dismissal, split and compact preview.
  `QTextDocument` renders without asset loads, and `markdown check --json PATH`
  validates size and encoding without QPA. See
  [ADR 0008](decisions/0008-markdown-document-and-desktop-writes.md).
- **Markdown verification:** On Linux x86-64/Qt 6.12.1, Debug `dev-make` and
  Release `package` passed CTest 2/2 (12 state and 8 window passes, zero
  skips), lint, staged capture/metadata and isolated Arch checksum/build/check
  and extraction/capture. Release used Ninja 1.13.2 from the existing
  `out/m5/ninja/` extraction. The Omarchy-disabled/no-tests build passed
  and had no Qt Test linkage. Inspected split, compact editor/preview, find,
  confirmation, conflict, empty, dark and 1.75× captures. Native Hyprland
  mapped and closed the staged window. In isolated Sway, Qt's fallback file
  dialogs accepted Open and Save As, refused an existing destination, and
  cancelled a subsequent Open. The original bytes were unchanged and the
  162-byte `航海 # copy.md` matched the expected edit. Commands, warnings
  and artifact paths are in
  [Milestone 7 verification](DEVELOPMENT.md#milestone-7-verification).
- **Limits:** Markdown's system portal dialog, macOS, Windows, mobile,
  translation catalogs and hosted CI were not verified. The observed Qt
  fallback selected row had weak contrast, and a filename entered without
  an extension was saved without one. Existing-file conflict checks are
  optimistic; they cannot lock out another writer between check and commit.
  No system packages or user configuration were changed. Milestone 8 is
  unstarted.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 7 completion checkpoint a3e92cd.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004, 0005 and
0008). Check Git status and history and run the documented Counter baseline
and scaffold tests before editing.

Start Milestone 8 — Image Converter only. Milestone 7 Markdown passed Linux
x86-64 Debug/Release tests, QML lint, stage/Arch package verification and
Qt fallback Open/Save As on isolated Wayland. Its pinned kit and packaging
are unchanged. Ask before pushing or running hosted CI. The standalone Go
CLI is planned for Milestone 15.

Generate Image Converter from the Milestone 4 generator with the pinned kit
and kit packaging. Follow the Milestone 8 acceptance criteria: drop/open,
preview, resize and convert with Qt image plugins; report deployed formats
and verify GUI and display-free --json output. Keep conversion independent
of CLI arguments, drag and drop, and external executables. Bound background
batch work, expose progress and cancellation, and handle mixed inputs,
invalid options, corrupted images, cancellation/retry, source/output aliases
and existing destinations without losing originals. Provide visible Open
and compact preview/progress. Inspect captures and smoke the staged tool.

Keep logs, fixtures, staging and packages under ignored out/ or isolated
scratch. Preserve technical IDs, licensing and optional read-only Omarchy
integration. Do not change system packages or user configuration, sign
or publish. Record actual verification and limits, update status, roadmap
and decisions, and commit the checkpoint and a separate handoff.
```
