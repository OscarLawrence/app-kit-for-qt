#!/bin/sh
# Builds the distributable CLI executables with their license notices and
# checksums into out/dist (or the directory given as the first argument).
#   tools/build-cli.sh [output] [version]
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$root"
output=${1:-out/dist}
version=${2:-$(git describe --tags --always --dirty)}
if [ -e "$output" ]; then
    echo "build-cli: $output already exists" >&2
    exit 1
fi
go run ./cmd/app-kit-for-qt verify-snapshot
mkdir -p "$output/notices"
for target in linux/amd64 darwin/arm64 windows/amd64; do
    os=${target%/*}
    arch=${target#*/}
    suffix=
    if [ "$os" = windows ]; then suffix=.exe; fi
    CGO_ENABLED=0 GOOS=$os GOARCH=$arch go build -trimpath -buildvcs=false \
        -ldflags "-s -w -X main.version=$version" \
        -o "$output/app-kit-for-qt-$os-$arch$suffix" ./cmd/app-kit-for-qt
done
cp LICENSE "$output/notices/app-kit-for-qt-LICENSE"
cp "$(go env GOROOT)/LICENSE" "$output/notices/go-LICENSE"
cp "$(go list -m -f '{{.Dir}}' golang.org/x/sys)/LICENSE" "$output/notices/golang.org-x-sys-LICENSE"
(cd "$output" && sha256sum app-kit-for-qt-* notices/* >SHA256SUMS)
echo "$output"
