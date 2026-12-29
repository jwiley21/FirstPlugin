# Building and releasing Orbital Pan

## Windows x64 downloads

Run [Build and test Windows VST3](.github/workflows/windows-package.yml)
on main, specifying the release tag or full commit as the source. Confirm
the version in VERSION and the tag match before starting. Use the same
source commit as the Mac build.

The workflow builds Release with the static MSVC runtime and no automatic
installation, then runs the DSP and plug-in load tests. It packages a
versioned VST3 folder, a Windows install guide and build metadata. It loads
the extracted ZIP in a test host, runs pluginval and renders the editor.
Download the ZIP artifact intact and review the editor PNG before publishing.
Verify the build, source commit and VST3 IDs against the Mac release. Attach
the original ZIP and its SHA-256 checksum to that release, then compare an
anonymous download with the tested artifact. Do not move a published tag.

Use the release ZIP verifier from the current checkout before uploading and
again on the public download. For example, from a PowerShell prompt with
the v0.4.0 ZIP in your Downloads folder, run

```powershell
python packaging/verify-windows-zip.py "$HOME\Downloads\OrbitalPan-v0.4.0-b1.1-26cc12a-Windows-x64.zip" 0.4.0 b1.1-26cc12a (git rev-parse "v0.4.0^{commit}")
```

Review THIRD-PARTY-NOTICES.txt when updating JUCE or the SDK and attach
the notices to the release along with the platform checksums.

## Preparing future Mac tester downloads

Run the [Mac tester workflow](.github/workflows/macos-tester.yml) from
**Actions → Build Mac tester download** or push a source update to `main`.
The workflow checks the ZIP contents and copies the extracted plug-in to
a clean VST3 folder. The test host must discover the plug-in there, process
audio and reload saved settings on Apple silicon and under Rosetta.

After a successful push build on `main`, run [Package and test Mac VST3 installer](.github/workflows/macos-package.yml)
with the numeric Mac build run ID from its URL. This workflow checks the ZIP
digest, builds a PKG containing only the verified VST3 and compares the
expanded payload to the source. On disposable Intel and Apple silicon runners
it installs the PKG, tests backups and reinstallation, and runs pluginval.
The older [ZIP installation check](.github/workflows/macos-install.yml)
is for the separate shell installer.

Wait for **both** native jobs to pass. Download the exact PKG artifact within
30 days. Attach it to a GitHub Release tagged at the tested plug-in source
commit, link the packaging run, then compare the anonymous download SHA-256
with the workflow digest. A hosted install test does not exercise browser
quarantine, Finder or Ableton Live on the tester's Mac.

## Versions, progress, and tester feedback

[PROGRESS.md](PROGRESS.md) tracks the current handoff, verified results, remaining
work, and tester feedback. [AGENTS.md](AGENTS.md) tells future AI contributors how
to maintain it. [CHANGELOG.md](CHANGELOG.md) records changes by release version.

`VERSION` is the source of the release number. CMake uses it
for the plugin's version metadata and visible header. Each GitHub build also gets
an automatic ID using the workflow run number, rerun attempt, and short commit.
For example (illustrative):

```text
OrbitalPan-v0.2.4-b12.1-abc1234-macOS-Universal.pkg
```

The next push gets a different build number even if VERSION is unchanged.
Rerunning the same build changes the attempt (`b12.2-abc1234`). These identifiers
use GitHub's documented [run variables](https://docs.github.com/en/actions/reference/workflows-and-actions/variables).
The intermediate ZIP contains the plug-in and one guide. The workflow appends the
generated `BUILD-INFO.txt` to `READ-ME-FIRST.txt` so testers can compare the
build and source commit with the version and build in the plug-in header.

The PKG uses that build's prefix and installs just the plug-in. For example,

```text
OrbitalPan-v0.2.4-b12.1-abc1234.vst3
```

The version/build appears on the **PKG, ZIP, enclosing folder, actual .vst3 bundle,
and plugin header**. CMake's intermediate build output is still `OrbitalPan.vst3`;
packaging copies it to the versioned name. The internal VST3 ID stays stable. The Windows module filename must match the containing bundle.

