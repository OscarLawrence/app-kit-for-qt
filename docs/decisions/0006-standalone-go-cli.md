# ADR 0006: Standalone Go CLI

**Status:** Implemented in
[Milestone 16](../ROADMAP.md#16-unified-tooling--implemented-hosted-check-pending).
[ADR 0021](0021-no-python.md) replaces the scope that kept helpers in Python.

**Decision:** Distribute App Kit's project generator and agent skill installer
as a standalone CLI written in Go. Ship a single executable per supported
host platform with the templates and pinned toolkit snapshot embedded.

**Why:** Developers and coding agents can use the same executable to create
projects offline and install the skill without setting up a language runtime
or locating a source checkout. In exchange, App Kit will build, test and
distribute a binary for each supported host platform.

**Scope:** Go is for the developer CLI. Generated apps still use C++, Qt and
CMake. The existing Python generator and skill installer remain in use until
the replacement is ready; moving packaging or CI helpers off Python is outside
the initial CLI scope. Command names, flags and installation conventions are
deferred. The coordinated naming and compatibility policy remains in
[ADR 0017](0017-qt-app-kit-name-and-licensing-defaults.md).
