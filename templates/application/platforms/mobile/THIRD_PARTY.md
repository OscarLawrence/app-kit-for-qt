
## Android and iOS packages

Mobile packages carry Qt itself and include the notice texts (Android
`assets/licenses/`, iOS `licenses/`). `licensing/licensing.json` covers them only
as far as you keep it current: **`packaging/licenses.cmake` does not inspect APK,
AAB or iOS bundles**, the app does not show the notices, and there is no source
offer or relink material. Android also adds the NDK C++ runtime and AndroidX
libraries. Qt for iOS is linked statically, which has no resolved LGPL path for
proprietary distribution. Treat mobile builds as development builds.
