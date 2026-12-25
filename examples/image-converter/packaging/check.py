"""Build installer inputs and smoke-test staged distributions (Python 3.10+)."""

import argparse
import hashlib
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time
import zipfile

import licenses


ROOT = Path(__file__).resolve().parents[1]
SLUG = "image-converter"
APP_ID = "dev.nativeappkit.ImageConverter"


def run(args, **kwargs):
    print(subprocess.list2cmdline([str(arg) for arg in args]), flush=True)
    return subprocess.run(args, check=True, **kwargs)


def runtime_env(home):
    if sys.platform == "win32":
        keys = ("SYSTEMROOT", "WINDIR", "LOCALAPPDATA", "APPDATA", "USERPROFILE")
        env = {key: os.environ[key] for key in keys if key in os.environ}
        env["PATH"] = str(Path(env["SYSTEMROOT"]) / "System32")
    else:
        locale = "en_US.UTF-8" if sys.platform == "darwin" else "C.UTF-8"
        env = {"PATH": "/usr/bin:/bin", "HOME": str(home), "LANG": locale}
    env.update(TMP=str(home), TEMP=str(home), TMPDIR=str(home), QT_FORCE_STDERR_LOGGING="1")
    return env


def smoke(stage, capture):
    stage = stage.resolve(strict=True)
    capture = capture.resolve()
    capture.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="launch-", dir=capture.parent) as work:
        home = Path(work)
        env = runtime_env(home)
        # macdeployqt ships Cocoa, not the SDK's offscreen QPA plugin.
        platform = []
        if sys.platform == "darwin":
            app = stage / f"{SLUG}.app"
            executable = app / "Contents" / "MacOS" / SLUG
            notices = app / "Contents" / "Resources" / "licenses"
            run(["plutil", "-lint", app / "Contents" / "Info.plist"])
            links = run(["otool", "-L", executable], capture_output=True, text=True).stdout
            print(links, end="")
            if not all(line.strip().startswith(("@", "/usr/lib/", "/System/Library/"))
                       for line in links.splitlines()[1:]):
                raise ValueError("the bundle executable contains non-relocatable dependencies")
            platform = ["-platform", "cocoa"]
        else:
            suffix = ".exe" if sys.platform == "win32" else ""
            executable = stage / "bin" / (SLUG + suffix)
            notices = stage / "share" / "licenses" / APP_ID
            if suffix:
                platform = ["-platform", "windows"]
                for dll in ("Qt6Core.dll", "Qt6Qml.dll", "Qt6Svg.dll", "vcruntime140.dll"):
                    if not (executable.parent / dll).is_file():
                        raise ValueError(f"missing app-local runtime: {dll}")
            else:
                data = stage / "share"
                desktop = data / "applications" / f"{APP_ID}.desktop"
                run(["desktop-file-validate", desktop])
                (data / "icons" / "hicolor" / "scalable" / "apps" / f"{APP_ID}.svg").stat()
        (notices / "LICENSE").stat()
        # A mounted DMG also holds Finder items; inventory what gets installed.
        payload = app if sys.platform == "darwin" else stage
        for warning in licenses.inspect(payload)["warnings"]:
            print(f"license warning: {warning}")
        png = home / "capture.png"
        run([executable, *platform, "--capture", png, "--size", "520x360"],
            cwd=home, env=env, timeout=30)
        if not png.read_bytes().startswith(b"\x89PNG\r\n\x1a\n"):
            raise ValueError("staged app did not create a PNG capture")
        png.replace(capture)


def smoke_dmg(image, capture):
    capture.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="dmg-", dir=capture.resolve().parent) as work:
        mount = Path(work)
        run(["hdiutil", "attach", "-readonly", "-nobrowse", "-mountpoint", mount, image], timeout=120)
        try:
            smoke(mount, capture)
        finally:
            run(["hdiutil", "detach", mount], timeout=120)


def smoke_zip(archive, capture):
    capture.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="zip-", dir=capture.resolve().parent) as work:
        with zipfile.ZipFile(archive) as package:
            package.extractall(work)
        smoke(Path(work), capture)


def prepare_arch(output):
    recipe = (ROOT / "packaging" / "arch" / "PKGBUILD").read_text(encoding="utf-8")
    version = re.search(r"^pkgver=([0-9.]+)$", recipe, re.MULTILINE).group(1)
    output.mkdir(parents=True)
    basename = f"{SLUG}-{version}"
    archive = output.resolve() / f"{basename}.tar.gz"
    run(["git", "archive", "--format=tar.gz", f"--prefix={basename}/", "-o", archive, "HEAD"], cwd=ROOT)
    digest = hashlib.sha256(archive.read_bytes()).hexdigest()
    (output / "PKGBUILD").write_text(recipe.replace("REPLACE_WITH_SOURCE_SHA256", digest),
                                    encoding="utf-8", newline="\n")


def make_installer(stage, output, version):
    stage = stage.resolve(strict=True)
    output = output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    run(["makensis", f"/DSTAGE={stage}", f"/DOUTPUT={output}", f"/DVERSION={version}",
         "installer.nsi"], cwd=ROOT / "packaging" / "windows", timeout=120)


def smoke_installer(installer, capture):
    import winreg

    root = Path(os.environ["LOCALAPPDATA"]) / "Programs" / APP_ID
    programs = Path(os.environ["APPDATA"]) / "Microsoft" / "Windows" / "Start Menu" / "Programs"
    shortcut = programs / APP_ID / f"{SLUG}.lnk"
    key = rf"Software\Microsoft\Windows\CurrentVersion\Uninstall\{APP_ID}"

    def registered():
        try:
            with winreg.OpenKey(winreg.HKEY_CURRENT_USER, key):
                return True
        except FileNotFoundError:
            return False

    if root.exists() or shortcut.exists() or registered():
        raise ValueError("installer smoke requires a fresh, disposable Windows user")
    uninstaller = root / "uninstall.exe"
    try:
        run([installer.resolve(), "/S"], timeout=120)
        if not shortcut.is_file() or not registered():
            raise ValueError("installer did not register the app and its shortcut")
        smoke(root / "payload", capture)
    finally:
        if uninstaller.is_file():
            run([uninstaller, "/S"], timeout=120)
    deadline = time.monotonic() + 30
    while root.exists() and time.monotonic() < deadline:
        time.sleep(0.25)
    if root.exists() or shortcut.exists() or registered():
        raise ValueError("uninstaller did not remove the payload and registration")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for command, handler in (("stage", smoke), ("dmg", smoke_dmg), ("zip", smoke_zip),
                             ("test-installer", smoke_installer)):
        test = commands.add_parser(command)
        test.add_argument("artifact", type=Path)
        test.add_argument("capture", type=Path)
        test.set_defaults(run=lambda args, check=handler: check(args.artifact, args.capture))
    arch = commands.add_parser("prepare-arch")
    arch.add_argument("output", type=Path)
    arch.set_defaults(run=lambda args: prepare_arch(args.output))
    installer = commands.add_parser("make-installer")
    installer.add_argument("stage", type=Path)
    installer.add_argument("output", type=Path)
    installer.add_argument("version")
    installer.set_defaults(run=lambda args: make_installer(args.stage, args.output, args.version))
    args = parser.parse_args()
    args.run(args)


if __name__ == "__main__":
    main()
