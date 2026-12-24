# Development and verification

## Native App Kit workflow

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure --no-tests=error
cmake --build --preset dev --target all_qmllint
cmake --install out/build/dev --prefix out/stage/counter
```

Use `dev-make` and `out/build/dev-make` if Ninja is missing. The build requires Qt Quick and Quick Controls, Qt Test when `BUILD_TESTING=ON`, and the Qt SVG image format plugin at runtime for the embedded mark. The staged executable (`out/stage/counter/bin/counter` on Linux) uses the system Qt runtime. Keep `CMakeUserPresets.json` available for per-machine options. On macOS/Windows use the matching Qt SDK paths (e.g. `CMAKE_PREFIX_PATH` in a user preset) and a native compiler environment. Multi-config builds must name the configuration for build/test/install. Install into `out/` by default; only install into a real user prefix at the user's request.

Register tests with CTest and keep `BUILD_TESTING=OFF` viable without Qt Test as a runtime dependency. Separate core and GUI tests when their application initialization differs. Use temporary paths and explicit `QSettings` test storage, rather than relying solely on `HOME` redirection (especially for Windows registry/macOS native preferences). Keep true headless CLI tests separate from UI tests using Qt offscreen. UI tests load the actual module, collect QML warnings, use `QSignalSpy` for notification assertions and `QTest` for key/click events. Prefer readiness conditions (`QTRY_*`) over fixed sleeps, with bounded timeouts. Review visual output separately. Record the command, environment, counts, warnings, failures and screenshots inspected in status/handoff.

## Generator and snapshot workflow

- `native-app-kit new <slug> --display-name ... [--parent PATH] [--app-id ID] [--qml-uri URI]` writes under an existing parent (default: current directory). Use lowercase ASCII letters/digits and single hyphens for the slug, starting with a letter. App IDs use at least three dot-separated identifiers and QML URIs at least two; use ASCII letters, digits and underscores and start each segment with a letter. Both default to a namespace plus the slug with hyphens replaced by underscores (`dev.nativeappkit` and `App`, respectively). Set explicit IDs and URIs when the defaults are unsuitable. Windows device names and Qt/kit module namespaces are rejected. The display name is single-line Unicode with no control characters or surrounding whitespace.
- Generation and skill installation stage in a private sibling directory, then publish with an exclusive directory rename (Linux `renameat2`/`RENAME_NOREPLACE`, macOS `renamex_np`/`RENAME_EXCL`, Windows rename). They fail safely if that operation is unavailable on the filesystem/platform. Use `install-skill --skills-dir PATH` against an existing skills directory. The resulting skill can run without this checkout.
- Refresh the archive from a clean Git checkout with `python3 tools/scaffold/pack_snapshot.py --ref <full-commit-or-release-tag> --version <version>`. Optionally pass `--source <clean-checkout>` to read a separate checkout while writing the payload here. Pin the version and confirm the resolved commit, review changes to `kit/` and `LICENSE` at the source revision, and run `python3 tools/scaffold/native-app-kit verify-snapshot` before committing `tools/scaffold/snapshot/{kit.zip,manifest.json}`. Commit the archive and its manifest together. An interrupted refresh with mismatched files fails verification; rerun the packer. Test the payload from a new generated project before replacing an app's entire vendored directory in a reviewed change.

## Milestone 4 verification

Host: Omarchy 4.6.1 x86-64, GCC 16.2.1, Qt 6.12.1, CMake 4.5.1 and GNU Make 4.4.1.
Before editing, clean `main` at `01ac288` passed the
[Milestone 3 baseline commands](#build-and-tests) with `COUNTER_CAPTURE_DIR`
set to `out/captures/m4-baseline` and staging at `out/stage/counter-m4-baseline`:
fresh `dev-make`, clean build, 3/3 tests, QML lint, staged install and
`desktop-file-validate`. Both normal/compact Counter captures were inspected.
The inherited optional Vulkan/Linguist diagnostics and two offscreen RTL
size-hint warnings remain; see `out/logs/m4-baseline.log`.

The checked-in snapshot is `0.1.0-git.7530b84` (18 files from commit
`7530b84e17bbe485ea1433b0b8fa0e1554253279`). Packing with
`--source <clean-checkout> --ref 7530b84 --version 0.1.0-git.7530b84` twice
produced identical ZIP and manifest SHA-256s; packing from the dirty working
tree failed as intended. `python3 tests/scaffold_tests.py -v` and
`/usr/bin/python3 tests/scaffold_tests.py -v` each passed 4/4 (Python 3.15.3 and
3.14.10): invalid input, Unicode/escaping, manifest contents, existing and
racing destinations, broken symlinks, installed skill and cleanup after a
failed render or corrupted payload.

### Independent projects

Generated `lumen-board` with default ID and URI under `first/Projects Ω/`.
Installed the skill into a temporary `skills/` directory and generated `atelier`
using its bundled CLI inside a network/filesystem namespace with the source
checkout absent. `atelier` used `--app-id org.example.Atelier --qml-uri
Example.Atelier`, the display name `Atelier "Été" < & \ 雪`, and a parent
directory `second/More projects/`.

Each project ran the commands below inside its own Bubblewrap sandbox:
`--unshare-net --unshare-pid --unshare-ipc --new-session`, `--clearenv`,
read-only binds for `/usr` and `/etc/fonts`, the merged-`/usr` symlinks
`/bin`, `/lib` and `/lib64`, a private `/proc` and `/dev`, and only that project
bound writable. `PATH=/usr/bin`, `LANG=C.UTF-8` and `QT_FORCE_STDERR_LOGGING=1`
were set; `HOME`, `TMPDIR` and `XDG_RUNTIME_DIR` were under the project's
`out/`. The source and skill paths were absent; the network namespace ID
differed from the host and `/proc/net/route` had no routes.

```sh
# lumen-board: integration=ON, desktop=dev.nativeappkit.lumen_board, theme=dark, size=320x280
# atelier: integration=OFF, desktop=org.example.Atelier, theme=light, size=560x380
cmake --preset dev-make --fresh -DNAK_WITH_OMARCHY="$integration"
cmake --build --preset dev-make --parallel 3
ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage
desktop-file-validate "out/stage/share/applications/$desktop.desktop"
QT_QPA_PLATFORM=invalid "out/stage/bin/$slug" \
    --capture "out/$slug.png" --theme "$theme" --size "$size"
