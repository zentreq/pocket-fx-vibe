# 0.8 interaction migration — implementation and acceptance gates

Approved architecture: [INTERACTION-0.8.md](INTERACTION-0.8.md), 2026-12-15. Baseline firmware is 0.7.5-dev, 64c5a69f5c72fd3f850b49061f7f4cda5d68aa6f. Implementation has started with 0.8.0-dev. This is the acceptance backlog, not a qualified release. Do not publish a 0.8 binary merely because the architecture is approved.

## Gate 0 — baseline and known regression

Native 0.7.5 CI succeeded; actual Chromium browser BANK+DATA recall assertion failed in [run 49424344028](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49424344028): expected LOOP/CRUSH/FILTER [6,6,250], received [5,12,273]. Root cause not established. Reproduce in actual SDK worklet with ordered event logging, highlighted ID, applied ID and parameter snapshots. Verify the SDK event translator and menu navigation; do not weaken the assertion or label it a test-only issue without evidence. Retain last browser-qualified 0.7.3 as fallback (with old control map). Record version-specific results separately from roadmap. Preserve native audio regression suite and existing saved slot schema.

## Candidate implementation — 0.8.0-dev

A: global K routing, centralized contextual action/caption table, SHIFT labels, host Play Keys opt-out, DATA-only modal navigation, context help in source. B: direct LIVE triggers with release ownership, B master mix, independent lane mix, phase/active-lane display, explicit audition. C: SEQ/FX separation, length/assign/sound/save overlays, confirmed shortening, stopped paint/erase; TOOLS placeholder only. D: six SETUP sections, input retry/output test, raw MIDI toggle, clock options and explicit local beat/bar align; advanced routing not implemented. Gate 0: suspected busy-queue rejection addressed by recall cutoff with audio-owned queue cursor; native and actual browser test added, verification pending. E/F open: atomic boundary/identity commit, quantized recall and cancel, full panic, advanced tool implementation, visual and host/hardware acceptance. No DSP algorithms or preset/parameter schema changes.

## Ordered work

| Stage | Deliverable | Gate |
|---|---|---|
| A | Central actions/captions, K1–K6 routing, explicit Play Keys opt-out, SHIFT state, single overlay navigation, RETURN/HOME | Box-only event matrix; actual browser/SDK event path, regression above resolved |
| B | LIVE integrated three triggers, actual labels, latches, simple original signal/activity display; B master mix; explicit FX audition | simultaneous triggers, release across pages, no sound change on navigation |
| C | SEQ and FX editor separation, four aligned controls, LENGTH/TOOLS/ASSIGN/SOUNDS/SAVE overlays | all 19 lanes, 116 core controls, 440 patterns, 84 sounds, 64 bars, user storage and step automation |
| D | SETUP six sections, AUDIO recovery/test, CLOCK existing detector and source controls, MIDI existing raw/profile functions | no input/clock regressions, real SDK host paths; disable unsupported settings |
| E | Quantized preset commit and explicit queue cancellation; panic; contextual help; polish and acceptance | boundary/host transport/stop tests, real host workflow retest, compare prior render output |
| F | Release 0.8 only after qualification | versioned artifact + checksum + source pin + CI links + exact limitations; current controls doc updated from tested code |

Undo/redo, expanded MIDI routing, advanced animations, audio capture, routing mixer and song mode are reserved milestones. Do not implement them as hidden shortcuts to fill unused buttons. 0.8 may use explicitly labeled immediate recall until quantized switching stage E passes; the release report must state exact behavior. Panic audio tail reset must not affect stored project or dry monitoring. Preserve input and tempo algorithms unless necessary to fix a reproduced regression.

## Acceptance matrix

All mandatory flows are exercised with real Box event IDs (no pads, keyboard, touch or VB_ENTER); then repeat with actual pinned SDK Chromium AudioWorklet. Touch/optional aliases get separate tests. Public Playground on macOS and physical hardware need manual evidence; simulated ports are not physical tests.

