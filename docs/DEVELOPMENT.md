# Development and verification

There are no project build targets at the architecture checkpoint. The commands in the first section are the intended Milestone 2 interface; create and verify them in that milestone.

## Native App Kit workflow from Milestone 2

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
cmake --build --preset dev --target all_qmllint
cmake --install out/build/dev --prefix out/stage/counter
```

Use `dev-make` and `out/build/dev-make` locally if Ninja is missing. Keep `CMakeUserPresets.json` available for per-machine options. On macOS/Windows use the matching Qt SDK paths (e.g. `CMAKE_PREFIX_PATH` in a user preset) and a native compiler environment. Multi-config builds must name the configuration for build/test/install. Install into `out/` by default; only install into a real user prefix at the user's request.

Register tests with CTest and keep `BUILD_TESTING=OFF` viable without Qt Test as a runtime dependency. Separate core and GUI tests when their application initialization differs. Use temporary paths and explicit `QSettings` test storage, rather than relying solely on `HOME` redirection (especially for Windows registry/macOS native preferences). Keep true headless CLI tests separate from UI tests using Qt offscreen. UI tests load the actual module, collect QML warnings, use `QSignalSpy` for notification assertions and `QTest` for key/click events. Prefer readiness conditions (`QTRY_*`) over fixed sleeps, with bounded timeouts. Review visual output separately. Record the command, environment, counts, warnings, failures and screenshots inspected in status/handoff.

## Milestone 1 research baseline

Observed toolchain: Omarchy 4.6.1 (package `4.6.1-1`), Linux x86-64, GCC 16.2.1, Clang 23.1.5, CMake 4.5.1, GNU Make 4.4.1, Qt 6.12.1 (`qt6-base`, `qt6-declarative`, `qt6-svg`, `qt6-wayland`), Python 3.15.3 on PATH and `/usr/bin/python3` 3.14.10. Qt Test, D-Bus CMake metadata, offscreen/Wayland/XCB plugins and `qmllint` available. Ninja and `qt6-tools` (Linguist tooling, including `lrelease`) absent. No package installation is needed for the planned Milestone 2 Make build; add tooling only with approval if later needed.

Research was done with throwaway directories under `/tmp/opencode/native-app-kit.eAai8k/`. To reproduce the isolated upstream probe, use a fresh temp directory and the inspected local skill (match its content against the commit in [Upstream sources](UPSTREAM_SOURCES.md)):

```sh
probe=$(mktemp -d /tmp/opencode/native-app-kit-probe.XXXXXX)
mkdir "$probe/starter" "$probe/home" "$probe/runtime"
chmod 700 "$probe/runtime"
cd "$probe/starter"
export HOME="$probe/home" XDG_CONFIG_HOME="$probe/home/config"
export XDG_STATE_HOME="$probe/home/state" XDG_DATA_HOME="$probe/home/data"
export XDG_RUNTIME_DIR="$probe/runtime" QT_QUICK_BACKEND=software LANG=C.UTF-8
unset DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE QT_QPA_PLATFORMTHEME
/usr/share/omarchy/default/agents/skills/omarchy-make-app/scaffold research-counter 'Research Counter' --no-build
bin/build
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure --no-tests=error
QT_QPA_PLATFORM=offscreen ctest --test-dir build -V --no-tests=error
/usr/lib/qt6/bin/qmllint --unqualified disable src/*.qml
QT_QPA_PLATFORM=offscreen OMARCHY_LOOK_SCREENSHOT="$probe/starter.png" \
  OMARCHY_LOOK_KEYS=Space timeout 15s ./build/research-counter
file "$probe/starter.png"
cmake --install build --prefix "$probe/staged"
```

Results: upstream scaffold generated 20 files, built successfully using Make, and CTest passed twice (1/1; verbose run reported 14 Qt Test passes including setup and cleanup, zero failures or skips). Verbose output included a `qtengine.configwatcher` missing-config warning from the isolated home. Upstream `qmllint` returned success with its documented `QQmlApplication.layoutDirection` warning. Capture produced a 960×680 PNG, inspected directly: the label showed `1 press` and the Count control had black text with no discernible filled background in the offscreen software run. Install staged the binary, desktop entry, SVG icon and license under the temporary prefix. This probe exercised no real external portal or native desktop window and no other OS. The temporary snapshots, logs and image are not repository inputs.
