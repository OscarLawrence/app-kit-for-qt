# ADR 0005: App Kit scope and pre-release naming

**Status:** Accepted for project scope and documentation in Milestone 5.1.
Naming is superseded by [ADR 0017](0017-qt-app-kit-name-and-licensing-defaults.md).

**Decision:** App Kit is the umbrella product for AI-first, compiled native app
development on Linux, macOS, Windows, Android and iOS. Native App Kit is the
existing desktop foundation. Retain modern C++, Qt 6, Qt Quick and QML, CMake,
Qt Test/CTest, versioned toolkit sources and native packaging. Share core
logic, design tokens and controls across platforms. Adapt app shells and
integrate OS services where the user workflow requires it. Omarchy remains
an optional, read-only Linux integration. Local-first is the default; apps
can add online APIs, authentication, cloud, sync and collaboration on demand.

Browser targets, web frontend frameworks (including React), WebAssembly,
QML-to-HTML/React transpilation, custom universal UI description languages,
game engines/toolkits and marketing site or landing-page generation are
outside the project. Qt's native stack already supplies the shared layer;
these additional targets would require a separate runtime or authoring stack
without improving the native baseline.

## Proposed coordinated naming migration

1. **Inventory before changing defaults.** Map commands and skills
   (`native-app-kit`, `make-native-app`), paths (`tools/scaffold`,
   `third_party/native-app-kit`, the repository), CMake targets/options,
   snapshot manifests, QML URIs and imports, default namespaces and IDs,
   application settings identities, package metadata and workflow references.
   Record which names are kit-owned tooling versus identities owned by apps.
2. **Choose canonical names with approval in pre-release.** Prefer changing
   branding and new tooling entry points first. Keep legacy CLI names as
   forwarding aliases if renamed, and support existing pinned source paths
   and QML imports or document an explicit versioned migration. Change the
   repository/remote only as an approved coordinated operation. Avoid issuing
   parallel toolkit trees or separate design systems just to carry a name.
3. **Keep installed apps upgradeable.** Preserve existing apps' bundle,
   desktop and installer IDs, settings organization/path and package
   identities by default. Treat any necessary identity change as an explicit
   app upgrade: map old data and registration, check OS/store update rules,
   and supply a tested recovery path. New default names must not rewrite
   existing source trees or data.
4. **Verify and document the cutover.** Test an existing generated app with
   unchanged pinned inputs, a deliberate dependency upgrade with existing
   preferences and documents, and a fresh project through the new tooling.
   Verify legacy entry points, packaging/update behavior on claimed
   platforms, source provenance and generated notices. Publish a compatibility
   and deprecation policy before dropping a legacy entry point.

No technical identifier changes are needed for Milestone 5.1.
