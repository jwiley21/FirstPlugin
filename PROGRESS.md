# OrbitalPan progress and AI handoff

Last updated 2026-12-28. Release history is in CHANGELOG.md.

## 0.2.5 release checks

- Fixed host reset leakage, invalid input recovery, exact balance
  endpoints, shelf automation and bass-filter precision. Improved scope
  phase coverage, scaling, source changes and idle repainting. No layout,
  branding, parameter ID, DSP range or plug-in identity changes.
- Linux x86-64 JUCE 8.0.12 build with installation disabled passed both CTests
  and pluginval 1.0.4 strictness 10 with three repetitions. Inspected before
  and after previews. The new reset regression failed on 0.2.4 and passed on
  0.2.5. A local probe tracked zero allocations in 12,000 audio callbacks.
- [First Mac run](https://github.com/jwiley21/FirstPlugin/actions/runs/52416843940)
  passed the host test but failed exact neutral samples. Added explicit
  XY centre rounding, identity shelf bypass and a fused-centre impulse test.
  Retesting before packaging. No 0.2.5 release or listening result yet.
- Windows Application Control blocked juceaide. Check native Windows, audio
  headroom, automation and Live Set recall before distribution. See the
  [engineering review](QUALITY_REVIEW.md) for measurements and limitations.

## Current Mac download (0.2.4)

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

## Published 0.2.4 checks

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
- Local feedback update matched the screenshot to the published build and
  passed `git diff --check`. Documentation only, no new binary or CI run.

## Tester feedback and remaining work

- Tester confirmed the direct PKG download, installation and loading in
  Ableton Live on his Mac. The editor screenshot shows v0.2.4 / b9.1-59ffbe9.
  Keep the versioned single-file PKG for testing. Playback, automation and
  reopening a saved Live Set still need separate confirmation.
- Gatekeeper blocked opening the downloaded unsigned PKG. Apple could not
  verify it for malware. The tester used Privacy & Security > Open Anyway.
  This was a verification warning. The screenshots show no malware detection.
  The VST3 is ad-hoc signed. Neither item is notarized.
- For Live 10.1+ (native Apple silicon 11.1+), enable VST3 system folders,
  Option-click Rescan, wait, then search Plug-ins. Keep one copy installed.
  If missing, request the exact step, screenshot, chip, macOS, Live version
  and build. For sound issues include sample rate, buffer and settings.

## Before wider Mac distribution

- Keep direct GitHub downloads. In a protected release workflow, sign the
  VST3 with Developer ID Application, then the PKG with Developer ID Installer.
  Use secure timestamps, enable hardened runtime for the plug-in and keep
  private keys out of the repository. Follow [Apple's notarization workflow](https://developer.apple.com/documentation/security/customizing-the-notarization-workflow).
- Submit the final signed PKG with notarytool. Require acceptance, staple
  and validate the ticket, verify signatures and check Gatekeeper with
  `spctl --assess --type install --verbose`. Test and hash the stapled file.
- Test the exact release download in a browser on a clean Mac with default
  security settings and no previous exception. Double-click in Finder,
  install without Open Anyway or Terminal, then load in Live and check the
  build. CI command-line installs do not cover this. Minimum OS versions
  remain untested.
