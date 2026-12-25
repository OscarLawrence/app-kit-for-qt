// Package doctor reports which build requirements a host is missing. It only
// looks: it installs nothing and reads no credentials.
package doctor

import (
	"fmt"
	"io"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"runtime"
	"slices"
	"strconv"
	"strings"
)

// Environment is the part of the host that the checks look at.
type Environment struct {
	OS     string
	Getenv func(string) string
	Look   func(string) (string, error)
	Output func(name string, args ...string) (string, error)
	Exists func(string) bool
}

// Host returns the environment of the running machine.
func Host() Environment {
	return Environment{
		OS:     runtime.GOOS,
		Getenv: os.Getenv,
		Look:   exec.LookPath,
		Output: func(name string, args ...string) (string, error) {
			output, err := exec.Command(name, args...).CombinedOutput()
			return string(output), err
		},
		Exists: func(path string) bool { _, err := os.Stat(path); return err == nil },
	}
}

const (
	qtVersion  = "6.12.1"
	ndkVersion = "30.0.16248370"
)

var (
	number = regexp.MustCompile(`(\d+)\.(\d+)`)
	javac  = regexp.MustCompile(`(?m)^javac \S+`)
)

func atLeast(text string, major, minor int) (string, bool) {
	found := number.FindStringSubmatch(text)
	if found == nil {
		return "unknown version", false
	}
	a, _ := strconv.Atoi(found[1])
	b, _ := strconv.Atoi(found[2])
	return found[0], a > major || a == major && b >= minor
}

type report struct {
	out    io.Writer
	passed bool
}

func (r *report) line(ok, required bool, name, detail, fix string) {
	state := "ok     "
	switch {
	case !ok && required:
		state, r.passed = "missing", false
	case !ok:
		state = "note   "
	}
	fmt.Fprintf(r.out, "  %s  %s", state, name)
	if detail != "" {
		fmt.Fprintf(r.out, ": %s", detail)
	}
	if !ok && fix != "" {
		fmt.Fprintf(r.out, "\n           %s", fix)
	}
	fmt.Fprintln(r.out)
}

func (r *report) tool(env Environment, required bool, label, fix string, names ...string) (string, bool) {
	for _, name := range names {
		if path, err := env.Look(name); err == nil {
			r.line(true, required, label, path, "")
			return path, true
		}
	}
	r.line(false, required, label, "not on PATH", fix)
	return "", false
}

// findQt returns the version and tool of the Qt that a build would likely use:
// the one CMAKE_PREFIX_PATH names, then PATH, then the Linux distribution's.
func findQt(env Environment) (version, tool string) {
	var candidates []string
	for _, prefix := range filepath.SplitList(env.Getenv("CMAKE_PREFIX_PATH")) {
		candidates = append(candidates, filepath.Join(prefix, "bin", "qtpaths"), filepath.Join(prefix, "bin", "qmake"))
	}
	candidates = append(candidates, "qtpaths6", "qtpaths", "qmake6")
	if env.OS == "linux" {
		candidates = append(candidates, "/usr/lib/qt6/bin/qtpaths", "/usr/lib64/qt6/bin/qtpaths")
	}
	for _, name := range candidates {
		path, err := env.Look(name)
		if err != nil {
			continue
		}
		args := []string{"--qt-version"}
		if strings.HasPrefix(filepath.Base(path), "qmake") {
			args = []string{"-query", "QT_VERSION"}
		}
		if output, err := env.Output(path, args...); err == nil {
			return output, path
		}
	}
	return "", ""
}

func (r *report) qt(env Environment) {
	fix := "Install Qt 6.8 or newer. For a Qt outside the system paths, set the CMAKE_PREFIX_PATH environment variable."
	output, path := findQt(env)
	if path == "" {
		r.line(false, true, "Qt 6.8+", "not found", fix)
		return
	}
	version, ok := atLeast(output, 6, 8)
	r.line(ok, true, "Qt 6.8+", version+" at "+path, fix)
}

