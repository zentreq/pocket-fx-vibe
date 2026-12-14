# Pocket FX Vibe

A native, open-source performance audio-effects processor built with the VIBE FM SDK, based on the public [Pendel](https://github.com/hugelton/Pendel) firmware by Leo Kuroshita (Hügelton Instruments).

****Status: 0.4.0-dev adds independent audio tempo detection, stereo routing and original Gate/Repeat engines. CI pending.**

[Download the first verified development artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49364860415/artifacts/16798280018) (GitHub login may be required). Extract the outer ZIP; install the inner pocket-fx-vibe.zip into the VIBE plugin, or use the WASM with the native browser host. Start with low monitoring volume and raise Wet mix (defaults to dry).

[Implementation and build instructions](docs/IMPLEMENTATION.md) · [Native CI](https://github.com/zentreq/pocket-fx-vibe/actions)

## Scope

- Reuse the licensed Pendel DSP engine, adapting it to the native host audio API.
- Build an original full-size 480 × 320 interface, RGB pad controls, MIDI, host transport and parameter automation.
- Target one native WebAssembly module for browser, plugin and hardware runtimes.
- No FM-1 emulation, vendor firmware, hardware bootloaders or device-specific updater code.

## Licensing and provenance

Only verified open-source material and independently authored contributions with established redistribution rights may enter this repository. Do not copy private research, proprietary-reference-derived designs, unlicensed assets, binaries, presets or undocumented third-party code. A repository-level license alone is not sufficient evidence for mixed-origin files.

The intended combined firmware license is GPL-3.0-only, as required by Pendel. Preserve original copyright notices and licenses for every component. See [source provenance](docs/SOURCE_PROVENANCE.md) and [port plan](docs/PORTING.md).

## Upstream

- [Pendel](https://github.com/hugelton/Pendel/tree/be86aebf74c1342734f8c9b411170b4562b82667) — DSP foundation, GPL-3.0-only.
- [VIBE FM SDK](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/tree/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324) — native platform, Apache-2.0; separately licensed assets must retain their notices.
- [Native porting guide](https://thefirmwarehub.com/lab/docs/port-from-fm1/).

Independent project; not endorsed by upstream maintainers or hardware vendors. No third-party logos are used.

The earlier 0.1.0-dev was a DSP bring-up only. The new 0.2.0-dev is an original eight-lane performance rack with a one-bar step grid, live triggering, native parameters and transport. No private source or proprietary reference material imported.ndel effects (Crush, Tremolo, Filter, Drive), mono input, wet/dry control and native parameter automation. The sequencer and preset persistence are not implemented yet.

See [MIDI and transport](docs/MIDI.md) for controller mapping and BlackHole monitoring.

The auto-tempo implementation is original and experimental; the selected source and effective BPM are shown on the screen. K1 TAP / K2 AUTO, knob 4 manual. See [implementation notes](docs/IMPLEMENTATION.md).
