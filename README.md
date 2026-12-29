# OrbitalPan

OrbitalPan is a stereo VST3 audio effect for Ableton Live and other VST3 hosts.

## Download and install on Mac

**[Download OrbitalPan v0.3.0 for Mac (.pkg)](https://github.com/jwiley21/FirstPlugin/releases/download/v0.3.0/OrbitalPan-v0.3.0-b12.1-d4cbcf0-macOS-Universal.pkg)** | [ZIP for manual install](https://github.com/jwiley21/FirstPlugin/releases/download/v0.3.0/OrbitalPan-v0.3.0-b12.1-d4cbcf0-macOS-Universal.zip) | [Release notes and checksums](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.3.0)

1. Quit Ableton Live and any other audio apps.
2. Double-click the downloaded **.pkg**. The installer is unsigned, so macOS
   will probably block it. If you trust the download, click **Done**, open
   **System Settings > Privacy & Security** and click **Open Anyway**.
3. Follow the installer. Your Mac may ask for an administrator password.
4. Reopen Live and search **Plug-ins** for **OrbitalPan**. Drag it onto an
   audio track. The header should show **v0.3.0** and **b12.1-d4cbcf0**.

**If the warning says the file contains malware, will damage your computer or
is damaged**, stop and send a screenshot. The plug-in is ad-hoc signed and
nothing is notarized by Apple. Keep your Mac security settings enabled.

**If Live can't find it**, open Settings or Preferences > Plug-Ins and enable
**Use VST3 Plug-In System Folders**. Hold **Option** while clicking **Rescan**.
Wait for indexing to finish, then search again.
[See Ableton's troubleshooting guide](https://help.ableton.com/hc/en-us/articles/115000349184-VST-AU-plug-in-doesn-t-appear-in-Live-s-Browser).

The installer places only `OrbitalPan-v0.3.0-b12.1-d4cbcf0.vst3` in
`/Library/Audio/Plug-Ins/VST3/` for all users. It moves recognized copies
from the system and active user's standard VST3 folders to
`OrbitalPan-backup.*` folders under the corresponding `Library/Audio`.

Targets Intel macOS 10.13+ and Apple silicon macOS 11+. Use Live 10.1+ for
VST3 or Live 11.1+ for native Apple silicon. Live's OS requirements apply.
[Mac build and audio tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52437407579), [installer and pluginval tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52439844887)
and [ZIP install tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52439848110) passed. A tester
confirmed that the v0.2.4 installer worked on their Mac after Gatekeeper
approval. Testing v0.3.0 in Ableton Live is pending.

## Controls

Drag the orange point around the circular pad to place the signal from left
to right and from front to back.

- Left/right adjusts stereo balance with an equal-power curve. At either edge
  it mutes the opposite channel before Width and the dry/wet blend.
- Moving toward the front makes the signal slightly brighter and louder.
- Moving toward the back makes the signal darker, quieter, and more reverberant.
- **Depth** controls the strength of the front/back effect.
- **Width** adds 0–200% stereo widening, including on mono material routed to the stereo input. Zero leaves the existing width unchanged. Double-click the dial to reset it.
- **Mix** blends the original and processed signals, including Width.
- **−** and **+** zoom the scope picture (1×, 1.75× default, 2.5× or 3.5×). The sound is unaffected.
- **Scope** shows the stereo image; switch between the processed **OUT** signal and original **IN** signal. Low frequencies are blue (below 250 Hz), mids are green (250 Hz–4 kHz), and highs are red (above 4 kHz), with smooth crossover overlap. Mono appears vertically; stereo differences spread horizontally. The cloud is a stereo vectorscope, not a physical front/back or frequency-axis map.

Width uses an original phase-decorrelated mid/side algorithm inspired by the functionality of stereo wideners such as [Polyverse Wider](https://polyversemusic.com/products/wider/); it does not reproduce their proprietary algorithm. The added side signal cancels when summed to mono, preserving the mono sum **relative to Width at zero**, including with the other controls active. A fixed 120 Hz high-pass reduces added bass width. This is not a brick-wall bass crossover or a mono bass switch. Widening can increase stereo peaks; leave headroom in the track.

Monitor the output in your DAW, especially when combining front placement,
off-centre balance and Width. The scope shows stereo shape. Use the DAW's
meters to check peaks. OrbitalPan leaves gain above 0 dBFS intact in the
floating-point signal, so leave headroom before export.

Version 0.2 corrected the old neutral gain boost and reverb sample-rate setup.
Sessions saved before Width was introduced load with Width at zero. Newer
sessions restore their saved Width. See [QUALITY_REVIEW.md](QUALITY_REVIEW.md)
for the audit, validation and remaining release checks.

Current project details:

- Version: see [VERSION](VERSION); changes are recorded in [CHANGELOG.md](CHANGELOG.md)
- Format: 64-bit VST3 effect (stereo input and output)
- Language: C++17
- Framework: JUCE 8.0.12 (local checkout or pinned CMake download)
- Windows: 0.2 builds with Visual Studio 2022 and passes the audio regression suite; the previous version was tested in Ableton Live, and 0.2 still needs DAW listening/automation checks
- macOS: the universal installer was tested on Intel and Apple silicon. See [tester feedback and release checks](PROGRESS.md).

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
packaging copies it to the versioned name. The executable inside the bundle and
the internal VST3 ID remain stable so existing projects can use the update.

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

Use these steps if you need to compile OrbitalPan locally. The Mac tester download above is ready to install.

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

The 0.2 Windows build and automated audio tests pass with Visual Studio 2022. The previous version was tested in Ableton Live; the new DSP and controls still need a DAW listening/automation check.

### Requirements

- [Visual Studio 2022 Community](https://visualstudio.microsoft.com/vs/community/) with the **Desktop development with C++** workload
- [CMake](https://cmake.org/download/), selected in the Visual Studio Installer or installed separately
- Git, available from [Git for Windows](https://git-scm.com/download/win)

Open **Developer PowerShell for VS 2022** as Administrator, then run:

```powershell
New-Item -ItemType Directory -Force "$HOME\Plugins" | Out-Null
Set-Location "$HOME\Plugins"
git clone https://github.com/jwiley21/FirstPlugin.git
git clone --depth 1 --branch 8.0.12 https://github.com/juce-framework/JUCE.git "$HOME\JUCE"
Set-Location FirstPlugin
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DJUCE_DIR=$HOME\JUCE"
cmake --build build --config Release --parallel
```

Running the developer shell as Administrator lets the build copy OrbitalPan to the standard 64-bit VST3 folder:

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
