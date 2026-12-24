# Platform support and distribution

Milestone 2 built and ran the kit's Counter on Omarchy Linux x86-64. Distribution verification starts in Milestone 5.

| Target | Planned toolchain and distribution | Kit verification |
|---|---|---|
| Linux x86-64 | GCC with system Qt on Omarchy; fixed compatible Qt SDK on a supported Linux CI runner; staged install and Arch package | Counter built, tested offscreen and smoke-tested from a staged install on Omarchy Wayland ([M2 results](DEVELOPMENT.md#milestone-2-verification)); package and CI unverified |
| macOS arm64 | Apple Clang and native Qt arm64; `.app` bundle, unsigned DMG for development | Unverified |
| macOS x86-64 | Intel host/runner and compatible Qt/SDK where available; separate bundle/DMG | Unverified; runner and SDK availability to confirm |
| Windows x86-64 | VS 2022 and MSVC Qt kit; staged `.exe` and runtime, unsigned installer | Unverified |
| Linux arm64, Windows arm64 | Native toolchain and compatible Qt/runtime when infrastructure is available | Secondary, unverified |

Record source revision, OS/arch, compiler, Qt version, build/test results and packaged launch separately. Platform verification requires running tests on that OS and architecture. Distribution verification additionally needs launch from the staged package in a clean environment with no SDK paths, plus a desktop smoke check (identity/icon, shortcut conventions, theme changes and file dialog when present). CI compilation and offscreen tests alone do not prove those desktop behaviors.

## Milestone 5 packaging plan

- **Linux:** Install with `GNUInstallDirs`, reverse-DNS desktop-file basename, icon under the correct hicolor layout and app notices. Use `DESTDIR` for package staging; test the launcher on Omarchy. Generate or maintain an Arch PKGBUILD using the app's pinned source and the shared CMake flow; run CTest in `check()`. Use distro Qt dependencies for the initial package. Evaluate AppImage (convenient direct distribution, needs baseline/glibc and runtime integration checks) versus Flatpak (more explicit sandbox/portal permissions, runtime/manifest dependency) after basic packaging. Do not publish or edit Omarchy's package repositories.
- **macOS:** Use `MACOSX_BUNDLE`, a stable bundle identifier, versioned `Info.plist` metadata and `.icns`; stage Qt via `qt_generate_deploy_qml_app_script` and check `.app` without SDK environment variables. Use `hdiutil` or CPack DragNDrop for unsigned DMG. Choose signing and notarization configuration only when credentials and release distribution are approved. Do not infer Intel verification from an arm64 build.
- **Windows:** Use stable version resources, icon and app/shortcut identity. Deploy Qt/QML, platform/image plugins and the appropriate MSVC runtime with Qt's deployment script. Start with a staged ZIP for runtime smoke and CPack NSIS for an unsigned per-user installer if runner tools support it. Verify install/uninstall and launcher behavior; when document tools gain CLI commands, test stdout, stderr and process exit from PowerShell as well. Choose a separate console launcher only if the GUI subsystem impedes the documented CLI.

Use native GitHub Actions runners with explicitly recorded images and SDK versions, read-only workflow permissions by default, and actions pinned to immutable commits in release workflows. Confirm runner/SDK availability as part of implementation. Test the staged install before adding release automation. Keep credentials outside Git. See [upstream sources and licensing](UPSTREAM_SOURCES.md) for redistribution gates.
