"""Contract tests for the standalone generator and installed skill."""

import hashlib
import json
from pathlib import Path
import plistlib
import re
import runpy
import subprocess
import sys
import tempfile
import unittest
from xml.etree import ElementTree


ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/scaffold/app-kit-for-qt"


class ScaffoldTests(unittest.TestCase):
    def setUp(self):
        scratch = ROOT / "out"
        scratch.mkdir(exist_ok=True)
        directory = tempfile.TemporaryDirectory(prefix="scaffold-test-", dir=scratch)
        self.addCleanup(directory.cleanup)
        self.parent = Path(directory.name)

    def cli(self, *args, tool=TOOL):
        return subprocess.run([sys.executable, str(tool), *args], cwd=self.parent,
                              capture_output=True, encoding="utf-8", check=False)

    def test_bad_inputs_leave_no_output(self):
        for slug in ("../escape", "/absolute", r"one\two", "nul", "com1", "lpt9", "bad.",
                     "double--dash", "Upper", "two words", "a" * 65):
            with self.subTest(slug=slug):
                result = self.cli("new", slug, "--display-name", "App")
                self.assertNotEqual(result.returncode, 0)
        cases = (("--app-id", "single"), ("--app-id", "org.example.bad;name"),
                 ("--app-id", "org.example.CON"), ("--qml-uri", "QtQuick.Controls"),
                 ("--qml-uri", "NativeAppKit.Controls"), ("--qml-uri", "Others..App"),
                 ("--display-name", "\nInjected"), ("--display-name", "x\u2028y"),
                 ("--display-name", "  "), ("--parent", "missing"))
        for flag, value in cases:
            with self.subTest(flag=flag, value=value):
                result = self.cli("new", "sample", "--display-name", "App", flag, value)
                self.assertNotEqual(result.returncode, 0)
        self.assertEqual(list(self.parent.iterdir()), [])

    def test_unicode_and_format_escapes(self):
        parent = self.parent / "Projet été"
        parent.mkdir()
        name = r'Mon "été" < & \ 雪 @NAK_SLUG@ ${UNSET}'
        result = self.cli("new", "summer-app", "--display-name", name, "--parent", str(parent),
                          "--app-id", "org.example.Summer_App", "--qml-uri", "Example.Days")
        self.assertEqual(result.returncode, 0, result.stderr)
        app = parent / "summer-app"
        desktop = (app / "app.desktop").read_text(encoding="utf-8")
        cpp = (app / "app/main.cpp").read_text(encoding="utf-8")
        qml = (app / "app/Main.qml").read_text(encoding="utf-8")
        cmake = (app / "CMakeLists.txt").read_text(encoding="utf-8")
        self.assertIn("Name=" + name.replace("\\", "\\\\") + "\n", desktop)
        self.assertIn('QStringLiteral(' + json.dumps(name, ensure_ascii=False) + ')', cpp)
        self.assertIn('qsTr(' + json.dumps(name, ensure_ascii=False) + ')', qml)
        self.assertIn('Icon=org.example.Summer_App\n', desktop)
        self.assertIn('URI Example.Days\n', cmake)
        self.assertIn('Exec=summer-app\n', desktop)
        plist = plistlib.loads((app / "packaging/macos/Info.plist").read_bytes())
        self.assertEqual(plist["CFBundleDisplayName"], name)
        self.assertEqual(plist["CFBundleIdentifier"], "org.example.Summer-App")

        vendor = app / "third_party/native-app-kit"
        manifest = json.loads((vendor / "manifest.json").read_bytes())
        actual_files = {file.relative_to(vendor).as_posix() for file in vendor.rglob("*") if file.is_file()}
        self.assertEqual(actual_files, set(manifest["files"]) | {"manifest.json"})
        for path, digest in manifest["files"].items():
            self.assertEqual(hashlib.sha256((vendor / path).read_bytes()).hexdigest(), digest)

    def test_existing_paths_and_publish_race(self):
        sample = self.parent / "sample"
        sample.mkdir()
        (sample / "edits").write_text("keep", encoding="utf-8")
        result = self.cli("new", "sample", "--display-name", "App")
        self.assertNotEqual(result.returncode, 0)
        self.assertEqual(list(sample.iterdir()), [sample / "edits"])
        self.assertEqual((sample / "edits").read_text(encoding="utf-8"), "keep")
        if sys.platform != "win32":
            (self.parent / "dangling").symlink_to(self.parent / "absent")
            result = self.cli("new", "dangling", "--display-name", "App")
            self.assertNotEqual(result.returncode, 0)
            self.assertTrue((self.parent / "dangling").is_symlink())

        stage = runpy.run_path(str(TOOL))["staged_directory"]
        racing = self.parent / "racing"
        with self.assertRaises(FileExistsError):
            with stage(self.parent, racing.name) as tree:
                (tree / "completed").touch()
                racing.mkdir()  # A target that regular POSIX rename could replace.
        self.assertEqual(list(racing.iterdir()), [])
        self.assertEqual(list(self.parent.glob(".app-kit-for-qt-*")), [])

    def test_application_license_choice(self):
        result = self.cli("new", "closed", "--display-name", "App")
        self.assertEqual(result.returncode, 0, result.stderr)
        text = (self.parent / "closed/LICENSE").read_text(encoding="utf-8")
        self.assertIn("[COPYRIGHT HOLDER]. All rights reserved.", text)
        self.assertNotIn("Vincent", text)
        config = json.loads((self.parent / "closed/licensing/licensing.json").read_bytes())
        self.assertEqual(config["app_license"], "LicenseRef-Proprietary")
        result = self.cli("new", "open", "--display-name", "App", "--license", "mit",
                          "--copyright-holder", "Example Org")
        self.assertEqual(result.returncode, 0, result.stderr)
        text = (self.parent / "open/LICENSE").read_text(encoding="utf-8")
        self.assertIn("MIT License", text)
        self.assertIn("Example Org", text)
        self.assertIn("license=('MIT' 'MIT')",
                      (self.parent / "open/packaging/arch/PKGBUILD").read_text(encoding="utf-8"))

    def test_license_check_on_a_staged_package(self):
        result = self.cli("new", "sample", "--display-name", "App", "--copyright-holder", "Example Org")
        self.assertEqual(result.returncode, 0, result.stderr)
        app = self.parent / "sample"
        licenses = runpy.run_path(str(app / "packaging/licenses.py"))
        stage = self.parent / "stage"
        notices = stage / "share/licenses/dev.nativeappkit.sample"
        notices.mkdir(parents=True)
        for name in licenses["NOTICES"]:
            (notices / name).write_text("text", encoding="utf-8")
        config = json.loads((app / "licensing/licensing.json").read_bytes())
        (notices / "licensing.json").write_text(json.dumps(config), encoding="utf-8")
        (notices / "build-info.json").write_text(
            json.dumps({"name": "sample", "version": "0.1.0", "qt_version": "6.12.1"}), encoding="utf-8")

        def add(name):
            (stage / name).parent.mkdir(parents=True, exist_ok=True)
            (stage / name).write_bytes(b"data")
            return stage / name

        def fails(expected, release=False):
            with self.assertRaisesRegex(ValueError, expected):
                licenses["inspect"](stage, release)

        add("bin/sample.exe")
        add("qml/NativeAppKit/Controls/qmldir")
        report = licenses["inspect"](stage, True)
        self.assertEqual(report["components"], ["application"])
        document = licenses["spdx"](report)
        self.assertEqual(document["spdxVersion"], "SPDX-2.3")
        self.assertEqual(len(document["files"]), len(report["files"]))

        for name, expected in (("bin/mystery.dll", "unknown file"),
                               ("bin/Qt6VirtualKeyboard.dll", "GPL-only"),
                               ("bin/platforms/nested/../../extra.so", "unknown file")):
            path = add(name)
            fails(expected)
            path.resolve().unlink()

        # The flat macOS layout: only libraries a bundled Qt qmldir declares are Qt's.
        qmldir = add("Contents/Resources/qml/QtQml/Models/qmldir")
        qmldir.write_text("module QtQml.Models\noptional plugin modelsplugin\n", encoding="utf-8")
        plugin = add("Contents/PlugIns/libmodelsplugin.dylib")
        self.assertIn("qt", licenses["inspect"](stage)["components"])
        stray = add("Contents/PlugIns/libstray.dylib")
        fails("unknown file.*libstray")
        for extra in (stray, plugin, qmldir):
            extra.unlink()

        qt = add("bin/Qt6Core.dll")
        debug = add("bin/qmltooling/qmldbg_tcp.dll")
        self.assertEqual(len(licenses["inspect"](stage)["warnings"]), 1)
        fails("development file", release=True)
        debug.unlink()
        fails("qt_source_url", release=True)
        config["qt_source_url"] = "https://example.org/qt-source"
        (notices / "licensing.json").write_text(json.dumps(config), encoding="utf-8")
        fails("qt-third-party", release=True)
        add("share/licenses/dev.nativeappkit.sample/qt-third-party/FreeType.txt")
        licenses["inspect"](stage, True)
        qt.unlink()

        (notices / "LICENSE").write_text("[COPYRIGHT HOLDER]", encoding="utf-8")
        fails("copyright holder", release=True)
        (notices / "QT-NOTICE.md").unlink()
        fails("missing notice: QT-NOTICE.md")

    def files(self, root):
        return {file.relative_to(root).as_posix(): file.read_bytes()
                for file in root.rglob("*") if file.is_file()}

    def test_platform_selection(self):
        for value in ("android", "desktop,windows", "desktop,desktop", "desktop,", ""):
            with self.subTest(value=value):
                result = self.cli("new", "sample", "--display-name", "App", "--platforms", value)
                self.assertNotEqual(result.returncode, 0)
        result = self.cli("new", "sample", "--display-name", "App", "--app-id", "org.example.new",
                          "--platforms", "desktop,android")
        self.assertIn("Java keywords", result.stderr)
        self.assertEqual(list(self.parent.iterdir()), [])

        def make(folder, *args):
            (self.parent / folder).mkdir()
            result = self.cli("new", "sample", "--display-name", "App", "--parent", folder, *args)
            self.assertEqual(result.returncode, 0, result.stderr)
            return self.files(self.parent / folder / "sample")

        default = make("default")
        self.assertEqual(default, make("explicit", "--platforms", "desktop"))
        self.assertFalse([path for path in default if path.startswith("platforms/")])
        self.assertNotIn(b"mobile", default["CMakeLists.txt"])

        for target, other in (("android", "ios"), ("ios", "android")):
            files = make(target, "--platforms", f"desktop,{target}")
            self.assertIn("platforms/mobile_main.cpp", files)
            self.assertIn(f"platforms/{target}/{target}.cmake", files)
            self.assertFalse([path for path in files if path.startswith(f"platforms/{other}/")])
            names = [preset["name"] for preset in json.loads(files["CMakePresets.json"])["configurePresets"]]
            self.assertIn("dev", names)
            self.assertIn("android" if target == "android" else "ios-simulator", names)
            self.assertFalse([name for name in names if name.startswith(other)])
            # Mobile targets only add to the desktop project; app logic is shared.
            self.assertFalse(set(default) - set(files))
            changed = {path for path in default if default[path] != files[path]}
            self.assertEqual(changed, {".gitignore", "CMakeLists.txt", "CMakePresets.json",
                                       "README.md", "THIRD_PARTY.md"})

        both = make("both", "--platforms", "ios,android,desktop")
        self.assertEqual(both["THIRD_PARTY.md"].count(b"## Android and iOS packages"), 1)
        self.assertIn(b"platforms/mobile.cmake", both["CMakeLists.txt"])
        self.assertNotIn(b"@NAK_", b"".join(data for path, data in both.items() if not path.endswith(".png")))

    def test_android_name_escaping(self):
        name = r"""@Tom's "A&B" <100%> ?\ 雪"""
        result = self.cli("new", "sample", "--display-name", name, "--platforms", "desktop,android")
        self.assertEqual(result.returncode, 0, result.stderr)
        path = self.parent / "sample/platforms/android/res/values/strings.xml"
        value = ElementTree.parse(path).find("string").text
        self.assertEqual(value[0] + value[-1], '""')
        self.assertEqual(re.sub(r"\\(.)", r"\1", value[1:-1]), name)

    def test_legacy_tool_name_forwards(self):
        legacy = TOOL.with_name("native-app-kit")
        result = self.cli("new", "sample", "--display-name", "App", tool=legacy)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue((self.parent / "sample/CMakeLists.txt").is_file())
        self.assertNotEqual(self.cli("new", "sample", "--display-name", "App", tool=legacy).returncode, 0)

    def test_installed_payload_and_failure_cleanup(self):
        result = self.cli("install-skill", "--skills-dir", str(self.parent))
        self.assertEqual(result.returncode, 0, result.stderr)
        skill = self.parent / "make-qt-app"
        self.assertTrue((skill / "SKILL.md").is_file())
        installed = skill / "bundle/tools/scaffold/app-kit-for-qt"
        result = self.cli("install-skill", "--skills-dir", str(self.parent))
        self.assertNotEqual(result.returncode, 0)
        result = self.cli("verify-snapshot", tool=installed)
        self.assertEqual(result.returncode, 0, result.stderr)

        template = skill / "bundle/templates/application/tests/state_tests.cpp"
        original = template.read_bytes()
        template.unlink()
        result = self.cli("new", "sample", "--display-name", "App", tool=installed)
        self.assertNotEqual(result.returncode, 0)
        self.assertEqual(list(self.parent.iterdir()), [skill])
        template.write_bytes(original)
        result = self.cli("new", "sample", "--display-name", "App", tool=installed)
        self.assertEqual(result.returncode, 0, result.stderr)
        sample = self.parent / "sample"
        # The installed payload generates the same multi-platform project as the checkout.
        for folder, tool in (("installed", installed), ("checkout", TOOL)):
            (self.parent / folder).mkdir()
            result = self.cli("new", "sample", "--display-name", "App", "--parent", folder,
                              "--platforms", "desktop,android,ios", tool=tool)
            self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(self.files(self.parent / "installed"), self.files(self.parent / "checkout"))
        for path in (".github/workflows/build.yml", "packaging/check.py", "packaging/arch/PKGBUILD",
                     "packaging/macos/icon.icns", "packaging/windows/icon.ico",
                     "packaging/windows/installer.nsi"):
            self.assertTrue((sample / path).is_file(), path)
        (installed.parent / "snapshot/kit.zip").write_bytes(b"corrupted")
        result = self.cli("new", "another", "--display-name", "App", tool=installed)
        self.assertIn("SHA-256 mismatch", result.stderr)
        self.assertFalse((self.parent / "another").exists())
        self.assertEqual(list(self.parent.glob(".app-kit-for-qt-*")), [])


if __name__ == "__main__":
    unittest.main()
