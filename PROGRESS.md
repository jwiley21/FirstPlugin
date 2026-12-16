# OrbitalPan progress and AI handoff

Last updated 2026-12-16. Release history is in CHANGELOG.md.

## 0.2.3 Mac discovery update

- Source pushed at `40cca62`. Mac run 49727109028 in progress at this update.
  Publication and Ableton confirmation pending.
  Tester reports that Live may not have found OrbitalPan. Exact error, chip,
  macOS and Live versions unknown. No confirmed binary defect.
- Simplified ZIP to the versioned VST3 and one guide with generated build info.
  Check exact ZIP contents and identity, simulate a Finder install, scan the
  folder and test audio and non-default Width recall in a fresh VST3 instance.
  DSP, controls and identifiers unchanged.
- Locally verified the 0.2.2 public download hash, integrity, executable mode
  and both Mach-O minima. Workflow YAML and all five Bash steps parsed.
  ZIP fixtures passed, including rejection of extras, missing files, duplicates,
  lost execute permissions and wrong class IDs. Minimum OS and dependency
  fixtures passed. Windows MSVC standard headers unavailable.
- Added an optional Mac installation helper and manual native Intel and
  Apple silicon pluginval workflow. YAML and Bash syntax checked locally.
  Installer and independent host checks pending.

## Previous release

- **0.2.2**. Mac tester build **b7.2-b6903ff** is pushed,
  CI-built, and published in the public `v0.2.2` GitHub Release. The tag points
  to the exact build source, `b6903ff0532430aff78195aa9934e866ecd9cc9a`.
  [Release and installation instructions](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.2)
- ZIP `OrbitalPan-v0.2.2-b7.2-b6903ff-macOS-Universal.zip` contains
  `OrbitalPan-v0.2.2-b7.2-b6903ff.vst3`, `READ-ME-FIRST.txt`, and
  `BUILD-INFO.txt`. The public asset replaces the old Actions artifact link
  in the repository README. [Direct Mac ZIP](https://github.com/jwiley21/FirstPlugin/releases/download/v0.2.2/OrbitalPan-v0.2.2-b7.2-b6903ff-macOS-Universal.zip)
- The handoff changed distribution and documentation. The shipped binary is
  the ZIP from the existing successful rerun, with version 0.2.2 and the
  existing VST3 identity.

## Checks completed

- Run 7, attempt 2 passed both native CTests, the Rosetta audio regression
  suite, and VST3 discovery, instantiation, stereo audio, state and editor
  tests on the extracted bundle in both architecture modes. It verified the
  ad-hoc code signature, executable permissions, bundle identity and version,
  and system-only dependencies. [Mac CI results](https://github.com/jwiley21/FirstPlugin/actions/runs/42260131512/attempts/2)
- From Windows, downloaded the original artifact, checked ZIP integrity,
  bundle ID/version/build metadata and executable mode 755, and independently
  read the Mach-O minimum versions (Intel 10.13, Apple silicon 11.0).
- Downloaded the published asset without authentication (HTTP 200). Its
  SHA-256 matched the CI artifact:
  `0eb42340a131e95ca841c37fa8b0295e035c9d63ba9aa951d70a40a81f70e25c`.
- No fresh Windows compile in this distribution task. The previous attempt
  for 0.2.2 was blocked by Visual Studio discovery and missing headers.

## Tester feedback and remaining work

- Tester previously reported a grey file and an approximate file type error.
  The exact step, message, Mac model, macOS, and Live version are unknown.
  Installation, scanning and playback on the client's Ableton setup remain
  unconfirmed. Rosetta coverage uses Apple silicon hardware.
- Finder installation uses one versioned bundle in the user's VST3 folder.
  Move other OrbitalPan bundles outside both scanned VST3 folders because
  they share one internal identity. Ad-hoc signing can leave a download
  quarantine block. The bundled guide covers that case for this plugin.
- VST3 requires Live 10.1+ or Live 11.1+ for native Apple silicon. If the
  plugin does not appear, collect the exact error, Mac chip, macOS version,
  Live version, and BUILD-INFO.txt. For audio issues, include the sample
  rate, buffer, and reproduction steps. Listening, automation, CPU, mono
  playback, and project recall in Live still need tester feedback.
