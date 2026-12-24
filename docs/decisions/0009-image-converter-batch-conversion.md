# ADR 0009: Image Converter batch conversion

**Status:** Implemented in Milestone 8. See
[verification](../DEVELOPMENT.md#milestone-8-verification) for observed
platforms.

**Decision:** Generate Image Converter as an independent project with the
pinned kit and its packaging. Keep conversion policy in a core library that is
independent of CLI arguments, drag and drop, QML and external executables.

- `Converter` reports readable and writable formats from
  `QImageReader`/`QImageWriter`, so the list reflects the deployed Qt image
  plugins. Options are an output format, optional quality 0–100 (or writer
  default), optional maximum width/height and an output directory. Validation
  rejects unknown formats, out-of-range quality, negative bounds and missing
  or non-directory output folders. Resizing preserves aspect ratio, fits the
  bounds and never upscales. EXIF orientation is applied through the reader.
- Inputs are bounded to 32 MiB and 32 megapixels. A batch runs sequentially in
  one worker thread, so memory and concurrency stay bounded to one image. The
  progress callback reports each item start and finish with the item result;
  a shared atomic flag cancels cooperatively between items and before
  writing. Cancelled, unstarted items are reported as skipped, so partial
  results are consistent and a retry converts only items that are not done.
- Each output is written to a sibling `QTemporaryFile` with `QImageWriter`,
  then committed with Qt's atomic non-overwriting rename. Existing files,
  directories and symbolic links at the destination are refused before heavy
  work and again by the commit. The destination is compared with the input by
  canonical and clean absolute path, so same-format aliases and symlink
  aliases are refused. Originals are never opened for writing. This is
  stronger than an existence check alone for destinations; alias checks
  remain optimistic between check and rename.
- `image-converter formats` and `image-converter convert` classify before
  constructing `QGuiApplication` and use `QCoreApplication`. Both support
  versioned JSON (`schemaVersion` 1) on stdout; diagnostics stay on stderr.
  `convert --json` lists every input with `ok`, output dimensions and bytes,
  or an error/skipped marker, plus total/succeeded/failed/skipped/cancelled
  counts. Exit code 0 means every input succeeded, 1 means an operation
  failure or partial result, and 2 means a usage or option error. Byte counts
  are JSON strings to avoid precision loss for large files.
- `Backend` runs the same core through `QtConcurrent` with a
  `QFutureWatcher`, updates per-item status as each callback arrives, exposes
  progress, summary, error and preview properties, and cancels through the
  same atomic flag. Changing options resets item results. Retry converts only
  items not marked done. The preview reads the first local input header via
  `QImageReader` and loads the image through QML only when the probe succeeds,
  so corrupt inputs do not emit decoder warnings. Local URL checks stay at the
  Qt dialog and drop boundary. Drag and drop only forwards URLs to the same
  backend entry point as the accessible Open action; FolderDialog selects the
  output folder.
- The view keeps Open, Convert/Retry, Cancel, progress, options and the input
  list reachable at compact widths, switches between Files and Preview below
  480 logical pixels, and never depends on drag and drop or a hardware
  keyboard. No source or assets were imported from external tools. Omarchy
  integration remains optional and read-only; no network, external commands
  or mobile storage adapter are added here.
