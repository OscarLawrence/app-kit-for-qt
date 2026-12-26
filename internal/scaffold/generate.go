// Package scaffold generates projects and installs the agent skill from the
// embedded templates and toolkit snapshot.
package scaffold

import (
	"bytes"
	"fmt"
	"io/fs"
	"os"
	"path"
	"path/filepath"
	"regexp"
	"slices"
	"strings"
)

const (
	templates = "templates/application"
	workflow  = ".github/workflows/build.yml"
	skill     = "skills/make-qt-app/SKILL.md"
	// SkillName is the directory the skill installs as.
	SkillName = "make-qt-app"
)

var templateFiles = []string{
	".gitattributes", ".gitignore", "AGENTS.md", "CMakeLists.txt.in",
	"CMakePresets.json", "README.md.in", "THIRD_PARTY.md", "app.desktop.in",
	"app/Backend.cpp", "app/Backend.h", "app/Main.qml.in", "app/icon.svg",
	"app/main.cpp.in", "licensing/GPL-3.0-only.txt", "licensing/LGPL-3.0-only.txt",
	"licensing/QT-NOTICE.md", "licensing/build-info.json.in", "licensing/licensing.json.in",
	"packaging/licenses.cmake", "tests/state_tests.cpp", "tests/window_tests.cpp.in",
	"packaging/check.cmake.in", "packaging/arch/PKGBUILD.in",
	"packaging/macos/Info.plist.in", "packaging/macos/icon.icns",
	"packaging/windows/app.rc.in", "packaging/windows/icon.ico", "packaging/windows/installer.nsi.in",
}

// Copied into the project's platforms/ directory for the selected mobile targets.
var platformFiles = map[string][]string{
	"mobile":  {"mobile/mobile.cmake", "mobile/mobile_main.cpp.in", "mobile/smoke.cmake.in"},
	"android": {"android/android.cmake.in", "android/res/drawable/icon.xml", "android/res/values/strings.xml.in"},
	"ios": {"ios/ios.cmake.in", "ios/Assets.xcassets/Contents.json",
		"ios/Assets.xcassets/AppIcon.appiconset/Contents.json",
		"ios/Assets.xcassets/AppIcon.appiconset/AppIcon-1024.png"},
}

// Appended to the desktop project's files instead of being copied.
var platformFragments = map[string][]string{
	"mobile":  {"THIRD_PARTY.md", "gitignore"},
	"android": {"presets.json", "README.md.in"},
	"ios":     {"presets.json", "README.md.in"},
}

var placeholder = regexp.MustCompile(`@NAK_([A-Z_]+)@`)

func render(files fs.FS, name string, substitutions map[string]string) ([]byte, error) {
	data, err := fs.ReadFile(files, name)
	if err != nil {
		return nil, err
	}
	// A checkout may have converted line endings before the executable embedded it.
	data = bytes.ReplaceAll(data, []byte("\r\n"), []byte("\n"))
	var missing error
	result := placeholder.ReplaceAllFunc(data, func(match []byte) []byte {
		key := string(placeholder.FindSubmatch(match)[1])
		value, ok := substitutions[key]
		if !ok {
			missing = fmt.Errorf("%s: unknown placeholder %s", name, key)
		}
		return []byte(value)
	})
	return result, missing
}

// emit copies a template to output, rendering it when its name ends in ".in".
func emit(files fs.FS, name, output string, substitutions map[string]string) error {
	var data []byte
	var err error
	if strings.HasSuffix(name, ".in") {
		data, err = render(files, name, substitutions)
		output = strings.TrimSuffix(output, ".in")
	} else {
		data, err = fs.ReadFile(files, name)
	}
	if err != nil {
		return err
	}
	return write(output, data, 0o666)
}

