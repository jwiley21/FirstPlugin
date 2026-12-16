OrbitalPan for Ableton Live on Mac
=================================
Intel macOS 10.13+ or Apple silicon macOS 11+. Use Live 10.1+ for VST3
or Live 11.1+ for native Apple silicon. Check Live's own OS requirements.

INSTALL IN FINDER

1. Quit Live. Unzip the Mac download. Look for this whole plug-in bundle:

   @ORBITALPAN_PACKAGE_PREFIX@.vst3

   A grey file in Open, Import or a folder picker can be normal. Close the
   dialog. You install the plug-in by copying it in Finder. Don't open the
   .vst3, rename it or take anything out of it.

2. In Finder press Command-Shift-G to check each folder below. Move every
   older OrbitalPan*.vst3 to a backup folder outside both locations.

   ~/Library/Audio/Plug-Ins/VST3/
   /Library/Audio/Plug-Ins/VST3/

3. Copy the new .vst3 into the FIRST folder only. If that folder is missing,
   open Terminal and run these two lines to create it and open it in Finder.

   mkdir -p "$HOME/Library/Audio/Plug-Ins/VST3"
   open "$HOME/Library/Audio/Plug-Ins/VST3"

4. Launch Live. In Settings or Preferences > Plug-Ins, turn on Use VST3
   Plug-In System Folders. Click Rescan and let scanning finish. Search for
   OrbitalPan in Live's Plug-ins browser and drag it onto an audio track.
   Play audio and turn Width up from zero to check the effect.

IF IT IS MISSING

Hold Option while clicking Rescan in Live. If macOS specifically blocks
verification, this tester build is ad-hoc signed without Apple notarization.
Only for the trusted release from github.com/jwiley21/FirstPlugin, verify the
ZIP checksum against the release page first. Quit Live and run this single
line in Terminal to remove download quarantine for that plug-in alone.

plugin="$HOME/Library/Audio/Plug-Ins/VST3/@ORBITALPAN_PACKAGE_PREFIX@.vst3" && codesign --verify --strict "$plugin" && xattr -dr com.apple.quarantine "$plugin"

Reopen Live and Option-click Rescan. Leave Mac security settings enabled.
If it still fails, send a screenshot of the exact error, where it happened,
your Mac chip, macOS and Live versions and this file.

BUILD DETAILS
