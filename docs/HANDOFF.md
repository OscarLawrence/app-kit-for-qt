# Handoff: Milestone 8 complete — Image Converter reference app

- **Repository:** `/home/vindao/Work/native-app-kit`, branch `main`.
- **Milestone checkpoint:** `528b7b5` ("Add Image Converter reference app and
  complete Milestone 8"). This handoff is committed separately. `origin/main`
  is at `0e8fa42`; the Focus, Markdown and Image Converter checkpoints and
  handoffs are local and unpushed. Ask before pushing or running hosted CI.
- **Tooling direction:** The [standalone Go CLI](decisions/0006-standalone-go-cli.md)
  remains planned for Milestone 15. Reference apps use the Python generator.
- **Before-edit baseline:** Started clean at `b23b624`. Counter passed the
  clean `dev-make` build, CTest 3/3 (16 QTest passes, zero skips), QML lint,
  staged install and desktop-file validation; inspected normal, compact
  keyboard and compact RTL captures. Scaffold passed 4/4 each on Python
  3.15.3 and 3.14.10; all 18 files in the pinned snapshot verified.
- **Image Converter implementation:** `examples/image-converter/` was generated
  with `native-app-kit new image-converter --display-name "Image Converter"
  --app-id dev.nativeappkit.ImageConverter --qml-uri ImageConverter.App
  --parent examples`. The pinned `0.1.0-git.7530b84` vendor files and notices
  are unchanged. `Converter` owns deployed-plugin readable/writable formats,
  option validation, bounded resize (aspect fit, no upscaling), 32 MiB/32 MP
  input limits, sequential cancellable batches with per-item progress/results,
  and atomic non-overwriting sibling-temp outputs. It refuses existing
  destinations, symlinks and input/output aliases, so originals are preserved.
  `Backend` runs the same core via Qt Concurrent with live per-item status,
  progress, Cancel and Retry only for non-done items. The QML view provides an
  accessible Open action, drag and drop to the same URL entry point, preview,
  options, output-folder dialog, input list, progress bar and compact
  Files/Preview switching. `image-converter formats [--json]` and
  `image-converter convert ... [--json]` run under `QCoreApplication` without a
  display. See
  [ADR 0009](decisions/0009-image-converter-batch-conversion.md).
- **Image Converter verification:** On Linux x86-64/Qt 6.12.1, Debug and
  Release CTest passed 2/2 (12 state and 8 window passes, zero skips), lint
  and the no-Omarchy/no-tests build passed without Qt Test linkage. The staged
  kit check passed metadata, notices and 520×360 capture. Inspected preview,
  progress/cancel/retry, partial-failure, dark, compact 320×420 and stage
  captures. Display-free `formats --json` reported deployed-plugin formats and
  `convert --json` created a resized WebP while the PNG original stayed
  byte-identical. A staged native Hyprland launch mapped and previewed a
  fixture and closed cleanly. An isolated standalone Arch checkout passed
  checksum, build, `makepkg check()` CTest 2/2, extraction and extracted
  capture (282,794-byte package). Commands, warnings and artifacts are in
  [Milestone 8 verification](DEVELOPMENT.md#milestone-8-verification).
- **Limits:** Native Wayland dialog selection and drag and drop from a
  compositor, XCB, macOS, Windows, mobile, translation catalogs and hosted CI
  were not verified. Image output names use the source base name plus the new
  extension; existing destinations are refused rather than overwritten. The
  output format list reflects the host's deployed Qt image plugins. No system
  packages or user configuration were changed. Milestone 9 is unstarted.

## Paste into a fresh session

```text
Continue App Kit in /home/vindao/Work/native-app-kit on main at the handoff
following Milestone 8 completion checkpoint 528b7b5.
Read AGENTS.md, README.md, docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md,
docs/ARCHITECTURE.md, docs/DESIGN_SYSTEM.md, docs/DEVELOPMENT.md,
docs/PLATFORM_SUPPORT.md, docs/MOBILE_COMPATIBILITY.md,
docs/UPSTREAM_SOURCES.md and relevant ADRs (especially 0002, 0004, 0005,
0008 and 0009). Check Git status and history and run the documented Counter
baseline and scaffold tests before editing.

Start Milestone 9 — Desktop stabilization and development release only.
Milestone 8 Image Converter passed Linux x86-64 Debug/Release tests, QML lint,
stage/Arch package verification, display-free formats/convert --json and a
native Hyprland smoke. Its pinned kit and packaging are unchanged. Ask before
pushing or running hosted CI. The standalone Go CLI is planned for Milestone 15.

Follow the Milestone 9 acceptance criteria: review generated and reference
apps for accessibility, clean entry points, performance, data/settings
compatibility and duplication/API complexity; verify a fresh independent
project from the release payload; retest claimed platforms and artifact
types; audit attribution, bundled SDK/plugins, redistribution terms and
artifact provenance; record known limitations, compatibility boundaries and
release notes/versioned sources. Publish or sign only with user authorization
and verified credentials/processes.

Keep logs, fixtures, staging and packages under ignored out/ or isolated
scratch. Preserve technical IDs, licensing and optional read-only Omarchy
integration. Do not change system packages or user configuration, sign or
publish. Record actual verification and limits, update status, roadmap and
decisions, and commit the checkpoint and a separate handoff.
```
