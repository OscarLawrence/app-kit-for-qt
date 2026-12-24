# Handoff: Milestone 10 complete — Android Counter

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. Verification
  checkpoint `09bc2d8`; this final handoff is the next commit. No push.
- **Android build:** Qt 6.12.1 host, ARM64 and x86-64 kits, NDK r30,
  Zulu JDK 21, API 28 minimum and API 36 compile/target. The shared Counter
  backend, kit, compiled QML and SVG are built by `cmake --preset android`.
  The local SDK is under `out/m10/qt-sdk/6.12.1/`; isolated environment
  settings are in `out/m10/android-env.sh`. See [workflow](ANDROID.md) and
  [ADR 0011](decisions/0011-android-counter-build.md).
- **Packages:** `out/m10/packages/counter-unsigned.apk`,
  `counter-unsigned.aab` and `counter-debug.apk`. Both native ABIs and
  the Qt Android and SVG plugins are present. APK/AAB validation, APK
  ZIP alignment, runtime inventory and local debug signature checks
  passed. See [package hashes and commands](DEVELOPMENT.md#android-packages-and-app-smoke).
- **Target runs:** The debug APK passed install, cold launch, QML/SVG,
  touch, private `counter.ini`, Home/resume and force-stop/restart on the
  API 36 x86-64 emulator with `-gpu swangle` and on the Fire 6 ARM64 phone
  running Android 14 (API 34). The phone exercised the German catalog and
  dark palette. Bundletool installed the AAB's base, x86-64, English and
  density splits on the emulator, and that install launched correctly.
  Inspected captures under `out/m10/emulator-counter-swangle/` and
  `out/m10/phone-counter/`; the debug app remains installed on the phone.
- **Desktop:** Both `dev-make` and `dev` passed CTest 3/3 (16 Qt Test
  passes, no skips), QML lint, staging and metadata validation. Scaffold
  passed 4/4 on Python 3.14 and 3.15 and verified all 18 snapshot files.
  The `0.1.0-dev.1` source archive SHA-256 still matches Milestone 9.
- **Limits:** Direct SwiftShader on this emulator clipped triangles;
  ANGLE and phone captures rendered correctly. API 28, other device/API
  combinations, physical ARM64 AAB splits, Play delivery and production
  updates remain unverified. Only a disposable local debug key was
  used. No production signing, publishing, remote push, system packages
  or host user configuration changes. Milestone 11 is unstarted.

## Paste into a fresh session when ready for Milestone 11

```text
Continue App Kit on main in /home/vindao/Work/native-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and docs/UPSTREAM_SOURCES.md.
Check Git status/history and rerun the documented desktop/scaffold baseline.

Milestone 10 is complete. Start Milestone 11 — iOS builds and packaging.
Identify a suitable macOS/Xcode environment and pin the Qt iOS and host SDKs.
Reuse Counter's backend and shared kit. Follow the roadmap's simulator,
device and archive checks; report any provisioning or runner blocker.
Keep existing desktop and Android presets working. Obtain separate approval
before system package or user configuration changes, hosted or remote work,
device signing/provisioning, or publishing. Record exact verification results
and limits and update the status, roadmap, decisions and handoff.
```
