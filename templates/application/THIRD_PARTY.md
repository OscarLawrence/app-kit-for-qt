# Notices

- Native App Kit starter files are provided under [MIT](LICENSE).
- The vendored Native App Kit source is provided under its
  [MIT license](third_party/native-app-kit/LICENSE); its exact content and
  provenance are listed in [the snapshot manifest](third_party/native-app-kit/manifest.json).
- Qt is installed separately. Linux packages depend on system Qt; macOS and
  Windows artifacts deploy Qt modules and plugins. The starter notices cover
  the starter and its vendored kit. Before distributing binaries, review
  [Qt licensing](https://doc.qt.io/qt-6/licensing.html), add the applicable
  Qt and third-party license texts, and satisfy any source and relinking
  obligations of the exact runtime you ship. Also check the Visual Studio
  toolset's redist terms for the Windows runtime DLLs.
- The starter `.icns` and `.ico` are rasterizations of `app/icon.svg` and
  are provided under the starter's MIT license.
- In staged artifacts, the kit license and manifest are named
  `NativeAppKit-LICENSE` and `NativeAppKit-manifest.json` alongside this file.
