# OrbitalPan engineering review

## 0.4.0 distribution checks

The [current release handoff](PROGRESS.md) records the Windows x64, Intel Mac
and Apple silicon checks. The historical results below apply to the versions
named in each section. Automated tests do not cover listening in a DAW.

## 0.2.5 local verification

The reference build was v0.2.4. Its existing tests passed, but a new test
found a reverb tail after the host requested a reset. The same sequence now
returns silence. In the original scope preview, a sustained 10 kHz stereo
tone collapsed to a few peak positions. The revised preview shows the
phase relationship with both channels sampled at the same instant.

| Check | Result |
| --- | --- |
| Neutral and dry signal | Exact sample equality with the finite test input at neutral and Mix zero. Hard balance fully mutes the opposite channel with Width zero and Mix full. |
| Tone and level | At full Depth, measured front/back gain was within 0.1 dB of ±3 dB at 80 Hz, ±5 dB at 2.5 kHz and ±7 dB at 12 kHz. Opposite-polarity channels isolate the shelf and level by cancelling the reverb send. |
| Width | Preserves the mono sum relative to Width zero through balance, depth, reverb and mix automation. For a constant +0.4/-0.4 stereo input at maximum Width, the measured settled residual at 192 kHz fell from about 0.000019 peak to zero at float output precision. |
| Automation | Identical events in oversized and irregular buffers produced output within 0.000001 per sample with scope off and on. A constant-input front sweep passed the adjacent-sample jump check. |
| Scope | Passed frequency separation, paired channels, phase coverage, source switching, partial-window reset, queue overflow and disable checks. Reviewed before/after software previews with synthetic tones. |
| Sessions | All five parameters round-tripped. A preset predating Width reset it to zero. The compiled VST3 loaded through a JUCE host and recalled Width after switching from 48 to 44.1 kHz. |

Both CTests passed on Linux x86-64 with JUCE 8.0.12, GCC, CMake
RelWithDebInfo and automatic installation disabled. The core DSP tests
cover 44.1, 48, 96 and 192 kHz. Pluginval 1.0.4 passed at strictness 10
with three repetitions. A separate local instrumentation run observed
zero tracked allocations in 12,000 processing callbacks including periodic
resets. This checked C++ new/new[] and linked malloc, calloc and realloc
calls in the test executable. It does not measure DAW scheduling or CPU load.

### Listening and release checks

- Check loudness-matched vocals, bass, drums and full mixes in Live. Sweep
  pan and depth, fold to mono and compare Width to zero at the same settings.
  Use the DAW meters. With synthetic input bounded by ±0.5, the stress run
  reached 1.82 peak at one setting. This is one observation, not a maximum.
  The floating-point path intentionally leaves peaks above unity intact.
- Save, close and reopen a Live Set with automation on all five parameters.
  Check transport stops, jumps and reverb tails, plus IN/OUT and editor
  reopening. Confirm the displayed version before comparing builds.
