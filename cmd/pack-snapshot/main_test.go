package main

import (
	"os"
	"path/filepath"
	"testing"

	"github.com/OscarLawrence/app-kit-for-qt/internal/scaffold"
)

func TestPack(t *testing.T) {
	work := t.TempDir()
	source, destination := filepath.Join(work, "source"), filepath.Join(work, "tools/scaffold/snapshot")
	write := func(path, text string) {
		t.Helper()
		path = filepath.Join(source, path)
		if err := os.MkdirAll(filepath.Dir(path), 0o777); err != nil {
			t.Fatal(err)
		}
		if err := os.WriteFile(path, []byte(text), 0o666); err != nil {
			t.Fatal(err)
		}
	}
	write("LICENSE", "license\n")
	write("kit/CMakeLists.txt", "# kit\n")
	write("outside.txt", "not packed\n")
	for _, args := range [][]string{{"init", "-q"}, {"add", "-A"},
		{"-c", "user.name=test", "-c", "user.email=test@example.invalid", "commit", "-qm", "kit"}} {
		if _, err := git(source, args...); err != nil {
			t.Fatal(err)
		}
	}
	if _, err := pack(source, destination, "HEAD", "not-a-version"); err == nil {
		t.Error("a malformed version was accepted")
	}
	if _, err := pack(source, destination, "HEAD", "1.0.0"); err != nil {
		t.Fatal(err)
	}
	snapshot, err := scaffold.LoadSnapshot(os.DirFS(work))
	if err != nil {
		t.Fatal(err)
	}
	if len(snapshot.Contents) != 2 || string(snapshot.Contents["LICENSE"]) != "license\n" {
		t.Errorf("contents: %v", snapshot.Manifest.Files)
	}
	write("kit/uncommitted.cpp", "")
	if _, err := pack(source, destination, "HEAD", "1.0.1"); err == nil {
		t.Error("a dirty checkout was packed")
	}
}
