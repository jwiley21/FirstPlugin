#!/bin/bash
# Run on macOS with the verified tester ZIP, build ID and source commit.
set -euo pipefail
archive="$1"
build="$2"
commit="$3"
version=$(tr -d '\r\n' < VERSION)
[[ "$build" =~ ^b[0-9]+\.[0-9]+-[a-f0-9]{7}$ ]]
[[ "$commit" =~ ^[a-f0-9]{40}$ ]]
python3 packaging/verify-macos-zip.py "$archive" "$version" "$build" "$commit"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
ditto -x -k "$archive" "$work/source"
folder=$(basename "$archive" .zip)
prefix=${folder%-macOS-Universal}
plugin="$prefix.vst3"
pkg="${archive%.zip}.pkg"
receipt=com.orbitalaudio.orbitalpan.pkg.vst3
mkdir "$work/root" "$work/resources" "$work/scripts"
ditto "$work/source/$folder/$plugin" "$work/root/$plugin"
sed "s/@PLUGIN_NAME@/$plugin/g" packaging/pkg/preinstall > "$work/scripts/preinstall"
chmod 755 "$work/scripts/preinstall"

# Never let Installer relocate the plug-in to a previous build in Downloads.
pkgbuild --analyze --root "$work/root" "$work/components.plist"
python3 - "$work/components.plist" <<'PY'
import plistlib, sys
from pathlib import Path
path = Path(sys.argv[1])
components = plistlib.loads(path.read_bytes())
for component in components:
    component["BundleIsRelocatable"] = False
    component["BundleOverwriteAction"] = "upgrade"
path.write_bytes(plistlib.dumps(components))
PY
pkgbuild --root "$work/root" --component-plist "$work/components.plist" \
    --identifier "$receipt" --version "$version" --ownership recommended \
    --install-location /Library/Audio/Plug-Ins/VST3 --scripts "$work/scripts" "$work/VST3.pkg"

cat > "$work/distribution.xml" <<XML
<installer-gui-script minSpecVersion="2">
  <title>OrbitalPan v$version ($build)</title>
  <options customize="never" require-scripts="false" hostArchitectures="arm64,x86_64"/>
  <domains enable_anywhere="false" enable_currentUserHome="false" enable_localSystem="true"/>
  <volume-check><allowed-os-versions><os-version min="10.13"/></allowed-os-versions></volume-check>
  <welcome file="welcome.html"/>
  <conclusion file="finish.html"/>
  <choices-outline><line choice="vst3"/></choices-outline>
  <choice id="vst3" visible="false" title="OrbitalPan VST3"><pkg-ref id="$receipt"/></choice>
  <pkg-ref id="$receipt" version="$version">VST3.pkg</pkg-ref>
</installer-gui-script>
XML
cat > "$work/resources/welcome.html" <<HTML
<html><body style="font: 14px Helvetica">
<h2>OrbitalPan v$version</h2>
<p><b>Quit Ableton Live and other audio apps before continuing.</b></p>
<p>This installs a single VST3 effect for all users on this Mac in
<code>/Library/Audio/Plug-Ins/VST3/</code>.</p>
<p>Installer moves previous OrbitalPan copies from the standard system and
current user VST3 folders to backup folders under the corresponding
<code>Library/Audio</code> folder.</p>
<p>Intel and Apple silicon &middot; Tester build $build</p>
</body></html>
HTML
cat > "$work/resources/finish.html" <<HTML
<html><body style="font: 14px Helvetica">
<h2>Find OrbitalPan in Ableton Live</h2>
<p>Open Live and search for <b>OrbitalPan</b> under <b>Plug-ins</b>.
Drag it onto an audio track.</p>
<p>If it is missing, open Settings or Preferences &rarr; Plug-Ins.
Enable <b>Use VST3 Plug-In System Folders</b>, hold <b>Option</b> and
click <b>Rescan</b>. Wait for scanning to finish.</p>
<p>The plug-in header should show v$version &middot; $build.</p>
</body></html>
HTML
productbuild --distribution "$work/distribution.xml" --resources "$work/resources" \
    --package-path "$work" --version "$version" --identifier "$receipt" "$pkg"

# The installer payload must be byte-for-byte identical to the tested VST3.
pkgutil --expand-full "$pkg" "$work/expanded"
diff -r "$work/root" "$work/expanded/VST3.pkg/Payload"
python3 packaging/verify-macos-bundle.py "$work/expanded/VST3.pkg/Payload/$plugin" "$version"
shasum -a 256 "$pkg"
