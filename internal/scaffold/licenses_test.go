package scaffold

import (
	"encoding/json"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"runtime"
	"strings"
	"testing"
)

// The generated license check, run by CMake against made-up packages.
func TestLicenseCheckOnAStagedPackage(t *testing.T) {
	parent := t.TempDir()
	o := options(parent, "sample")
	o.CopyrightHolder = "Example Org"
	app := generate(t, o)
	stage := filepath.Join(parent, "stage")
	notices := filepath.Join(stage, "share/licenses/dev.nativeappkit.sample")
	put := func(path, text string) {
		t.Helper()
		if err := write(path, []byte(text), 0o666); err != nil {
			t.Fatal(err)
		}
	}
	add := func(name, text string) string {
		path := filepath.Join(stage, filepath.FromSlash(name))
		put(path, text)
		return path
	}
	for _, name := range []string{"LICENSE", "THIRD_PARTY.md", "NativeAppKit-LICENSE",
		"NativeAppKit-manifest.json", "QT-NOTICE.md", "LGPL-3.0-only.txt", "GPL-3.0-only.txt"} {
		put(filepath.Join(notices, name), "text")
	}
	var config map[string]any
	if err := json.Unmarshal([]byte(read(t, filepath.Join(app, "licensing/licensing.json"))), &config); err != nil {
		t.Fatal(err)
	}
	saveConfig := func() {
		data, err := json.Marshal(config)
		if err != nil {
			t.Fatal(err)
		}
		put(filepath.Join(notices, "licensing.json"), string(data))
	}
	saveConfig()
	put(filepath.Join(notices, "build-info.json"), `{"name": "sample", "version": "0.1.0", "qt_version": "6.12.1"}`)

	sbom := filepath.Join(parent, "sbom.json")
	check := func(release bool) (string, error) {
		args := []string{"-P", filepath.Join(app, "packaging/licenses.cmake"), "--", "check", stage, "--sbom", sbom}
		if release {
			args = append(args, "--release")
		}
		output, err := exec.Command("cmake", args...).CombinedOutput()
		// CMake wraps long error messages.
		return strings.Join(strings.Fields(string(output)), " "), err
	}
	passes := func(release bool, part string) {
		t.Helper()
		output, err := check(release)
		if err != nil {
			t.Fatalf("release=%v failed: %s", release, output)
		}
		contains(t, output, part)
	}
	fails := func(release bool, expected string) {
		t.Helper()
		output, err := check(release)
		if err == nil || !regexp.MustCompile(expected).MatchString(output) {
			t.Errorf("expected %q, got %v: %s", expected, err, output)
		}
	}

	add("bin/sample.exe", "data")
	add("qml/NativeAppKit/Controls/qmldir", "data")
	passes(true, "components: application")
	var document struct {
		SPDXVersion string `json:"spdxVersion"`
		Files       []struct {
			FileName string `json:"fileName"`
		} `json:"files"`
		Packages []struct {
			Name string `json:"name"`
		} `json:"packages"`
	}
	if err := json.Unmarshal([]byte(read(t, sbom)), &document); err != nil {
		t.Fatal(err)
	}
	if document.SPDXVersion != "SPDX-2.3" || len(document.Files) != 11 || len(document.Packages) != 3 {
		t.Errorf("SBOM: %s, %d files, %d packages", document.SPDXVersion, len(document.Files), len(document.Packages))
	}

	for name, expected := range map[string]string{
		"bin/mystery.dll":                       "unknown file",
		"bin/Qt6VirtualKeyboard.dll":            "GPL-only",
		"bin/platforms/nested/../../extra.so":   "unknown file",
		"bin/odd[name].dll":                     "not supported",
		"share/licenses/another/licensing.json": "found 2",
	} {
		path := add(name, "{}")
		fails(false, expected)
		if err := os.Remove(path); err != nil {
			t.Fatal(err)
		}
	}

	// Declared third-party files, with characters that need escaping in JSON.
	config["third_party"] = []map[string]any{{"name": `An "odd" \ library`, "version": "1.0",
		"license": "MIT", "files": []string{"lib/*.so"}}}
	saveConfig()
	library := add("lib/extra.so", "data")
	passes(true, `An "odd" \ library`)
	if err := json.Unmarshal([]byte(read(t, sbom)), &document); err != nil {
		t.Fatal(err)
	}
	if last := document.Packages[len(document.Packages)-1].Name; last != `An "odd" \ library` {
		t.Errorf("package name %q", last)
	}
	config["third_party"] = []map[string]any{{"name": "Incomplete"}}
	saveConfig()
	fails(false, "needs name, version and license")
	delete(config, "third_party")
	saveConfig()
	os.Remove(library)

	// The flat macOS layout: only libraries a bundled Qt qmldir declares are Qt's.
	qmldir := add("Contents/Resources/qml/QtQml/Models/qmldir", "module QtQml.Models\noptional plugin modelsplugin\n")
	plugin := add("Contents/PlugIns/libmodelsplugin.dylib", "data")
	passes(false, "qt")
	stray := add("Contents/PlugIns/libstray.dylib", "data")
	fails(false, "unknown file.*libstray")
	for _, path := range []string{stray, plugin, qmldir} {
		os.Remove(path)
	}

	if runtime.GOOS != "windows" {
		// A symlinked directory is inventoried as itself and not followed.
		link := filepath.Join(stage, "bin/link")
		if err := os.Symlink(notices, link); err != nil {
			t.Fatal(err)
		}
		fails(false, "unknown file.*bin/link")
		os.Remove(link)
	}

	qt := add("bin/Qt6Core.dll", "data")
	debug := add("bin/qmltooling/qmldbg_tcp.dll", "data")
	passes(false, "warning: development file")
	fails(true, "development file")
	os.Remove(debug)
	fails(true, "qt_source_url")
	config["qt_source_url"] = "https://example.org/qt-source"
	saveConfig()
	fails(true, "qt-third-party")
	add("share/licenses/dev.nativeappkit.sample/qt-third-party/FreeType.txt", "data")
	passes(true, "components: application, qt")
	msvc := add("bin/vcruntime140.dll", "data")
	fails(true, "review the redistribution terms of msvc-runtime")
	config["reviewed_runtimes"] = []string{"msvc-runtime"}
	saveConfig()
	passes(true, "msvc-runtime")
	os.Remove(msvc)
	os.Remove(qt)

	put(filepath.Join(notices, "LICENSE"), "[COPYRIGHT HOLDER]")
	fails(true, "copyright holder")
	os.Remove(filepath.Join(notices, "QT-NOTICE.md"))
	fails(false, "missing notice: QT-NOTICE.md")
}
