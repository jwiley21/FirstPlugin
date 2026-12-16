#!/bin/bash
# Run after closing Live. The release supplies the tag, ZIP name and SHA-256.
set -euo pipefail
tag=$1
zip=$2
digest=$3
name="${zip%-macOS-Universal.zip}.vst3"
[[ "$zip" =~ ^OrbitalPan-v[0-9]+\.[0-9]+\.[0-9]+-b[0-9]+\.[0-9]+-[a-f0-9]{7}-macOS-Universal\.zip$ ]]
[[ "$digest" =~ ^[a-f0-9]{64}$ ]]
plugins="$HOME/Library/Audio/Plug-Ins/VST3"
system=/Library/Audio/Plug-Ins/VST3

if [[ -d "$system" ]] && [[ -n "$(find "$system" -iname 'OrbitalPan*.vst3' -print -quit)" ]]; then
    echo "Move old OrbitalPan plug-ins out of $system in Finder, then try again."
    exit 1
fi

work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
if [[ $# == 4 ]]; then
    # CI supplies the verified artifact before the release URL exists.
    cp "$4" "$zip"
else
    curl -fLsS --proto '=https' --proto-redir '=https' --retry 2 \
        "https://github.com/jwiley21/FirstPlugin/releases/download/$tag/$zip" -o "$zip"
fi
echo "$digest  $zip" | shasum -a 256 -c -
ditto -x -k "$zip" unpacked
sourceBundle="unpacked/${zip%.zip}/$name"
codesign --verify --strict --all-architectures "$sourceBundle"
test -x "$sourceBundle/Contents/MacOS/OrbitalPan"

mkdir -p "$plugins"
if [[ -n "$(find "$plugins" -mindepth 2 -iname 'OrbitalPan*.vst3' -print -quit)" ]]; then
    echo "Move nested OrbitalPan copies out of $plugins in Finder, then try again."
    exit 1
fi
shopt -s nullglob nocaseglob
backup=""
for previous in "$plugins"/OrbitalPan*.vst3; do
    id=$(/usr/libexec/PlistBuddy -c 'Print :CFBundleIdentifier' "$previous/Contents/Info.plist" 2>/dev/null || true)
    if [[ "$id" != com.orbitalaudio.orbitalpan ]]; then
        echo "Could not identify $previous. Move it outside the VST3 folder and try again."
        exit 1
    fi
    if [[ -z "$backup" ]]; then
        backup=$(mktemp -d "$HOME/OrbitalPan-backup.XXXXXX")
        echo "Backing up earlier copies to $backup"
    fi
    mv "$previous" "$backup/"
done
ditto "$sourceBundle" "$plugins/$name"
codesign --verify --strict --all-architectures "$plugins/$name"
echo "Installed $name. In Live, enable VST3 System Folders and Option-click Rescan."
