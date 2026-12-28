# OrbitalPan progress and AI handoff

Last updated 2026-12-28. Release history is in CHANGELOG.md.

## Mac installer in progress

- Pushed source 59ffbe9 for the 0.2.4 VST3-only installer. The DJ reported
  that a folder opened during a drag in Finder. No security alert confirmed.
  The requested setup should avoid Terminal and manual copying.
- [Mac build](https://github.com/jwiley21/FirstPlugin/actions/runs/52402877436)
  running. Added a separate packaging workflow for the tested ZIP. Local YAML,
  Bash syntax, XML, component plist and simulated backup checks passed.
  Mac installation tests and publication are pending. Previous release below.

## Current Mac download

- **0.2.3 / b8.1-40cca62** pushed, CI-built and published. Tag `v0.2.3`
  points to the tested source `40cca624c687464def1b8651fec63d93156ac9aa`.
  [Send this release page](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.3)
  for one-paste installation or Finder steps. The installer is pinned to
  `4155b93` and verified by SHA-256 in the release command.
- [Public ZIP](https://github.com/jwiley21/FirstPlugin/releases/download/v0.2.3/OrbitalPan-v0.2.3-b8.1-40cca62-macOS-Universal.zip)
  contains only `OrbitalPan-v0.2.3-b8.1-40cca62.vst3` and `READ-ME-FIRST.txt`
  with generated build details. DSP, controls and plug-in identity unchanged.
- Anonymous HTTP 200 download, 3,157,616 bytes. SHA-256 matched CI and GitHub
  `f69bff5b2e4bf0d58a9754e95b4bbd573fd2d56ae7cd1611377bfe9a5828b2dd`.

## Checks completed

- [Mac build](https://github.com/jwiley21/FirstPlugin/actions/runs/49727109028)
  on arm64 macOS 15.8.3 passed both CTests and Rosetta audio regressions.
  The extracted ZIP passed signature, architecture, system dependency, version,
  class ID and mode checks. Both modes discovered the installed bundle, ran
  neutral/widened audio at 48 kHz, restored Width in a new 44.1 kHz instance,
  processed widened audio again and created the editor.
- [Pre-release](https://github.com/jwiley21/FirstPlugin/actions/runs/49728432021)
  and [public download tests](https://github.com/jwiley21/FirstPlugin/actions/runs/49728621238)
  passed on Intel macOS 15.8.3 and Apple silicon macOS 26.7.3. The helper
  rejected a bad checksum, installed into a clean test home and backed up
  an older copy during replacement. pluginval 1.0.4 level 5 passed on both,
  including scanning, editor, processing, state and automation.
- Locally rechecked ZIP integrity, exact contents, executable mode 755, bundle
  ID, version, build, stable VST3 IDs and Mach-O minima (Intel 10.13, arm64
  11.0). YAML, Bash, Python and negative package fixtures passed. Windows
  MSVC standard headers unavailable. No Windows build claimed.

## Tester feedback and remaining work

- The DJ reported possible discovery trouble in Live and previously a grey
  file. Exact step and message unknown. No confirmed binary defect. Confirm
  installation, playback and session recall on the DJ's actual Mac before
  changing sound or controls. Minimum OS versions have not been tested.
- Requires VST3 support (Live 10.1+, native Apple silicon Live 11.1+).
  Keep a single OrbitalPan across both user and system VST3 folders. Enable
  VST3 system folders, Option-click Rescan, wait and use Live's Plug-ins browser.
  The build is ad-hoc signed without notarization. Browser download quarantine
  can still interfere. See the guide for the trusted plug-in only.
- If missing, collect a screenshot of Plug-Ins settings or the exact error,
  step, Mac chip, macOS and Live versions, and build/filename. For audio
  issues include sample rate, buffer, settings and steps to reproduce.
