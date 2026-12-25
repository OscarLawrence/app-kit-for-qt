package scaffold

import (
	"archive/zip"
	"bytes"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"io/fs"
	"regexp"
	"slices"
)

// Paths of the pinned toolkit snapshot inside the embedded files.
const (
	SnapshotArchive  = "tools/scaffold/snapshot/kit.zip"
	SnapshotManifest = "tools/scaffold/snapshot/manifest.json"
)

var (
	VersionPattern = regexp.MustCompile(`^[0-9]+\.[0-9]+\.[0-9]+(?:-[A-Za-z0-9]+(?:[.-][A-Za-z0-9]+)*)?$`)
	commitPattern  = regexp.MustCompile(`^(?:[0-9a-f]{40}|[0-9a-f]{64})$`)
	memberPattern  = regexp.MustCompile(`^kit/(?:[A-Za-z0-9_]+/)*[A-Za-z0-9_]+\.[A-Za-z0-9_]+$`)
)

// Manifest describes a toolkit snapshot.
type Manifest struct {
	ArchiveSHA256 string            `json:"archive_sha256"`
	Commit        string            `json:"commit"`
	Files         map[string]string `json:"files"`
	Format        int               `json:"format"`
	Version       string            `json:"version"`
}

// SnapshotMember reports whether a path may be part of a snapshot.
func SnapshotMember(path string) bool {
	return path == "LICENSE" || memberPattern.MatchString(path)
}

// Digest returns the hexadecimal SHA-256 of data.
func Digest(data []byte) string {
	sum := sha256.Sum256(data)
	return hex.EncodeToString(sum[:])
}

// Snapshot is a verified toolkit snapshot.
type Snapshot struct {
	Manifest     Manifest
	ManifestData []byte
	Contents     map[string][]byte
}

// LoadSnapshot reads the snapshot and verifies every digest and path.
func LoadSnapshot(files fs.FS) (*Snapshot, error) {
	manifestData, err := fs.ReadFile(files, SnapshotManifest)
	if err != nil {
		return nil, err
	}
	archiveData, err := fs.ReadFile(files, SnapshotArchive)
	if err != nil {
		return nil, err
	}
	var manifest Manifest
	if err := json.Unmarshal(manifestData, &manifest); err != nil {
		return nil, fmt.Errorf("invalid toolkit snapshot metadata: %w", err)
	}
	if manifest.Format != 1 || !VersionPattern.MatchString(manifest.Version) ||
		!commitPattern.MatchString(manifest.Commit) {
		return nil, errors.New("invalid toolkit snapshot metadata")
	}
	if Digest(archiveData) != manifest.ArchiveSHA256 {
		return nil, errors.New("toolkit snapshot archive SHA-256 mismatch")
	}
	archive, err := zip.NewReader(bytes.NewReader(archiveData), int64(len(archiveData)))
	if err != nil {
		return nil, err
	}
	var names, expected []string
	for _, member := range archive.File {
		names = append(names, member.Name)
	}
	for name := range manifest.Files {
		expected = append(expected, name)
	}
	slices.Sort(names)
	slices.Sort(expected)
	_, license := manifest.Files["LICENSE"]
	_, cmake := manifest.Files["kit/CMakeLists.txt"]
	if !slices.Equal(names, expected) || !license || !cmake {
		return nil, errors.New("toolkit snapshot file list mismatch")
	}
	contents := map[string][]byte{}
	for _, member := range archive.File {
		if !SnapshotMember(member.Name) {
			return nil, fmt.Errorf("unsafe toolkit snapshot path: %q", member.Name)
		}
		reader, err := member.Open()
		if err != nil {
			return nil, err
		}
		data, err := io.ReadAll(reader)
		reader.Close()
		if err != nil {
			return nil, err
		}
		if Digest(data) != manifest.Files[member.Name] {
			return nil, fmt.Errorf("toolkit snapshot file SHA-256 mismatch: %s", member.Name)
		}
		contents[member.Name] = data
	}
	return &Snapshot{manifest, manifestData, contents}, nil
}
