# App Kit for Qt

An independent project, not affiliated with or endorsed by The Qt Company. Qt
is a trademark of The Qt Company Ltd.

App Kit for Qt is an opinionated development kit for building high-quality Qt applications with people and coding agents. It turns an application brief into a maintainable, testable, local-first project with native packaging, built on C++20, Qt 6, Qt Quick and QML, CMake and CTest, with a pinned reusable toolkit. Omarchy is an optional, read-only integration.

The intended targets are **Linux, macOS, Windows, Android and iOS**. Intended does not mean verified, and verified does not mean ready to distribute: see [platform support](docs/PLATFORM_SUPPORT.md) and [licensing](docs/LICENSING.md). The generator targets desktop by default and can add Android and iOS; a generated iOS starter has only been built and launched on the Simulator. Web applications and game development are out of scope.

The source is public; no release or app build has been published yet. The [0.1.0 release notes](docs/RELEASE_NOTES.md) are a draft that lists what is supported and the known limitations.

## Getting started

You need Go (see `go.mod`), CMake 3.25+, a C++20 compiler and Qt 6.12.1.

```sh
git clone https://github.com/OscarLawrence/app-kit-for-qt.git
cd app-kit-for-qt
tools/scaffold/app-kit-for-qt doctor
mkdir -p out/try
tools/scaffold/app-kit-for-qt new sample-tool --display-name "Sample Tool" --parent out/try
cd out/try/sample-tool
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
```

Use `dev-make` without Ninja. The generated README covers running and packaging.

The [Counter](examples/counter/) is the first consumer of the shared toolkit and design system. Click **Count**, or press **Tab** to focus the button and **Space** to increment. The tally resets on launch. Counter follows the system appearance or a supported Omarchy palette in Auto mode; see [configuration](docs/DESIGN_SYSTEM.md#counter-preferences) for overrides.

The [Focus](examples/focus/) reference application is a generated standalone project with focus/break durations, visible start/pause/reset controls and shortcuts, checked persistence, an injected suspend-inclusive clock and notification seam, and in-app completion when system notifications are unavailable. It keeps the pinned `0.1.0-git.7530b84` kit snapshot and kit packaging. Linux x86-64 build, tests, staging, Arch packaging and native Wayland smoke passed. Later mobile and hosted desktop results for the three reference apps are in [Milestone 14 verification](docs/DEVELOPMENT.md#milestone-14-verification). See [Milestone 6 verification](docs/DEVELOPMENT.md#milestone-6-verification).

The [Markdown](examples/markdown/) reference application edits local UTF-8
files with undo/redo, find, safe saving, and a live, asset-free preview. It
switches from a split view to individual editor and preview panes in compact
windows. `markdown check --json PATH` validates input without a display.
Linux x86-64 build, tests, staged launch, Arch package and Qt fallback
Open/Save As dialogs on Wayland passed. See
[Milestone 7 verification](docs/DEVELOPMENT.md#milestone-7-verification).

The [Image Converter](examples/image-converter/) reference application previews
local images, resizes and converts them with deployed Qt image plugins, and
runs bounded background batches with progress, cancellation and retry. Outputs
use atomic non-overwriting writes and originals are preserved. Display-free
`formats --json` and `convert --json` reuse the same core. Linux x86-64 build,
tests, staging, Arch package, CLI and native Wayland smoke passed. See
[Milestone 8 verification](docs/DEVELOPMENT.md#milestone-8-verification).

## Try Counter

With CMake 3.25+, a C++20 compiler and Qt 6.12.1 (Quick, Quick Controls, SVG image support and Qt Test):

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
./out/build/dev/examples/counter/counter
```

Use `dev-make` in the commands and launch path if Ninja is unavailable. Qt LinguistTools enables the German and Arabic catalogs. The app has been built and smoke-tested on Omarchy Linux x86-64 with Qt 6.12.1. See [Development](docs/DEVELOPMENT.md) for staging, captures and verification limits.

## Start a standalone app

The `app-kit-for-qt` CLI is a single Go executable that carries the templates and
pinned toolkit, so a built copy needs no checkout, language runtime or network.
No binaries are published yet. Build them for Linux x86-64, macOS arm64 and
Windows x86-64 with `tools/build-cli.sh` (needs Go; see `go.mod`), or run the CLI
from this checkout, with an existing destination parent:

```sh
tools/scaffold/app-kit-for-qt doctor
tools/scaffold/app-kit-for-qt new sample-tool --display-name "Sample Tool" \
  --app-id org.example.SampleTool --qml-uri Example.SampleTool --parent "$HOME/Work"
```

On Windows use `go run ./cmd/app-kit-for-qt` in place of the script. `doctor`
reports missing tools and SDKs; add `--platforms desktop,android,ios` to include
mobile targets.

Add `--platforms desktop,android,ios` for mobile targets that share the same
backend and QML. Android was built and run on an emulator; iOS only built and launched on the
Simulator.

The generator publishes a complete project and refuses to replace an existing
directory, file or symlink. The app builds from its own sources and pinned
toolkit snapshot with a local Qt SDK. Its README covers building, testing,
capturing and packaging for Linux (Arch), macOS (DMG) and Windows (ZIP and
per-user installer). The included CI workflow is configured to exercise these
paths on native runners. Choose a reverse-DNS ID you control before release.

To install the self-contained [make-qt-app](skills/make-qt-app/SKILL.md)
agent skill, choose an existing skills directory:

```sh
tools/scaffold/app-kit-for-qt install-skill --skills-dir /path/to/skills
```

The installer adds `make-qt-app/` with the instructions and a copy of the
executable. It never overwrites: to upgrade, remove that directory and install
again. See [Development](docs/DEVELOPMENT.md#generator-and-snapshot-workflow)
for input rules, snapshot refresh and isolated verification. The
cross-compiled macOS and Windows executables have not been run; see
[Milestone 16 verification](docs/DEVELOPMENT.md#milestone-16-verification).

## Project documentation

- [Changelog](CHANGELOG.md), [contributing](CONTRIBUTING.md), [security](SECURITY.md) and [releasing](docs/RELEASING.md)
- [Architecture](docs/ARCHITECTURE.md) and [decisions](docs/decisions/)
- [Development and verification](docs/DEVELOPMENT.md)
- [Platform support and packaging](docs/PLATFORM_SUPPORT.md)
- [Design system](docs/DESIGN_SYSTEM.md)
- [Mobile compatibility assessment](docs/MOBILE_COMPATIBILITY.md)
- [Roadmap](docs/ROADMAP.md), [status](docs/STATUS.md) and [session handoff](docs/HANDOFF.md)
- [Upstream research and attribution](docs/UPSTREAM_SOURCES.md), [licensing](docs/LICENSING.md) and [Qt licensing audit](docs/QT_LICENSING_AUDIT.md)

App Kit for Qt's own code is [MIT-licensed](LICENSE). Qt and other dependencies have their own terms. See [licensing](docs/LICENSING.md) before distributing an app.
