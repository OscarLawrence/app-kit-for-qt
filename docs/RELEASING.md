# Releasing

Publishing, signing, pushing and hosted runs need the owner's approval.

## Versioning

The project and its CLI use [Semantic Versioning](https://semver.org/) with Git
tags `vMAJOR.MINOR.PATCH`. Before 1.0, a minor version may change CLI options,
generated layout or toolkit APIs; a patch version does not. Every such change
is listed under **Changed** or **Removed** in the [changelog](../CHANGELOG.md).

The toolkit snapshot has its own version (`0.1.0-git.<commit>`), printed by
`app-kit-for-qt version`. Generated apps own their source and version. A new
release never modifies an existing app.

## What a release contains

The tagged source and the files that `tools/build-cli.sh` writes: the three CLI
executables, their notices and `SHA256SUMS`. No application binaries and no Qt.
The checksums detect corruption; the executables are not signed or notarized.

## Procedure

1. Date the version in the changelog and update the
   [release notes](RELEASE_NOTES.md), [platform support](PLATFORM_SUPPORT.md) and
   [licensing](LICENSING.md) status.
2. From a clean checkout run `go test ./...`, the
   [desktop baseline](DEVELOPMENT.md#app-kit-desktop-workflow) and, for each
   reference app, the `package` preset, tests, lint and stage check.
3. If `kit/` or `LICENSE` changed, refresh the snapshot and the reference apps'
   vendored copies ([workflow](DEVELOPMENT.md#generator-and-snapshot-workflow)).
4. With approval, push and require `build.yml` to pass on all three hosts. Run
   `cli.yml` and `reference-apps.yml`. The three `cli.yml` logs must show the
   same checksums.
5. Tag, then build from the tag with the Go version that `cli.yml` printed:

   ```sh
   git tag -a v0.1.0 -m "App Kit for Qt 0.1.0"
   tools/build-cli.sh out/dist v0.1.0
   ```

   The same commit, version argument and Go toolchain give identical bytes.
   Compare a second build in a fresh clone before uploading.
6. With approval, push the tag and create the GitHub release from `out/dist`.
   Release assets have no directories, so upload the three executables,
   `SHA256SUMS` and the notices as one archive:

   ```sh
   tar -czf out/notices.tar.gz -C out/dist notices
   ```

## Fixing a bad release

Do not move a tag or replace a release file. Mark the release as withdrawn in
its description and publish a new patch version.
