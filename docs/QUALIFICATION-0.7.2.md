# Pocket FX VIBE 0.7.2-dev qualification — 2026-12-14

Firmware source/build commit 7ef699773d3306c261d15a5272f8cca260b8619c. [CI 49406832531](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49406832531), [artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49406832531/artifacts/16813584770). ZIP SHA256 ac47cab7cb6ddc03c3e7dea5ad56ea18327b0004eac22c877bacb44fa15c5357; WASM SHA256 123a469e5b255dea3e305323f0d110c181789158a01342a39494267ed34233b7 (899625 bytes). All manifest entries verified. WASM is byte-identical to earlier native-only run 49406350388 (source 3b0b2f1fc6b95ce69493916157bac46b4ae70b14), so local measurements apply to the browser-CI artifact.

## Changes and native regression

Original 100 Hz primary feature search now covers 25–100 hops (approximately 60–240 BPM), tests strong evidence at high tempo and selects supported shorter integer-period harmonics. Interval fallback may maintain an established primary lock but cannot acquire independently; this prevents noise false locks exposed by widening the search. No new external DSP or tempo source. Earlier intermediate CI failures: 49405736158 (220 BPM aliases to 73); 49405896306 and 49406171536 (noise accepted); final native and browser runs pass.

All prior host and WASM suites passed at 44100, 44118, 48000, 88200 and 96000 Hz, including 440 factory data records, 84 sound domains/render checks, native storage mock, input/dry/bypass, MIDI and 64-bar recall. 190 and 220 BPM generated fixtures acquired at all rates; at 48 kHz 189.70 and 220.45. Noise, tone and silence fixtures rejected; quiet 128 BPM acquired 127.88. Local downloaded WASM pulse sweep at 48 kHz for 80/96/110/128/137/156/172/190 yielded 80.0/96.0/109.9/127.9/136.8/156.1/171.8/189.8. Same private repeated music excerpt: 127.3/127.9/127.9/127.9/127.9/127.9 at five-second intervals. No independent music BPM labels; no private audio committed.

## Beat and bar launch

SHIFT+PLAY arms bar 1 at the next credible beat rather than playing a fractional first step. SHIFT+K1 (TAP) tries a repeating 4/4 accent hypothesis; three complete groups must agree on a strong accent. If accent confidence is absent, use next-beat alignment; if beat confidence is absent, manual launch. ARM during wait. Host position remains authoritative. No general downbeat recognition claim. Tests: host accented pulse phase 3.997 at annotated boundary; even pulse train rejects bar hypothesis. Native CI annotated 120 BPM next-beat block error +0.67 ms (block/difference proxy). Additional downloaded-WASM matrix: 15 launches across five rates, sample-level first wet-minus-dry difference >0.0002. Accented 120 BPM SHIFT+K1 launched on next annotated bar with +1.72 to +7.91 ms; unaccented 120 BPM SHIFT+K1 fell back to next beat with +1.72 to +6.98 ms; 190 BPM SHIFT+PLAY +9.01 to +9.93 ms. These are synthetic fixture errors including wet ramp and threshold, not real input/output latency. Real music meter/downbeat can be ambiguous, and no annotated original-hardware capture exists.

## Dense load

CI forces all 19 lanes active on a single sustained host-position step; default controls, 2 s stereo per rate. This is a dense fixed-step stress case, not an entire changing bar. Browser-CI runner p99 including JS overhead: 0.153, 0.131, 0.134, 0.130, 0.136 ms at five rates respectively (block budgets 2.902, 2.901, 2.667, 1.451, 1.333 ms). Separate local downloaded-WASM 64-bar project stress: all 19 lanes on forced step 1, all lane parameters re-randomized within advertised domains every 8192 frames, all lane mixes 100%, 4 s at each rate. Loud synthetic stereo, 128 frames, timing measures WASM call only. Zero invalid output, bounded peaks <=0.970.

| Rate | Blocks | p99 ms | max ms | budget ms | deadline exceedances |
|---:|---:|---:|---:|---:|---:|
| 44100 | 1379 | .415 | 3.007 | 2.902 | 1 |
| 44118 | 1379 | .399 | 2.437 | 2.901 | 0 |
| 48000 | 1500 | .253 | 4.132 | 2.667 | 1 |
| 88200 | 2757 | .221 | .442 | 1.451 | 0 |
| 96000 | 3000 | .238 | 3.032 | 1.333 | 2 |

OS scheduling included. Four exceedances in 10015 measured blocks; no hard real-time guarantee or hardware overload/thermal qualification. SDK callback duration telemetry not established; no adaptive CPU-throttling claim.

## Actual browser worklet, storage and controller translator

New tools/test_browser.mjs runs in Chromium on GitHub Actions with the pinned SDK worklet.js and controllers.js (test-only checkout, not imported into firmware), actual WebAudio and actual IndexedDB. A local Chromium attempt was blocked by administrator policy; CI used its own standard runner test environment. Test page is purpose-built, not the public Firmware Hub page. Actual SDK AudioWorklet reported dry RMS .21841464 and sustained LEVEL gain=0 wet RMS 0. Wrote pat-00.v1 (78196 bytes) and sounds.v1 (1456 bytes); page reload restored both [mode 6, gain 0] and painted pad level .65, no worklet errors. Prior mock covers 64th-bar playback, browser test covers actual persistence. Launchpad Mini MK3 translator input note 81 and configured SMC-PAD channel 10 note 36 produce pad levels .15,1,.15,1,.15 across press/release; six Launchpad LED SysEx messages captured at simulated output port; configured SMC notes 52/53 map PLAY/STOP. No physical MIDI or Bluetooth connection, no verified SMC device LED protocol; use host profile or raw fallback, not both. MIDI timing at actual hardware port and live public Playground/DAW storage remain separate.

## Original-device comparison and hardware acceptance

Synthetic original test fixture: 48 kHz stereo PCM, 128 BPM, eight bars (15 s), annotated stronger beat 1, dry input plus matching 7.5 s native-reference renders for first factory sound of each core family. Generated independently and provided as a downloadable qualification kit with render script, measurements and capture instructions. All fourteen reference outputs differ from dry and are finite. No original device output was supplied, so no comparative listening or sound-equivalence pass. Capture INIT and named sounds on actual Pocket FX 1.7 with identical source, manual 128 BPM, master wet 100, inactive for bars 1–2 and sustain bars 3–6; record full 15 s WAV without per-take normalization. Align latency and compare rhythmic envelope, pitch, tone, channel balance and tails. Device-specific transport and independent DSP may differ.

Physical VIBE Box controls, audio dropouts/latency under dense load, actual storage restart, physical Launchpad/M-VAVE input and LED response, Bluetooth routing and original hardware comparison require the devices. Do not mark them passed. User previously reported no physical Box. No proprietary algorithms, commercial presets or private music introduced.
