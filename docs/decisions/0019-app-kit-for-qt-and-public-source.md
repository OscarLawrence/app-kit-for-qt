# ADR 0019: App Kit for Qt, public source

- **Status:** Accepted (2026-12-25). Replaces the name in
  [ADR 0017](0017-qt-app-kit-name-and-licensing-defaults.md).

The project is **App Kit for Qt**, repository `app-kit-for-qt`, generator
`tools/scaffold/app-kit-for-qt`. Qt's
[trademark rules](https://www.qt.io/trademark/) allow "Tool for Qt" and do not
allow the mark combined with another name without written permission. This is
the project's reading, not legal advice. The `make-qt-app` skill keeps its
descriptive name, and the identifiers ADR 0017 lists stay unchanged.
`tools/scaffold/native-app-kit` forwards to the new generator. Older records
keep the old names.

With the owner's approval the repository was made public on 2026-12-25 and the
CI artifacts built until then were deleted. No app build is approved for public
distribution. Tracked files use repository-relative paths; earlier commits
still contain a few local paths, because history was not rewritten.
