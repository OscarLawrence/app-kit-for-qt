# ADR 0004: Native development packaging for generated apps

**Status:** Implemented in Milestone 5; verified locally on Linux x86-64.
Hosted matrix execution is pending confirmation of the account's runner
allowance. The approved private repository has Actions enabled. See the
[Milestone 5.1 run procedure](../PLATFORM_SUPPORT.md#hosted-verification-approval-and-repository-needed).

**Decision:** Ship a single native CI workflow from the kit and copy it into
generated repositories and the installable skill. Build the generated app
from its vendored source snapshot. Run CTest and QML lint, perform a CMake
install, and render from both the stage and each distributable with the SDK
environment removed.

Use distro Qt and an Arch PKGBUILD on Linux. Generate a SHA-256 for a local
source tarball from the generated project's committed Git tree. On macOS and
Windows, use Qt's CMake deployment script for dynamically linked Qt and QML.
Use CPack DragNDrop and ZIP for development artifacts, and an app-owned NSIS
script for a per-user Windows installer. CPack's stock NSIS template requests
administrative privileges; the small app-owned script keeps the installer
under the user profile with a matching removal path.

**Constraints:** No release automation, signing identity or credentials.
Generated source includes the kit notices; redistribution requires a separate
audit of deployed Qt, its dependencies and the Windows runtime. Capture tests
use a clean process environment; they do not establish native desktop
integration or release readiness by themselves. See [platform support](../PLATFORM_SUPPORT.md).
