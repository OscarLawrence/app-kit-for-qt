# ADR 0011: Android Counter build and packaging

**Status:** Accepted and verified in Milestone 10. Both native ABIs
cross-built and packaged; the debug APK passed lifecycle and persistence
checks on API 36 x86-64 (emulator ANGLE) and API 34 ARM64 (physical).
Local AAB split installation and launch passed on the emulator. See the
[workflow](../ANDROID.md) and [evidence](../DEVELOPMENT.md#milestone-10-verification).

**Decision:** Use the matching Qt 6.12.1 host, ARM64 and x86-64 SDKs with
Qt's supported NDK r30 and JDK 21. Keep the Qt Android toolchain in its own
CMake preset and use Qt's multi-ABI APK and AAB targets. Use API 28 as the
native and manifest floor and API 36 for the compile and target SDK. The
desktop counter, generator snapshot and development source candidate keep
their existing entry points and versioning.

Use the same compiled `NativeAppKit.Counter` and `NativeAppKit.Controls` QML
modules, SVG and typed Counter backend. Android selects a small entry point
that loads the kit preferences, system palette and UI language without
desktop capture options or Omarchy. It saves the small tally using checked
`QSettings` writes to the app's private config directory on each change.
Resume keeps the live instance if Android retains the process; a new
process initializes from the last saved count. The window drops its desktop
size constraints and keyboard hint on Android.

Package identity is `dev.nativeappkit.Counter` with version code `1`. The
normal Release preset produces unsigned development artifacts. A separate
debug deployment or a local split set can use a disposable debug key with
approval. Production signature, update lineage, device/API coverage and
binary redistribution are distinct release gates.

**Alternatives:** Keep one Android ABI per package, or add a custom Gradle
project or Java activity. Qt's multi-ABI deployment lets an emulator and
physical device exercise the same package and QML modules. Qt's packaged
activity suffices for this probe. Shared lifecycle and adaptive UI services
can follow evidence from the two mobile platforms.
