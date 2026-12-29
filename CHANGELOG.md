# OrbitalPan version history

Semantic versions describe product changes. Automatic build IDs distinguish
individual pushes and reruns, even when they have the same semantic version.
`VERSION` is authoritative for the current source tree. A version entry records
changes; it does not by itself mean a binary has been published or tested in a DAW.

## 0.4.0 — Scope zoom and website

- Published the Windows x64 ZIP and checksums alongside the Mac downloads
  after [Windows host and pluginval checks](https://github.com/jwiley21/FirstPlugin/actions/runs/52456718886).
  Added a tagged Windows build workflow, ZIP verifier and third-party notices.
  Moved developer setup to BUILDING.md and updated installation instructions.
  The plug-in sources and version are unchanged for this packaging update.

- Magnify the stereo cloud 1.75 times by default, with slightly larger dots.
  At that setting, points louder than about -5 dBFS in a band rest on the rim.
- Add themed - and + buttons under IN/OUT for 1, 1.75, 2.5 and 3.5 times,
  on a linear scale. The choice lasts while the plug-in instance is loaded.
  It is not a parameter and is not saved in projects.
- Add a small www.terrestrialaudio.com line at the bottom of the editor.
- Audio processing, parameters, saved state and VST3 identity are unchanged.
- Published [Mac build `b13.1-26cc12a`](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.4.0) after native
  Intel and Apple silicon installation and pluginval checks. Not yet tried in
  Ableton Live.

## 0.3.0 — Retro cosmic editor

- Use the supplied Terrestrial Audio artwork, add a smoking saucer pilot
  and move the three planet dials with their parameters. Keep editable
  values, reset gestures, frequency legend and build identification.
- Add clickable help beside Scope and IN/OUT. Each live point fades and
  shrinks at its measured stereo position. No decorative orbits.
- Add editor control checks and exercise a richer stereo signal in the
  offscreen preview. DSP, parameters, state and VST3 identity are unchanged.
- Published [Mac build `b12.1-d4cbcf0`](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.3.0) as a PKG and
  ZIP with checksums after native Intel and Apple silicon installation and
  pluginval checks. Not yet tried in Ableton Live.

## 0.2.5 — Audio and vectorscope fixes

- Clear delay lines, filter state and queued scope history on host reset.
  Reject non-finite input samples before they can contaminate later audio.
- Make centre balance and hard-pan endpoints exact, interpolate shelf changes
  during automation and improve the bass filter's internal precision.
  Keep the existing balance law, Width algorithm, parameters and VST3 IDs.
- Analyse only the selected scope source. Sample more phases of sustained
  tones, keep simultaneous stereo pairs and fit full-scale mono in the pad.
  Clear history on source changes and stop repainting after the trail fades.
- Add regression checks for reset, automation, frequency response, DC
  rejection, source switching and recall of all five parameters.
- Handle floating-point rounding at the centre of the XY pad and pass
  audio directly through a neutral shelf once its ramp has finished.
- Published [Mac build `b11.1-3abb700`](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.5) after native Intel and Apple
  silicon installation checks. Updated the direct download link and verified
  the public PKG against the tested artifact.

## 0.2.4 — Mac VST3 installer

- Give the Mac installer build its own version in the filename, plug-in
  metadata and editor so testers can distinguish it from the 0.2.3 ZIP.
  Audio processing, controls and VST3 identity are unchanged.
- Build a double-clickable PKG from the verified Mac ZIP. Install only the
  universal VST3 in the system folder. Back up recognized OrbitalPan copies
  in the system and active user's standard folders, including copies inside
  an extracted OrbitalPan download folder.
- Check the installer payload against the tested plug-in and exercise clean
  installs, upgrades, reinstalls and pluginval on native Intel and Apple
  silicon runners before publication. The tester PKG is unsigned.
- Published `b9.1-59ffbe9` as the v0.2.4 GitHub Release. Updated the README
  to point directly to the verified, account-free PKG download.
- Documented tester confirmation of installation and editor loading in
  Ableton Live after a Gatekeeper warning. Recorded signing, notarization
  and browser installation checks for future releases in PROGRESS.md.

## 0.2.3 — Mac installation and discovery

- Ship only the versioned universal VST3 and one installation guide containing
  the generated build information. Check the ZIP contents, executable mode,
  VST3 class IDs, versions and build metadata before upload.
- Copy the extracted bundle to a clean test VST3 folder and require the host
  to discover it there. Exercise neutral and widened audio, then restore Width
  in a fresh instance at a different sample rate and buffer size.
- No changes to processing, parameters or plug-in identity. The reported
  Ableton discovery issue still needs confirmation on the tester's Mac.
- Added an optional checksum-verified installer outside the ZIP and a
  manual workflow for install, upgrade and pluginval tests on native Intel
  and Apple silicon runners.
- Published `b8.1-40cca62` as the v0.2.3 GitHub Release. Updated the README
  with the install link after the public ZIP passed both native install tests.

## 0.2.2 — Mac compatibility and package verification

- Broadened the Intel deployment target from macOS 11 to macOS 10.13;
  Apple silicon still requires macOS 11+. The host's OS requirements also apply.
- Added a VST3 host smoke test for discovery, reported version, instantiation,
  stereo audio processing, state restore, and editor creation.
- Mac CI now runs audio regressions natively and as x86_64 under Rosetta,
  then loads both slices of the versioned bundle extracted from the final ZIP.
  Shell invocations use CMake-generated executable paths, avoiding assumptions
  about how JUCE maps product names to console executable filenames.
- Packaging checks the extracted signature, executable permissions, stable
  bundle ID, version, both Mach-O minimum OS versions, and system dependencies.
- Clarified greyed-out files, wrong downloads, Live's VST3 requirement (10.1+),
  installation, and the existing plugin-specific quarantine workaround.
- Kept the version/build in the ZIP, folder, actual .vst3, and plugin header.
  Internal identity, parameters and DSP are unchanged. Still an ad-hoc signed,
  non-notarized tester build; older macOS and Ableton need tester confirmation.
- Verified Mac tester artifact: `b7.1-b6903ff` (GitHub run 7); recorded its
  download and checks in README/PROGRESS with a documentation-only follow-up.
- Published the verified rerun `b7.2-b6903ff` as a public GitHub Release asset
  and put the download and Finder/Ableton steps at the top of the README.
  The release ZIP matches the Actions artifact SHA-256.
  [OrbitalPan 0.2.2 release](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.2)

## 0.2.1 — version identification and tester handoff

- Added a visible version and build ID above the plugin's controls.
- Added one VERSION file shared by CMake, plugin metadata, and download metadata.
- Mac ZIPs and their enclosing folders now include the version, workflow build
  number, attempt number, and source commit abbreviation.
- Downloads include BUILD-INFO.txt and this change history for tester feedback.
- Added AGENTS.md and PROGRESS.md to preserve context between AI sessions.
- The actual downloaded `.vst3` bundle is versioned too, as explicitly requested.
  Internal plugin identity remains stable for saved host references. Remove old
  OrbitalPan bundles from scanned plugin folders before installing an update.
- No audio processing or parameter changes relative to 0.2.0.

## 0.2.0 — stereo width and frequency scope

- Added the 0–200% Width dial with smoothed automation, mono-sum preservation,
  stereo generation from dual-mono material, and attenuation of added bass width.
- Added blue low-frequency, green mid-frequency, and red high-frequency scope
  traces with 250 Hz / 4 kHz crossovers and a frequency legend.
- Corrected vectorscope coordinates, trail expiry, stale queues, and capture use.
- Fixed neutral gain, reverb sample-rate setup, and audio-thread allocations.
- Added regression tests and migration of older presets to Width zero.
- Added a universal Mac tester build workflow.
- Fixed top-level C language configuration (`f4266af`) and lipo argument ordering
  (`d3c40da`). The user subsequently reported a successful Mac workflow run.
- Compatibility: neutral output is approximately 3 dB lower than 0.1.0 because
  of the gain correction; reverb timing now follows the host sample rate.

## 0.1.0 — original plugin

- Stereo XY positioning with Depth, Mix, front/back tone and reverb.
- Single-colour input/output stereo scope.
