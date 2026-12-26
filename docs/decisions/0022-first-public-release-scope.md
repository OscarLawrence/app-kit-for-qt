# ADR 0022: Scope and version of the first public release

**Status:** Proposed in Milestone 17; the owner decides at release time.

**Decision:** Release version `0.1.0`: the tagged source and the CLI executables,
with no application binaries. Desktop generation is supported; Android and iOS
generation is experimental, and iOS device support is not claimed. It replaces
the unpublished `0.1.0-dev.1` candidate of
[ADR 0010](0010-desktop-development-candidate.md).

**Why:** Desktop generation is verified on three hosts. Device signing and
binary redistribution are unresolved and are not needed to use the kit. A 0.x
version leaves room to change CLI options and toolkit APIs.

**Consequences:** The M11 device, archive and TestFlight checks stay open until
iOS device support is claimed. Executables are unsigned.
