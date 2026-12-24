# Native App Kit

Native App Kit is an opinionated foundation for building compiled, local-first desktop applications with C++, Qt Quick and QML. The goal is to turn a short application brief into a maintainable repository with a working UI, tests, and native distribution paths.

The [Counter](examples/counter/) is the first consumer of the shared toolkit and design system. Click **Count**, or press **Tab** to focus the button and **Space** to increment. The tally resets on launch. Counter follows the system appearance or a supported Omarchy palette in Auto mode; see [configuration](docs/DESIGN_SYSTEM.md#counter-preferences) for overrides.

## Try Counter

With CMake 3.25+, a C++20 compiler and Qt 6.8+ (Quick, Quick Controls, SVG image support and Qt Test):

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
./out/build/dev/examples/counter/counter
```

Use `dev-make` in the commands and launch path if Ninja is unavailable. Qt LinguistTools enables the German and Arabic catalogs. The app has been built and smoke-tested on Omarchy Linux x86-64 with Qt 6.12.1. See [Development](docs/DEVELOPMENT.md) for staging, captures and verification limits.

## Project documentation

- [Architecture](docs/ARCHITECTURE.md) and [decisions](docs/decisions/)
- [Development and verification](docs/DEVELOPMENT.md)
- [Platform support and packaging](docs/PLATFORM_SUPPORT.md)
- [Design system](docs/DESIGN_SYSTEM.md)
- [Roadmap](docs/ROADMAP.md), [status](docs/STATUS.md) and [session handoff](docs/HANDOFF.md)
- [Upstream research and attribution](docs/UPSTREAM_SOURCES.md)

Native App Kit is MIT-licensed. Qt and other dependencies have their own licensing terms.
