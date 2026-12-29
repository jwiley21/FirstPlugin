# OrbitalPan progress and AI handoff

Last updated 2026-12-28. Release history is in CHANGELOG.md.

## Current Mac tester download

- **[Send this v0.2.5 installer](https://github.com/jwiley21/FirstPlugin/releases/download/v0.2.5/OrbitalPan-v0.2.5-b11.1-3abb700-macOS-Universal.pkg)**. Pushed, CI-built and
  [published](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.5). Tag `v0.2.5` points to `3abb700`. Build `b11.1-3abb700`.
  The anonymous download matched the tested package byte for byte
  (3,161,266 bytes). SHA-256 `e090a28044f1ae1ff1dc10a53c0132c6ec26b2a2723cf79a302dd44c42d90fcd`.
- Quit Live, double-click the PKG, authenticate if prompted and reopen Live.
  Only `OrbitalPan-v0.2.5-b11.1-3abb700.vst3` installs to the system VST3 folder.
  Recognized OrbitalPan copies in the system and active user's standard
  VST3 folders move to backups under their respective Library/Audio folders.
- Unsigned PKG and ad-hoc signed VST3 without Apple notarization. The same
  verification warning as v0.2.4 may appear. No new Ableton test yet.

## 0.2.5 verification

- [First Mac run](https://github.com/jwiley21/FirstPlugin/actions/runs/52416843940) failed the exact neutral
  signal test. Normalized near-zero XY targets, bypassed the identity shelf
  and added an impulse test for fused rounding. Kept the exact assertions.
- [Final Mac build](https://github.com/jwiley21/FirstPlugin/actions/runs/52418568479) passed CTest, Rosetta audio tests and
  host checks on both slices from the extracted ZIP. Verified version, build,
  signature, executable permissions, class IDs, system libraries and Mach-O
  minimum versions (Intel 10.13 and Apple silicon 11.0).
- [Installer checks](https://github.com/jwiley21/FirstPlugin/actions/runs/52419828548) passed clean installation, simulated
  upgrades, backup, reinstall and pluginval level 5 on native Intel and
  Apple silicon. Verified PKG metadata and public download against CI.
- Reproduced the original failure locally with fused multiply-add enabled.
  Linux x86-64 passed both CTests and pluginval level 10 with three repetitions
  on the corrected code. Inspected the updated scope preview.
  The local probe observed zero tracked allocations over 12,000 callbacks.
  Windows Application Control blocked juceaide. See the [engineering review](QUALITY_REVIEW.md).
- Confirm headroom, automation, scope switching and Live Set recall on the
  tester's Mac. No current Windows build, listening test or minimum OS test.

## Tester feedback and remaining work

- For v0.2.4 the tester confirmed the direct PKG download, installation and loading in
  Ableton Live on his Mac. The editor screenshot shows v0.2.4 / b9.1-59ffbe9.
  Keep the versioned single-file PKG for testing. Playback, automation and
  reopening a saved Live Set still need separate confirmation.
- Gatekeeper blocked the unsigned v0.2.4 PKG. Apple could not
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
