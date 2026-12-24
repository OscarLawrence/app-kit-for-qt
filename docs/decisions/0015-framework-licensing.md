# ADR 0015: Framework licensing and evaluation

- **Status:** Superseded on the framework question by
  [ADR 0016](0016-stay-with-qt.md) (2026-12-25). The findings below remain the
  record of the evaluation as of 2026-12-24.
- **Relates to:** [ADR 0001](0001-portable-qt-foundation.md), which stays in
  force; [Qt licensing audit](../QT_LICENSING_AUDIT.md);
  [Focus comparison plan](../FOCUS_COMPARISON.md).

This is a technical evaluation, not legal advice. **[Legal]** marks questions
for a qualified lawyer.

## Context

App Kit must let independent developers build and sell proprietary or
open-source native apps on Linux, macOS, Windows, Android and iOS without a
mandatory paid framework license. It also considers releases that carry
metadata and are distributed by a separate service; this repository contains no
specification for one.

## Findings: Qt

- App Kit uses only modules available under LGPLv3 (full inventory in the
  audit). No GPL-only module was found in the inspected payloads.
- Linux, macOS and Windows direct downloads have a workable LGPL route with
  notices, source hosting and library replacement. None has been
  demonstrated on a release package.
- Android is plausible but needs a demonstrated rebuild and legal review.
- iOS has **no demonstrated compliant path**: Qt is linked statically, so a
  publisher would have to ship relinkable application object code, and
  compatibility with Apple's terms is unresolved **[Legal]**.
- Commercial Qt resolves this but is paid, per developer, and cannot be
  assumed to apply retroactively to open-source work.
- Every publisher inherits these duties. That burden exists even where
  compliance is achievable.

Qt therefore does not currently meet the requirement **with confidence** on
iOS, and to a lesser degree Android. It has not been shown to fail it.

## Release automation

A release pipeline can cover the mechanical duties. Proposed release
manifest fields:

| Field | Purpose |
|---|---|
| Publisher, app ID, version, app license and EULA | Who conveys what, on which terms |
| Framework, exact version, toolchain, target, ABI | Reproduce the build |
| File list with SHA-256, component, SPDX expression, linkage | Inventory and gate |
| Notice bundle hash | 4a–4c |
| Source artifact URLs, hashes, retention date | GPLv3 section 6 |
| Relink kit URL, hash, instructions | 4d |
| Modifications to the framework (yes/no, patch hashes) | Source completeness |
| Distribution channels and policy version | Store-specific review |
| Reviewer, date, open exceptions | Human sign-off |

Automatable: generating inventories and SBOMs; mapping known files; failing
on unmapped or forbidden components; bundling notices and texts; in-app
license screen; hosting and checking source archives; producing relink kits;
a desktop library-replacement smoke test; keeping records per release.

A distribution service serving binaries would itself convey them **[Legal]**, so it needs
matching source access, retention after a publisher leaves, and store terms
that add no restriction on the LGPL rights.

### What automation cannot solve

- Whether LGPL obligations are met for a given store, signing and
  installation model, including Installation Information.
- Compatibility with Apple, Google and Microsoft terms, which also change.
- Whether shipping app object files is acceptable to a publisher.
- A publisher's EULA, DRM or anti-tamper choices that restrict modification.
- Honest declaration of framework patches and added dependencies.
- Keeping the source offer alive: an organizational and financial commitment.
- Who is liable: publisher, distribution service or both.
- Commercial license purchase and open-source-to-commercial transition.
- Patents (codecs and similar), trademarks and export rules, under any
  framework.

## Alternatives

