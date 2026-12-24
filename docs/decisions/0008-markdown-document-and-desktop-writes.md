# ADR 0008: Markdown document and desktop writes

**Status:** Implemented in Milestone 7. See
[verification](../DEVELOPMENT.md#milestone-7-verification) for observed platforms.

**Decision:** Generate Markdown as an independent project with the pinned
kit and its packaging. Keep document bytes, filesystem policy and the
desktop view at separate boundaries.

- `Document` validates UTF-8 (maximum 512 KiB), retains the exact saved
  bytes, and compares normalized editor text against the saved text to detect
  unsaved changes. Unchanged saves preserve mixed endings; edits retain an
  existing BOM and use the first original line-ending style. The editor reads
  `QTextDocument::toRawText()` to preserve NBSP and U+2028; the file boundary
  rejects NUL and literal U+2029, which would collide with paragraph breaks.
  Qt handles the undo stack. Successful saves update the snapshot without
  clearing it; document replacement resets it.
- The desktop file policy does bounded reads and background open/save. An
  existing document is replaced via `QSaveFile` with direct-write fallback
  disabled, after checking the original bytes before writing and again before
  committing. Missing, unreadable, externally changed and symlink destinations
  are rejected for replacement; the draft remains available. This is optimistic
  checking: a concurrent writer can still race the final replacement. A new
  destination uses a sibling `QTemporaryFile` and its atomic non-overwriting
  rename; no direct-write path. New files inherit temporary-file permissions.
- `QtQuick.Dialogs.FileDialog` is the production picker. `Picker` accepts
  `QUrl` at that boundary, passes local paths to the desktop policy and has a
  fake mode for the real-window tests. A rejected or failed open does not
  replace the document, even after the user chose Discard. Escape and Cancel
  never discard. If someone edits during a save preceding a dismissal,
  the unsaved prompt is shown again.
- Preview uses Qt's Markdown parser with HTML interpretation disabled.
  An isolated `QTextDocument` denies resource loads and strips image
  formats before rich text reaches Qt Quick. Links are inert. The source and
  preview share a split layout at wide sizes and switch panes at compact
  sizes; source focus and undo history survive switching. Preview work is
  debounced and capped at the editor's size limit.
- `markdown check` uses `QCoreApplication` and the same byte validation as
  Open. It is a read-only compatibility check with versioned JSON, and does
  not initialize QPA or validate Markdown syntax.

No source or assets were imported from the reference apps. No provider URLs,
live disk watching, autosave, sync or mobile storage adapter are added here.
