# Native port plan

Use public Pendel as the DSP baseline and the native VIBE FM SDK as the exclusive platform layer. Do not use FM-1 emulation or conversion.

## Technical findings

- Pendel uses signed Q15 samples in int32_t, a static arena and an in-place effect rack with a maximum process block of 32 frames (PD_BLOCK).
- The host audio callback can supply variable blocks of 1–256 frames. Split into chunks no larger than PD_BLOCK; verify block-boundary behavior and input/output bounds.
- Convert host float audio to bounded Q15, preserve internal headroom, and convert the final saturated output back to float. Start with the upstream mono effect path feeding both output channels; stereo processing is a later separately tested change.
- Audit PD_FS and generated lookup tables (pd_tables.h / tools/gen_tables.py), delay sizes, oscillator rates and filter coefficients. Never silently substitute a sample rate. Establish a supported baseline and validate 44.1/48/96 kHz before claiming support.
- Use statically allocated memory, no allocation or storage writes in the audio callback. Check arena sizes and SDK memory/import constraints.

## Milestones

1. Close the DSP dependency graph, verify each license, review generated tables, and pin the SDK. Build original upstream host tests as reference.
2. Implement native vibe_on_init, vibe_on_audio, vibe_on_event, vibe_on_draw. Establish passthrough and one real Pendel effect. Verify with SDK checker and host reference renders.
3. Add upstream rack effects and independent control mapping, 480 × 320 screen, native pad LEDs and accessible DATA/ENTER focus.
4. Implement an original performance sequencer using audio-frame timing and host transport; stable parameter IDs for automation, native MIDI I/O and preset storage outside the audio callback.
5. Test variable block sizes, sample rates, silence, clipping, tails, bypass, transport seek/stop, automation and GUI-disabled processing. Compare against original DSP at matched settings. Build WASM and validate browser/plugin; record hardware as untested until physically verified.
6. Publish only cleared source, corresponding build instructions, license/notice texts, test evidence and the native WASM. Verify current contest rules before submission.

## First acceptance gate

A licensed Pendel effect processes actual external audio using the native SDK, with audible parameter changes and no FM-1 emulator. Reference renders, finite output, bounds checks, and successful SDK validation are required. No claim of audio parity or hardware compatibility until measured.
