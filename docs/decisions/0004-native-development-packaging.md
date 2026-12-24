# ADR 0004: Native development packaging for generated apps

**Status:** Implemented in Milestone 5; verified locally and in hosted CI on
Linux x86-64. The third Qt 6.12.1 hosted run passed Linux and macOS, including
bundle startup and mounted-DMG launch/detach with the SDK path hidden. Windows
provisioned Qt and built, then failed its offscreen window test on a missing
font directory. See the [third hosted run](../DEVELOPMENT.md#third-hosted-run-and-windows-offscreen-font-fix).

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
