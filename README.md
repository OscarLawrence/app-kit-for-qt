# App Kit

App Kit is an opinionated, AI-first toolkit for building high-quality compiled native applications. It helps developers and coding agents turn an application brief into a maintainable, testable project with native platform packaging.

The intended targets are **Linux, macOS, Windows, Android and iOS**. The existing Native App Kit implementation is the desktop foundation. The plan is to share application logic, design tokens and reusable Qt Quick components across desktop and mobile, with platform-specific layout, services and packaging where needed. The stack is modern C++, Qt 6, Qt Quick and QML, CMake, Qt Test and CTest, with versioned reusable toolkit dependencies. Omarchy is a first-class, optional, read-only integration.

Local-first is the default. Apps can use online APIs, cloud services, authentication, synchronization and collaboration when their workflows need them. Browser targets, React and other web frontend frameworks, WebAssembly deployment, QML-to-HTML or QML-to-React transpilers, custom universal UI languages, game engines and game development toolkits, and marketing websites and landing-page generation are outside App Kit's scope.

The current generator targets desktop. Linux x86-64 packaging has passed locally and in hosted CI. macOS arm64 passed hosted build, tests, lint, bundle startup and mounted-DMG launch/detach with Qt 6.12.1. Windows x86-64 passed hosted build, tests, lint, stage and ZIP startup, and per-user install/launch/uninstall with Qt 6.12.1. Android is in progress. iOS simulator build, install, QML/SVG, private settings, resume/restart and an unsigned arm64 device build passed in hosted macOS run 51642485106; device launch, signing and archive are unverified. See [platform support](docs/PLATFORM_SUPPORT.md) and the [App Kit scope and naming decision](docs/decisions/0005-app-kit-scope-and-naming.md).

The [0.1.0-dev.1 source candidate](docs/RELEASE_NOTES.md) was retested locally
on Linux x86-64. The macOS and Windows results above apply to an earlier
generated packaging probe.

The [Counter](examples/counter/) is the first consumer of the shared toolkit and design system. Click **Count**, or press **Tab** to focus the button and **Space** to increment. The tally resets on launch. Counter follows the system appearance or a supported Omarchy palette in Auto mode; see [configuration](docs/DESIGN_SYSTEM.md#counter-preferences) for overrides.

The [Focus](examples/focus/) reference application is a generated standalone project with focus/break durations, visible start/pause/reset controls and shortcuts, checked persistence, an injected suspend-inclusive clock and notification seam, and in-app completion when system notifications are unavailable. It keeps the pinned `0.1.0-git.7530b84` kit snapshot and kit packaging. Linux x86-64 build, tests, staging, Arch packaging and native Wayland smoke passed; macOS, Windows and mobile Focus verification has not run. See [Milestone 6 verification](docs/DEVELOPMENT.md#milestone-6-verification).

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

From this checkout, using Python 3.10+ and an existing destination parent:

```sh
python3 tools/scaffold/native-app-kit new sample-tool --display-name "Sample Tool" \
  --app-id org.example.SampleTool --qml-uri Example.SampleTool --parent "$HOME/Work"
```

The generator publishes a complete project and refuses to replace an existing
directory, file or symlink. The app builds from its own sources and pinned
toolkit snapshot with a local Qt SDK. Its README covers building, testing,
capturing and packaging for Linux (Arch), macOS (DMG) and Windows (ZIP and
per-user installer). The included CI workflow is configured to exercise these
paths on native runners. Choose a reverse-DNS ID you control before release.

To install the self-contained [make-native-app](skills/make-native-app/SKILL.md)
agent skill, choose an existing skills directory:

```sh
python3 tools/scaffold/native-app-kit install-skill --skills-dir /path/to/skills
```

The installer adds `make-native-app/` with the generator, templates and snapshot.
See [Development](docs/DEVELOPMENT.md#generator-and-snapshot-workflow) for input
rules, snapshot refresh and isolated verification.

The [planned standalone Go CLI](docs/decisions/0006-standalone-go-cli.md) will
let developers and agents create projects and install the skill without Python
or a source checkout. The Python workflow above is the current one.

## Project documentation

- [Architecture](docs/ARCHITECTURE.md) and [decisions](docs/decisions/)
- [Development and verification](docs/DEVELOPMENT.md)
- [Platform support and packaging](docs/PLATFORM_SUPPORT.md)
- [Design system](docs/DESIGN_SYSTEM.md)
- [Mobile compatibility assessment](docs/MOBILE_COMPATIBILITY.md)
- [Roadmap](docs/ROADMAP.md), [status](docs/STATUS.md) and [session handoff](docs/HANDOFF.md)
- [Upstream research and attribution](docs/UPSTREAM_SOURCES.md) and [Qt licensing audit](docs/QT_LICENSING_AUDIT.md)

App Kit's own code is MIT-licensed. Qt and other dependencies have their own licensing terms.
