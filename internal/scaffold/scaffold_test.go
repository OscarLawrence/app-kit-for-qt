package scaffold

import (
	"encoding/json"
	"encoding/xml"
	"errors"
	"io/fs"
	"os"
	"path/filepath"
	"regexp"
	"runtime"
	"slices"
	"strings"
	"testing"
	"testing/fstest"

	appkit "github.com/OscarLawrence/app-kit-for-qt"
)

func options(parent, slug string) Options {
	return Options{Slug: slug, DisplayName: "App", Platforms: "desktop", Parent: parent}
}

func generate(t *testing.T, o Options) string {
	t.Helper()
	path, err := Generate(appkit.Files, o)
	if err != nil {
		t.Fatal(err)
	}
	return path
}

func tree(t *testing.T, root string) map[string]string {
	t.Helper()
	files := map[string]string{}
	err := filepath.WalkDir(root, func(path string, entry fs.DirEntry, err error) error {
		if err != nil || entry.IsDir() {
			return err
		}
		data, err := os.ReadFile(path)
		name, _ := filepath.Rel(root, path)
		files[filepath.ToSlash(name)] = string(data)
		return err
	})
	if err != nil {
		t.Fatal(err)
	}
	return files
}

func read(t *testing.T, path string) string {
	t.Helper()
	data, err := os.ReadFile(path)
	if err != nil {
		t.Fatal(err)
	}
	return string(data)
}

func contains(t *testing.T, text, part string) {
	t.Helper()
	if !strings.Contains(text, part) {
		t.Errorf("missing %q in:\n%s", part, text)
	}
}

func empty(t *testing.T, directory string) {
	t.Helper()
	entries, err := os.ReadDir(directory)
	if err != nil || len(entries) != 0 {
		t.Fatalf("expected no output, got %v %v", entries, err)
	}
}

func TestBadInputsLeaveNoOutput(t *testing.T) {
	parent := t.TempDir()
	for _, slug := range []string{"../escape", "/absolute", `one\two`, "nul", "com1", "lpt9", "bad.",
		"double--dash", "Upper", "two words", strings.Repeat("a", 65)} {
		if _, err := Generate(appkit.Files, options(parent, slug)); err == nil {
			t.Errorf("slug %q was accepted", slug)
		}
	}
	for name, change := range map[string]func(*Options){
		"short app ID":      func(o *Options) { o.AppID = "single" },
		"punctuated app ID": func(o *Options) { o.AppID = "org.example.bad;name" },
		"reserved app ID":   func(o *Options) { o.AppID = "org.example.CON" },
		"Qt URI":            func(o *Options) { o.QMLURI = "QtQuick.Controls" },
		"kit URI":           func(o *Options) { o.QMLURI = "NativeAppKit.Controls" },
		"empty segment":     func(o *Options) { o.QMLURI = "Others..App" },
		"newline name":      func(o *Options) { o.DisplayName = "\nInjected" },
		"separator name":    func(o *Options) { o.DisplayName = "x\u2028y" },
		"blank name":        func(o *Options) { o.DisplayName = "  " },
		"invalid UTF-8":     func(o *Options) { o.DisplayName = "a\xffb" },
		"long holder":       func(o *Options) { o.CopyrightHolder = strings.Repeat("h", 121) },
		"unknown license":   func(o *Options) { o.License = "gpl" },
		"missing parent":    func(o *Options) { o.Parent = filepath.Join(parent, "missing") },
	} {
		o := options(parent, "sample")
		change(&o)
		if _, err := Generate(appkit.Files, o); err == nil {
			t.Errorf("%s was accepted", name)
		}
	}
	empty(t, parent)
}

