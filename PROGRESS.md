# OrbitalPan progress and AI handoff

Last updated 2026-12-28. Release history is in CHANGELOG.md.

## Current Mac download

- **[Send this v0.2.4 installer](https://github.com/jwiley21/FirstPlugin/releases/download/v0.2.4/OrbitalPan-v0.2.4-b9.1-59ffbe9-macOS-Universal.pkg)**. Pushed, CI-built and
  [published](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.4). Tag `v0.2.4` points to plug-in source `59ffbe9`.
  Packaging workflow and scripts at `f3636fe`. Build `b9.1-59ffbe9`.
- Quit Live, double-click the PKG, authenticate if prompted and reopen Live.
  No account, ZIP, Terminal or dragging required. Only
  `OrbitalPan-v0.2.4-b9.1-59ffbe9.vst3` installs to the system VST3 folder.
  Recognized system and active user copies are moved to `OrbitalPan-backup.*`
  under the respective Library/Audio folders. DSP, controls and IDs unchanged.
- Verified anonymous download, 3,158,266 bytes, identical to the tested PKG.
  CI and GitHub SHA-256
  `cdf04eeeeb09cd2d6c39a8d8ede4cdaba597736789caad1a7ce9c5f2014cdda6`.

## Checks completed

- [Universal Mac build](https://github.com/jwiley21/FirstPlugin/actions/runs/52402877436) passed CTest, Rosetta audio regressions
  and the extracted ZIP checks. Both slices passed discovery, audio, state
  restoration at a new sample rate and editor creation. Confirmed executable
  mode, signature, dependencies, version, class IDs and actual Mach-O minima
  (Intel 10.13, arm64 11.0).
- [PKG build and installation tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52404481532) compared the expanded and
  installed payloads to the tested VST3. Native Intel macOS 15.8.3 and
  Apple silicon macOS 26.7.3 passed clean install, upgrade with simulated
  previous copies in both folders and a nested ZIP folder, unrelated ID
  preservation, reinstall and pluginval level 5.
- Local YAML, Bash syntax, distribution XML, component plist, simulated
  backups, ZIP metadata, PKG archive, release tag and digest checks passed.
  No Windows compilation or DAW listening test performed.

## Tester feedback and remaining work

- The DJ reported a folder opening during a Finder drag, a grey file and
  possible discovery trouble with earlier downloads. No confirmed binary
  defect or security warning. Confirm double-click installation, discovery,
  playback and session recall on his Mac. Minimum OS versions untested.
- Unsigned PKG, ad-hoc signed VST3, no Apple notarization. CI used the
  command-line installer. Browser quarantine and Gatekeeper may block a
  double-click. Keep security settings enabled and collect the exact warning.
- For Live 10.1+ (native Apple silicon 11.1+), enable VST3 system folders,
  Option-click Rescan, wait, then search Plug-ins. Keep one copy installed.
  If missing, request the exact step, screenshot, chip, macOS, Live version
  and build. For sound issues include sample rate, buffer and settings.
