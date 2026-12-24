# ADR 0016: Stay with Qt

- **Status:** Accepted (2026-12-25).
- **Supersedes:** the framework question left open by
  [ADR 0015](0015-framework-licensing.md). [ADR 0001](0001-portable-qt-foundation.md)
  stays in force.

## Decision

Qt App Kit is built on C++, Qt and QML and is not migrated to another
framework. The [Flutter comparison](../FOCUS_COMPARISON.md) (Milestone 12.2)
is not run. The work is to finish and stabilize the kit, not to widen it.

The repository is self-contained. Using the kit or an app it generates requires
no account, hosted service, gateway, registration or network connection. Any
later integration with an external service must be optional and use a
documented external interface.

## Scope

Intended targets are Linux, macOS, Windows, Android and iOS. Documentation
separates intended, technically verified and distribution-ready targets
([platform support](../PLATFORM_SUPPORT.md)). Web applications and game
development stay out of scope.

## Consequences

Keeping Qt is a product decision. It does not settle the licensing questions in
ADR 0015: iOS has no demonstrated LGPL-compliant path and Android needs legal
review. Those targets stay build targets and are not recommended for public
distribution until answered. No commercial Qt license is required of users of
the kit, and none is purchased. See [licensing](../LICENSING.md).
