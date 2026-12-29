# OrbitalPan progress and AI handoff

Last updated 2026-12-29. Release history is in CHANGELOG.md.

## 0.4.0 public release

- [v0.4.0](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.4.0) now includes
  the Mac universal PKG and manual ZIP, Windows x64 ZIP, separate platform
  checksums and third-party notices. All built from tag v0.4.0 at `26cc12a`.
  DSP, plug-in IDs, saved state and version were left unchanged for this rollout.
- Windows `b1.1-26cc12a` passed [CI](https://github.com/jwiley21/FirstPlugin/actions/runs/52456718886).
  The two CTests passed. A JUCE host scanned the extracted ZIP, loaded
  v0.4.0, tested neutral and widened audio, recalled state at a different
  sample rate and opened the editor. Pluginval passed at strictness 5.
  The rendered editor PNG was reviewed. The workflow YAML and PowerShell
  steps passed local syntax checks.
- The tested ZIP matched the anonymous Windows download. The Windows
  verifier checked the artifact and rejected five modified copies with
  extra or missing files, incorrect IDs, bad architecture or stale metadata.
  Use BUILDING.md for future builds. README.md is the public installation guide.
- Mac `b13.1-26cc12a` passed the [universal build](https://github.com/jwiley21/FirstPlugin/actions/runs/52443692171),
  [PKG checks](https://github.com/jwiley21/FirstPlugin/actions/runs/52444948028)
  and [ZIP checks](https://github.com/jwiley21/FirstPlugin/actions/runs/52444951378)
  on native Intel and Apple silicon. Public PKG and ZIP matched the published
  digests. The ZIP passed the bundle metadata and permissions check again.
- No v0.4.0 listening test, Ableton automation/project recall, physical
  device warning prompts or minimum OS version checks are recorded. Windows
  and the Mac installer are unsigned. The Mac plug-in is ad-hoc signed and
  not notarized. No new tester feedback this release.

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
