# Android Counter development build

This workflow cross-builds the repository Counter on Linux x86-64. It uses
the same C++ backend, compiled QML and SVG as desktop. Android builds use
Qt's deployment targets; desktop builds keep their existing presets. See
[verification](DEVELOPMENT.md#milestone-10-verification) for measured coverage.

## Toolchain lock

| Tool | Pin |
|---|---|
| Qt host and targets | 6.12.1: Linux `gcc_64`, `android_arm64_v8a`, `android_x86_64`; include `qttasktree` for all three |
| Android NDK | r30 (`30.0.16248370`), Clang 21 |
| JDK | Azul Zulu `21.0.10+7`, distribution `21.48.17`, Linux x86-64 |
| Android SDK | Platform `android-36` rev 2, Build Tools `37.0.0`, Platform Tools `37.0.4`, Command-line Tools `19.0` |
| Gradle | `9.5.1`, Android Gradle Plugin `9.2.1`, from the Qt 6.12.1 SDK |
| Build host tools | CMake `4.5.1`, Ninja `1.13.2` |
| Emulator | `37.4.5` (build `17302827`), AOSP x86-64 API 36 image rev 2 |
| Bundle inspection and splits | `bundletool` `1.18.3` |

The package ID is `dev.nativeappkit.Counter`, version name `0.1.0`, version
code `1`. Native minimum and manifest minimum are API 28; compile and target
SDK are API 36. Both package formats target `arm64-v8a` and `x86_64`. This
lock is for the development probe, not a Play policy or device support claim.

## Provision in `out/m10/`

Run from the repository root. Start a dedicated shell so these variables do
not affect desktop work. Install the matching Qt kits from Qt, or use
`aqtinstall` `3.3.1.dev79` for the public binary archives:

```sh
repo=$PWD
work=$repo/out/m10
mkdir -p "$work"/{home,tmp,downloads,sdk,gradle,android-user,avd,packages}
export HOME="$work/home" TMPDIR="$work/tmp"
export NAK_ANDROID_QT="$work/qt/6.12.1"
export ANDROID_HOME="$work/sdk" ANDROID_SDK_ROOT="$work/sdk"
export ANDROID_USER_HOME="$work/android-user" ANDROID_AVD_HOME="$work/avd"
export GRADLE_USER_HOME="$work/gradle"
export JAVA_HOME="$work/jdk"
export PATH="$JAVA_HOME/bin:$ANDROID_SDK_ROOT/platform-tools:$PATH"
export JAVA_TOOL_OPTIONS="-Duser.home=$HOME -Djava.io.tmpdir=$TMPDIR"
unset QML_IMPORT_PATH QML2_IMPORT_PATH

(cd "$work/downloads" &&
  aqt install-qt linux desktop 6.12.1 linux_gcc_64 -m qttasktree \
    --archives qtbase qtsvg qtdeclarative qttools qttranslations icu -O "$work/qt" &&
  aqt install-qt linux android 6.12.1 android_arm64_v8a -m qttasktree \
    --archives qtbase qtsvg qtdeclarative qttools qttranslations -O "$work/qt" &&
  aqt install-qt linux android 6.12.1 android_x86_64 -m qttasktree \
    --archives qtbase qtsvg qtdeclarative qttools qttranslations -O "$work/qt")
```

Use the [Azul Zulu archive](https://cdn.azul.com/zulu/bin/zulu21.48.17-ca-jdk21.0.10-linux_x64.tar.gz),
with SHA-256 `d9bcbea873e758c1282cccee2f73a0e733d23f054fc1b0f6a876169e73a28076`.
Create `$JAVA_HOME`, then extract with `tar -xzf … --strip-components=1 -C "$JAVA_HOME"`.
For the SDK, the table lists the exact archive from Google's
repository and the installed directory under `$ANDROID_SDK_ROOT`. Check
the archive against Google's [SDK metadata](https://dl.google.com/android/repository/repository2-3.xml)
or [AOSP image metadata](https://dl.google.com/android/repository/sys-img/android/sys-img2-3.xml)
before extracting. Rename the archive's top-level directory when necessary
to match the destination.

| Archive under `https://dl.google.com/android/repository/` | Google's SHA-1 | Destination |
|---|---|---|
| `android-ndk-r30-linux.zip` | `5107f898313790e449e87eee2183d9a20602dee9` | `ndk/30.0.16248370` |
| `platform-36_r02.zip` | `2c1a80dd4d9f7d0e6dd336ec603d9b5c55a6f576` | `platforms/android-36` |
| `build-tools_r37_linux.zip` | `70954e99f4c3d9d46ee70fa32624672fe7cd6ebe` | `build-tools/37.0.0` |
| `platform-tools_r37.0.4-linux.zip` | `ea47cb02c83c6194957d618fe62c3d68bccd7f38` | `platform-tools` |
| `commandlinetools-linux-13114758_latest.zip` | `5fdcc763663eefb86a5b8879697aa6088b041e70` | `cmdline-tools/19.0` |
| `emulator-linux_x64-17302827.zip` | `353722f5ea175d007df3dab42df06b362f51bead` | `emulator` |
| `sys-img/android/x86_64-36_r02.zip` | `829c076e8ff448a336097ae25a355b495ba36e2c` | `system-images/android-36/default/x86_64` |

Get [bundletool 1.18.3](https://github.com/google/bundletool/releases/tag/1.18.3)
as `$work/downloads/bundletool-all-1.18.3.jar` (SHA-256
`a099cfa1543f55593bc2ed16a70a7c67fe54b1747bb7301f37fdfd6d91028e29`).
Qt's Gradle wrapper provisions the pinned Gradle distribution on first use
and resolves AGP and dependencies from the SDK's Gradle repositories.

## Build and inspect

```sh
cmake --preset android --fresh
cmake --build --preset android --target apk --parallel 3
cp out/build/android/examples/counter/android-build/counter.apk "$work/packages/counter-unsigned.apk"
cmake --build --preset android --target aab --parallel 3
cp out/build/android/examples/counter/android-build/build/outputs/bundle/release/android-build-release.aab \
  "$work/packages/counter-unsigned.aab"
```

Build the two targets sequentially because they share Qt's Gradle staging
tree. Use the retained artifacts as `apk` and `aab` below. Qt's AAB target
also generates a debug variant; retain the unsigned release output as shown.

To check the two native payloads without invoking Gradle, build
`cmake --build --preset android --target counter_prepare_apk_dir --parallel 3`.
Qt also includes APK generation in the default Android build.

```sh
tools="$ANDROID_SDK_ROOT/build-tools/37.0.0"
bundletool="$work/downloads/bundletool-all-1.18.3.jar"
"$tools/aapt2" dump badging "$apk"
unzip -Z1 "$apk"
unzip -Z1 "$aab"
java -jar "$bundletool" validate --bundle="$aab"
java -jar "$bundletool" dump manifest --bundle="$aab" --module=base
sha256sum "$apk" "$aab"
```

Confirm package ID, version, API bounds, both ABI directories and Qt's
platform, QML and SVG deployment for both ABIs. Save the command output and
hashes under `out/`.

The `apk` and `aab` targets build both Counter and the
[mobile probe](../examples/mobile-probe/) (`dev.nativeappkit.Probe`, under
`out/build/android/examples/mobile-probe/android-build/`). Use
`probe_make_apk` or `counter_make_apk` to build one. The probe adds
`POST_NOTIFICATIONS`, a notification receiver and the kit's Java sources via
`nak_android_package`. When reusing `out/m10/android-env.sh`, set
`NAK_ANDROID_QT="$work/qt-sdk/6.12.1"` after sourcing it.

## Local install and lifecycle checks

Android requires signed APKs for installation. For an approved local test,
use a disposable debug keystore under `$ANDROID_USER_HOME` and a separate
build tree for the debuggable APK:

```sh
cmake --preset android -B out/build/android-smoke --fresh -DQT_ANDROID_DEPLOYMENT_TYPE=DEBUG
cmake --build out/build/android-smoke --target apk --parallel 3
```

Select the serial returned by `adb devices -l`. For the emulator, create a
local AVD using `system-images;android-36;default;x86_64` and start it with
`$ANDROID_SDK_ROOT/emulator/emulator -avd counter-m10 -no-snapshot
-no-metrics -gpu swangle`. The direct `swiftshader` mode rendered triangle
artifacts on the verification host; ANGLE rendered the same APK correctly.
On a phone, use an authorized
USB-debugging connection and confirm ARM64 with `adb -s "$serial" shell
getprop ro.product.cpu.abilist`.

```sh
id=dev.nativeappkit.Counter
activity="$id/org.qtproject.qt.android.bindings.QtActivity"
adb -s "$serial" install "$debug_apk"
adb -s "$serial" shell am start -W -n "$activity"
adb -s "$serial" exec-out screencap -p >"$work/cold.png"
# Tap Count twice and observe 2. Press Home and relaunch the same activity.
adb -s "$serial" shell input keyevent KEYCODE_HOME
adb -s "$serial" shell am start -W -n "$activity"
adb -s "$serial" exec-out screencap -p >"$work/resumed.png"
adb -s "$serial" shell run-as "$id" find . -name counter.ini
adb -s "$serial" shell am force-stop "$id"
adb -s "$serial" shell am start -W -n "$activity"
adb -s "$serial" exec-out screencap -p >"$work/restarted.png"
```

Wait for the first rendered frame before each capture. Verify the header,
SVG mark, touch control and count in the captures; check that `counter.ini`
is inside the app's sandbox and contains the last count. Compare the process
ID before and after Home/launch and force-stop/launch to distinguish resume
from restart. Record the device API and ABI, and filter runtime logs to
Counter's process for loader, QML or settings diagnostics.

For split testing, use the same local-only debug key with the unsigned AAB.
Omit `--mode=universal` so this actually exercises ABI and configuration splits.
Run on a disposable device or emulator with an appropriate package state:

```sh
java -jar "$bundletool" build-apks --bundle="$aab" --output="$work/packages/counter.apks" \
  --ks="$ANDROID_USER_HOME/debug.keystore" --ks-key-alias=androiddebugkey \
  --ks-pass=pass:android --key-pass=pass:android
java -jar "$bundletool" install-apks --apks="$work/packages/counter.apks" --device-id="$serial"
adb -s "$serial" shell pm path "$id"
adb -s "$serial" shell am start -W -n "$activity"
```

Verify that `pm path` lists the base and the device's ABI split and repeat the
visual launch check. `run-as` is for the debuggable APK; it need not work with
release splits. A local split test does not verify Play delivery.

## Before production distribution

Review the permanent package ID, release version-code allocation, current
store target API and native-library alignment policies, shipping ABIs, and the
exact runtime's [redistribution requirements](UPSTREAM_SOURCES.md). Obtain
separate approval for signing and publishing with production credentials.
An update needs a consistent package ID and accepted signing lineage and a
higher version code. Test updates from a prior signed package (via the actual
distribution route) and confirm private data survives. A disposable debug
signature is not a production or upload credential.
