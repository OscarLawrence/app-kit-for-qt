# Handoff: Milestone 10 — Android Counter checkpoint

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. Implementation
  and evidence checkpoint `d510e12`; this handoff is the next commit.
  Milestone 9 ended at `d6598cc`. No push.
- **Android:** The `android` CMake preset pins Qt 6.12.1 host and targets,
  NDK r30 and the API 28 native floor. The [toolchain and workflow](ANDROID.md)
  add JDK 21, API 36 compile/target, Build Tools, Gradle, `adb`, emulator,
  image and bundletool pins. Counter has a minimal entry point, checked
  sandbox tally persistence, a touch control, and the same C++ backend,
  kit, QML and SVG. See [ADR 0011](decisions/0011-android-counter-build.md).
- **Verified:** The pre-edit Counter and scaffold baseline passed.
  Post-edit Linux `dev` and `dev-make` each passed CTest 3/3 (16 Qt Test
  passes, no skips), QML lint, stage and metadata validation; both sets
  of captures match the baseline. Scaffold passed 4/4 on both Python
  versions and verified all 18 snapshot files. An isolated Linux build of
  the Android entry point rendered the SVG and restored count 2 after
  `SIGKILL` and relaunch. See [exact commands and warnings](DEVELOPMENT.md#milestone-10-verification).
- **Android provisioning blocker:** Initial Qt archive downloads timed out;
  the alternate mirror returned incomplete reads. `adb` 37.0.4 is verified
  under `out/m10/sdk/`. See `out/m10/` for the resumable downloader scratch
  scripts, partial archives and logs. Preflight configure stopped before
  compilation because the Qt ARM64 toolchain file was missing. Do not treat
  Linux evidence as Android verification.
- **Remaining:** Finish provisioning and verify checksums, configure and
  cross-build both ABIs, produce and inventory the APK/AAB, verify cold
  launch, SVG, touch, private settings, resume and process restart on the
  x86-64 emulator and ARM64 phone, then validate and locally install AAB
  splits. The user approved a disposable debug key in `out/m10/` for
  these checks. A phone is available; request an authorized connection
  when the APK is ready. Production signing, publication, remote pushes,
  system packages and user configuration are outside scope.
- **Desktop candidate:** `0.1.0-dev.1` remains at source checkpoint
  `5314d0b`; the generated toolkit snapshot `0.1.0-git.7530b84` and the
  [Milestone 9 hosted verification](DEVELOPMENT.md#milestone-9-verification)
  remain the desktop candidate evidence.

## Paste into a fresh session

```text
Continue App Kit on main in /home/vindao/Work/native-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/PLATFORM_SUPPORT.md and docs/UPSTREAM_SOURCES.md.
Check Git status/history and rerun the documented desktop/scaffold baseline.

Continue Milestone 10 only. Finish pinned SDK provisioning under out/m10/
(initial Qt downloads hit mirror timeouts; partial data and logs are there).
Cross-build Counter for ARM64 and x86-64, build the APK and AAB, and record
toolchain, package contents, emulator and ARM64 phone lifecycle/settings
checks, AAB split install and screenshots. Local debug-key use under out/m10/
is approved; no production signing, publishing, remote push, system packages
or user configuration changes. A phone is available for ARM64 verification.
Fix build/runtime issues, keep desktop presets working, and update status,
verification, decisions, roadmap and handoff with the actual results.
```
