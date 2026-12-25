//go:build !windows

package scaffold

import (
	"os"
	"os/exec"
	"path/filepath"
	"testing"
)

// The generated device check, run against stand-ins for adb and xcrun.
func TestMobileSmoke(t *testing.T) {
	parent := t.TempDir()
	o := options(parent, "sample")
	o.Platforms = "desktop,android,ios"
	app := generate(t, o)
	tools := filepath.Join(parent, "tools")
	adb := `#!/bin/sh
case "$*" in
  *"shell pidof"*) echo "$FAKE_PID" ;;
  *logcat*) echo "$FAKE_LOG" ;;
  *screencap*) printf 'PNG' ;;
esac
`
	xcrun := `#!/bin/sh
case "$*" in
  *launchctl*) printf 'PID\tStatus\tLabel\n%s\t0\tUIKitApplication:dev.nativeappkit.sample[a1][rb]\n' "$FAKE_PID" ;;
  *screenshot*) for last; do :; done; printf 'PNG' >"$last" ;;
esac
`
	for name, script := range map[string]string{"adb": adb, "xcrun": xcrun} {
		if err := write(filepath.Join(tools, name), []byte(script), 0o755); err != nil {
			t.Fatal(err)
		}
	}
	t.Setenv("PATH", tools+string(os.PathListSeparator)+os.Getenv("PATH"))
	screenshot := filepath.Join(parent, "out/screen.png")
	for _, test := range []struct {
		name, target, pid, log string
		passes                 bool
	}{
		{"android running", "android", "42", "I Qt: ready", true},
		{"android stopped", "android", "", "", false},
		{"android QML error", "android", "42", "W Qt: qrc:/qt/qml/App/sample/Main.qml:12: TypeError", false},
		{"ios running", "ios", "42", "", true},
		{"ios stopped", "ios", "-", "", false},
	} {
		os.Remove(screenshot)
		t.Setenv("FAKE_PID", test.pid)
		t.Setenv("FAKE_LOG", test.log)
		output, err := exec.Command("cmake", "-P", filepath.Join(app, "platforms/smoke.cmake"), "--",
			test.target, app, screenshot, "--wait", "0").CombinedOutput()
		if (err == nil) != test.passes {
			t.Errorf("%s: %v\n%s", test.name, err, output)
		}
		if test.passes && read(t, screenshot) != "PNG" {
			t.Errorf("%s: no screenshot", test.name)
		}
	}
}
