# App Kit 0.1.0-dev.1

Local desktop development source candidate. The archive contains the Python
generator, installable `make-native-app` skill, templates, toolkit, four
examples, tests, and source/packaging documentation. Build with your own
Qt SDK and native tools; the archive carries no Qt SDK, runtime or installers.

- Generate independent C++20/Qt Quick projects with a verified vendored kit
  and native packaging recipes. The skill can generate an app after the
  source archive has been removed.
- Try Counter, Focus, Markdown and Image Converter. Image Converter now lets
  keyboard users Tab to the input list and browse rows with Up/Down; numeric
  values remain readable in compact layouts and while a conversion is running.
- App and QML IDs, settings locations/formats, document rules, reference app
  package versions and the pinned kit source (`0.1.0-git.7530b84`) are retained.

## Compatibility

Use Qt **6.12.1** for this candidate, a C++20 compiler and CMake 3.25+.
Python 3.10+ is the generator's documented requirement; 3.14.10 and 3.15.3
were exercised. The existing Qt 6.8 CMake constraint is not a tested support
floor: 6.8.3 failed the macOS and Windows generated probe builds. Minimum
compiler and CMake versions have not been retested.

| Target | Evidence for this candidate |
|---|---|
| Linux x86-64 / Arch-family, system Qt 6.12.1 | Counter stage; fresh generated probe and all three standalone references through build, tests, QML lint, stage and Arch package extraction/startup. Probe also launched by desktop ID on isolated Wayland. Fresh candidate probe also passed hosted run `51631512068`. |
| macOS arm64 | Fresh generated-probe hosted run [51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068) at `21c9a6f` (only `docs/HANDOFF.md` differs from source checkpoint `5314d0b`) passed build, CTest 2/2, QML lint, bundle plist/dependency checks, Cocoa capture with the SDK path hidden, unsigned DMG creation, read-only mount, launch from the mount and detach. |
| Windows x86-64 | Fresh generated-probe hosted run [51631512068](https://github.com/OscarLawrence/app-kit/actions/runs/51631512068) at `21c9a6f` passed build, CTest 2/2, QML lint, stage capture with app-local DLL checks, ZIP extraction/capture, NSIS installer build, per-user install with shortcut/registration checks, installed-payload capture and silent uninstall. |

The source archive command below records `5314d0b` for this candidate; the
hosted run at `21c9a6f` differs only in `docs/HANDOFF.md`. The immutability
rule in [ADR 0010](decisions/0010-desktop-development-candidate.md) keeps the
existing archive unchanged. No candidate claim is made for other
architectures, mobile, XCB, clean-machine upgrade, or screen-reader
interoperability. Focus, Markdown and Image Converter were not run on macOS
or Windows. The references' platform-specific limits are in
[Platform support](PLATFORM_SUPPORT.md) and
[verification](DEVELOPMENT.md#milestone-9-verification).

## Produce the local source archive

Use the full reviewed source commit identified in the [handoff](HANDOFF.md)
for this candidate. This records the release separately from the unchanged
vendor snapshot and app package versions.

```sh
version=0.1.0-dev.1
mkdir -p out/release
git archive --format=tar --prefix="app-kit-$version/" "$source_commit" |
  gzip -n >"out/release/app-kit-$version.tar.gz"
git get-tar-commit-id < <(gzip -dc "out/release/app-kit-$version.tar.gz")
(cd out/release && sha256sum "app-kit-$version.tar.gz" >"app-kit-$version.tar.gz.sha256")
```

In the extracted archive, use the [standalone-app quickstart](../README.md#start-a-standalone-app).
See the [redistribution review](UPSTREAM_SOURCES.md#development-artifact-audit)
before distributing any app binaries. No development packages are cleared for
public redistribution by this audit.