func (r *report) desktop(env Environment) {
	fmt.Fprintln(r.out, "desktop")
	if path, err := env.Look("cmake"); err != nil {
		r.line(false, true, "CMake 3.25+", "not on PATH", "Install CMake 3.25 or newer.")
	} else {
		output, _ := env.Output(path, "--version")
		found, ok := atLeast(output, 3, 25)
		r.line(ok, true, "CMake 3.25+", found, "Install CMake 3.25 or newer.")
	}
	r.tool(env, true, "Ninja or Make", "Install Ninja, or GNU Make and use the dev-make preset.", "ninja", "make")
	compilers := []string{"c++", "g++", "clang++"}
	fix := "Install a C++20 compiler."
	switch env.OS {
	case "windows":
		compilers = []string{"cl"}
		fix = "Run from an x64 MSVC developer prompt."
	case "darwin":
		fix = "Install the Xcode command line tools."
	}
	r.tool(env, true, "C++20 compiler", fix, compilers...)
	r.qt(env)
	switch env.OS {
	case "linux":
		r.tool(env, false, "desktop-file-validate (package check)", "Install desktop-file-utils.", "desktop-file-validate")
		r.tool(env, false, "git (Arch source archive)", "Install git.", "git")
	case "windows":
		r.tool(env, false, "makensis (Windows installer)", "Install NSIS 3.", "makensis")
	}
}

func (r *report) directory(env Environment, label, variable, relative, fix string) {
	root := env.Getenv(variable)
	if root == "" {
		r.line(false, true, label, variable+" is not set", fix)
		return
	}
	path := filepath.Join(root, filepath.FromSlash(relative))
	ok := env.Exists(path)
	detail := path
	if !ok {
		detail = "not found: " + path
	}
	r.line(ok, true, label, detail, fix)
}

func (r *report) android(env Environment) {
	fmt.Fprintln(r.out, "android")
	r.tool(env, true, "Ninja", "Install Ninja; the Android presets use it.", "ninja")
	sdk := "Set ANDROID_SDK_ROOT and install the component with the Android sdkmanager."
	r.directory(env, "Android platform 36", "ANDROID_SDK_ROOT", "platforms/android-36", sdk)
	r.directory(env, "Build tools 37.0.0", "ANDROID_SDK_ROOT", "build-tools/37.0.0", sdk)
	r.directory(env, "NDK r30", "ANDROID_SDK_ROOT", "ndk/"+ndkVersion, sdk)
	r.directory(env, "Platform tools", "ANDROID_SDK_ROOT", "platform-tools", sdk)
	jdk := "Set JAVA_HOME to a JDK 21."
	if home := env.Getenv("JAVA_HOME"); home == "" {
		r.line(false, true, "JDK 21", "JAVA_HOME is not set", jdk)
	} else {
		output, err := env.Output(filepath.Join(home, "bin", "javac"), "-version")
		// The JVM may print notices first, for example about JAVA_TOOL_OPTIONS.
		found := javac.FindString(output)
		r.line(err == nil && strings.HasPrefix(found, "javac 21"), true, "JDK 21", found, jdk)
	}
	for _, kit := range []string{"gcc_64", "android_arm64_v8a", "android_x86_64"} {
		if kit == "gcc_64" && env.OS != "linux" {
			r.line(false, false, "Qt host kit", "the presets assume a Linux host",
				"Set QT_HOST_PATH in CMakeUserPresets.json.")
			continue
		}
		r.directory(env, "Qt "+qtVersion+" "+kit, "NAK_ANDROID_QT", kit+"/lib/cmake/Qt6",
			"Set NAK_ANDROID_QT to the folder holding the Qt "+qtVersion+" kits, with qtsvg and qtdeclarative.")
	}
}

func (r *report) ios(env Environment) {
	fmt.Fprintln(r.out, "ios")
	if env.OS != "darwin" {
		r.line(false, true, "macOS with Xcode", "this host is "+env.OS, "Build iOS targets on macOS.")
		return
	}
	r.tool(env, true, "Xcode", "Install Xcode and select it with xcode-select.", "xcodebuild")
	for _, kit := range []string{"macos", "ios_simulator_arm64"} {
		r.directory(env, "Qt "+qtVersion+" "+kit, "NAK_IOS_QT", kit+"/lib/cmake/Qt6",
			"Set NAK_IOS_QT to the folder holding the Qt "+qtVersion+" kits.")
	}
}

// Run writes a report for the platforms and returns false if anything required
// is missing.
func Run(out io.Writer, env Environment, platforms []string) bool {
	r := &report{out: out, passed: true}
	r.desktop(env)
	if slices.Contains(platforms, "android") {
		r.android(env)
	}
	if slices.Contains(platforms, "ios") {
		r.ios(env)
	}
	return r.passed
}
