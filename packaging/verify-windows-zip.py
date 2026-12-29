"""Check a release ZIP against the version, build and source used by CI."""
import argparse
from pathlib import Path
import re
import struct
from zipfile import ZipFile


def require(ok, message):
    if not ok:
        raise ValueError(message)


def verify(archive, version, build, commit):
    require(re.fullmatch(r"[0-9a-f]{40}", commit) and build.endswith("-" + commit[:7]),
            "Build ID must match the full Git revision")
    prefix = f"OrbitalPan-v{version}-{build}"
    root = f"{prefix}-Windows-x64"
    require(archive.name == root + ".zip", "Unexpected archive name")

    bundle = f"{prefix}.vst3"
    contents = f"{root}/{bundle}/Contents"
    binary = f"{contents}/x86_64-win/{bundle}"
    manifest = f"{contents}/Resources/moduleinfo.json"
    metadata = f"{root}/BUILD-INFO.txt"
    guide = f"{root}/README.txt"
    files = {binary, manifest, metadata, guide}
    directories = {name[:i+1] for name in files for i, c in enumerate(name) if c == "/"}

    with ZipFile(archive) as z:
        names = set(z.namelist())
        require(len(names) == len(z.infolist()) and files <= names <= files | directories,
                "Missing, duplicate or unexpected ZIP contents")
        require(z.testzip() is None, "Corrupt archive")
        info = z.read(metadata).decode().splitlines()
        for field in (f"OrbitalPan v{version}", f"Build: {build}", f"Source commit: {commit}",
                      "Uncommitted source changes: no", "Platform: Windows", f"Plugin file: {bundle}"):
            require(field in info, f"Missing build metadata: {field}")
        require(bundle in z.read(guide).decode(), "Installation guide names a different bundle")

        # The JUCE manifest permits trailing commas. Use the same IDs as macOS.
        description = z.read(manifest).decode()
        ids = re.findall(r'"CID"\s*:\s*"([^"]+)"', description)
        require(sorted(ids) == ["ABCDEF011234ABCD4F7262614F726250",
                                "ABCDEF019182FAEB4F7262614F726250"], "VST3 identity changed")
        require(re.findall(r'"Version"\s*:\s*"([^"]+)"', description) == [version] * 3,
                "VST3 version mismatch")
        module = z.read(binary)
        require(module[:2] == b"MZ" and len(module) >= 64, "Missing executable header")
        pe = struct.unpack_from("<I", module, 60)[0]
        require(module[pe:pe+6] == b"PE\x00\x00\x64\x86", "Expected an x64 Windows module")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("version")
    parser.add_argument("build")
    parser.add_argument("commit")
    args = parser.parse_args()
    verify(args.archive, args.version, args.build, args.commit)
    print(f"PASS Windows x64 ZIP, VST3 identity, version and build metadata: {args.archive}")
