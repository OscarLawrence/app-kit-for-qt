// Command pack-snapshot refreshes the bundled toolkit snapshot from an explicit
// clean Git revision. Run it from the repository root:
//
//	go run ./cmd/pack-snapshot --ref <commit or tag> --version <version>
package main

import (
	"archive/zip"
	"bytes"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"hash/crc32"
	"os"
	"os/exec"
	"path/filepath"
	"slices"
	"strings"

	"github.com/OscarLawrence/app-kit-for-qt/internal/scaffold"
)

func git(source string, args ...string) ([]byte, error) {
	command := exec.Command("git", append([]string{"--no-replace-objects", "-C", source}, args...)...)
	command.Stderr = os.Stderr
	return command.Output()
}

// add stores a member uncompressed with the same metadata on every host.
func add(archive *zip.Writer, path string, data []byte) error {
	header := &zip.FileHeader{
		Name:               path,
		Method:             zip.Store,
		CreatorVersion:     3 << 8, // UNIX
		ExternalAttrs:      0o100644 << 16,
		ModifiedDate:       1<<5 | 1, // 1980-01-01
		CRC32:              crc32.ChecksumIEEE(data),
		CompressedSize64:   uint64(len(data)),
		UncompressedSize64: uint64(len(data)),
	}
	writer, err := archive.CreateRaw(header)
	if err != nil {
		return err
	}
	_, err = writer.Write(data)
	return err
}

func pack(source, destination, ref, version string) (string, error) {
	if !scaffold.VersionPattern.MatchString(version) {
		return "", errors.New("expected a version such as 0.1.0 or 0.1.0-git.7530b84")
	}
	if ref == "" {
		return "", errors.New("--ref is required")
	}
	status, err := git(source, "status", "--porcelain", "--untracked-files=all")
	if err != nil {
		return "", err
	}
	if len(status) != 0 {
		return "", errors.New("snapshot requires a clean working tree and index")
	}
	output, err := git(source, "rev-parse", "--verify", "--end-of-options", ref+"^{commit}")
	if err != nil {
		return "", err
	}
	commit := strings.TrimSpace(string(output))
	listing, err := git(source, "ls-tree", "-r", "-z", commit, "--", "LICENSE", "kit")
	if err != nil {
		return "", err
	}
	objects := map[string]string{}
	var paths []string
	for _, entry := range strings.Split(strings.TrimSuffix(string(listing), "\x00"), "\x00") {
		metadata, path, found := strings.Cut(entry, "\t")
		fields := strings.Fields(metadata)
		if !found || len(fields) != 3 || fields[0] != "100644" || fields[1] != "blob" {
			return "", fmt.Errorf("snapshot entry must be a regular source file: %q", entry)
		}
		if !scaffold.SnapshotMember(path) {
			return "", fmt.Errorf("unsafe toolkit snapshot path: %q", path)
		}
		objects[path] = fields[2]
		paths = append(paths, path)
	}
	slices.Sort(paths)
	if !slices.Contains(paths, "LICENSE") || !slices.Contains(paths, "kit/CMakeLists.txt") {
		return "", errors.New("revision does not contain the toolkit and license")
	}
	var blob bytes.Buffer
	archive := zip.NewWriter(&blob)
	manifest := scaffold.Manifest{Format: 1, Version: version, Commit: commit, Files: map[string]string{}}
	for _, path := range paths {
		data, err := git(source, "cat-file", "blob", objects[path])
		if err != nil {
			return "", err
		}
		manifest.Files[path] = scaffold.Digest(data)
		if err := add(archive, path, data); err != nil {
			return "", err
		}
	}
	if err := archive.Close(); err != nil {
		return "", err
	}
	manifest.ArchiveSHA256 = scaffold.Digest(blob.Bytes())
	metadata, err := json.MarshalIndent(manifest, "", "  ")
	if err != nil {
		return "", err
	}
	if err := os.MkdirAll(destination, 0o777); err != nil {
		return "", err
	}
	stage, err := os.MkdirTemp(destination, ".pack-")
	if err != nil {
		return "", err
	}
	defer os.RemoveAll(stage)
	outputs := []struct {
		name string
		data []byte
	}{{"kit.zip", blob.Bytes()}, {"manifest.json", append(metadata, '\n')}}
	for _, file := range outputs {
		if err := os.WriteFile(filepath.Join(stage, file.name), file.data, 0o666); err != nil {
			return "", err
		}
	}
	for _, file := range outputs {
		if err := os.Rename(filepath.Join(stage, file.name), filepath.Join(destination, file.name)); err != nil {
			return "", err
		}
	}
	return fmt.Sprintf("Wrote %s from %s (%d files)", version, commit, len(paths)), nil
}

func main() {
	version := flag.String("version", "", "snapshot version (required)")
	ref := flag.String("ref", "", "commit or release tag to read (required)")
	source := flag.String("source", ".", "clean Git checkout to read")
	destination := flag.String("output", filepath.Dir(scaffold.SnapshotArchive), "directory to write")
	flag.Parse()
	message, err := pack(*source, *destination, *ref, *version)
	if err != nil {
		fmt.Fprintf(os.Stderr, "pack-snapshot: %v\n", err)
		os.Exit(1)
	}
	fmt.Println(message)
}
