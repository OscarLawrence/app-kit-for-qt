# Licensing

Practical guidance for people who build and distribute apps with App Kit for Qt.
**This is not legal advice**, and nothing here or in the tooling makes an app
automatically compliant. The detailed analysis is in the
[Qt licensing audit](QT_LICENSING_AUDIT.md).

## What the kit's license permits

App Kit for Qt's own code, templates, skill, documentation and placeholder icons
are under the [MIT license](../LICENSE). You may use, change, sell and
redistribute them, including inside proprietary apps, if you keep the copyright
and permission notice with copies of the kit's code.

MIT covers the kit only. It does not cover Qt, other dependencies or the SDKs.

## Your app's license

A generated app is yours and does not inherit the kit's license. Choose when
you generate it:

```sh
tools/scaffold/app-kit-for-qt new sample-tool --display-name "Sample Tool" \
  --license mit --copyright-holder "Your Name"
```

The default is `--license proprietary` (all rights reserved). For another
license, replace `LICENSE`, set `app_license` in `licensing/licensing.json` to
its SPDX identifier and update `license=` in the Arch PKGBUILD. The vendored
toolkit in `third_party/` keeps its MIT notice whichever you choose.

| | Open-source app | Proprietary app |
|---|---|---|
| Qt under LGPLv3 | Your license must be compatible with LGPLv3 and GPLv3 | Possible with dynamic linking if users can replace Qt. Your terms must allow modifying Qt and reverse engineering to debug that |
| GPL-only Qt modules | Only if your app is distributed under compatible GPL terms. The kit's check rejects them | Not allowed without a commercial Qt license |
| Static linking (iOS) | Source availability makes relinking straightforward; store terms remain | You would have to supply object files or source to relink. Unresolved |

A commercial Qt license is an alternative from The Qt Company. The kit does not
require one. Qt's [open-source FAQ](https://www.qt.io/faq/qt-open-source-licensing)
limits moving a project from open-source to commercial terms, so ask them early
if you might need it.

## What you are responsible for

If you hand an app package to someone, you are its distributor.

- Ship the notices and license texts, and show the Qt notice where your app
  shows copyright information (for example an About view).
- When your package contains Qt, offer the source of exactly that Qt from a
  place **you control**. Qt's FAQ says a link to the Qt Project is not enough.
  Keep it available as long as the license requires.
- Let users replace Qt and run the result. Do not add integrity checks, DRM or
  terms that block it.
- Include the notices for third-party code inside Qt and for every library,
  font, icon and asset you add.
