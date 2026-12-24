# Native App Kit

Native App Kit is an opinionated foundation for building compiled, local-first desktop applications with C++, Qt Quick and QML. The goal is to turn a short application brief into a maintainable repository with a working UI, tests, and native distribution paths.

Milestone 2 delivers the [Counter](examples/counter/) reference app. Click **Count**, or press **Tab** to focus the button and **Space** to increment. The app keeps the tally in memory. The shared toolkit, generator (`native-app-kit new`), `make-native-app` skill and other reference apps are planned.

## Try Counter

With CMake 3.25+, a C++20 compiler and Qt 6.8+ (Quick, Quick Controls, SVG image support and Qt Test):

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
./out/build/dev/examples/counter/counter
```

Use `dev-make` in the commands and launch path if Ninja is unavailable. The app has been built and smoke-tested on Omarchy Linux x86-64 with Qt 6.12.1. See [Development](docs/DEVELOPMENT.md) for staging, captures and verification limits.

## Project documentation

- [Architecture](docs/ARCHITECTURE.md) and [decisions](docs/decisions/)
- [Development and verification](docs/DEVELOPMENT.md)
- [Platform support and packaging](docs/PLATFORM_SUPPORT.md)
- [Design system](docs/DESIGN_SYSTEM.md)
- [Roadmap](docs/ROADMAP.md), [status](docs/STATUS.md) and [session handoff](docs/HANDOFF.md)
- [Upstream research and attribution](docs/UPSTREAM_SOURCES.md)

Native App Kit is MIT-licensed. Qt and other dependencies have their own licensing terms.
