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
