# Pocket FX VIBE

A native, open-source performance audio-effects processor built with the VIBE FM SDK, based on the public [Pendel](https://github.com/hugelton/Pendel) firmware by Leo Kuroshita (Hügelton Instruments). One native WebAssembly module for browser, plugin and hardware; not FM-1 emulation.

**Development status:** 0.8.1-dev software-gate candidate: next-bar recall, cancellation, dry panic/reset and lane/bar editing tools in source. Native and actual pinned SDK Chromium CI passed; physical qualification remains separate. See [migration gates](docs/MIGRATION-0.8.md).

## operation manual

[GitHub Wiki](https://github.com/zentreq/pocket-fx-vibe/wiki) · [Versioned manual source](docs/wiki/Home.md). Numbered chapters, original diagrams and current-version workflows. The Wiki publisher synchronizes the reviewed manual source; publication status is reported in Actions.

## 0.8 interaction contract

[**Approved interaction architecture**](docs/INTERACTION-0.8.md) · [Migration and acceptance gates](docs/MIGRATION-0.8.md) · [Current/version-specific controls](docs/CONTROLS.md) · [Roadmap](docs/ROADMAP.md)

The permanent target controls are K1 LIVE, K2 BANK, K3 SETUP, K4 BYPASS, K5 FX, K6 SEQ. A selects effect lane, B controls master wet/dry, DATA handles navigation and confirmation, and encoders 1–4 edit the four visible values. Preset selection is BANK → turn DATA → click DATA. The physical VIBE Box is the baseline; no keyboard, pads or touchscreen required. These are the candidate's primary assignments; consult the manual for implemented details and remaining gates.

## Downloads and existing functionality

[0.8.1-dev — native and Chromium tested development build](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49439937784/artifacts/16832113889) · [CI](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49439937784).

[0.7.5-dev native-tested candidate](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49424344028/artifacts/16826015620) (browser preset recall failure remains open).
[0.7.3-dev browser-qualified fallback](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49415653975/artifacts/16821275054) (actual BlackHole/Common live routing was not part of CI; use the version-specific controls).

Extract the outer ZIP; install the inner pocket-fx-vibe.zip into the VIBE plugin, or load the WASM in the native browser host. Start with low monitoring volume. All FX inactive at startup; dry input should pass immediately.

Existing implementation: 19 stereo FX lanes (14 independently rebuilt core families plus five Pendel effects), 116 original parameter controls, 137 native parameters overall, 440 authored factory patterns, 84 authored FX sounds, 1–64 bars, step automation, three assignable triggers, user pattern/sound storage, auto/manual/host tempo, MIDI and input diagnostics. The 0.7.0 native parameter schema changed from earlier builds. See [parity audit](docs/PARITY.md), [MIDI and transport](docs/MIDI.md), [implementation/build](docs/IMPLEMENTATION.md), [CI](https://github.com/zentreq/pocket-fx-vibe/actions). Historical qualification: [0.7.1](docs/QUALIFICATION-0.7.1.md), [0.7.2](docs/QUALIFICATION-0.7.2.md), [0.7.3](docs/QUALIFICATION-0.7.3.md). Physical Box, physical controllers and comparative original-device listening remain unqualified.

## Licensing and provenance

Only verified open-source material and independently authored contributions with established redistribution rights may enter this repository. Do not copy private research, proprietary-reference-derived designs, unlicensed assets, binaries, presets or undocumented third-party code. A repository-level license alone is not sufficient evidence for mixed-origin files. Combined firmware GPL-3.0-only; preserve original notices and licenses. No vendor firmware, bootloader or updater code. See [source provenance](docs/SOURCE_PROVENANCE.md) and [port plan](docs/PORTING.md).

- [Pendel](https://github.com/hugelton/Pendel/tree/be86aebf74c1342734f8c9b411170b4562b82667) — GPL-3.0-only.
- [VIBE FM SDK](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/tree/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324) — Apache-2.0; separately licensed assets retain notices.
- [Native porting guide](https://thefirmwarehub.com/lab/docs/port-from-fm1/).

Independent project; not endorsed by upstream maintainers or hardware vendors. No third-party logos used. [Archived pre-0.8 README](docs/archive/README-0.7.5.md).
