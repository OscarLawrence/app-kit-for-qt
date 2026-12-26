# Changelog

This project follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
Versioning rules are in [Releasing](docs/RELEASING.md#versioning).

## 0.1.0 (unreleased)

First public version. See the [release notes](docs/RELEASE_NOTES.md) for what is
supported.

### Added

- `app-kit-for-qt`, a single Go executable with `new`, `install-skill`,
  `doctor`, `verify-snapshot` and `version` (also `--version`).
- Desktop project generation for Linux, macOS and Windows with packaging,
  licensing checks and CI, and optional Android and iOS targets.
- A pinned, vendored toolkit and the `make-qt-app` agent skill.
- Focus, Markdown and Image Converter reference applications.

### Changed

- Reinstalling the skill over an existing copy now says how to upgrade.

### Fixed

- A Windows checkout no longer changes line endings in sources the CLI embeds.
- Image Converter clipped format names in compact windows.
- An intermittent Image Converter window test failure caused by a Qt animation
  timer warning.
