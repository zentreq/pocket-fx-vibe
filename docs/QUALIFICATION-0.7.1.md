# Pocket FX VIBE 0.7.1-dev — qualification, 2026-12-14

## Candidate

Source commit `76a71a9c69d1abd3ef7e5b7f1fb202cfe7ce911f`. [CI run 49402200398](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49402200398), [artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49402200398/artifacts/16811214940).
Downloaded ZIP SHA256 `0f0d50fca20274e00f875e2b98b948b8ab64478dc7f9bc7c3d1e1cc89d44a19d`.
WASM SHA256 `3267397e553bf5bc1a59e593ec0e527598e97aed08b2e23f3b49b5dba94c49f2` (894297 bytes).
Outer ZIP and all three inner SHA256 manifest entries verified locally.

## Actual compiled WASM: music fixture

Private, previously supplied music excerpt, 12 seconds decoded to stereo float32 at 48 kHz, input multiplied by 0.65. The track is not committed or redistributed. Pattern runs used 128 BPM manual, fresh firmware init per ID, physical Box control events with screen draws, bank apply, stopped input warm-up, then two bars (3.75 seconds) of rendered stereo. Sound runs used fresh init, native sound bank apply, preview and sustained editor audition, measured four seconds. Compared against the original input to the WASM, not the original Pocket FX device output. Clipping means abs(output) >= 0.99999; invalid means nonfinite or abs(output) > 1.00001.

| Measurement | 0.7.0 | 0.7.1 |
|---|---:|---:|
| Factory pattern runs | 440 | 440 |
| Factory sound runs | 84 | 84 |
| Non-INIT patterns altering signal | 439 | 439 |
| Sounds altering signal | 84 | 84 |
| Invalid output samples | 0 | 0 |
| Pattern runs with clipped samples | 46 | 0 |
| Sound runs with clipped samples | 2 | 0 |
| Worst pattern clipping percentage | 4.7867% | 0% |
| Maximum pattern absolute sample | 1 | 0.97670 |
| Maximum sound absolute sample | 1 | 0.90634 |
| Original controls with measurable endpoint difference | 115/116 | 116/116 |

INIT was exactly dry on both builds. A wet-only soft knee above 0.85 and reduced tonal excitation remove observed full-scale clipping without changing preset values. Native loud dry/bypass transparency verified separately. Internal nonlinear effects and intentional limiter/quantization retain their character; this does not establish zero clipping/distortion for every possible input or parameter combination.

Parameter sweep: test min/max state in a selected contextual configuration per control, identical stereo input and timing, 2 s warm-up and 4 s sustained effect audition. Measurable means RMS waveform difference > 0.00001. The 0.7.0 VINYL SLOPE result was 4.25e-8 with neutral CURVE, versus 0.12052 after independent envelope warps. All 116 controls show a difference on 0.7.1, minimum 0.0036291 (VOWEL B). This is an endpoint/conditional-context check, not exhaustive state verification, perceptual listening, or old hardware equivalence.

## Clock and controller results

Native SDK stage 1 and host/WASM tests passed at 44100, 44118, 48000, 88200 and 96000 Hz; added tests cover raw MIDI channel 10 mapping, note on/off, velocity-zero, CC120/123, release across help/grid, disabling raw MIDI, record and playback, automatic user-pattern length restoration from two bars to saved 64, and independent VINYL slope at neutral curve. Storage is SDK mock, not real IndexedDB or microSD. Local additional mono input tests passed.

The 30-second offline repeated music fixture converged at 127.3, 127.8, 127.9, 127.9, 127.9, 128.0 BPM (5 s intervals). These are measured estimates, not external tempo ground truth. Synthetic decaying kick pulses at 48 kHz, 30 s:

| Injected BPM | Final displayed estimate |
|---:|---:|
| 80 | 80.0 |
| 96 | 96.0 |
| 110 | 109.9 |
| 128 | 127.9 |
| 137 | 136.8 |
| 156 | 156.1 |
| 172 | 171.8 |
| 190 | 95.1 |

The detector still folds very fast tempos into half-time (190 → 95.1). Do not claim full tempo/phase parity, automatic downbeat detection or jitter-free real controller clock behavior. Manual BPM or host transport remain alternatives. No tempo algorithm changed in this revision.

## Performance and outstanding checks

Local Node/V8 256-frame runs at 48 kHz: largest per-pattern mean callback time 0.1164 ms and largest per-pattern p99 1.326 ms. Two pattern runs had at least one callback exceeding the 5.333 ms block budget; maximum observed 12.1335 ms. This includes host scheduling effects; not a hard-real-time Box or browser benchmark. SDK stage 1 on CI reports mean 1.6%, p99.9 4.8%, peak 12% of its 128-frame block on that runner. Physical device overload protection, worst-case simultaneous effects, genuine browser/DAW persistence and controller LEDs/mapping on actual hardware, and comparative listening against original Pocket FX remain outstanding. No claims of physical Box testing or proprietary algorithm equivalence.

## Licensing

No new third-party algorithms or preset content. The changes are independently authored wet-headroom, envelope and state/transport tests. Existing documented GPL provenance remains unchanged.