- Accept each SDK and store agreement yourself, and follow runtime
  redistribution terms such as Microsoft's
  [Visual C++ redistribution rules](https://learn.microsoft.com/en-us/cpp/windows/redistributing-visual-cpp-files),
  which limit redistribution to licensed Visual Studio users.
- Consider patents, trademarks and export rules. The kit checks none of them.

## What the kit automates

Applies to newly generated desktop apps.

| Automated | Still yours |
|---|---|
| App license file with your choice and name | Deciding the license |
| Qt notice, LGPLv3 and GPLv3 texts and toolkit notice in packages | Showing notices in the app |
| Package inventory, Qt version and linked module list, SPDX 2.3 SBOM | Libraries compiled into a binary, and QML plugins loaded from the system |
| Failure on unknown files and GPL-only Qt modules | Reading each license, declaring your additions |
| `--release` gate for holder name, debugging files, source URL, Qt third-party notices and Microsoft runtimes | Hosting source, checking the URL, legal review |

`cmake -P packaging/licenses.cmake -- check <package root> --release` is described in
the generated `THIRD_PARTY.md`. The stage check in CI and the Arch recipe run
the non-release form. The kit does not remove Windows or macOS debugging
plugins yet; `--release` fails while they are present.

Generated Android and iOS packages include the notice texts, but the check does
not inspect them. The reference apps have this tooling for their desktop packages. Their Android
and iOS builds, and the other mobile examples, do not.

## Inventory

| Part | License | Shipped in apps |
|---|---|---|
| Kit code, templates, icons | MIT | Toolkit code yes; generator no |
| Qt runtime modules and plugins (list in the [audit](QT_LICENSING_AUDIT.md#qt-components-in-use)) | LGPL-3.0 chosen; GPL and commercial also offered | Windows, macOS, Android, iOS: yes. Linux system packages: no |
| Third-party code within Qt | Various, including MPL-2.0 data | With Qt |
| Fonts | None bundled | — |
| Linux system libraries | Their own | No; listed in the SBOM comment |
| MSVC and Direct3D runtimes | Microsoft terms | Windows |
| Android C++ runtime, AndroidX, Kotlin | NDK notices; Apache-2.0 | Android |
| NSIS installer stub | zlib/libpng and others ([NSIS license](https://nsis.sourceforge.io/License)) | Windows installer |
| CMake, Ninja, Make, compilers, Go, aqtinstall, XcodeGen, CI actions, Qt Test and Qt build tools | Their own | No, development only |

No Qt source is modified. No upstream source or assets are imported
([provenance](UPSTREAM_SOURCES.md)).

## Readiness by platform

Status for 0.2.0 on 2026-12-26. Nothing in licensing changed since 0.1.0.
"Addressed" means technically handled by the tooling, not legally cleared.

| Platform | Builds | Tested on target | Artifact inspected | Licensing addressed | Legal review | Public distribution |
|---|---|---|---|---|---|---|
| Linux x86-64, system Qt | Yes | Yes | Yes: Arch package and stage | Notices, inventory, SBOM | Advisable for proprietary sales | Not published: releases contain no app binaries |
| Windows x86-64 | Yes (hosted) | Hosted runner only | Yes: stage, ZIP and installed payload pass the check; 12 debugging plugins | Notices and gate; no source hosting, trimming or replacement test | Needed | Not recommended |
| macOS arm64 | Yes (hosted) | Hosted runner only | Yes: stage and DMG bundle pass the check | As Windows; unsigned, not notarized | Needed | Not recommended |
| Android | Yes (examples) | Emulator and one phone | Yes, earlier development APK | Not addressed: no generator support, debugging plugins present, no relink kit | Needed | Not recommended |
| iOS | Simulator and unsigned device build | Simulator only | No | Not addressed: static Qt, no relink path | Needed | Not recommended |

AppImage, Flatpak or any other Linux package that bundles Qt conveys Qt and is
treated like the Windows row.

## Open questions

The full list is at the end of
[ADR 0015](decisions/0015-framework-licensing.md#open-legal-questions). In
short: the App Store with statically linked Qt; whether installation information
is owed for app-only mobile distribution; bundled desktop libraries versus
supplying relink material; and Play App Signing or MSIX signing.

## When to get legal advice

Before selling a proprietary app, publishing through an app store, linking Qt
statically, modifying Qt, using a GPL-only module, or distributing on behalf of
others.

## Sources

Checked 2026-12-25; terms change, so check again for each release.

- [Qt 6.12 licensing](https://doc.qt.io/qt-6/licensing.html) and
  [LGPL obligations](https://www.qt.io/licensing/open-source-lgpl-obligations).
  Qt states that some store rules may conflict with the LGPL.
- [Apple standard EULA](https://www.apple.com/legal/internet-services/itunes/dev/stdeula/):
  restricts reverse engineering and modification except as open-source license
  terms permit.
- [Apple Developer Program License Agreement](https://developer.apple.com/support/terms/apple-developer-program-license-agreement/),
  section 3.3.4(A)(v): requires complying with FOSS terms and forbids use that
  would subject Apple software to them. Only that part was read.
- [Google Play Developer Distribution Agreement](https://play.google/developer-distribution-agreement.html)
  (effective 2025-09-15, read in a German rendering): the developer needs the
  rights to third-party material, and the agreement takes precedence over the
  developer's EULA. App signing terms were not reviewed.
- Microsoft Store terms were not reviewed.

## CLI executables

The `app-kit-for-qt` executables contain the Go runtime and standard library and
`golang.org/x/sys` (both BSD-3-Clause), the MIT templates and toolkit snapshot,
and the GPL and LGPL license texts that generated apps ship. `tools/build-cli.sh`
writes the notices and checksums beside them; distribute them together.