Keep a single OrbitalPan installed. The PKG backs up recognized copies from
the system and current user's standard VST3 folders. Move copies in custom
locations outside any scanned folders before installing.

For future product updates, edit VERSION and add a changelog entry (PATCH for
fixes, MINOR for features). CI generates build identifiers without committing
changes back to the repository. Local builds show `local-<commit>` with `-dirty`
when there are uncommitted changes. Rerun CMake configuration after changing
source revisions so the local metadata is refreshed. Builds from source archives
without Git metadata show `local-source`. An explicit `-DORBITALPAN_BUILD_ID=...`
can label a manual tester build; use only letters, digits, dots, hyphens or underscores.

Ask testers to include their **version + build ID**, Mac chip, macOS/Ableton
versions, sample rate, buffer size, and reproduction steps with every report.

## macOS: build from source

Use these steps if you need to compile OrbitalPan locally. For a packaged release, see the [installation guide](README.md).

### 1. Open Terminal

In Finder, open **Applications → Utilities → Terminal**.

All commands below are pasted into Terminal. Press **Return** after each command.

### 2. Install Apple's command-line tools

```bash
xcode-select --install
```

Click **Install** in the window that appears and wait for it to finish. If Terminal says the tools are already installed, continue to the next step. The full Xcode application is not required.

### 3. Install Homebrew and CMake