| ID | Flow | Pass condition |
|---|---|---|
| A01 | boot, live audio before first gesture | immediate dry stereo/mono; no selector required; correct WAIT/NO IN/SILENT |
| A02 | LIVE → K2 → DATA turn → click | expected exact pattern ID/group and original multi-lane settings, overlay closes, no A/B use |
| A03 | K2 browse across groups; RETURN | unchanged loaded pattern/parameters/transport, current overlay gone |
| A04 | K2 from each workspace; empty/corrupt slot | same navigation; rejects invalid selection without active identity change |
| A05 | running recall, immediate/next bar | no unintended stop/reset; actual committed identity visible; queued and canceled states correct |
| A06 | A lane, B mix, 1–4 visible values | no unintended audition; B affects only master wet; lane mix independent; full dry/bypass transparency |
| A07 | F1–F3 LIVE simultaneous hold/release, SHIFT assign | exact lane identities; release after lane/page/overlay change; no stuck FX |
| A08 | REC → live triggers → STOP/PLAY | recorded steps/pairs play; STOP dry; no accidental recording of browsing or audition |
| A09 | K6 → A/DATA/click; −/+; SHIFT −/+ | exact cell; bar navigation; one-bar no-op; rotation carries values |
| A10 | K5 → 1–4, banks, scope, SHIFT fine | all original controls reachable, scoped behavior and units; explicit audition only |
| A11 | SHIFT+K5 or FX SOUND → DATA click | correct lane-only preset, no other encoder, cancel unchanged |
| A12 | SHIFT+K2 save and reload | overwrite confirmation, correct length/automation/assignments, storage error visible; actual IndexedDB reload |
| A13 | K3 AUDIO/INPUT/test | signal recovery and output-only tone; never auto-tone, browser stream limits described |
| A14 | SHIFT+K3 clock, tap/auto, host lock | source explicit, no accidental tempo takeover, beat/bar alignment and fast tempo regressions |
| A15 | K3 MIDI/controller | raw opt-in, mapped vs raw deduplication, note release/panic, actual SDK simulated port LEDs; hardware claims separate |
| A16 | all pages, overlay, help; SHIFT | captions match dispatcher, global STOP/BYPASS, HOME/RETURN behavior, reserved keys inert, SDK Play Keys disabled and SHIFT+DATA untouched |
| A17 | long/short touch and physical controls | correct hit geometry, no duplicate event, DATA clicks reliably select; actual Box testing when available |
| A18 | dense DSP, storage/edit transitions | bounded audio, no invalid output; timing limits disclosed; full prior regression suite and waveform comparison |
| A19 | visual inspection at 480×320 | no clipping, common header, current and highlighted/queued names distinct, 1–4 aligned, F labels readable |
| A20 | unfamiliar-user task walkthrough | without manual, user finds BANK, play/stop, bypass, FX, SEQ, input recovery; log failed tasks and revise within approved contract |

## Evidence

Automated tests must assert exact state, not just output differs. Browser tests should include actual user-visible overlay/frame identity, event ordering and selection as well as native parameters. Use real UI snapshots rendered by the SDK. Keep native and Chromium results, actual public Playground/DAW testing, physical Box, physical controller LED/Bluetooth and old-hardware listening as separate evidence categories. A lack of hardware is a blocker for those categories, not for documenting or implementing the design.

0.8 specification approved; no implementation or new firmware binary in the architecture-only commit. Existing 0.7.5 browser failure remains open. Any change to the approved permanent mapping requires an explicit design review.

## First candidate evidence

[Native + browser CI 49431023563](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49431023563) passed at source 2d7a59df58b5d8a888c3f397a63665f22ab29837. Exact highlighted GLITCH GRID and recalled [6,6,250] were observed via actual SDK worklet frames. Native STOP/recall without draining edits, global K map, DATA browsing, cancellation and five-rate LIVE/FX/SEQ storage, release, MIDI, mix and bypass regressions passed. Actual IndexedDB reload restored sound and pattern values. This closes the reproduced 0.7.5 recall regression for the tested event sequence, not every possible real host race. The manual publisher verified 17 Wiki pages in [run 49431023228](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49431023228). Subsequent header/AUDIO display refinement requires its own CI. Remaining gates: E (atomic next-bar recall, queue cancellation, panic), C advanced TOOLS, all physical Box and public Playground walkthroughs, visual acceptance across all values and F release. No claim of completed A01–A20 matrix.

## 0.8.1-dev software gates

Candidate source implements E's next-four-beat-bar recall with an immutable prepared snapshot, atomic audio claim/commit and UI acknowledgement; BANK UNQUEUE, stop and local realignment cancel pending recall. Immediate option in CLOCK. Pattern mutation and recording are blocked while a recall is pending; host transport remains authoritative. Local/host-boundary native and actual worklet regressions added. SHIFT+STOP provides immediate dry monitoring with chunked audio-owned DSP reset (64 KiB per callback plus small rack initialization on completion); no outgoing musical notes exist yet. C adds lane/bar copy/paste/clear with destructive confirmation and packed automation preserved. Further undo/redo and advanced tools remain reserved. Display examples use complete 3:2 views. CI pending. Physical Box, public Playground, external-device and comparative listening evidence remain separate; no claim of real hardware deadline qualification.

### 0.8.1-dev qualification evidence

Source 2b4cbce89e70cd9d38e893ee4d6d5640c55e8b69. [Native and actual pinned SDK Chromium CI](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49439937784) passed. New assertions verified old INIT audio and parameter retention until next bar, exact GLITCH GRID values after commit, UNQUEUE, STOP cancellation, immediate option, host four-beat boundary recall, exact saved lane/bar automation after copy/paste/clear, and first-block dry panic plus absence of stale delay at 44100/44118/48000/88200/96000 Hz. Maximum reported reset callback including JS was 0.107 ms in this CI fixture, not a physical hardware deadline guarantee. Actual worklet values before/after/canceled/stopped return were [250,273,273,250]; no worklet errors. Prior controller mock, input recovery and IndexedDB reload also passed. Archive [artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49439937784/artifacts/16832113889) SHA256 a04e2868cdd01cd73a3bb3e72fcd817ee7cc0e1e272a48a207d3a6ba7b2312ff; inner manifest checked. [Wiki validation and publication](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49439937769) passed 14 SVGs at 390/900px in light/dark mode, 17 pages published. All seven SDK screenshots have 480x320 dimensions. Manual examples are schematic, not native captures. Open software gates: more advanced tools/undo and full A01–A20 matrix; non-4/4/host seeks, public host and physical qualification remain explicitly separate.
