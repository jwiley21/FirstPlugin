# Orbital Pan

A free stereo VST3 effect for Mac and Windows by [Terrestrial Audio](https://www.terrestrialaudio.com/).
Drag the dot to position a sound, then adjust Depth, Width and Mix.
Use the scope to compare the input and output.

## Download v0.4.0

| Platform | Download | Format |
| --- | --- | --- |
| Mac, Intel and Apple silicon | [Universal installer](https://github.com/jwiley21/FirstPlugin/releases/download/v0.4.0/OrbitalPan-v0.4.0-b13.1-26cc12a-macOS-Universal.pkg) | PKG |
| Windows, 64-bit Intel and AMD | [Windows x64](https://github.com/jwiley21/FirstPlugin/releases/download/v0.4.0/OrbitalPan-v0.4.0-b1.1-26cc12a-Windows-x64.zip) | ZIP |

[Release notes, checksums and manual Mac ZIP](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.4.0)

You need a desktop host that supports VST3 effects on stereo tracks. Quit
your DAW before installing. Keep only one copy in the folders your DAW scans.
Back up your earlier version outside those folders before updating.

### Mac

Open the PKG and follow the installer. It installs the plug-in in
`/Library/Audio/Plug-Ins/VST3/` for all users. It backs up recognized
previous copies in the system and active user's standard VST3 folders.
The manual ZIP is an alternative for a per-user installation.

The installer is unsigned and the plug-in is ad-hoc signed. Neither is
notarized. macOS may ask for approval in Privacy & Security. See
[Apple's guidance](https://support.apple.com/en-us/102445). Keep security
protections enabled. Stop if you see a malware or damaged-file alert.

### Windows

Extract the ZIP. Copy the entire folder ending in `.vst3` to
`C:\Program Files\Common Files\VST3`. Allow administrator access for the
copy if prompted. Keep the folder and its contents together. The Windows
build is unsigned. Keep security protections enabled and stop if the
download is flagged as malware.

### In your DAW

Rescan VST3 plug-ins, search for **OrbitalPan**, and insert it on a stereo
track. In Ableton Live, enable **Use VST3 Plug-In System Folders** under
**Settings → Plug-Ins**. Live 10.1+ supports VST3, and native Apple silicon
requires Live 11.1+. If the plug-in is missing, check for duplicate copies
and confirm that your host is scanning the correct system folder.

To uninstall, close your DAW and remove the OrbitalPan VST3 folder from
the location where you installed it. Save a copy if older projects need it.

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

## Development and feedback

[Third-party notices](THIRD-PARTY-NOTICES.txt) · [Build and release guide](BUILDING.md) · [Version history](CHANGELOG.md) ·
[Verification status](PROGRESS.md)

For a bug report, include the version and build ID shown in the editor,
your OS, DAW, CPU, sample rate, buffer size and steps to reproduce the issue.
