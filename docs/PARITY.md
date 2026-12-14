# Pocket FX 1.7 → VIBE parity audit

## 0.7.0 implementation

Original source: zentreq/pocket-fx at e95db5969a676d66370cf4e69c7a4d1404420ed2. Original 14 families, 116 occupied controls, 440 original patterns, 84 original factory sounds and three trigger assignments. The native port now represents all these data and controls. Extra Pendel Tremolo/Drive/Wah/Fuzz/Noise add 15 controls. Six global controls make 137 native parameters. All DSP for the core fourteen is independently authored for VIBE; the five extras use previously verified public GPL Pendel source.

| Gap from 0.6.1 | 0.7.0 |
|---|---|
| 116 parameters | All original state ranges, occupied controls, 3x3 editor with four-encoder banks and coarse/fine. Original physical values displayed where mapped. |
| 84 original FX sounds | All original authored names and numeric values; six per original family, four user slots + INIT. |
| 440 pattern settings | Original names, masks, category, converted per-step pair and lane-wide state, assignments. Conversion reimplemented from GPL-authored migration tables. |
| Sequence lengths | 1–64 power-of-two bars; grow repeats, shorten discards tail. Recall adapts to current length. |
| Per-step automation | First two values per painted cell, ALL/STEP, rotation carries automation, live recording paints current pair. |
| User storage | 32 pattern files + sound-bank file, version/checksum/bounds validated, explicit save, RAM fallback if host storage fails. |
| Three performance triggers | Dedicated Box PERFORM page, F1–3 hold, Shift+F1–3 assign, F4 reassign. |
| Live paint/erase | F3/F4 held follow playhead, F5 latch. |
| Stereo processing | Native stereo path, stereo modulation/pan/spread/width. |

## Independent engine differences

LOOP: variable-direction history reader, bounded decimated capture, size/swing/decay, pan and mix; VARSPEED: curved speed envelope and bounded capture; GRAIN: up to three triangular-window heads, pitch/tempo combined, jitter/width; RING: four carrier shapes, modulated frequency and channel phase; VINYL: slowing/starting history with scratch, rate, pattern and smoothness; SPECTRUM: 1–4 colored taps; TONAL: two feedback tuned taps with tone/width; CRUSH: quantizer, hold, three-band pre-EQ and drive; FILTER: 16 selections including comb and four original ladder-like colors, two vowel endpoints; PHASER: 1–4 allpasses; MOD: modulated delay, tone modes and feedback; DELAY: musical stereo delay with independent times, two crossfaded pitch feedback taps, tone and quality; REVERB: four-tap recirculating room, predelay, filters, width; LEVEL: gate/tremolo/pan/gain, gain and hard ceiling. Per-lane wet is smoothed, master dry/wet independent. These are native approximations, not original hardware or commercial DSP equivalence. Quality/capture limits differ with sample rate; full granular transport independence, exact filter color/reverb response, transient behavior, automatic downbeat detection and overload protection on real hardware remain unqualified. Parameter-state schema changed from 0.6.1; no DAW automation migration guarantee. 

Verification so far: host tests validate all 440 expanded records and 84 factory sound domains, 64-bar repeats/truncation, rotation, corruption rejection, all fourteen core engines at five sample rates and all 84 factory sounds rendering finite stereo at 48 kHz. SDK stage 1 passed. Browser/DAW/Box listening, individual conditional parameter audibility, actual host storage reload and dense real-device CPU qualification remain outstanding. WASM test harness simulates SDK storage rather than testing IndexedDB/microSD or a DAW.

## Verified candidate

[CI 49397205038](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49397205038), source 2f4f6a6d04ddbc91a018856d4ac617e4660ce368: host DSP/tempo tests, all 440 expanded factory records and 84 domains, five-rate core DSP tests, all 84 sound renders at 48 kHz, SDK stage 1 and five-rate WASM regression passed. The native control test exercises exact original Crush sound values, user sound save/restart, explicit 64-bar length, step editing, stored slot bytes (including 64th bar cell), restart with host storage mock, last-bar audio and first-bar dry, two simultaneous assigned Box triggers, stereo dry/bypass, variable blocks and input retry. It is not a comprehensive MIDI/tempo regression suite for the rewritten control path, or a claim that every parameter is individually audible in every conditional context. The prior 0.6.1 build is still a fallback. [Artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49397205038/artifacts/16810577773), outer SHA256 ae6dd5acb25cd68e7979120c6934d8e0c4eb123f78090fff0a364bf762ded3b8. Outer and inner checksum manifest checked. SDK-generated screenshots include editor, pattern, sound bank, pattern bank and performance page.
