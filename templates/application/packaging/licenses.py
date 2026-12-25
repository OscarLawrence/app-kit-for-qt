"""Inventory a staged package, write an SPDX SBOM and check notices (Python 3.10+)."""

import argparse
import datetime
import fnmatch
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import time


NOTICES = ("LICENSE", "THIRD_PARTY.md", "NativeAppKit-LICENSE", "NativeAppKit-manifest.json",
           "QT-NOTICE.md", "LGPL-3.0-only.txt", "GPL-3.0-only.txt", "licensing.json",
           "build-info.json")
# Modules offered only under GPL or commercial terms.
GPL_ONLY = re.compile(
    r"(?:lib)?(?:Qt6?)(?:VirtualKeyboard|Quick3D|Graphs|Charts|DataVisualization|NetworkAuth|"
    r"Lottie|Bodymovin|Mqtt|HttpServer|Grpc|Protobuf|Coap|QuickTimeline|WaylandCompositor|"
    r"QmlCompiler|CanvasPainter)|qtvirtualkeyboard", re.IGNORECASE)
PLUGIN_TYPES = {"generic", "iconengines", "imageformats", "networkinformation", "platforminputcontexts",
                "platforms", "platformthemes", "qmltooling", "quick", "styles", "tls"}
RUNTIMES = (("msvc-runtime", r"(?:msvcp\d|vcruntime\d|concrt\d|vccorlib\d).*\.dll"),
            ("graphics-runtime", r"(?:d3dcompiler_47|dxcompiler|dxil|opengl32sw)\.dll"))
PLACEHOLDER = "[COPYRIGHT HOLDER]"


def classify(path, slug, third_party, qml_path=None, qt_plugins=()):
    """Return the component that a package file belongs to, or None if unknown."""
    name = path.rsplit("/", 1)[-1]
    parts = path.split("/")
    for entry in third_party:
        if any(fnmatch.fnmatchcase(path, pattern) for pattern in entry.get("files", [])):
            return entry["name"]
    # qmldir and type files of the app's and the toolkit's own QML modules.
    if any(f"/qml/{module}/" in f"/{path}" for module in ("NativeAppKit", qml_path) if module):
        return "application"
    for component, pattern in RUNTIMES:
        if re.fullmatch(pattern, name, re.IGNORECASE):
            return component
    if (re.fullmatch(r"Qt6[A-Za-z0-9]*\.dll", name)
            or any(re.fullmatch(r"Qt[A-Za-z0-9]+\.framework", part) for part in parts)):
        return "qt"
    for index, part in enumerate(parts[:-1]):
        following = parts[index + 1]
        if part in ("PlugIns", "plugins", "bin") and following in PLUGIN_TYPES:
            return "qt"
        if part == "qml" and re.fullmatch(r"Qt[A-Za-z0-9]*", following):
            return "qt"
    # macOS deployment puts QML plugin libraries flat in PlugIns.
    if parts[-2:-1] == ["PlugIns"] and name in qt_plugins:
        return "qt"
    if "translations" in parts[:-1] and re.fullmatch(r"qt.*\.qm", name):
        return "qt"
    if ("licenses" in parts or name in (slug, slug + ".exe", "qt.conf", "Info.plist", "PkgInfo",
                                        "icon.icns", "CodeResources")
            or path.startswith(("share/applications/", "share/icons/"))):
        return "application"
    return None


def declared_qt_plugins(files):
    """Library names that the package's own Qt QML modules declare as their plugins."""
    names = set()
    for path, file in files.items():
        if re.search(r"(?:^|/)qml/Qt[A-Za-z0-9]*/(?:[^/]+/)*qmldir$", path):
            text = file.read_text(encoding="utf-8")
            names.update(f"lib{plugin}.dylib" for plugin in
                         re.findall(r"^(?:optional )?plugin (\w+)", text, re.MULTILINE))
    return names


def package_files(stage):
    for directory, subdirectories, names in os.walk(stage):
        for name in names + [d for d in subdirectories if os.path.islink(os.path.join(directory, d))]:
            path = Path(directory, name)
            yield path.relative_to(stage).as_posix(), path


def linked_libraries(executable):
    """Libraries the Linux loader resolves from the system; runtime plugins are not listed."""
    if not shutil.which("ldd"):
        raise ValueError("ldd is required to inventory a Linux package")
    output = subprocess.run(["ldd", str(executable)], check=True, capture_output=True, text=True).stdout
    return sorted({line.split()[0].rsplit("/", 1)[-1] for line in output.splitlines() if line.strip()})


