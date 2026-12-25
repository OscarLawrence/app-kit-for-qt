# ADR 0021: No Python in the codebase

- **Status:** Accepted (2026-12-25); implementation is part of
  [Milestone 16](../ROADMAP.md#16-unified-tooling--implemented-hosted-check-pending). Replaces the part
  of [ADR 0006](0006-standalone-go-cli.md) that kept packaging and CI helpers
  in Python.

## Decision

The repository and the projects it generates contain no Python source and no
inline Python, and need no Python installed to generate, build, test, package
or check an app.

| Work | Implementation |
|---|---|
| Generator, skill installer, snapshot verification | Go CLI |
| Kit maintenance (snapshot packing) and generator tests | Go |
| Helpers shipped in generated apps (package check, license check, mobile smoke) | CMake script mode (`cmake -P`) |
| Workflow steps | Shell and the runner's native tools |

Generated apps already require CMake, so their helpers add no toolchain and do
not depend on the App Kit CLI being installed.

## Consequences

- Building the CLI from a checkout needs Go. A distributed executable does not.
- Hosted workflows provision Qt through a pinned third-party action instead of
  installing `aqtinstall` with `pip`. The action may use Python internally.
- The old `tools/scaffold/` entry points are shell scripts that need Go.
- Apps generated earlier keep their own Python helpers, and previously
  installed skills keep working. Neither is migrated automatically.
- Historical decisions and verification records still mention Python.
