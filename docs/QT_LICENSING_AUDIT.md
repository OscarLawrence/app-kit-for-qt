# Qt licensing audit (Milestone 12.1)

Audit date: 2026-12-24. Decision and recommendation:
[ADR 0015](decisions/0015-framework-licensing.md).

This is a technical review, **not legal advice**. Statements marked
**[Legal]** are interpretations that need review by a qualified lawyer.
Everything else is an observation from the build, the Qt SBOM or a quoted
source.

The payload inventory reflects the Milestone 12 work (in progress, committed
as `5b5c556`). Repeat it for each release.

**Update 2026-12-25:** generated desktop apps now ship notices and license
texts and include an inventory, SBOM and release check, which narrows gaps 1,
2 and 5 below. Source hosting, payload trimming, relink material and mobile
support remain open. [Licensing](LICENSING.md) has the current readiness and the
framework decision is in [ADR 0016](decisions/0016-stay-with-qt.md). The text
below records the audit as made.

## Evidence used

| Evidence | Location |
|---|---|
| Linux linkage | `ldd` on `out/build/dev-make` Counter and Probe, Qt 6.12.1 (distro packages) |
| Android payload | `out/m10/packages/counter-debug.apk.contents`; M12 Probe release APK under `out/build/android/` |
| Android licenses | Qt SBOM in `out/m10/qt-sdk/6.12.1/android_arm64_v8a/sbom/` |
| Windows payload | `out/m9/final-hosted/evidence.txt` (run 51631512068, generated probe) |
| macOS payload | Native `otool -L` summary in [upstream sources](UPSTREAM_SOURCES.md#development-artifact-audit); **partial**, the mounted bundle was not fully listed |
| iOS payload | **Not inventoried.** No link map was retained |
| License texts | The `qt6-base` package license directory (GPL-3.0, LGPL-3.0) |

`out/` is ignored by Git, so these files exist only on the development host.

## Qt components in use

| Component | Used by | Shipped |
|---|---|---|
| Core, Gui, Qml, QmlModels, QmlMeta, QmlWorkerScript, Network, OpenGL | All apps | Yes (Linux: from the system) |
| Quick, QuickTemplates2, QuickControls2 (Basic, Impl), QuickLayouts | All apps | Yes |
| QuickShapes | Pulled in by QML imports | Android, Windows, macOS |
| QuickDialogs2 (and its QML/QuickImpl parts) | Markdown, Image Converter, mobile probe | Yes |
| Concurrent | Markdown, Image Converter, mobile probe | Yes |
| Svg, SVG image and icon plugins | All apps | Yes |
| DBus | Focus notifications (Linux); also linked transitively by Qt Gui on Linux | System library |
| Test | Test executables | No |
| Qt Android Java bindings (compiled into `classes*.dex`) | Android | Yes |
| QtEntryPoint | iOS, Windows | Yes (static) |
| moc, rcc, qmlcachegen, lrelease, deploy tools | Build | No |

Deployed plugins beyond what the apps call:

- **Android:** `qoffscreen`, twelve `qmldbg_*` debugging plugins,
  `qopensslbackend` TLS (OpenSSL itself is not bundled) and Android network
  information, plus GIF, ICO and JPEG image plugins.
- **Windows:** `qmldbg_*` debugging plugins, TLS, `qnetworklistmanager`,
  `qtuiotouchplugin` and extra image plugins.

These should be trimmed from release payloads. That reduces size and the
notice list; it does not change which license applies.

## Licenses (from the SBOM)

- Every Qt library and runtime plugin that could be matched in the Android
  SBOM is `LicenseRef-Qt-Commercial OR LGPL-3.0-only OR GPL-2.0-only OR
  GPL-3.0-only`. Platform and `qmldbg`/TLS plugin file names were not matched
  automatically; they come from qtbase and qtdeclarative but need an explicit
  mapping in release tooling.
- No module on Qt's [GPL-only list](https://doc.qt.io/qt-6/licensing.html)
  appears in the Android Probe APK or the Windows listing. Keep it that way:
  Virtual Keyboard, Quick 3D, Graphs, Qml Compiler, Network Authorization,
  Lottie, MQTT, HTTP Server, GRPC, CoAP, Quick Timeline, Canvas Painter and
  Wayland Compositor are GPL-only or commercial.
- Build tools are commercial or GPL-3.0 with the Qt GPL exception. Do not
  ship them.

Third-party code inside Qt needs its own notices. From the qtbase and
qtdeclarative Android SBOMs, the candidates include:

| License | Components |
|---|---|
| FreeType License (or GPL-2.0) | FreeType, grayraster |
| MIT and similar | HarfBuzz, md4c, tinycbor, Vulkan Memory Allocator, Yoga, forkfd |
| BSD | PCRE2, double-conversion, easing curves, masm (QML), others |
| IJG and BSD-3-Clause | libjpeg-turbo |
| libpng, Zlib | libpng, zlib |
| Unicode-3.0 | UCD and CLDR data |
| Apache-2.0 | Tika MIME data, emoji segmenter |
| **MPL-2.0** | Public Suffix List data in Qt Network (file-level copyleft: offer that file's source) |

The SBOM lists what may be compiled in for a build, not what a specific
binary contains. Release tooling must map per target SDK, and a person should
review the first mapping.

Non-Qt runtime files also need a separate inventory: MSVC runtime,
`d3dcompiler_47`, `dxcompiler`, `dxil`, `opengl32sw` and NSIS stubs on
Windows; `libc++_shared`, AndroidX and Kotlin libraries on Android.

## LGPLv3 requirements

Section 4 (Combined Works) applies to each distributed app:

| Requirement | Summary | Automatable |
|---|---|---|
| 4 (lead) | App terms must not restrict modifying Qt's portion or reverse engineering to debug those changes | Template EULA clause; adequacy is **[Legal]** |
| 4a, 4c | Prominent notice; Qt copyright shown if the app shows copyright notices | Yes |
| 4b | Ship GPLv3 and LGPLv3 texts | Yes |
| 4d0 | Provide Qt source and the application's object code or source so the user can relink | Mostly |
| 4d1 | Or use a shared library already on the user's system, working with an interface-compatible modified Qt | Yes where the platform allows |
| 4e | Installation Information, only where GPLv3 section 6 would require it | **[Legal]** |

The distributor also conveys Qt's object code and must supply its
Corresponding Source under GPLv3 section 6 (for example 6d: equivalent access
from the same place, kept available as long as needed). Qt's
[FAQ](https://www.qt.io/faq/qt-open-source-licensing) says a link to the
source provided by the Qt Project is not sufficient.

About 4e: GPLv3 section 6 requires Installation Information when object code
is conveyed in or for a consumer device **"as part of a transaction in which
the right of possession and use of the User Product is transferred"**. An
independent developer distributing an app does not normally transfer the
phone or computer. **[Legal]** This suggests 4e often does not apply to
app-only distribution, and does apply to device makers. Qt's FAQ states that
the user needs to be able to run the relinked binary on its intended target
device. Treat the question as open.

## Linking choices

| | Dynamic | Static |
|---|---|---|
| Relinking | User replaces the library (4d1, or a documented 4d0 variant when the copy is bundled) | Ship application object files or source, link inputs and instructions (4d0) |
| Closed-source app | Practical | Possible in principle; exposes object code to every recipient. **[Legal]** |
| Qt source offer | Required when you convey Qt | Required |

A bundled private copy of Qt is not "a copy already present on the user's
computer system". **[Legal]** Whether replaceable bundled libraries satisfy
4d1, or need 4d0 material as well, should be confirmed. Shipping the relink
material either way is the conservative option.

## Per platform

| Platform | Current packaging | Technical path | Open questions | Assessment |
|---|---|---|---|---|
| Linux | System Qt; stage and Arch package | 4d1 with the system library. Notices and texts in `share/licenses`. An AppImage or Flatpak that bundles Qt would convey it and need the source and relink material | Source duty when Qt comes only from the distro | Achievable |
| macOS | Qt frameworks and plugins inside `.app`, unsigned DMG | Replace frameworks and re-sign ad hoc. Hardened runtime with library validation rejects replaced libraries unless disabled by entitlement | Notarized releases: test replacement and re-signing on a clean Mac. Mac App Store terms **[Legal]** | Achievable for direct download; untested |
| Windows | App-local DLLs, ZIP and NSIS | Replace DLLs; no signature check by default. Do not add integrity checks that block this | Microsoft Store packaging (MSIX is signed and not user-editable) **[Legal]** | Achievable for direct download; untested |
| Android | Qt `.so` in APK/AAB, Qt Java classes in dex | Ship relink material; user rebuilds and signs with their own key and sideloads. Dex classes cannot be swapped as a shared library | Play App Signing and store terms; installing over the store copy needs uninstalling it (data loss); 4e **[Legal]** | Plausible; needs legal review and a demonstrated rebuild |
| iOS | Static Qt in the app | 4d0 only: Qt source, app object files, project and instructions; user signs with their own Apple account and provisioning | App Store and Developer Program terms; free provisioning limits; 4e; whether publishers accept shipping object files **[Legal]** | **No demonstrated compliant path** |

For iOS, Apple's
[standard EULA](https://www.apple.com/legal/internet-services/itunes/dev/stdeula/)
restricts reverse engineering and modification but excepts what the licenses
of included open-source components permit. The Developer Program License
Agreement also contains FOSS conditions; read the current text, which was
not reviewed here. Neither settles LGPL compatibility. Qt states that its
commercial license is compatible with the leading app stores and that each
store's terms "may or may not be compatible" with open-source licensing. No
Qt for iOS shared build was tested or confirmed as supported.

An earlier revision of this audit said a commercial license is *required* for
iOS. That is stronger than the evidence: it is a risk-based recommendation,
not an established legal fact.

## Commercial Qt

Commercial terms replace the LGPL obligations for Qt (third-party notices
remain). Per the
[commercial FAQ](https://www.qt.io/faq/qt-commercial-licensing): licenses are
per developer, including test automation staff. Qt's open-source FAQ says
open-source and commercial development cannot be mixed, and that moving an
existing open-source code base to commercial terms is arranged with Qt. A
developer who starts with App Kit under LGPL and later wants commercial iOS
terms cannot assume an automatic switch.

This conflicts with App Kit's requirement that no paid framework license be
mandatory, if iOS has no acceptable LGPL path.

## Gaps in the repository

1. No package ships the Qt notice, license texts, third-party notices,
   source offer or relink instructions.
2. No file-to-license inventory or release gate exists. macOS is partial,
   iOS is missing.
3. No project-controlled Qt source hosting.
4. Release payloads carry debugging and unused plugins.
5. `templates/application/THIRD_PARTY.md` leaves compliance to the developer.

No development artifact in this repository has been publicly distributed.

## Repeating the audit

1. Pin the Qt version; keep its source archives and SBOMs.
2. List every file in each final package (`ldd`, `otool -L`, `dumpbin`,
   `unzip -Z1`, the iOS link map, the Gradle dependency report).
3. Map each file to a license; fail on anything unmapped or GPL-only.
4. Check the package for notices and texts, and check the hosted source.
5. In a clean environment, rebuild or replace Qt using only the shipped
   instructions and run the app.
6. Record hashes, versions and results with the release.
