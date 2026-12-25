#!/usr/bin/env python3
"""Refresh the bundled toolkit snapshot from an explicit clean Git revision."""

import argparse
import hashlib
import io
import json
from pathlib import Path
import re
import runpy
import subprocess
import tempfile
import zipfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True)
    parser.add_argument("--ref", required=True)
    parser.add_argument("--source", type=Path, help="clean Git checkout to read (default: this repository)")
    args = parser.parse_args()
    tool = runpy.run_path(str(Path(__file__).with_name("app-kit-for-qt")))
    root = tool["ROOT"]

    def git(*arguments):
        return subprocess.check_output(["git", "--no-replace-objects", "-C", args.source or root, *arguments])

    try:
        if not re.fullmatch(tool["VERSION"], args.version):
            raise ValueError("expected a version such as 0.1.0 or 0.1.0-git.7530b84")
        if git("status", "--porcelain", "--untracked-files=all"):
            raise ValueError("snapshot requires a clean working tree and index")
        commit = git("rev-parse", "--verify", "--end-of-options", args.ref + "^{commit}").decode().strip()
        files = {}
        blob = io.BytesIO()
        with zipfile.ZipFile(blob, "w") as archive:
            entries = git("ls-tree", "-r", "-z", commit, "--", "LICENSE", "kit").split(b"\0")
            for entry in sorted(filter(None, entries), key=lambda item: item.split(b"\t", 1)[1]):
                metadata, path = entry.decode("ascii").split("\t", 1)
                mode, kind, object_id = metadata.split()
                if mode != "100644" or kind != "blob":
                    raise ValueError(f"snapshot entry must be a regular source file: {path}")
                if not tool["snapshot_member"](path):
                    raise ValueError(f"unsafe toolkit snapshot path: {path!r}")
                data = git("cat-file", "blob", object_id)
                files[path] = hashlib.sha256(data).hexdigest()
                member = zipfile.ZipInfo(path)
                member.create_system = 3  # Store the same UNIX metadata on every host.
                member.external_attr = 0o100644 << 16
                archive.writestr(member, data)
        if not {"LICENSE", "kit/CMakeLists.txt"} <= files.keys():
            raise ValueError("revision does not contain the toolkit and license")
        archive_data = blob.getvalue()
        manifest = {"format": 1, "version": args.version, "commit": commit,
                    "archive_sha256": hashlib.sha256(archive_data).hexdigest(), "files": files}
        destination = root / tool["SNAPSHOT"]
        destination.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(prefix=".pack-", dir=destination) as scratch:
            stage = Path(scratch)
            (stage / "kit.zip").write_bytes(archive_data)
            (stage / "manifest.json").write_bytes(
                (json.dumps(manifest, indent=2, sort_keys=True) + "\n").encode())
            for name in ("kit.zip", "manifest.json"):
                (stage / name).replace(destination / name)
        print(f"Wrote {args.version} from {commit} ({len(files)} files)")
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"pack_snapshot: {error}\n")


if __name__ == "__main__":
    main()
