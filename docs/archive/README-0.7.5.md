# Pocket FX Vibe

A native, open-source performance audio-effects processor built with the VIBE FM SDK, based on the public [Pendel](https://github.com/hugelton/Pendel) firmware by Leo Kuroshita (Hügelton Instruments).

**Status: 0.7.3-dev — direct multi-FX preset workflow, active preset identity, input diagnostics; native and pinned SDK Chromium CI passed. BlackHole/Common live retest pending.**

[Download verified 0.7.0-dev development artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49397205038/artifacts/16810577773) (GitHub login may be required). Extract the outer ZIP; install the inner pocket-fx-vibe.zip into the VIBE plugin, or use the WASM with the native browser host. Start with low monitoring volume. All effects are inactive at startup; dry input should pass immediately.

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

Ten stereo performance lanes, one-bar sequencer, live overdub, host/manual/automatic tempo, optional MIDI and native parameters. Patterns and USER sound edits are session-only. See [control inventory and mapping](docs/CONTROLS.md).

See [MIDI and transport](docs/MIDI.md) for controller mapping and BlackHole monitoring.

The auto-tempo implementation is original and experimental; the selected source and effective BPM are shown on the screen. K1 TAP / K2 AUTO, knob 4 manual on every page. See [implementation notes](docs/IMPLEMENTATION.md).

[Hardware-first roadmap](docs/ROADMAP.md).

See [parity audit](docs/PARITY.md) for what has actually been ported versus independently rebuilt.

0.7.0 changes the native parameter schema; do not assume automation compatibility with earlier development builds. See [parity audit](docs/PARITY.md) and [Box controls](docs/CONTROLS.md).

[Verified 0.7.0-dev artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49397205038/artifacts/16810577773) · [CI 49397205038](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49397205038)

### 0.7.1 verified development candidate

[Download 0.7.1-dev artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49402200398/artifacts/16811214940) · [CI](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49402200398) · [Qualification report](docs/QUALIFICATION-0.7.1.md). Full original library sweep: 440 patterns (INIT dry), 84 sounds, 116 parameter endpoint checks; zero full-scale clipped samples in the repeated music fixture. Saved user lengths restored automatically, VINYL SLOPE corrected, raw MIDI recording regression passed. Hardware/browser retest required.

### 0.7.2 qualified development candidate

[Download](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49406832531/artifacts/16813584770) · [Native + browser CI](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49406832531) · [Qualification report](docs/QUALIFICATION-0.7.2.md). Native 190/220 BPM, confidence-gated bar launch, 19-lane stress, actual Chromium AudioWorklet and IndexedDB reload, SDK Launchpad LED output and SMC-PAD mapping through simulated ports. Hardware and public host retests remain necessary.

### 0.7.3 performance workflow and input diagnostics

B opens the complete multi-FX pattern bank from LIVE/GRID/PERFORM; A selects a group while B/DATA select a preset. F3 applies the complete pattern, another F3 closes the browser, and PLAY starts playback if stopped. The applied group/name remain visible on the sequencer; `*` indicates edited state. Per-FX sound recall remains in FX EDIT. SHIFT+FX opens the pattern bank from any page. F6 requests input; SHIFT+F6 explicitly plays a quiet half-second 440 Hz output test, not a generated input. SILENT means connected buffers but no recent measurable signal. The firmware cannot reopen a live browser MediaStream itself. See [0.7.3 notes](docs/QUALIFICATION-0.7.3.md).

[Download verified 0.7.3](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49415653975/artifacts/16821275054) · [CI](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49415653975) · [Qualification](docs/QUALIFICATION-0.7.3.md).

## 0.7.4 — single-encoder preset workflow (supersedes 0.7.3)

In LIVE/PERFORM, turn the large DATA encoder to open the floating preset overlay and browse; click that same encoder to load and close. Click DATA from the closed view to open at the current preset (first GLITCH entry on INIT). DATA browses continuously across group boundaries. A or F1 CAT jumps groups; B browse is optional. SHIFT+DATA is reserved by the SDK for soft-key navigation. ENTER confirms; RETURN dismisses without applying the highlighted entry. F3 APPLY still supports the previous apply-then-close workflow. GRID/EDIT keep DATA step editing; GRID F1 BANK or SHIFT+K5 opens the preset overlay, then DATA browses and confirms. LIVE latch remains F5. The underlying view, meters, transport and active preset identity remain visible; browsing does not load a preset. Existing audio and DSP unchanged. Native regression covers same-encoder browse/confirm, group change, cancellation and GRID step control; physical encoder behavior still needs direct verification.

## 0.7.5 — explicit BANK, single DATA encoder (supersedes prior preset mappings)

Press F1 BANK in LIVE or GRID to open the floating multi-FX overlay at the currently loaded preset (INIT when fresh). Turn DATA to highlight any preset, continuously across groups; press DATA once to load and close. ENTER and F3 LOAD are equivalent confirms; RETURN cancels without changing the preset. A and B do not control the multi-FX overlay. CAT / CAT- / CAT+ are optional group-jump buttons, not required for browsing. Outside the overlay DATA retains step navigation; in GRID clicking DATA toggles the step. B is reserved for individual sounds in FX EDIT. LIVE F2 now opens PERFORM; K6 opens GRID; SHIFT+K5 remains an alternate explicit bank-opening gesture, including from PERFORM. SHIFT+DATA remains SDK-reserved. No audio or DSP changes. 