QT_QPA_PLATFORM=invalid "out/stage/bin/$slug" --version
```

Both projects passed 2/2 CTest entries (6 Qt Test passes each including setup
and cleanup; zero skips). The compiled module loaded without QML warnings and
the window test verified Tab focus, Space activation and updated status. The
builds, `all_qmllint` and desktop metadata validation passed without warnings
other than two missing optional `WrapVulkanHeaders` diagnostics per configure.
Staged executables returned `0.1.0` and captured successfully. Inspected
the 320×280 dark Lumen Board and 560×380 light Atelier images: the mark, name,
status and control were legible; Atelier rendered the quotes, `<`, `&`,
backslash and `雪` as plain text. Logs are `out/logs/m4-{lumen-board,atelier}.log`;
screenshots and staged files are in each project under
`out/m4/probe.YuX3zK/`. Snapshot entries were also compared byte-for-byte
with their source Git blobs.

In the Atelier sandbox, `cmake -S . -B out/build/no-tests -G "Unix Makefiles"
-DBUILD_TESTING=OFF -DNAK_WITH_OMARCHY=OFF` and
`cmake --build out/build/no-tests --parallel 3` also passed;
`ldd out/build/no-tests/atelier` showed no Qt Test dependency.

Verification covers Qt 6.12.1, Linux x86-64, GNU Make and extant host Qt
libraries. The Ninja preset and generated Debian/GitHub Actions workflow
were not run. Minimum SDKs, macOS and Windows builds and publication
primitives, native renderer/launcher behavior for the starter, and distributable
packages remain unverified. Neither dependency installation nor desktop
configuration changes were needed.

## Milestone 3 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, Hyprland 0.57.2, GCC 16.2.1, Qt 6.12.1, CMake 4.5.1 and GNU Make 4.4.1. Before editing, clean `main` at `ff22ddd` passed the Milestone 2 fresh `dev-make` configure, clean build, offscreen suite (2/2; 8 Qt Test passes, no warnings), `all_qmllint`, staged install and desktop entry validation. Inspected both baseline captures in `out/captures/baseline/`.

### Build and tests

```sh
mkdir -p out/tmp out/logs out/captures/m3
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 3
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/captures/m3" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage/counter-m3
desktop-file-validate out/stage/counter-m3/share/applications/dev.nativeappkit.Counter.desktop

