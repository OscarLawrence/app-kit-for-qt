# ADR 0002: Versioned source snapshots in generated repositories

**Status:** Accepted and implemented in Milestone 4.

**Decision:** Generate apps with a buildable kit source snapshot under `third_party/native-app-kit/`, consumed through `add_subdirectory` and stable CMake targets. The scaffold's distribution carries a kit source payload, identified by version and commit; record the source and artifact digest in a checked-in manifest, include required notices, and verify the snapshot when generating or updating. Ship only the files needed to build the kit, with no toolchain binaries, templates or examples. Pin release inputs; allow explicitly identified commit snapshots before the first release. Reject dirty development snapshots for reproducible generation. Updating replaces the snapshot deliberately and is reviewed in the generated app. Never overwrite manual app changes on regeneration.

| Option | Evaluation |
|---|---|
| Vendored snapshot | Offline build with Qt already installed; no fetch during configure and no unexplained local path. Larger app checkouts and explicit version updates. |
| CMake `FetchContent` with immutable reference | Convenient online, possible offline with pre-seeded cache, but network/cache provisioning becomes part of a first configure. Defer. |
| Git submodule | Precise commit, adds initialization, authenticated fetch and source-archive pitfalls. Defer. |
| Installable CMake package | Useful later for distro reuse; introduces Qt/compilation ABI combinations and installed QML import/deployment rules. Defer until usage warrants it. |

**Constraints:** Build the kit's C++ and QML modules into the app from source; use dynamically linked Qt where distributing community-license builds. Keep the vendored project safe as a CMake subdirectory: no global warning changes, no examples or kit tests unless explicitly enabled, and no conflicting install rules. App packages still need Qt runtime modules, QML imports, plugins and license materials. Source pinning and recorded SDK/toolchains give reproducible inputs; binary bit-for-bit reproducibility is not assumed.

**Acceptance:** Generate into an isolated directory and build/test a clean checkout with the original kit checkout inaccessible and no build-time network. Verify it contains all required files and notices. This is a gate for generating the reference apps.

**Implementation:** `tools/scaffold/snapshot/kit.zip` contains the exact regular
Git blobs from `kit/` plus `LICENSE`, packed in stable path order with fixed ZIP
metadata. `manifest.json` pins the commit and version, archive SHA-256 and
member SHA-256s. The generator verifies the complete payload before using it
and stores uncompressed sources and the manifest in each project. The installed
skill carries the same payload. This checks consistency with the trusted
distribution manifest; it does not authenticate a modified distribution.
Refresh the snapshot from a clean Git checkout and review the manifest and
underlying Git source diff. Update apps by reviewing a vendor-directory
replacement from a separate generated project. See the
[workflow and isolation results](../DEVELOPMENT.md#generator-and-snapshot-workflow).
