# ADR 0017: Qt App Kit name and licensing defaults

- **Status:** Accepted (2026-12-25). Replaces the naming plan in
  [ADR 0005](0005-app-kit-scope-and-naming.md).

## Name

The project is **Qt App Kit**, repository name `qt-app-kit`. The generator is
`tools/scaffold/qt-app-kit` and the agent skill is `make-qt-app`.

Renamed: display name, documentation, the generator, its staging-directory
prefix and the skill. `tools/scaffold/native-app-kit` remains and forwards to
the new tool. A previously installed `make-native-app` skill is self-contained
and keeps working; installing again adds `make-qt-app` beside it.

Kept on purpose, because changing them would break generated apps, installed
apps or stored data:

| Identifier | Used by |
|---|---|
| `dev.nativeappkit.*` app IDs, including the new-app default | Installs, desktop entries, settings |
| `Native App Kit` organization and `nativeappkit.dev` domain in Counter | Settings paths |
| `NativeAppKit.*` QML URIs | App imports |
| `third_party/native-app-kit/`, `NativeAppKit-LICENSE`, `NativeAppKit-manifest.json` | Generated projects and package checks |
| `project(NativeAppKit)`, `nak` namespace, `nak_*` targets, `NAK_*` options | App source and build scripts |
| Java package `dev.nativeappkit.kit`, `nativeappkit` log category | Android manifests, log filters |

Historical decisions, verification records and release notes keep the old names.

With the owner's approval, the GitHub repository and local directory were
renamed to `qt-app-kit` on 2026-12-25, keeping the history.

## Licensing defaults

- The kit's own code and templates stay MIT.
- A generated app does not inherit the kit's license or copyright holder. It
  starts as proprietary (`LicenseRef-Proprietary`) until the developer chooses;
  `--license mit` is offered. The vendored kit keeps its MIT notice.
- Generated apps link Qt dynamically under LGPL-3.0 and ship the notices and a
  release check. The check covers mechanical duties only and is not legal
  clearance.