cmake -S . -B out/build/m3-generic -G 'Unix Makefiles' -DNAK_WITH_OMARCHY=OFF -DBUILD_TESTING=ON
cmake --build out/build/m3-generic --parallel 2
ctest --test-dir out/build/m3-generic -V --output-on-failure --no-tests=error
cmake -S . -B out/build/m3-no-tests -G 'Unix Makefiles' -DBUILD_TESTING=OFF
cmake --build out/build/m3-no-tests --parallel 2
ldd out/build/m3-no-tests/examples/counter/counter
```

- Normal and compiled-out builds passed all 3 CTest entries (16 and 15 Qt Test passes including setup and cleanup, respectively; no failures or skips). Temporary-store tests checked validation, write failures and original bytes; palette tests checked live token changes, source precedence, contrast degradation and fallback. The Omarchy fixture exercised absent state, aliases, atomic writes, a directory-to-symlink swap, updates to the target, language removal and a disabled watcher. Window tests verified mouse, keyboard, focus and live theme/RTL reflow with a long Arabic fixture translation.
- Compiler output, `all_qmllint`, QML runtime and desktop metadata validation were clean. Qt offscreen QPA logged `This plugin does not support propagateSizeHints()` twice in the live RTL test when the translated minimum height changed; the test allows that exact platform warning and asserts that wrapping fits. CMake reported `Could NOT find WrapVulkanHeaders (missing: Vulkan_INCLUDE_DIR)` twice and `Qt LinguistTools unavailable: Counter builds with source strings`. The no-tests executable did not link Qt Test.
- Qt Linguist and Ninja were absent. Parsed both `.ts` files with Python's `xml.etree.ElementTree` and matched all five QML sources and `%1` placeholders in each. Real `.qm` compilation, embedding and catalog loading remain unverified here; when LinguistTools is available, `counter.window` also checks the embedded German (including `de-AT` fallback) and Arabic catalogs. Other platforms, minimum SDKs, XCB, native pointer input, portal functionality and launcher registration were not exercised.

### Explicit capture runner

Run the staged executable with `--capture` and an existing destination directory. It selects offscreen/software rendering before starting Qt, ignores installed user preferences, waits for an exposed window and a ready mark, and writes PNG atomically. Use `--size WIDTHxHEIGHT` (logical pixels), `--theme light|dark|custom`, `--text-scale` or `--language` for fixtures. Qt's `QT_SCALE_FACTOR` separately controls display scale. Expect exit 0 on success, 1 on rendering or output failure, and 2 for invalid options or dimensions below the window minimum.

```sh
unset DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE QML_IMPORT_PATH QML2_IMPORT_PATH
export QT_QPA_PLATFORM=invalid QT_FORCE_STDERR_LOGGING=1
c=out/stage/counter-m3/bin/counter
for theme in light dark custom; do
  "$c" --capture "out/captures/m3/$theme.png" --size 320x336 --theme "$theme"
done
QT_SCALE_FACTOR=1.5 "$c" --capture out/captures/m3/light-large-scaled.png \
  --size 760x560 --theme light --text-scale 1.5
"$c" --version
"$c" --help
"$c" --capture out/captures/m3/missing-parent/test.png   # exit 1, missing directory
"$c" --capture out/captures/m3/invalid-size.png --size 200x200  # exit 2, no PNG
```

Inspected the three 320×336 captures, the 1140×840 scaled light capture, the 520×416 mouse capture showing `1`, and the 320×336 keyboard capture showing `2` with an amber focus outline. The 320×514 RTL fixture showed the mark and title mirrored and three lines of readable Arabic hint text at 1.5× type scale. Headers, tally, button and hints were visible without clipping in these captures.

### Native Wayland smoke

Used the [native smoke procedure below](#native-wayland-smoke) with the staged `out/stage/counter-m3/bin/counter`, `XDG_CACHE_HOME="$PWD/out/native-cache-m3"` and `out/logs/m3-native.log`. `hyprctl -j activewindow` confirmed the PID, class `dev.nativeappkit.Counter`, `xwayland: false`, and a 1005×608 logical tile at 1.25×. The inspected 1256×760 `native-auto.png` and `native-auto-keyboard.png` used the installed palette's dark surfaces and orange accent. Tab and two Space presses took the count from `0` to `2` with visible focus. The app used Intel Mesa OpenGL 4.6 and exited 0 after compositor close. Qt logged the same app-ID registration warning as Milestone 2.

A second launch used `XDG_CONFIG_HOME="$PWD/out/m3-preference-fixture"` and `QT_QPA_PLATFORMTHEME=` with a fixture `Native App Kit/counter/preferences.ini` (`theme=custom`, `textScale=1.5`, `omarchy=false`, `language=en` in the sections documented in [Design system](DESIGN_SYSTEM.md#counter-preferences)). The inspected 616×760 `native-preferences.png` showed the custom purple accent and larger text. Compositor close returned exit 0; Qt logged `Failed to register with host portal` (`org.freedesktop.portal.Error.Failed`: `Could not register app ID: App info not found for 'dev.nativeappkit.Counter'`). Live Omarchy changes were exercised only in temporary tests. Captures, fixture, stage and logs are ignored under `out/`.

## Milestone 2 verification

Verified 2026-12-24 on Omarchy 4.6.1 x86-64, Hyprland 0.57.2 (`0.57.2-12.1`), GCC 16.2.1, CMake 4.5.1, GNU Make 4.4.1 and Qt 6.12.1 (base, declarative, SVG and Wayland). Ninja and Qt Linguist were absent. At clean `main` checkpoint `9d7d966`, `cmake --list-presets` and `cmake --preset dev-make` reported the missing `CMakePresets.json`; `ctest --show-only --no-tests=error` listed 0 tests. That checkout contained documentation only.

Final build, tests, capture and install commands, from the repository root:

```sh
mkdir -p out/tmp out/logs out/captures
export TMPDIR="$PWD/out/tmp"
unset QML_IMPORT_PATH QML2_IMPORT_PATH
cmake --preset dev-make --fresh
cmake --build --preset dev-make --clean-first --parallel 4
ctest --preset dev-make --output-on-failure --no-tests=error
env -u DISPLAY -u WAYLAND_DISPLAY -u HYPRLAND_INSTANCE_SIGNATURE \
  QT_FORCE_STDERR_LOGGING=1 COUNTER_CAPTURE_DIR="$PWD/out/captures" \
  ctest --preset dev-make -V --output-on-failure --no-tests=error
