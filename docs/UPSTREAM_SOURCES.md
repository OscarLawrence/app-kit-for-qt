# Upstream research and attribution

Reviewed on 2026-12-24. The source is the installed Omarchy skill `omarchy-make-app` (Omarchy 4.6.1). `diff -qr` found that all four files match the skill directory at the pinned upstream `quattro` commit below. This matches the skill's content; it does not identify the installed package's full source revision. The application repositories were inspected in read-only research clones under `/tmp/opencode`; neither upstream nor the installed desktop was modified.

## What transfers

| Source (immutable tree) | Reviewed paths and findings | Decision |
|---|---|---|
| [Omarchy `49219b8ef4d105793ca712626a3fd13ca9445866`](https://github.com/omacom/omarchy/tree/49219b8ef4d105793ca712626a3fd13ca9445866) | `default/agents/skills/omarchy-make-app/{SKILL.md,templates.md,patterns.md,scaffold}` cover `QGuiApplication`, backend binding, embedded QML/resources, real-window tests, fake theme/language/Hyprland, screenshot mode, desktop metadata and PKGBUILD. `bin/omarchy-agent-look-app` switches renderers and can use temporary fixture homes. `bin/omarchy-theme-set` swaps the theme directory and writes a generation marker; `bin/omarchy-lang` commands resolve the configured language path. | Reuse the testing and layout approach, atomic-save conventions, and watch/re-arm pattern. Replace bash/markdown-scaffold parsing, hardwired Arch CI, context properties and embedded screenshot timers with explicit portable projects and an opt-in capture harness. Keep focusable controls. |
| [Omacut `d222d31079f3dc28052739dc248fc044237b6880`](https://github.com/omacom/omacut/tree/d222d31079f3dc28052739dc248fc044237b6880) | `src/{filepicker.h,portalfilepicker.cpp,theme.cpp,main.cpp}`, `CMakeLists.txt`: injectable picker; portal pre-subscription with a handle token, generation guard for stale replies, cleanup and recovery on the next request if a response gets stuck. The adapter has media-specific filters and D-Bus assumptions; opening the interface may block on introspection. | Keep these lifecycle lessons if a Linux picker override proves necessary. Prefer QtQuick.Dialogs first; no media dependencies in the kit. |
| [Monologue `28fa956e4a00fdc1e2957f288e167f32f8c43861`](https://github.com/omacom/monologue/tree/28fa956e4a00fdc1e2957f288e167f32f8c43861) | `tests/ui_tests.cpp`, `src/main.cpp`, `CMakeLists.txt`: load the real QML against a fake backend and inject keys; assert focus, cancellation and actual modal states, collect engine warnings. | Use the same test strategy with typed fakes and the compiled module. No dependency on local devices for UI tests. |
| [Hype `91c882c6eba8d3db8054727cc8d73aac5fc1c3d4`](https://github.com/omacom/hype/tree/91c882c6eba8d3db8054727cc8d73aac5fc1c3d4) | `src/{main.cpp,cli.cpp,resources.qrc,skill.md}`, `tests/test_cli.py`: selects headless mode before GUI startup, keeps command operations and JSON contract separate, embeds an agent skill. | Reuse process-facing conventions, prefer `QCoreApplication` when rendering isn't needed; avoid changing the interactive platform theme for all apps. |
| [Folio `37981b7df7533a27fb2596ec1d3f57844891a3ae`](https://github.com/omacom/folio/tree/37981b7df7533a27fb2596ec1d3f57844891a3ae) | `CMakeLists.txt`, `src/{main.cpp,fileops.cpp,notifications.cpp}`, `scripts/i18n-sync.py`, `docs/i18n.md`, `tests/test_i18n.cpp`: QML module and embedded resources, job watchers and `QEventLoopLocker`, catalog validation and Linux notification service. File operations, chooser and private Wayland bindings depend on platform-specific APIs. | Reuse module/job lifecycle and catalog checks; use Qt Linguist instead of JSON plural code and hosted translation jobs. Focus implements an app-owned freedesktop notification adapter with Qt DBus; no Folio source was copied. |
| [Plain `7f35ef593cd5765e519f1332f16e47d280adad56`](https://github.com/omacom/plain/tree/7f35ef593cd5765e519f1332f16e47d280adad56) | `src/{document.cpp,editing.cpp,EditorView.qml,theme.cpp}`, `tests/plain_tests.cpp`: handles byte encoding/newlines, file watches, disk revision and safe replacement; some Linux file types offer a separately confirmed, POSIX in-place path. | Carry the data-preservation and conflict policy into Markdown. No in-place path in the initial kit; use Qt APIs and explicitly test supported file semantics. |
| [Omawrite `f4e8f013ce8146ef0688573aef0f6ea3f272ad9b`](https://github.com/omacom/omawrite/tree/f4e8f013ce8146ef0688573aef0f6ea3f272ad9b) | `src/{backend.cpp,Main.qml,systemtheme.cpp}`, `tests/omawrite_tests.cpp`: drives the actual editor and tests `QTextDocument` behavior, fakes portal/platform settings, isolates settings. Its document write enables direct-write fallback. | Test text round trips and undo/focus behavior; use strict atomic saves and app-scoped storage. |
| [Omacalc `f66b31a266e844b34ea15b72d595cef1b6573fd8`](https://github.com/omacom/omacalc/tree/f66b31a266e844b34ea15b72d595cef1b6573fd8) | `src/{systemtheme.cpp,main.cpp}`, `tests/omacalc_tests.cpp`: Qt color-scheme signal alongside portal and Omarchy inputs, scoped identity and isolated settings tests. | Start with Qt color scheme, add Omarchy as an optional input. Keep portal/host appearance checks out of the default core. |
| [Signed `5955b5f7b9d9a7720e5188d7d9ce5d7edcbe5997`](https://github.com/omacom/signed/tree/5955b5f7b9d9a7720e5188d7d9ce5d7edcbe5997) | `src/main.cpp`, `tests/test_cli.py`, `CMakeLists.txt`: subprocess tests build synthetic fixtures, isolate config/data, remove display variables, check status and JSON. | Apply this model to headless app commands; PDF libraries are not kit dependencies. |

### License policy

The root `LICENSE` at each of these nine revisions was checked: all are MIT (the Omarchy root spells out the MIT grant without an MIT heading). All credit David Heinemeier Hansson; the eight application notices specify 2026, while the Omarchy root notice has no year. The skill template and scaffold also explicitly attribute their shared app starter to Hansson. Plain's portal adapter already carries Omacut attribution.

**Code or assets incorporated into this repository at Milestone 1: none.** Adopt patterns by default. When adapting actual source, check its file-level notices and transitive origins, retain the applicable complete upstream permission and copyright notices with the distribution, link the exact revision and original path here, and list the destination and modifications. Carry applicable notices into generated repositories and packages. Root licenses do not establish licensing for bundled third-party artifacts or copied artwork; audit those separately.

Native App Kit's MIT license covers its own work. Qt runtime modules, plugins and pulled-in third-party libraries are separate. Default to dynamic Qt and verify the exact per-module terms (including GPL-only modules and distinct tool licenses) for the chosen SDK. Before redistribution, include applicable license/notice and corresponding source or offer materials, honor library replacement/relinking and applicable installation-information requirements, and check bundled codecs and fonts. Keep Qt build-only tools out of runtime packages. Review [Qt licensing](https://doc.qt.io/qt-6/licensing.html), [Qt third-party licenses](https://doc.qt.io/qt-6/licenses-used-in-qt.html), and the [Qt SBOM](https://doc.qt.io/qt-6/sbom.html); generating a package alone does not establish compliance. The [Qt licensing audit](QT_LICENSING_AUDIT.md) maps the current modules, per-target LGPLv3 obligations, the commercial option and the remaining gaps.

For App Kit's planned mobile targets, assess the selected Qt kit's linkage
and distribution terms before shipping, including static Qt on iOS, relinking
and installation requirements, and store signing and redistribution terms.
See the [mobile assessment](MOBILE_COMPATIBILITY.md#toolchains-packaging-and-distribution).
Milestone 5.1 imported no source or assets. Milestone 6 imported no source or assets; Focus's Linux notification adapter is original app code using Qt DBus and the documented `org.freedesktop.Notifications` interface.
Milestone 7 imported no upstream source or assets; Markdown uses public Qt
APIs and retains the generator's pinned kit and notices.
Milestones 8 and 9 imported no upstream source or assets.

Milestone 10 uses the [Qt 6.12.1 Android SDK](ANDROID.md) and the standard
Qt activity and Gradle wrapper supplied by that SDK. The Counter entry point
and package configuration are App Kit source; Qt templates are consumed
from the SDK at build time. An Android release needs the exact APK/AAB and
split runtime inventory, including Qt and QML plugins, the NDK C++ runtime,
Java dependencies and applicable notices, source and replacement or
relinking requirements. These conditions still need to be verified before
redistribution.

The Milestone 10 [development package check](DEVELOPMENT.md#android-packages-and-app-smoke)
records hashes and per-file inventories for the unsigned APK/AAB and
local debug APK in `out/m10/packages/`. It identifies the two Qt runtimes,
ABI-specific platform and image plugins, and the Java activity. The AAB
base, x86-64, English and density splits were installed and launched
locally. No production key or public distribution was used.

Current distribution guidance is in [licensing](LICENSING.md).

## Development artifact audit

The source candidate includes the root MIT license and generated-project MIT
notices. The 18 vendored files match both the `kit.zip` member digests and Git
blobs at `7530b84e17bbe485ea1433b0b8fa0e1554253279` in all three standalone
examples. The placeholder SVG and its ICO/ICNS renderings match the starter
assets byte-for-byte; see `templates/application/THIRD_PARTY.md`.

| Artifact inspected | Runtime and notice findings |
|---|---|
| Local Arch and CMake stage | The Arch archive contained the app executable, desktop and icon data, package metadata and app/vendor notices and manifest. `ldd` resolved system Qt 6.12.1 rather than bundled libraries. The host's Qt Base, Declarative, SVG and Image Formats packages were all `6.12.1-1`; package-level license labels do not establish terms for every compiled component. |
| Archived macOS DMG, hosted runs `51607477567` and `51631512068` | DMGs identified on Linux; native `otool -L` output from both runs names Qt Core, Gui, Network, OpenGL, Qml, Quick, QuickControls2 and Svg 6.12.1 in app-local frameworks plus system libraries. Deployment logs identify QML plugin dylibs for Quick, Models, WorkerScript, Basic, Templates, Layouts and Shapes, among others. This is a partial inventory from native logs; a full mounted bundle/plugin inventory and nested notices were not verified in M9. The candidate run `51631512068` produced a 37,096,747-byte DMG; its mounted app passed the same plist, dependency and capture checks. |
| Archived Windows ZIP and NSIS setup, both runs | The candidate run `51631512068` ZIP contains the same runtime family: Qt Core/Gui/Network/OpenGL/QML/Quick/Controls/Layouts/Svg and supporting DLLs, QML imports, `qwindows.dll`, GIF/ICO/JPEG/SVG image plugins, network/TLS and QML tooling plugins. Also present: `msvcp140*.dll`, `vcruntime140*.dll`, `concrt140.dll`, `d3dcompiler_47.dll`, `dxcompiler.dll`, `dxil.dll`, and `opengl32sw.dll`. App/vendor notices were present; no complete runtime notice set was identified. The recipe feeds the same stage to CPack and NSIS, and the per-user install/launch/uninstall check passed in both runs, but the installer payload was not independently enumerated in M9. |

The Windows ZIP listing and historical artifact digests are recorded in
`out/m9/historical-inventory.log`; the candidate run `51631512068` artifact hashes
and ZIP listing are recorded in `out/m9/final-hosted/evidence.txt`. These
digests identify retained local copies from the private hosted runs; they are
not signatures or source-candidate package digests (the source candidate
carries no binaries).

For any public binaries, inventory and hash the exact final payload and map
shipped modules, plugins and indirect/static inclusions to the chosen SDK
build and its [SBOM](https://doc.qt.io/qt-6/sbom.html). For example, check
FreeType, HarfBuzz, JPEG and PNG in Qt Gui/image plugins, TIFF/WebP if added,
and Mesa/LLVM attribution for software OpenGL where bundled. Remove
unnecessary QML tooling from release payloads and smoke the trimmed builds.
For LGPL-covered parts, follow [LGPLv3 §4](https://doc.qt.io/qt-6/lgpl.html):
provide prominent notices and license texts, satisfy applicable corresponding
source obligations and demonstrate a suitable library replacement mechanism
or provide relinkable material and required installation information. Assess
GPL-only components or document a commercial licensing route where needed.

Match each Windows runtime file to its exact SDK/toolset and applicable
[Visual Studio 2022 terms and REDIST list](https://learn.microsoft.com/en-us/cpp/windows/redistributing-visual-cpp-files?view=msvc-170).
Check DirectX components and NSIS stubs/plugins separately; inclusion in a
tool's deployment output does not establish redistribution permission. The
current app/kit notices are complete for their own sources, not a full
redistribution record for the bundled runtimes.

Technical references: [QML CMake integration](https://doc.qt.io/qt-6/qtqml-cmake-integration.html), [Qt Quick Dialogs](https://doc.qt.io/qt-6/qtquickdialogs-index.html), and [QML deployment script](https://doc.qt.io/qt-6/qt-generate-deploy-qml-app-script.html).

## CLI and workflow dependencies (Milestone 16)

No source was imported. These are fetched at build or CI time.

| Dependency | Pin | License |
|---|---|---|
| `golang.org/x/sys`, in the CLI executables | v0.50.0 (`go.sum`) | BSD-3-Clause |
| `jurplel/install-qt-action` | `b344308e4483fc892e0d27b3cd1b173ebdd95f06` (v4.5.0) | MIT |
| `actions/setup-go` | `d8cbb8045d7f43706b9177cceb36c1f91a6644d5` (v7.1.0) | MIT |
