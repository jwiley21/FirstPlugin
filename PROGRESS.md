# OrbitalPan progress and AI handoff

Last updated 2026-12-28. Release history is in CHANGELOG.md.

## 0.3.0 editor

- Local redesign based on the supplied Terrestrial Audio PNG with live
  planet controls, stereo cloud, smoke and two help buttons. No processor,
  scope capture, parameter or preset changes.
- Linux x86-64 with plug-in copying disabled passed both CTests. The
  editor checks cover help, source switching, scope off/on, dial bindings,
  reset values, editable inputs and XY drag. Inspected the rendered preview
  using phase-locked tones and then a multi-partial stereo signal.
- Pending Mac build, ZIP, native installer checks and publication. Until
  then the [0.2.5 installer](https://github.com/jwiley21/FirstPlugin/releases/tag/v0.2.5)
  remains the last published build. No listening test or Live confirmation.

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