Install [Homebrew](https://brew.sh/):

```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

The Homebrew installer may show a **Next steps** section when it finishes. If it does, copy and run the commands shown there. Then close Terminal, reopen it, and run:

```bash
brew install cmake
```

Confirm that the required tools are available:

```bash
git --version
cmake --version
```

Both commands should print a version number.

### 4. Download OrbitalPan

```bash
mkdir -p "$HOME/Plugins"
cd "$HOME/Plugins"
git clone https://github.com/jwiley21/FirstPlugin.git
cd FirstPlugin
```

Download the same JUCE release used by the tested Windows build:

```bash
git clone --depth 1 --branch 8.0.12 https://github.com/juce-framework/JUCE.git "$HOME/JUCE"
```

### 5. Build and install the plug-in

Paste these commands one at a time:

```bash
cmake -S . -B build -DJUCE_DIR="$HOME/JUCE" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

The first command prepares the build. The second compiles OrbitalPan for the Mac being used and may take several minutes. On an Apple silicon Mac (M1, M2, M3, M4, or newer), a normally opened Terminal builds the native `arm64` plug-in required by native Ableton Live.

The project automatically installs the result here without requiring an administrator password:

```text
~/Library/Audio/Plug-Ins/VST3/OrbitalPan.vst3
```

Confirm that it exists:

```bash
test -d "$HOME/Library/Audio/Plug-Ins/VST3/OrbitalPan.vst3" && echo "OrbitalPan installed successfully"
```

If the success message appears, the build and installation worked.

### 6. Enable OrbitalPan in Ableton Live

1. Open Ableton Live.
2. Open **Live → Settings → Plug-Ins**. Older Live versions call this **Preferences**.
3. Turn **Use VST3 Plug-In System Folders** on.
4. Wait for Live's background plug-in scan to finish.
5. In Live's Browser, open **Plug-ins** and search for **OrbitalPan**.
6. Drag OrbitalPan onto a stereo audio track.

The user-level VST3 folder used above is one of Ableton's supported macOS locations. Do not select it as a custom VST3 folder; enabling the VST3 system folders is enough. See Ableton's official [macOS plug-in guide](https://help.ableton.com/hc/en-us/articles/209068929-Using-AU-and-VST-plug-ins-on-macOS).

### macOS troubleshooting

#### `brew: command not found`

Reopen Terminal and try again. If it still fails, rerun the Homebrew installer and carefully follow the **Next steps** it prints at the end.

#### `FirstPlugin` already exists

The project was downloaded previously. Update it instead of cloning it again:

```bash
cd "$HOME/Plugins/FirstPlugin"
git pull
```

Then repeat the two commands in step 5.

#### The build fails after a previous attempt

Configure into a fresh build folder, leaving the old one untouched:

```bash
cd "$HOME/Plugins/FirstPlugin"
cmake -S . -B build-mac -DJUCE_DIR="$HOME/JUCE" -DCMAKE_BUILD_TYPE=Release
cmake --build build-mac --config Release --parallel
```

#### OrbitalPan does not appear in Ableton Live

1. Quit every open copy of Live and reopen it.
2. Check that **Use VST3 Plug-In System Folders** is on.
3. Wait a few minutes for indexing to finish.
4. Hold **Option** while clicking **Rescan** to perform a deep rescan.
5. Check for missing or duplicate copies in both VST3 folders with:

   ```bash
   find "$HOME/Library/Audio/Plug-Ins/VST3" /Library/Audio/Plug-Ins/VST3 -iname 'OrbitalPan*.vst3' -prune -print
   ```

On Apple silicon, Live 11.1 and newer only loads VST3 plug-ins built for Apple silicon when Live itself is running natively. This guide builds OrbitalPan natively on the Mac where the commands are run. See Ableton's [Apple silicon plug-in guidance](https://help.ableton.com/hc/en-us/articles/4410323149074-Plug-ins-on-Mac-in-Live-11-1-and-later).

If a command fails, copy the complete error text or take a screenshot before trying unrelated fixes.

## Windows: build and install

For a ready-to-use build, download the Windows ZIP from the [release page](https://github.com/jwiley21/FirstPlugin/releases/latest).

### Requirements

- [Visual Studio 2022 Community](https://visualstudio.microsoft.com/vs/community/) with the **Desktop development with C++** workload
- [CMake](https://cmake.org/download/), selected in the Visual Studio Installer or installed separately
- Git, available from [Git for Windows](https://git-scm.com/download/win)

Open **Developer PowerShell for VS 2022**, then run:

```powershell
New-Item -ItemType Directory -Force "$HOME\Plugins" | Out-Null
Set-Location "$HOME\Plugins"
git clone https://github.com/jwiley21/FirstPlugin.git
git clone --depth 1 --branch 8.0.12 https://github.com/juce-framework/JUCE.git "$HOME\JUCE"
Set-Location FirstPlugin
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DJUCE_DIR=$HOME\JUCE" -DORBITALPAN_COPY_PLUGIN_AFTER_BUILD=OFF -DORBITALPAN_BUILD_TESTS=ON
cmake --build build --config Release --parallel
```

Run `ctest --test-dir build -C Release --output-on-failure` before installing.
If needed, close the host and copy the entire
`build\OrbitalPan_artefacts\Release\VST3\OrbitalPan.vst3` directory to the
standard 64-bit VST3 folder. Avoid duplicate installations.

```text
C:\Program Files\Common Files\VST3\OrbitalPan.vst3
```

In Ableton Live, open **Settings/Preferences → Plug-Ins**, enable **Use VST3 Plug-In System Folders**, and rescan. Ableton documents the same standard folder in its [Windows VST guide](https://help.ableton.com/hc/en-us/articles/209071729-Using-VST-plug-ins-on-Windows).

## Developer notes

The macOS guide uses JUCE 8.0.12 because that is the version in the tested Windows build. Pass any existing JUCE checkout to CMake with:

```bash
cmake -S . -B build -DJUCE_DIR=/absolute/path/to/JUCE -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

The build artifact remains under:

```text
build/OrbitalPan_artefacts/Release/VST3/OrbitalPan.vst3
```

To build the optional standalone application, configure with `-DORBITALPAN_BUILD_STANDALONE=ON`. The default build produces only VST3.

If `JUCE_DIR` is omitted, CMake downloads JUCE 8.0.12 through `FetchContent`.

### Regression checks without installing over an existing plug-in

```bash
cmake -S . -B build/quality -DJUCE_DIR=/absolute/path/to/JUCE -DORBITALPAN_BUILD_TESTS=ON -DORBITALPAN_COPY_PLUGIN_AFTER_BUILD=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build/quality --config Release --parallel
ctest --test-dir build/quality -C Release --output-on-failure
```

On Windows, use `-G "Visual Studio 17 2022" -A x64` when configuring a new build directory. The test executable optionally accepts an absolute PNG filename to render a preview of the editor with synthetic three-band audio. Build artifacts from this configuration stay under `build/quality/OrbitalPan_artefacts/Release/VST3/` until manually installed.
