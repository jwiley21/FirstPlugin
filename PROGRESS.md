# OrbitalPan progress and AI handoff

Last updated 2026-12-29. Release history is in CHANGELOG.md.

## Windows distribution

- Added a manually dispatched Windows x64 release build with a static runtime,
  CTest, versioned ZIP, extraction and host testing, pluginval and editor preview.
  YAML and PowerShell syntax checked locally. Awaiting the first CI build
  from the same v0.4.0 source as macOS. No audio or identity changes.

## 0.4.0 release (published)

- [v0.4.0](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.4.0) is public and latest: PKG, ZIP and
  SHA256SUMS.txt from build `b13.1-26cc12a`, tagged at `26cc12a`.
  [Direct PKG download](https://github.com/jwiley21/FirstPlugin/releases/download/v0.4.0/OrbitalPan-v0.4.0-b13.1-26cc12a-macOS-Universal.pkg).
- Adds 1.75x default scope zoom, themed -/+ buttons and a website line. Audio
  processing, parameters and saved state are unchanged since v0.3.0.
- Passed: [universal build and tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52443692171),
  [PKG install and pluginval](https://github.com/jwiley21/FirstPlugin/actions/runs/52444948028) and
  [ZIP install and pluginval](https://github.com/jwiley21/FirstPlugin/actions/runs/52444951378), the last two
  on native Intel and Apple silicon. Anonymous downloads matched.
- Not done: v0.4.0 in Ableton Live, listening, or a Finder/Gatekeeper install.
  Ask whether loud tracks crowd the rim and the website text is readable.

## 0.3.0 release (published)

- [v0.3.0](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.3.0) is public and latest: PKG, ZIP and
  SHA256SUMS.txt from build `b12.1-d4cbcf0`, tagged at `d4cbcf0`.
  [Direct PKG download](https://github.com/jwiley21/FirstPlugin/releases/download/v0.3.0/OrbitalPan-v0.3.0-b12.1-d4cbcf0-macOS-Universal.pkg).
- Passed: [universal build and tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52437407579),
  [PKG install and pluginval](https://github.com/jwiley21/FirstPlugin/actions/runs/52439844887) and
  [ZIP install and pluginval](https://github.com/jwiley21/FirstPlugin/actions/runs/52439848110), the last two
  on native Intel (macOS 15) and Apple silicon (macOS 26).
- Anonymous downloads matched the tested files. PKG payload is byte-identical
  to the ZIP bundle. Since v0.2.5 the processor, scope buffer and widener
  sources are unchanged, and bundle identity metadata differs only in version.
- Not done: v0.3.0 in Ableton Live, listening, automation playback, reopening
  a 0.2.5 Live Set, Finder/Gatekeeper install, minimum macOS versions.
- Release access on the Windows machine: `gh` is not installed. API calls use
  Git Credential Manager's github.com login via `git credential fill`.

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
