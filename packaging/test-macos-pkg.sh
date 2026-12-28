#!/bin/bash
# Only for fresh hosted runners. This exercises the real system installer.
set -euo pipefail
[[ "${GITHUB_ACTIONS:-}" == true && "${RUNNER_ENVIRONMENT:-}" == github-hosted ]]
pkg="$1"
version=$(tr -d '\r\n' < VERSION)
system=/Library/Audio/Plug-Ins/VST3
user="$HOME/Library/Audio/Plug-Ins/VST3"
name="${pkg%-macOS-Universal.pkg}.vst3"
bundle="$system/$name"
receipt=com.orbitalaudio.orbitalpan.pkg.vst3
install_and_check() {
    if ! sudo /usr/sbin/installer -pkg "$pkg" -target / -verbose; then
        sudo tail -100 /var/log/install.log
        exit 1
    fi
    pkgutil --pkg-info "$receipt" | grep -Fx "version: $version"
    python3 packaging/verify-macos-bundle.py "$bundle" "$version"
    diff -r "$RUNNER_TEMP/expanded/VST3.pkg/Payload/$name" "$bundle"
}

test ! -e "$bundle"
pkgutil --expand-full "$pkg" "$RUNNER_TEMP/expanded"
install_and_check

# Simulate legacy and versioned copies in both standard install locations.
# Also leave an unrelated bundle with a similar filename in the same folder.
test "$(stat -f '%u' /dev/console)" = "$(id -u)"
nested="$user/OrbitalPan-v0.0.1-b1.1-0000000-macOS-Universal"
mkdir -p "$nested" "$user/OrbitalPanOther.vst3/Contents"
ditto "$bundle" "$user/OrbitalPan.vst3"
ditto "$bundle" "$nested/$name"
cp "$bundle/Contents/Info.plist" "$user/OrbitalPanOther.vst3/Contents/"
/usr/libexec/PlistBuddy -c "Set :CFBundleIdentifier org.example.unrelated" "$user/OrbitalPanOther.vst3/Contents/Info.plist"
sudo mv "$bundle" "$system/OrbitalPan.vst3"
install_and_check
test ! -e "$system/OrbitalPan.vst3"
test ! -e "$user/OrbitalPan.vst3"
test ! -e "$nested/$name"
test -d "$user/OrbitalPanOther.vst3"
test -d "$HOME"/Library/Audio/OrbitalPan-backup.*/OrbitalPan.vst3
test -d "$HOME"/Library/Audio/OrbitalPan-backup.*/"$name"
sudo find /Library/Audio -path '*/OrbitalPan-backup.*/OrbitalPan.vst3' -print | grep -q .
install_and_check
echo "PASS clean install, backup, unrelated bundle preservation and reinstall"