def inspect(stage, release=False):
    stage = Path(stage).resolve(strict=True)
    files = dict(package_files(stage))
    found = [path for name, path in files.items() if name.rsplit("/", 1)[-1] == "licensing.json"]
    if len(found) != 1:
        raise ValueError(f"expected one licensing.json in the package, found {len(found)}")
    notices = found[0].parent
    errors = [f"missing notice: {name}" for name in NOTICES if not (notices / name).is_file()]
    if errors:
        raise ValueError("\n".join(errors))
    config = json.loads((notices / "licensing.json").read_text(encoding="utf-8"))
    build = json.loads((notices / "build-info.json").read_text(encoding="utf-8"))
    third_party = config.get("third_party", [])
    for entry in third_party:
        if not all(entry.get(key) for key in ("name", "version", "license")):
            errors.append(f"third_party entry needs name, version and license: {entry}")

    inventory, linked, warnings = [], [], []
    qt_plugins = declared_qt_plugins(files)
    for name, path in sorted(files.items()):
        component = classify(name, build["name"], third_party, build.get("qml_path"), qt_plugins)
        if component is None:
            errors.append(f"unknown file (declare it in licensing.json): {name}")
        if GPL_ONLY.search(name):
            errors.append(f"GPL-only Qt module: {name}")
        if not path.is_symlink():
            data = path.read_bytes()
            inventory.append({"path": name, "component": component or "unknown",
                              "sha1": hashlib.sha1(data).hexdigest(),
                              "sha256": hashlib.sha256(data).hexdigest()})
            if data.startswith(b"\x7fELF"):
                linked += linked_libraries(path)
        if (re.search(r"\.(pdb|lib|exp|ilk|debug|h)$|Qt6[A-Za-z0-9]*d\.dll$", name)
                or "qmltooling" in name.split("/")):
            (errors if release else warnings).append(f"development file in package: {name}")
    linked = sorted(set(linked))
    errors += [f"GPL-only Qt module linked: {name}" for name in linked if GPL_ONLY.search(name)]

    components = sorted({item["component"] for item in inventory})
    if release:
        if PLACEHOLDER in (notices / "LICENSE").read_text(encoding="utf-8"):
            errors.append("LICENSE does not name a copyright holder")
        if (config.get("qt_modified") or "qt" in components) and not config.get("qt_source_url"):
            errors.append("the package conveys Qt: set qt_source_url in licensing.json")
        if "qt" in components and not any((notices / "qt-third-party").glob("*")):
            errors.append("the package conveys Qt: add its third-party notices in licensing/qt-third-party")
        for runtime, _ in RUNTIMES:
            if runtime in components and runtime not in config.get("reviewed_runtimes", []):
                errors.append(f"review the redistribution terms of {runtime}")
    if errors:
        raise ValueError("\n".join(errors))
    return {"build": build, "config": config, "files": inventory, "linked": linked,
            "components": components, "warnings": warnings}


def spdx(report):
    build, config = report["build"], report["config"]
    own = config["app_license"]
    described = {"application": (build["version"], own), "Qt": (build["qt_version"], config["qt_license"]),
                 "App Kit for Qt toolkit": ("NOASSERTION", "MIT")}
    for runtime, _ in RUNTIMES:
        if runtime in report["components"]:
            described[runtime] = ("NOASSERTION", "NOASSERTION")
    for entry in config.get("third_party", []):
        described[entry["name"]] = (entry["version"], entry["license"])
    identifiers = {name: f"SPDXRef-Package-{index}" for index, name in enumerate(described)}
    packages = [{"SPDXID": identifiers[name], "name": build["name"] if name == "application" else name,
                 "versionInfo": version, "downloadLocation": "NOASSERTION", "filesAnalyzed": False,
                 "licenseConcluded": "NOASSERTION", "licenseDeclared": license_id,
                 "copyrightText": "NOASSERTION"}
                for name, (version, license_id) in described.items()]
    relationships = [{"spdxElementId": "SPDXRef-DOCUMENT", "relationshipType": "DESCRIBES",
                      "relatedSpdxElement": identifiers["application"]}]
    relationships += [{"spdxElementId": identifiers["application"], "relationshipType": "DEPENDS_ON",
                       "relatedSpdxElement": identifiers[name]}
                      for name in described if name != "application"]
    files = []
    for index, item in enumerate(report["files"]):
        identifier = f"SPDXRef-File-{index}"
        files.append({"SPDXID": identifier, "fileName": "./" + item["path"],
                      "checksums": [{"algorithm": "SHA1", "checksumValue": item["sha1"]},
                                    {"algorithm": "SHA256", "checksumValue": item["sha256"]}],
                      "licenseConcluded": "NOASSERTION", "copyrightText": "NOASSERTION"})
        owner = {"qt": "Qt"}.get(item["component"], item["component"])
        relationships.append({"spdxElementId": identifiers.get(owner, identifiers["application"]),
                              "relationshipType": "CONTAINS", "relatedSpdxElement": identifier})
    digest = hashlib.sha256(json.dumps(report["files"], sort_keys=True).encode()).hexdigest()
    epoch = int(os.environ.get("SOURCE_DATE_EPOCH", time.time()))
    created = datetime.datetime.fromtimestamp(epoch, datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    document = {"spdxVersion": "SPDX-2.3", "dataLicense": "CC0-1.0", "SPDXID": "SPDXRef-DOCUMENT",
                "name": f'{build["name"]}-{build["version"]}',
                "documentNamespace": f"urn:sha256:{digest}",
                "creationInfo": {"created": created, "creators": ["Tool: app-kit-for-qt-licenses"]},
                "comment": "Linked system libraries (not in the package): " + ", ".join(report["linked"]),
                "packages": packages, "files": files, "relationships": relationships}
    if own.startswith("LicenseRef-"):
        document["hasExtractedLicensingInfos"] = [
            {"licenseId": own, "extractedText": "See the application's LICENSE file."}]
    return document


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    check = commands.add_parser("check")
    check.add_argument("stage", type=Path)
    check.add_argument("--release", action="store_true", help="also require distribution decisions")
    check.add_argument("--sbom", type=Path)
    args = parser.parse_args()
    try:
        report = inspect(args.stage, args.release)
    except (OSError, ValueError, KeyError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"licenses: check failed\n{error}\n")
    for warning in report["warnings"]:
        print(f"warning: {warning}")
    if args.sbom:
        args.sbom.parent.mkdir(parents=True, exist_ok=True)
        args.sbom.write_text(json.dumps(spdx(report), indent=2) + "\n", encoding="utf-8")
    print(f'licenses: {len(report["files"])} files, components: {", ".join(report["components"])}')


if __name__ == "__main__":
    main()
