# 0020: Multi-platform generation

Date: 2026-12-25. Status: accepted; verified for desktop on Linux and for
Android on an emulator; a generated iOS starter was built and launched on the
hosted Simulator, without interaction tests.

- `new --platforms` takes `desktop`, `android` and `ios`. The default is
  `desktop`, which is always required: it is where the CTest suite runs.
- Mobile targets add a `platforms/` directory, presets and README sections.
  `CMakeLists.txt` gains one branch that includes `platforms/mobile.cmake`.
  A desktop-only project has none of these.
- All targets share the pinned snapshot, the backend and `Main.qml`. The starter
  view now uses the kit's `AdaptivePage`, on desktop too, and sets window
  minimums only on desktop.
- The mobile entry point is one file. The starter posts no notifications, so it
  has no custom Android manifest, receiver or notification permission.
- The device check is `platforms/smoke.py`: install, launch, confirm the process
  and, on Android, no QML errors, then take a screenshot. There are no generated
  on-device UI tests.
- Mobile packages include the notice texts. `licenses.py` does not inspect them.
- The iOS home-screen name is the slug, because Qt's iOS plist uses the product
  name. Changing it needs a verified custom plist.
- Generated CI stays desktop only. Signing and publishing are left to the owner.
