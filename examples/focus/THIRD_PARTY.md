# Third-party components

| Component | License | Conveyed by your package |
|---|---|---|
| Qt Core, Gui, Qml, Quick, Quick Controls, Svg and their plugins | LGPL-3.0-only (chosen here; see `licensing/licensing.json`) | Windows and macOS: yes. Linux system packages: no |
| Vendored toolkit in `third_party/native-app-kit` | [MIT](third_party/native-app-kit/LICENSE) | Yes, compiled into the app |
| Placeholder `app/icon.svg`, `.icns`, `.ico` | [MIT](third_party/native-app-kit/LICENSE) | Yes, until you replace them |
| MSVC and Direct3D runtime files | Microsoft terms | Windows: yes |

Add every library, font, icon or other asset you introduce, both here and in
the `third_party` list of `licensing/licensing.json`:

```json
{"name": "Example", "version": "1.0", "license": "MIT", "files": ["bin/example.dll"]}
```

`files` holds patterns relative to the package root for files you ship
separately. In staged packages the toolkit license and manifest are named
`NativeAppKit-LICENSE` and `NativeAppKit-manifest.json`.

## Checking a package

```sh
cmake -P packaging/licenses.cmake -- check out/stage --sbom out/sbom.spdx.json
cmake -P packaging/licenses.cmake -- check out/stage --release
```

The first command inventories the package, fails on unknown or GPL-only
components and missing notices, and writes an SPDX 2.3 SBOM. `--release` also
requires what you must decide or supply: a named copyright holder, no debugging
files, and, when the package contains Qt:

- `qt_source_url`: where **you** offer the source of the exact Qt you ship. A
  link to the Qt Project's downloads is not enough according to Qt's FAQ.
- `licensing/qt-third-party/`: the third-party notices for that Qt build.
- `reviewed_runtimes`: `"msvc-runtime"` and `"graphics-runtime"` once you have
  read their redistribution terms.

A passing check is not legal clearance. It does not test that a user can replace
Qt, review store terms, or see libraries compiled into a binary. Get legal
advice before selling a proprietary app, using an app store, linking Qt
statically or modifying Qt.
