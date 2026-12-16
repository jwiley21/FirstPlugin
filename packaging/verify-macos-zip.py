"""Check the exact tester download before extraction or publication."""
from pathlib import Path
import plistlib
import re
import stat
import sys
import zipfile


def verify(archive, version, build, commit):
    prefix = f"OrbitalPan-v{version}-{build}"
    root = f"{prefix}-macOS-Universal/"
    contents = f"{root}{prefix}.vst3/Contents/"
    guide = root + "READ-ME-FIRST.txt"
    binary = contents + "MacOS/OrbitalPan"
    manifest = contents + "Resources/moduleinfo.json"
    files = {guide, binary, manifest, contents + "Info.plist",
             contents + "PkgInfo", contents + "_CodeSignature/CodeResources"}
    directories = {name[:i+1] for name in files for i, c in enumerate(name) if c == "/"}
    if archive.name != root[:-1] + ".zip" or not build.endswith("-" + commit[:7]):
        raise ValueError("Unexpected release filename or build ID")
    with zipfile.ZipFile(archive) as z:
        names = set(z.namelist())
        if len(names) != len(z.infolist()) or not files <= names <= files | directories:
            raise ValueError(f"Unexpected ZIP contents: missing {files - names}, "
                             f"extra {names - files - directories}, or duplicate entries")
        for entry in z.infolist():
            mode = entry.external_attr >> 16
            if not (stat.S_ISDIR(mode) if entry.is_dir() else stat.S_ISREG(mode)):
                raise ValueError(f"Unexpected ZIP entry type: {entry.filename}")
        if not z.getinfo(binary).external_attr >> 16 & stat.S_IXUSR:
            raise ValueError("Missing executable permission in ZIP")
        if z.testzip() is not None:
            raise ValueError("ZIP checksum failed")
        info = plistlib.loads(z.read(contents + "Info.plist"))
        if info["CFBundleVersion"] != version or info["CFBundleShortVersionString"] != version:
            raise ValueError("Bundle version mismatch")
        # JUCE's VST3 manifest allows trailing commas. Match the stable effect
        # and controller IDs from the previous release without a JSON5 dependency.
        metadata = z.read(manifest).decode()
        if sorted(re.findall(r'"CID"\s*:\s*"([^"]+)"', metadata)) != [
                "ABCDEF011234ABCD4F7262614F726250", "ABCDEF019182FAEB4F7262614F726250"]:
            raise ValueError("VST3 class identity changed")
        if re.findall(r'"Version"\s*:\s*"([^"]+)"', metadata) != [version] * 3:
            raise ValueError("VST3 version mismatch")
        lines = z.read(guide).decode().splitlines()
        if not {f"OrbitalPan v{version}", f"Build: {build}", f"Plugin file: {prefix}.vst3",
                f"Source commit: {commit}", "Uncommitted source changes: no"} <= set(lines):
            raise ValueError("Installation guide and source metadata disagree")
        if build.encode() not in z.read(binary):
            raise ValueError("Expected editor build ID missing from executable")
    print(f"PASS ZIP contents, permissions, VST3 IDs and build metadata: {archive.name}")


if __name__ == "__main__":
    verify(Path(sys.argv[1]), *sys.argv[2:])
