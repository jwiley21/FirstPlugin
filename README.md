# OrbitalPan

OrbitalPan is a stereo VST3 audio effect for Ableton Live and other VST3 hosts.

## Download and install on Mac

**[Download OrbitalPan for macOS](https://github.com/jwiley21/FirstPlugin/releases/download/v0.2.2/OrbitalPan-v0.2.2-b7.2-b6903ff-macOS-Universal.zip)** · [Latest release and instructions](https://github.com/jwiley21/FirstPlugin/releases/latest)

The ZIP works for Apple silicon and Intel and downloads without a GitHub account.
It targets macOS 11+ on Apple silicon and macOS 10.13+ on Intel. Use Live 10.1+
for VST3 or Live 11.1+ for native Apple silicon. Check your version of Live's
own macOS requirements.

1. Quit Ableton Live and unzip the download in Finder.
2. In Finder, press **Command+Shift+G** and go to `~/Library/Audio/Plug-Ins/`.
   Open the `VST3` folder or create it if needed.
3. If you installed an older OrbitalPan, move its `.vst3` out of both
   `~/Library/Audio/Plug-Ins/VST3/` and `/Library/Audio/Plug-Ins/VST3/`.
   Copy the whole `OrbitalPan-v0.2.2-b7.2-b6903ff.vst3` bundle into your user
   `VST3` folder.
4. Open Live and go to **Settings / Preferences → Plug-Ins**. Turn on
   **Use VST3 Plug-In System Folders** and click **Rescan**. Search for
   **OrbitalPan** in Live's **Plug-ins** browser and drag it onto an audio track.

Use Finder for the copy and Live's **Plug-ins** browser to load the effect.
If it does not appear, hold **Option** while clicking **Rescan**. If macOS
blocks this ad-hoc signed tester build, follow the steps for this bundle in
the included `READ-ME-FIRST.txt`. If it still fails, send the exact error,
your macOS and Live versions, and `BUILD-INFO.txt`.
[Ableton's macOS plug-in guide](https://help.ableton.com/hc/en-us/articles/209068929-Using-AU-and-VST-plug-ins-on-macOS)

The released ZIP passed audio tests and plug-in loading checks on Apple
silicon and under Intel Rosetta. The tester's Ableton run is pending.
[Mac CI results](https://github.com/jwiley21/FirstPlugin/actions/runs/42260131512/attempts/2)

## Controls

Drag the orange point around the circular pad to place the signal from left
to right and from front to back.

- Left/right uses equal-power stereo panning.
- Moving toward the front makes the signal slightly brighter and louder.
- Moving toward the back makes the signal darker, quieter, and more reverberant.
- **Depth** controls the strength of the front/back effect.
- **Width** adds 0–200% stereo widening, including on mono material routed to the stereo input. Zero leaves the existing width unchanged. Double-click the dial to reset it.
- **Mix** blends the original and processed signals, including Width.
- **Scope** shows the stereo image; switch between the processed **OUT** signal and original **IN** signal. Low frequencies are blue (below 250 Hz), mids are green (250 Hz–4 kHz), and highs are red (above 4 kHz), with smooth crossover overlap. Mono appears vertically; stereo differences spread horizontally. The cloud is a stereo vectorscope, not a physical front/back or frequency-axis map.

Width uses an original phase-decorrelated mid/side algorithm inspired by the functionality of stereo wideners such as [Polyverse Wider](https://polyversemusic.com/products/wider/); it does not reproduce their proprietary algorithm. The added side signal cancels when summed to mono, preserving the mono sum **relative to Width at zero**, including with the other controls active. A fixed 120 Hz high-pass reduces added bass width. This is not a brick-wall bass crossover or a mono bass switch. Widening can increase stereo peaks; leave headroom in the track.

Version 0.2 corrects the old neutral-position gain boost and reverb sample-rate setup. Existing sessions retain their parameter values and load with Width at zero, but their output level/reverb can change because of those fixes. See [QUALITY_REVIEW.md](QUALITY_REVIEW.md) for the audit, validation, and remaining release checks.

Current project details:

- Version: see [VERSION](VERSION); changes are recorded in [CHANGELOG.md](CHANGELOG.md)
- Format: 64-bit VST3 effect (stereo input and output)
- Language: C++17
- Framework: JUCE 8.0.12 (local checkout or pinned CMake download)
- Windows: 0.2 builds with Visual Studio 2022 and passes the audio regression suite; the previous version was tested in Ableton Live, and 0.2 still needs DAW listening/automation checks
- macOS: the instructions below target both Apple silicon and Intel Macs, but the target Mac still needs to be tested

## Preparing future Mac tester downloads

Run the [Mac tester workflow](.github/workflows/macos-tester.yml) from
**Actions → Build Mac tester download** or push a source update to `main`.
The workflow verifies the extracted ZIP and runs the audio and plug-in tests.
Download the versioned ZIP from the successful run's **Artifacts** section
while signed in. Artifacts expire after 30 days. For a shareable download,
attach the verified ZIP as a GitHub Release asset and update the direct link
above.

## Versions, progress, and tester feedback

[PROGRESS.md](PROGRESS.md) tracks the current handoff, verified results, remaining
work, and tester feedback. [AGENTS.md](AGENTS.md) tells future AI contributors how
to maintain it. [CHANGELOG.md](CHANGELOG.md) records changes by release version.

`VERSION` is the source of the release number, currently `0.2.2`. CMake uses it
for the plugin's version metadata and visible header. Each GitHub build also gets
an automatic ID using the workflow run number, rerun attempt, and short commit.
For example (illustrative):

```text
OrbitalPan-v0.2.2-b12.1-abc1234-macOS-Universal.zip
```

The next push gets a different build number even if VERSION is unchanged.
Rerunning the same build changes the attempt (`b12.2-abc1234`). These identifiers
use GitHub's documented [run variables](https://docs.github.com/en/actions/reference/workflows-and-actions/variables).
The package includes `BUILD-INFO.txt`, `CHANGELOG.md`, and the source commit. The
plugin header shows the same version/build so testers can spot a stale install.

The actual plugin inside that ZIP is named:

```text
OrbitalPan-v0.2.2-b12.1-abc1234.vst3
```

The version/build appears on the **ZIP, enclosing folder, actual .vst3 bundle,
and plugin header**. CMake's intermediate build output is still `OrbitalPan.vst3`;
packaging copies it to the versioned name. The executable inside the bundle and
the internal VST3 ID remain stable so existing projects can use the update.

**Move all older OrbitalPan bundles out of both user/system VST3 folders before
installing the new one.** A distinct filename does not create an independent
plugin identity; do not leave several versions in the scanned folders.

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
5. Confirm the plug-in folder exists with:

   ```bash
   ls "$HOME/Library/Audio/Plug-Ins/VST3/OrbitalPan.vst3"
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