cmake --build --preset dev-make --target all_qmllint
cmake --install out/build/dev-make --prefix out/stage/counter
desktop-file-validate out/stage/counter/share/applications/dev.nativeappkit.Counter.desktop
cmake -S . -B out/build/no-tests -G "Unix Makefiles" -DBUILD_TESTING=OFF
cmake --build out/build/no-tests --parallel 4
ldd out/stage/counter/bin/counter
```

- The first build hit the host `/tmp` quota. With `TMPDIR` in `out/`, the clean build and the `BUILD_TESTING=OFF` build succeeded without compiler warnings. Both configure runs reported `Could NOT find WrapVulkanHeaders (missing: Vulkan_INCLUDE_DIR)` twice; OpenGL was available. The staged binary linked system Qt libraries and had no Qt Test dependency.
- Both CTest runs passed 2/2 (`counter.state`, `counter.window`); verbose totals were 8 Qt Test passes including setup and cleanup, zero failures or skips, and no Qt or QML warnings. The window test used the offscreen QPA plugin and software rendering. `all_qmllint` completed without diagnostics. The capture directory must exist; a failed image grab or write fails the test.
- Inspected `out/captures/normal-mouse.png` (520×416, count `1` after a click) and `out/captures/compact-keyboard.png` (320×336, count `2` after Tab and two Space presses). The mark, count, button and keyboard hint were legible with no clipping; the compact capture showed the amber focus border. Enlarging the native window prompted a layout fix to keep the count grouped with its label.
- Staged `bin/counter`, the reverse-DNS desktop entry, hicolor SVG and MIT license under `out/stage/counter/`. `desktop-file-validate` returned success without diagnostics.

### Native Wayland smoke

The staged binary ran in the existing Omarchy session with its inherited `QT_QPA_PLATFORMTHEME=qtengine`. Launch and capture commands (assign `geometry` and `address` from `hyprctl` only after confirming the focused window belongs to the new `pid`):

```sh
unset QML_IMPORT_PATH QML2_IMPORT_PATH QT_QUICK_BACKEND QSG_RHI_BACKEND QT_PLUGIN_PATH LD_LIBRARY_PATH
QT_QPA_PLATFORM=wayland QT_FORCE_STDERR_LOGGING=1 QSG_INFO=1 XDG_CACHE_HOME="$PWD/out/native-cache" \
  "$PWD/out/stage/counter/bin/counter" >out/logs/native.log 2>&1 &
pid=$!
hyprctl -j activewindow
# After the window maps, verify the PID, class and xwayland fields.
active=$(hyprctl -j activewindow)
address=$(jq -r '.address' <<<"$active")
geometry=$(jq -r '"\(.at[0]),\(.at[1]) \(.size[0])x\(.size[1])"' <<<"$active")
grim -g "$geometry" out/captures/native-initial.png
wtype -k Tab -k space -k space
# Allow the updated frame to be presented.
grim -g "$geometry" out/captures/native-keyboard.png
hyprctl dispatch "hl.dsp.window.close({ window = \"address:$address\" })"
wait "$pid"
```

Hyprland reported title `Counter`, class `dev.nativeappkit.Counter`, `xwayland: false`, and a 1005×608 logical tile at 1.25× display scale on the final run. The two inspected 1256×760 PNGs show count `0` before input and `2` with visible keyboard focus after input. Qt used the threaded scene graph and Intel Mesa OpenGL 4.6. The close dispatch returned `ok` and the app exited 0. The Qt platform plugin logged `Failed to register with host portal` (`org.freedesktop.portal.Error.Failed`: `Could not register app ID: Connection already associated with an application ID`); no QML warnings appeared.

Mouse activation was covered by the offscreen test; native pointer input, launcher registration, real portal dialogs, packaged execution, XCB, the Qt 6.8 / minimum compiler versions, Ninja and other OS/architecture targets were not exercised. Light/dark switching, catalogs/RTL and shared theming are Milestone 3 work. Logs, images and staged files are local ignored output.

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
