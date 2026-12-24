# Application development

- Read README.md and check Git status before changes. Run the configure, build,
  tests and QML lint commands there; inspect a capture for user-facing changes.
- Keep state, persistence and work in C++ and layout/interaction in QML. Use
  typed properties and meaningful notifications; call Qt public APIs first.
- Keep the app local-first. Use temporary test data, check writes and preserve
  existing files on failures. Keep theme integration optional and read-only.
- Use translated user-visible strings, keyboard navigation, visible focus and
  accessible names. Keep stable application IDs independent of display text.
- Change app-owned files directly; refresh the vendored toolkit separately
  with a pinned snapshot and its notices. Never regenerate over this project.
- Record every new dependency or asset in THIRD_PARTY.md and
  `licensing/licensing.json`. Do not change the license without the owner.
- Keep captures and staging under `out/`. Ask before a real install, package
  installation, desktop settings change, push or release.