func addPlatforms(files fs.FS, tree string, platforms []string, substitutions map[string]string) error {
	if len(platforms) == 1 {
		return nil
	}
	targets := append([]string{"mobile"}, platforms[1:]...)
	for _, platform := range targets {
		for _, entry := range platformFiles[platform] {
			// The mobile directory's own files go directly into platforms/.
			output := filepath.Join(tree, "platforms", filepath.FromSlash(strings.TrimPrefix(entry, "mobile/")))
			if err := emit(files, path.Join(templates, "platforms", entry), output, substitutions); err != nil {
				return err
			}
		}
	}
	for _, platform := range targets {
		for _, entry := range platformFragments[platform] {
			source := path.Join(templates, "platforms", platform, entry)
			if entry == "presets.json" {
				target := filepath.Join(tree, "CMakePresets.json")
				base, err := os.ReadFile(target)
				if err != nil {
					return err
				}
				fragment, err := fs.ReadFile(files, source)
				if err != nil {
					return err
				}
				merged, err := mergePresets(base, fragment)
				if err != nil {
					return err
				}
				if err := write(target, merged, 0o666); err != nil {
					return err
				}
				continue
			}
			output := strings.TrimSuffix(entry, ".in")
			if entry == "gitignore" {
				output = ".gitignore"
			}
			target := filepath.Join(tree, output)
			base, err := os.ReadFile(target)
			if err != nil {
				return err
			}
			added, err := render(files, source, substitutions)
			if err != nil {
				return err
			}
			if err := write(target, append(base, added...), 0o666); err != nil {
				return err
			}
		}
	}
	return nil
}

// Generate writes a new project and returns its path.
func Generate(files fs.FS, o Options) (string, error) {
	if o.License == "" {
		o.License = "proprietary"
	}
	license, ok := licenses[o.License]
	if !ok {
		return "", fmt.Errorf("license must be mit or proprietary, not %q", o.License)
	}
	platforms, err := SelectPlatforms(o.Platforms)
	if err != nil {
		return "", err
	}
	substitutions, err := values(o, platforms)
	if err != nil {
		return "", err
	}
	snapshot, err := LoadSnapshot(files)
	if err != nil {
		return "", err
	}
	return publish(o.Parent, o.Slug, func(tree string) error {
		for _, entry := range templateFiles {
			output := filepath.Join(tree, filepath.FromSlash(entry))
			source := path.Join(templates, entry)
			// CMake configures this one in the generated project.
			if entry == "licensing/build-info.json.in" {
				data, err := render(files, source, substitutions)
				if err == nil {
					err = write(output, data, 0o666)
				}
				if err != nil {
					return err
				}
				continue
			}
			if err := emit(files, source, output, substitutions); err != nil {
				return err
			}
		}
		if err := emit(files, workflow, filepath.Join(tree, filepath.FromSlash(workflow)), substitutions); err != nil {
			return err
		}
		vendor := filepath.Join(tree, "third_party", "native-app-kit")
		if err := write(filepath.Join(vendor, "manifest.json"), snapshot.ManifestData, 0o666); err != nil {
			return err
		}
		for name, data := range snapshot.Contents {
			if err := write(filepath.Join(vendor, filepath.FromSlash(name)), data, 0o666); err != nil {
				return err
			}
		}
		if err := addPlatforms(files, tree, platforms, substitutions); err != nil {
			return err
		}
		data, err := render(files, path.Join(templates, license[1]), substitutions)
		if err != nil {
			return err
		}
		return write(filepath.Join(tree, "LICENSE"), data, 0o666)
	})
}

// InstallSkill installs the skill and a copy of the executable, which carries
// the templates and snapshot, into an existing skills directory.
func InstallSkill(files fs.FS, skillsDir, executable string) (string, error) {
	// An installed copy of a damaged executable would be useless.
	if _, err := LoadSnapshot(files); err != nil {
		return "", err
	}
	instructions, err := fs.ReadFile(files, skill)
	if err != nil {
		return "", err
	}
	program, err := os.ReadFile(executable)
	if err != nil {
		return "", err
	}
	name := "app-kit-for-qt"
	if extension := filepath.Ext(executable); slices.Contains([]string{".exe", ".EXE"}, extension) {
		name += ".exe"
	}
	// An upgrade is an explicit removal, so that local edits are never lost.
	if existing := filepath.Join(skillsDir, SkillName); exists(existing) {
		return "", fmt.Errorf("destination already exists: %s\nto upgrade, remove that directory and install again", existing)
	}
	return publish(skillsDir, SkillName, func(tree string) error {
		if err := write(filepath.Join(tree, "SKILL.md"), instructions, 0o666); err != nil {
			return err
		}
		return write(filepath.Join(tree, "bin", name), program, 0o777)
	})
}

func exists(path string) bool {
	_, err := os.Lstat(path)
	return err == nil
}