- [Mac audio and host tests](https://github.com/jwiley21/FirstPlugin/actions/runs/52418568479) and [native installer checks](https://github.com/jwiley21/FirstPlugin/actions/runs/52419828548)
  passed on the released build. Windows Application Control blocked the JUCE
  build helper locally. Windows and listening checks remain open for 0.2.5.

## Historical 0.2 review

The following findings describe the earlier implementation and its tests.
The scope now analyses one selected source and varies sampling phase while
retaining short peaks. The 0.2.5 checks above supersede the older scope notes.

### Implemented

| Finding in 0.1 | Change and practical effect |
| --- | --- |
| No stereo width control | Added an automatable, saved Width dial in the bottom row. Range is 0–200% added width, default zero; original stereo is preserved at zero. A phase-decorrelated mid signal creates width from dual-mono audio, and the existing high-passed side signal is expanded. |
| Mono compatibility needed for widening | Width adds equal-and-opposite side information after the spatial processing. The mono sum therefore matches the same chain with Width zero, within floating-point precision. The fixed 120 Hz high-pass attenuates added low-frequency width. This is an original implementation, not Polyverse's algorithm. |
| Every scope point was blue | Full-rate, fourth-order Linkwitz–Riley analysis splits both channels at 250 Hz and 4 kHz before reducing display traffic. Three simultaneous coloured traces show the stereo distribution of the bands. Crossovers overlap rather than assigning each sample a hard frequency label. |
| Scope coordinates were raw L/R | Use conventional rotated stereo coordinates, with mono vertical and side information horizontal. The XY control still positions the effect independently of the scope. |
| Scope retained samples indefinitely, and inactive source queues filled | Fixed 350 ms trail lifetime; clear trails when switching sources. Drain the other source, discard queued history on opening/toggling, and disable analysis when the editor is closed or Scope is off. |
| Scope storage resized/reset while the UI could read it | Fixed-capacity single-producer/single-consumer storage. Preparing audio only resets producer-owned filter state, leaving consumer indices/storage intact. A full queue drops new display frames without blocking audio. |
| Reverb never received host sample rate | Call `setSampleRate` during preparation, fixing reverb timing above/below 44.1 kHz. Report a four-second tail rather than one second. |
| Neutral settings unintentionally boosted signal by about 3 dB | JUCE Reverb multiplies its dry setting by two; compensate and normalise centre balance to unity. Neutral position, Width zero now passes audio at unity, and Mix zero is exactly dry. |
| Audio callback resized/copied buffers and allocated shelf coefficients | Fixed 32-sample stack scratch space and fixed-storage biquads. No dynamic buffer resizing or reference-counted coefficient creation inside processing. Handles blocks larger than the host's advertised maximum. |
| Tone/reverb updates depended on host block length | Update from smoothed controls every 32 samples; retain the interval across host blocks. Width ramps over 50 ms, like the existing parameters. |
| Older sessions have no Width parameter | Append Width to the parameter list and migrate absent Width to zero, including when loading an old preset after a newer preset. Existing IDs and order are preserved. |
| Local and downloaded framework versions differed | Pin the fallback to JUCE 8.0.12, matching the documented local build. Add optional regression tests and an option to build without automatically installing. |

### Verification

Windows x64 Release VST3 built successfully with MSVC 19.44 and JUCE 8.0.12. CTest passed (1 suite, 0 failures), and the software-rendered editor preview was inspected for the three frequency colours and bottom controls. The build was staged separately and did not overwrite the installed plug-in.

The automated suite exercises:

- Zero-width transparency, mono-sum preservation on random stereo input, stereo generation from mono, and attenuation of added 40 Hz width.
- Neutral unity gain and exact dry output, including empty, single-sample, irregular and oversized buffers.
- The complete processing chain with pan, depth, reverb, mix and Width automation, comparing its mono sum against Width zero.
- New-state round-trip and old-state migration after a nonzero Width setting.
- Blue/green/red separation using 80 Hz, 1 kHz and 10 kHz tones; preservation of simultaneous left/right sample pairs; queue wrap, overflow and discard.
- Sample rates of 44.1, 48, 96 and 192 kHz.

Build and test commands are in the README. A rendered editor preview uses synthetic three-band audio rather than a DAW capture.

### Compatibility and remaining product work

The gain and reverb corrections intentionally change the sound of existing sessions: neutral output is about 3 dB lower than the old steady-state output, and reverb timing now follows the host sample rate. Width itself defaults to zero. Compare existing mixes before replacing a release in a production session.

The current XY horizontal control remains a stereo balance control: moving to an extreme attenuates the opposite input channel rather than folding both inputs into the selected channel. A true stereo positioning mode would require a separate design decision. Widening after balance can also spread a hard-panned signal back across the stereo field.

Before release, audition width on vocals, transient percussion, sustained bass and complete mixes; check headroom, off-centre placement and mono playback in Ableton. Stereo peaks can rise with widening or front-position gain; there is no output trim, peak meter or limiter. Output metering/trim would be useful next additions. Automatic limiting is intentionally absent because it would change dynamics and the mono-sum guarantee.

Still needed for distribution: DAW automation/editor lifecycle soak testing, pluginval or Steinberg host validation, macOS builds/testing, accessible keyboard control of the XY pad, scalable UI, and signed installers. Automated DSP tests and an editor snapshot do not replace listening tests or host validation.

Reference: [Polyverse Wider product page](https://polyversemusic.com/products/wider/) and [Wider manual](https://polyversemusic.com/docs/wider-manual/) describe mono-compatible widening and low-end exclusion. OrbitalPan implements its own algorithm and a fixed bass-protection cutoff, not all Wider features.