func TestUnicodeAndFormatEscapes(t *testing.T) {
	parent := filepath.Join(t.TempDir(), "Projet été")
	if err := os.Mkdir(parent, 0o777); err != nil {
		t.Fatal(err)
	}
	name := `Mon "été" < & \ 雪 @NAK_SLUG@ ${UNSET}`
	o := options(parent, "summer-app")
	o.DisplayName, o.AppID, o.QMLURI = name, "org.example.Summer_App", "Example.Days"
	app := generate(t, o)
	quoted := `"Mon \"été\" < & \\ 雪 @NAK_SLUG@ ${UNSET}"`
	desktop := read(t, filepath.Join(app, "app.desktop"))
	contains(t, desktop, "Name="+strings.ReplaceAll(name, `\`, `\\`)+"\n")
	contains(t, desktop, "Icon=org.example.Summer_App\n")
	contains(t, desktop, "Exec=summer-app\n")
	contains(t, read(t, filepath.Join(app, "app/main.cpp")), "QStringLiteral("+quoted+")")
	contains(t, read(t, filepath.Join(app, "app/Main.qml")), "qsTr("+quoted+")")
	contains(t, read(t, filepath.Join(app, "CMakeLists.txt")), "URI Example.Days\n")
	plist := read(t, filepath.Join(app, "packaging/macos/Info.plist"))
	contains(t, plist, "<string>org.example.Summer-App</string>")
	contains(t, plist, "Mon &quot;été&quot; &lt; &amp; \\ 雪 &#64;NAK_SLUG&#64; &#36;{UNSET}")

	vendor := filepath.Join(app, "third_party/native-app-kit")
	var manifest Manifest
	if err := json.Unmarshal([]byte(read(t, filepath.Join(vendor, "manifest.json"))), &manifest); err != nil {
		t.Fatal(err)
	}
	files := tree(t, vendor)
	if len(files) != len(manifest.Files)+1 {
		t.Fatalf("vendored %d files for %d manifest entries", len(files), len(manifest.Files))
	}
	for path, digest := range manifest.Files {
		if Digest([]byte(files[path])) != digest {
			t.Errorf("digest mismatch: %s", path)
		}
	}
}

func TestExistingPathsAndPublishRace(t *testing.T) {
	parent := t.TempDir()
	sample := filepath.Join(parent, "sample")
	if err := write(filepath.Join(sample, "edits"), []byte("keep"), 0o666); err != nil {
		t.Fatal(err)
	}
	if _, err := Generate(appkit.Files, options(parent, "sample")); err == nil {
		t.Error("an existing directory was replaced")
	}
	if files := tree(t, sample); len(files) != 1 || files["edits"] != "keep" {
		t.Errorf("existing files changed: %v", files)
	}
	if runtime.GOOS != "windows" {
		dangling := filepath.Join(parent, "dangling")
		if err := os.Symlink(filepath.Join(parent, "absent"), dangling); err != nil {
			t.Fatal(err)
		}
		if _, err := Generate(appkit.Files, options(parent, "dangling")); err == nil {
			t.Error("a dangling symlink was replaced")
		}
	}
	// A target that a regular POSIX rename could replace appears during the fill.
	racing := filepath.Join(parent, "racing")
	_, err := publish(parent, "racing", func(string) error { return os.Mkdir(racing, 0o777) })
	if !errors.Is(err, fs.ErrExist) {
		t.Errorf("publish over a racing directory: %v", err)
	}
	empty(t, racing)
	if left, _ := filepath.Glob(filepath.Join(parent, stagingPrefix+"*")); len(left) != 0 {
		t.Errorf("staging left behind: %v", left)
	}
}

func TestApplicationLicenseChoice(t *testing.T) {
	parent := t.TempDir()
	closed := generate(t, options(parent, "closed"))
	contains(t, read(t, filepath.Join(closed, "LICENSE")), "[COPYRIGHT HOLDER]. All rights reserved.")
	contains(t, read(t, filepath.Join(closed, "licensing/licensing.json")), `"LicenseRef-Proprietary"`)
	o := options(parent, "open")
	o.License, o.CopyrightHolder = "mit", "Example Org"
	open := generate(t, o)
	contains(t, read(t, filepath.Join(open, "LICENSE")), "MIT License")
	contains(t, read(t, filepath.Join(open, "LICENSE")), "Example Org")
	contains(t, read(t, filepath.Join(open, "packaging/arch/PKGBUILD")), "license=('MIT' 'MIT')")
}

func TestGeneratedProjectHasNoPython(t *testing.T) {
	o := options(t.TempDir(), "sample")
	o.Platforms = "desktop,android,ios"
	for path, data := range tree(t, generate(t, o)) {
		if strings.HasSuffix(path, ".py") || regexp.MustCompile(`(?i)\bpython3?\b`).MatchString(data) {
			t.Errorf("%s refers to Python", path)
		}
	}
}

func TestPlatformSelection(t *testing.T) {
	parent := t.TempDir()
	for _, value := range []string{"android", "desktop,windows", "desktop,desktop", "desktop,", ""} {
		o := options(parent, "sample")
		o.Platforms = value
		if _, err := Generate(appkit.Files, o); err == nil {
			t.Errorf("platforms %q were accepted", value)
		}
	}
	o := options(parent, "sample")
	o.Platforms, o.AppID = "desktop,android", "org.example.new"
	if _, err := Generate(appkit.Files, o); err == nil || !strings.Contains(err.Error(), "Java keywords") {
		t.Errorf("Java keyword: %v", err)
	}
	empty(t, parent)

	project := func(platforms string) map[string]string {
		o := options(t.TempDir(), "sample")
		o.Platforms = platforms
		return tree(t, generate(t, o))
	}
	base := project("desktop")
	for path := range base {
		if strings.HasPrefix(path, "platforms/") {
			t.Errorf("desktop project has %s", path)
		}
	}
	if strings.Contains(base["CMakeLists.txt"], "mobile") {
		t.Error("desktop CMakeLists has a mobile branch")
	}
	for target, other := range map[string]string{"android": "ios", "ios": "android"} {
		files := project("desktop," + target)
		for _, path := range []string{"platforms/mobile_main.cpp", "platforms/smoke.cmake",
			"platforms/" + target + "/" + target + ".cmake"} {
			if _, ok := files[path]; !ok {
				t.Errorf("%s project has no %s", target, path)
			}
		}
		for path := range files {
			if strings.HasPrefix(path, "platforms/"+other+"/") {
				t.Errorf("%s project has %s", target, path)
			}
		}
		var presets struct {
			ConfigurePresets []struct{ Name string } `json:"configurePresets"`
		}
		if err := json.Unmarshal([]byte(files["CMakePresets.json"]), &presets); err != nil {
			t.Fatal(err)
		}
		var names []string
		for _, preset := range presets.ConfigurePresets {
			names = append(names, preset.Name)
			if strings.HasPrefix(preset.Name, other) {
				t.Errorf("%s project has preset %s", target, preset.Name)
			}
		}
		wanted := map[string]string{"android": "android", "ios": "ios-simulator"}[target]
		if !slices.Contains(names, "dev") || !slices.Contains(names, wanted) {
			t.Errorf("%s presets: %v", target, names)
		}
		// Mobile targets only add to the desktop project; app logic is shared.
		var changed []string
		for path, data := range base {
			if added, ok := files[path]; !ok {
				t.Errorf("%s project lost %s", target, path)
			} else if added != data {
				changed = append(changed, path)
			}
		}
		slices.Sort(changed)
		expected := []string{".gitignore", "CMakeLists.txt", "CMakePresets.json", "README.md", "THIRD_PARTY.md"}
		if !slices.Equal(changed, expected) {
			t.Errorf("%s changed %v", target, changed)
		}
	}
	both := project("ios,android,desktop")
	if strings.Count(both["THIRD_PARTY.md"], "## Android and iOS packages") != 1 {
		t.Error("mobile notices are not added exactly once")
	}
	for path, data := range both {
		if !strings.HasSuffix(path, ".png") && strings.Contains(data, "@NAK_") {
			t.Errorf("unrendered placeholder in %s", path)
		}
	}
}

func TestAndroidNameEscaping(t *testing.T) {
	name := `@Tom's "A&B" <100%> ?\ 雪`
	o := options(t.TempDir(), "sample")
	o.DisplayName, o.Platforms = name, "desktop,android"
	app := generate(t, o)
	var resources struct {
		Value string `xml:"string"`
	}
	data := read(t, filepath.Join(app, "platforms/android/res/values/strings.xml"))
	if err := xml.Unmarshal([]byte(data), &resources); err != nil {
		t.Fatal(err)
	}
	value := resources.Value
	if len(value) < 2 || value[0] != '"' || value[len(value)-1] != '"' {
		t.Fatalf("not quoted: %q", value)
	}
	if got := regexp.MustCompile(`\\(.)`).ReplaceAllString(value[1:len(value)-1], "$1"); got != name {
		t.Errorf("got %q", got)
	}
}

func TestDamagedSnapshotLeavesNoOutput(t *testing.T) {
	files := fstest.MapFS{}
	for _, path := range []string{SnapshotArchive, SnapshotManifest} {
		data, err := fs.ReadFile(appkit.Files, path)
		if err != nil {
			t.Fatal(err)
		}
		files[path] = &fstest.MapFile{Data: data}
	}
	files[SnapshotArchive].Data = []byte("corrupted")
	parent := t.TempDir()
	_, err := Generate(files, options(parent, "sample"))
	if err == nil || !strings.Contains(err.Error(), "SHA-256 mismatch") {
		t.Errorf("got %v", err)
	}
	if _, err := InstallSkill(files, parent, "unused"); err == nil {
		t.Error("a damaged snapshot was installed")
	}
	empty(t, parent)
}
