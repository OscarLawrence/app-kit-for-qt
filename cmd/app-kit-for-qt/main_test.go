package main

import (
	"io/fs"
	"os"
	"os/exec"
	"path/filepath"
	"runtime"
	"testing"
)

func files(t *testing.T, root string) map[string]string {
	t.Helper()
	found := map[string]string{}
	if err := filepath.WalkDir(root, func(path string, entry fs.DirEntry, err error) error {
		if err != nil || entry.IsDir() {
			return err
		}
		data, err := os.ReadFile(path)
		name, _ := filepath.Rel(root, path)
		found[name] = string(data)
		return err
	}); err != nil {
		t.Fatal(err)
	}
	return found
}

// The built executable installs a skill whose copy of it works on its own.
func TestInstalledSkill(t *testing.T) {
	work := t.TempDir()
	name := "app-kit-for-qt"
	if runtime.GOOS == "windows" {
		name += ".exe"
	}
	binary := filepath.Join(work, "build", name)
	if output, err := exec.Command("go", "build", "-trimpath", "-buildvcs=false", "-o", binary, ".").CombinedOutput(); err != nil {
		t.Fatalf("%v\n%s", err, output)
	}
	run := func(executable, directory string, args ...string) (string, error) {
		command := exec.Command(executable, args...)
		command.Dir = directory
		output, err := command.CombinedOutput()
		return string(output), err
	}
	skills := filepath.Join(work, "skills")
	if err := os.Mkdir(skills, 0o777); err != nil {
		t.Fatal(err)
	}
	if output, err := run(binary, work, "install-skill", "--skills-dir", skills); err != nil {
		t.Fatal(output)
	}
	if _, err := run(binary, work, "install-skill", "--skills-dir", skills); err == nil {
		t.Error("the installed skill was replaced")
	}
	installed := filepath.Join(skills, "make-qt-app", "bin", name)
	if _, err := os.Stat(filepath.Join(skills, "make-qt-app", "SKILL.md")); err != nil {
		t.Error(err)
	}
	for folder, executable := range map[string]string{"direct": binary, "installed": installed} {
		parent := filepath.Join(work, folder)
		if err := os.Mkdir(parent, 0o777); err != nil {
			t.Fatal(err)
		}
		// Flags may follow the slug or precede it.
		if output, err := run(executable, parent, "new", "--display-name", "App", "sample",
			"--platforms=desktop,android,ios"); err != nil {
			t.Fatal(output)
		}
	}
	direct, copied := files(t, filepath.Join(work, "direct")), files(t, filepath.Join(work, "installed"))
	if len(direct) == 0 || len(direct) != len(copied) {
		t.Fatalf("%d and %d files", len(direct), len(copied))
	}
	for path, data := range direct {
		if copied[path] != data {
			t.Errorf("differs: %s", path)
		}
	}
	for _, args := range [][]string{{"new", "x"}, {"new", "--display-name", "App"}, {"new", "x", "--display-name", "App", "--app-id="},
		{"unknown"}, {"verify-snapshot", "extra"}, nil} {
		if output, err := run(binary, work, args...); err == nil {
			t.Errorf("%q succeeded: %s", args, output)
		}
	}
	for _, args := range [][]string{{"help"}, {"new", "--help"}, {"verify-snapshot"}, {"version"}, {"--version"}} {
		if output, err := run(binary, work, args...); err != nil {
			t.Errorf("%q failed: %s", args, output)
		}
	}
}
