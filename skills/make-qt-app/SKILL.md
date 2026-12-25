---
name: make-qt-app
description: Scaffold and build a local-first, compiled C++20 and Qt Quick desktop app with App Kit for Qt. Use for a new app brief, starter repository, or app implementation based on the kit.
---

# Make a Qt desktop app

1. Establish the app's job, primary workflow, target platforms, and any local
   files or OS capabilities it needs. Keep essential data local. Agree on a
   stable executable slug, reverse-DNS app ID, QML URI and destination.
2. Locate `bundle/tools/scaffold/app-kit-for-qt` relative to this installed
   skill. If using the skill directly from the kit checkout, use
   `tools/scaffold/app-kit-for-qt` from the repository root instead. Run it
   with Python 3.10+ and an existing project parent:

   ```sh
   python3 /path/to/app-kit-for-qt new example-tool --display-name "Example Tool" \
     --app-id com.example.ExampleTool --qml-uri Example.Tool --parent /path/to/projects
   ```

   Desktop is the default. Add mobile targets only when the brief asks for
   them, with `--platforms desktop,android,ios` (desktop is required). They
   share the backend and QML; follow the README's Android or iOS section.
   A generated iOS starter has only been built and launched on the Simulator, so
   claim no more than you have checked.
   The license check does not inspect mobile packages.

   The command stages output and refuses an existing destination. For an
   existing project, read its own `AGENTS.md` and edit the app directly.
3. Use the generated `README.md` and `AGENTS.md`. Replace the starter state and
   UI with the requested workflow. Keep C++ responsible for state and work;
   bind typed state into the QML view. Use Qt services before adding platform
   dependencies. Omarchy appearance/language is optional and read-only.
4. Configure and build (`cmake --preset dev`, `cmake --build --preset dev`),
   run `ctest --preset dev --output-on-failure --no-tests=error`, and run
   `cmake --build --preset dev --target all_qmllint`. Use `dev-make` instead
   when Ninja is absent and Make is available. Exercise the actual user flow.
   Run the README's `--capture` command and inspect compact, normal, light and
   dark layouts and keyboard focus; record what you could verify.
5. Follow the generated README to stage with the `package` preset and exercise
   the staged app with `packaging/check.py`. It includes Arch, unsigned macOS
   DMG and unsigned Windows ZIP/installer commands and a native CI matrix.
   Record actual platforms and artifacts verified, and review the notices
   before redistribution.
   New apps are proprietary by default. Ask who holds the copyright and which
   license the app has (`--copyright-holder`, `--license mit|proprietary`); do
   not choose for the user. Keep `licensing/licensing.json` and
   `THIRD_PARTY.md` current, and run `packaging/licenses.py check <stage>
   --release` before any distribution. A pass is not legal clearance.
   If the user asks for a real local install, confirm the destination and use
   the verified build with `cmake --install out/build/dev --prefix <approved-prefix>`.
   Ask before installing dependencies or changing desktop settings. Commit,
   push, sign or publish only with authorization.
