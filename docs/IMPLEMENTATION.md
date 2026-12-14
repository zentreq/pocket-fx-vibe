# Native prototype 0.1.0-dev

The first implementation uses four actual public Pendel effects: Crush, Tremolo, Filter (default low-pass mode), Drive (default level). No private overlay, presets, or user assets are used. The four modules are allocated once, with audio state exclusive to the audio flow. The control flow publishes a packed 32-bit atomic snapshot; no waits or host services in the audio path.

The native table generator uses the unchanged upstream Python generator for 44100, 44118, 48000, 88200 and 96000 Hz, selecting the matching tables only at init. Unsupported rates are explicitly shown and safely bypassed. This does not claim that every upstream effect is valid at every rate; only the four selected modules are exposed. A future rate audit must cover each additional effect, especially sample-count-dependent delay lines and coefficients. The current mono IN 1 feeds both output channels; stereo processing is not implemented. The wet mix starts dry for safe input monitoring. Fading through dry on effect selection avoids abrupt hard switching; listening tests still required.

VIBE Box itself has no keyboard or pads (SDK UI-GUIDE.md). Controls must work from encoders, F keys, focus and touch; pads are optional on external controllers and the browser. The UI follows the native soft-key strip rather than the older hardware layout.

## Build and test

Requires Python 3, Git, Zig 0.13.0, Node.js and a C compiler. Run sh tools/test.sh for host sanitizers and DSP checks, then sh tools/build.sh for SDK compilation and validation. The build obtains the pinned SDK via sparse checkout (SDK and necessary open-source tools only), stages the firmware and generated tables, runs vibe-check, and collects output with licenses and the source commit. The SDK emulator and proprietary runtime are not modified or redistributed.

The CI workflow runs these gates and uploads development artifacts only when both pass. No contest submission or public release yet. Browser, plugin, hardware, complete DSP parity and audible switching are not validated by these host tests.

Controls: encoders 1/2 effect parameters; 3 wet mix; 4 effect choice. F1–F4 or optional pads 1–4 select; F5 / pad 5 toggle wet/dry, F6 enables input. HOME opens help, RETURN closes it, DATA/ENTER focuses controls. DAW parameters have stable IDs. Parameter values are normalized for now; physical units, MIDI sequencing, presets, state persistence and routing are future milestones.

## First build evidence (14 December 2026)

[Run 49364860415](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49364860415), source 21d3f6caf72fead9609d4e00bd44a95bb73909bf: host ASan/UBSan tests passed at all five listed sample rates and block lengths 1–256, including exact Q15 Crush comparison after ramp. Native WASM built (350 KiB reported), SDK stage-1 checker passed, including 60 s randomized events, two flows, no NaN/infinity, no forbidden imports, no storage/logging in audio and bounded startup timing. WABT extension check was skipped by SDK checker; generic no-draw sound test was skipped because this is an external-audio processor, not a synth. [Development artifact 16798280018](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49364860415/artifacts/16798280018) (expires 2027-03-14); SHA256 of the uploaded outer ZIP reported by Actions: 461661f948f8e07dd4d002a8fcf33fe967031a3e4bbcf19685d78553bffed2a7. This is not a contest release or hardware claim.

A subsequent source change adds explicit remote encoder rings, return/focus handling, and an external-audio WASM smoke test at all five rates, exercising native parameters and soft keys with display closed. Its independent CI result is required before claiming that revision passed.

## 0.2.0-dev performance redesign

The owner verified loading and effect selection in the browser, but rejected the initial single-effect demo and the UI: clipped single-letter effect headings and an interface unrelated to the performance workflow. The new code independently implements eight public Pendel lanes (Crush, Tremolo, Filter, Drive, Phaser, Auto-wah, Fuzz, Noise), each with a 16-step pattern, a selectable parameter editor, simultaneous serial processing, live hold or latch triggers, internal tempo and host position when playing. Each lane publishes one atomic 32-bit word to the audio flow. A four-millisecond wet ramp reduces switching discontinuities. The grid is a new native design, not an import of previous UI code or assets. No private presets, effect code or reference material copied. Uses public SDK APIs only.

F1 GRID / K6, F2 LIVE, F3 toggle selected cell or latch selected live effect, F4 PLAY/STOP, F5 EDIT / K5, F6 INPUT. Encoders 1/2 select lane/step in GRID, edit parameters in EDIT; encoder 3 master wet, encoder 4 tempo (EDIT: lane). Pads toggle steps in GRID and hold lanes in LIVE. The pattern is empty initially, so input passes dry even at 100% master mix. Host transport is followed when playing; local clock is used otherwise. One bar only, no persistent patterns, no full stereo, no live overdub yet. All parameters are normalized initially; physical units, additional licensed effects, multibar patterns, external MIDI notes/CC mapping and storage remain future work.

CI now exercises the compiled WASM at five rates, variable blocks, eight live lanes, simultaneous triggers, master bypass and clocked steps, and saves SDK-rendered UI screenshots. Automated results are not a physical or listening-test claim.

First 0.2 CI run [49367684453](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49367684453) compiled native WASM and passed SDK checker plus all five performance WASM tests. Artifact packaging failed because the screenshot directory was not created before SDK capture. The follow-up creates the directory and fixes focus ordering; fresh CI required.

## 0.3.0-dev

Adds audio-owned pattern recording, native transport keys, optional raw MIDI input, input/output peak meters and documented host profiles. See [MIDI.md](MIDI.md). The firmware remains mono and one-bar; hardware verification pending.

## 0.4.0-dev: original engines and hybrid tempo

Adds original beat Gate (rhythmic gain with ramp) and Repeat (bounded recent history, seam fade), for ten lanes. Repeat uses up to 96000 16-bit samples per channel, approximately 1–2.18 seconds at supported rates. Both use the shared effective BPM; the first two controls are normalized division/duty or division/depth. Delay, reverse and additional original effects remain future work. IN 1 and IN 2 now process independently when supplied by the host; single input remains dual mono. No assumption that a browser supplies both BlackHole channels; verify host input linking. Audio dry monitoring is independent of play/record and the detector, and no wait for tempo lock is required.

New audio tempo detector uses a low-frequency-weighted onset feature at ~100 Hz, 512-hop ring, 4-second scoring window, scans three candidate lags per hop, normalized mean-centered correlation and grid concentration gates. Interval fallback runs continuously with independent interval estimates. Three agreeing fresh primary observations for acquisition, six for major changes, grace then fresh interval fallback, otherwise HOLD. Manual and host override both. Slew the local automatic BPM at <=8 BPM/s while running, preserving local phase; host position remains authoritative. This is an independently developed heuristic, not the external worker and not phase/downbeat lock. Range approximately 60–176 BPM for primary, ~60–180 for fallback. The UI shows effective BPM and PRIMARY/FALLBACK/HOLD/SEARCH/MAN/HOST. K1 TAP, K2 AUTO, encoder 4 in grid selects manual. Tap or use host clock if pulse interpretation is wrong. The synthetic tests are development fixtures only; real music, conflicting pulses, fallback transitions and device CPU/latency require further validation.

The selector now rejects duplicate observation ticks, counts every unaccepted primary scan toward grace and requires a recently confirmed interval cluster rather than merely a recent onset. Native interval confirmation freshness is one second (not the external experiment's 100 ms trace freshness), chosen to accommodate slow beat arrivals. The fault-injection unit test checks votes, grace, fallback/recovery, six-vote challengers and stale HOLD independently of music recognition.