| | Qt (current) | Flutter | Avalonia | Slint |
|---|---|---|---|---|
| Framework license | LGPL-3.0 / GPL / commercial | [BSD-3-Clause](https://github.com/flutter/flutter/blob/master/LICENSE) | [MIT](https://github.com/AvaloniaUI/Avalonia/blob/master/licence.md) | GPL-3.0 / [royalty-free 2.0](https://github.com/slint-ui/slint/blob/master/LICENSES/LicenseRef-Slint-Royalty-free-2.0.md) / commercial |
| Five targets | Yes | Yes, [first party](https://docs.flutter.dev/reference/supported-platforms) | Yes, [tiered](https://docs.avaloniaui.net/docs/supported-platforms) | Not evaluated |
| Language | C++ and QML | Dart (AOT) | C# (.NET 10; JIT or Native AOT) | — |
| Proprietary static/iOS | Problematic | Notices only for the framework | Notices only for the framework | Restricted |

### Flutter

- Permissive framework; duties are mainly notices, which its license
  registry can surface in the app. Engine third-party code and every plugin
  still need inventory.
- Linux requires GTK 3 (LGPL), normally from the system. A package that
  bundles GTK takes on LGPL duties again.
- Renders its own widgets rather than native controls.
- Notifications and file selection come from plugins, each with its own
  license and maintenance risk.
- Multi-window support is reported as experimental.
- The `flutter` tool has analytics that the kit's setup should disable.

### Avalonia

- MIT framework and .NET. Some IDE tools and components are paid; building
  apps does not require them.
- Build-time [telemetry](https://github.com/AvaloniaUI/Avalonia.BuildServices)
  runs by default; opting out does not work when only a Community or Trial
  license is present.
- Native Wayland is opt-in and early. Recent upstream issues report Linux
  screen reader gaps (issues 22696 and 22697). Verify on the current release.
- [Native AOT](https://learn.microsoft.com/en-us/dotnet/core/deploying/native-aot/)
  is experimental on Android, so Android would use the managed runtime.

### Slint

Excluded from prototyping. The royalty-free license says it "does not permit
the distribution of Application that exposes the APIs, in part or in total,
of the Software", excludes embedded systems and requires attribution. App Kit
is a toolkit that wraps framework APIs for other developers, and integrations
may expose extension surfaces. GPL-3.0 does not allow proprietary apps. **[Legal]**
Whether a source-template toolkit falls under the restriction could be asked
of the vendor; do not rely on the royalty-free license without a written
answer.

## What a migration could keep

Measured on the working tree: nearly all C++ and QML depends on Qt. C++ that
uses Qt types still carries Qt's license, so calling it from Dart or C#
would not help.

| Keep | Adapt | Replace |
|---|---|---|
| Architecture principles, ADR history, product scope | Design token values and layout rules | QML components and app UI |
| Test scenarios and expected behavior | Android notification Java (no Qt imports); iOS notification code | C++ core, state and persistence |
| Swift UI test approach, CI job structure | Desktop entry, plists, manifests, icons, installers | CMake, Qt deployment, snapshot contents |
| Attribution and audit process | Scaffold generator mechanics | Qt Test suites |

User data must survive: settings are Qt `QSettings` INI files and apps use
app-scoped paths. A replacement needs a reader and tests for existing data.

Both alternatives also conflict with the current engineering rule (C++20 and
Qt 6, C++ owns state). Adopting one means revising `AGENTS.md` and ADR 0001.
.NET adds a managed runtime; Dart adds the Dart runtime. Neither is a browser
runtime.

## Recommendation

1. **Do not migrate now.** Qt stays the implementation.
2. Get a focused legal opinion on the questions below. It may show Qt is
   acceptable, at far lower cost than a rewrite.
3. In parallel, build the [Flutter Focus comparison](../FOCUS_COMPARISON.md)
   as an isolated experiment. Flutter is the most promising alternative: BSD
   license, first-party support for all five targets and ahead-of-time
   compilation. This ranking comes from documentation; nothing was built or
   measured. Avalonia is second, on current Linux accessibility and Wayland
   maturity and build telemetry.
4. Milestone 12 is in progress: its hosted iOS Simulator run and ARM64 phone
   check remain. Finishing them is bounded work and gives the comparison a
   better Qt mobile reference. Further Qt-only mobile work (Milestone 13
   onward) is what a migration would discard, so decide before starting it.
5. Before any public Qt binary release, implement notices, source hosting,
   payload trimming and the release gate.

Decide after the comparison and the legal answers: keep Qt if counsel
accepts the iOS and Android paths and publishers can bear them; move if not
and the alternative passes the comparison gates.

## Open legal questions

1. Can a proprietary app with statically linked LGPL Qt be distributed
   through the App Store if object files and instructions are provided?
2. Do Apple's current standard or custom EULA and Developer Program terms
   impose restrictions that LGPLv3 forbids?
3. Does LGPLv3 4e require Installation Information from a developer who
   distributes only an app, on iOS or Android?
4. Do bundled, replaceable desktop libraries satisfy 4d1, or is 4d0 material
   needed?
5. Is Play App Signing or MSIX signing compatible with the relinking right?
6. Who conveys the binary when a distribution service distributes it, and who must host
   source for how long?
7. Does Slint's API-exposure limitation reach a template toolkit?
