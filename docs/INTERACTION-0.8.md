# Pocket FX VIBE 0.8 — interaction architecture

Status: maintainer-approved design baseline, 2026-12-15. **Not an implemented 0.8 release.** This is the normative interaction contract for 0.8 and subsequent milestones. The existing firmware is 0.7.5-dev at 64c5a69f5c72fd3f850b49061f7f4cda5d68aa6f. Implementation progress and acceptance gates are in [0.8 migration](MIGRATION-0.8.md). Current old-build controls are in [0.7.5 reference](archive/CONTROLS-0.7.5.md). Changes to this contract require an explicit design decision before code changes.

## 1. Product and constraints

I want a standalone, native performance FX instrument, not an FM-1 emulator or a browser-first instrument. The physical VIBE Box is the baseline: 480 × 320 screen, seven endless encoders (A, B, DATA, 1–4), only DATA has a push event, six F soft keys, six K area keys, SHIFT, RETURN, HOME, minus/plus, REC/STOP/PLAY and host-owned volume. No built-in pads, piano keys or separate ENTER on the Box. Touch, external pads, keyboard and DAW are optional accelerators. Every essential operation must be reachable without them.

Design principles:
- One action has one primary path. Explicit button to open a choice; DATA alone turns to browse and clicks to confirm. No A/B switching inside preset browsers.
- Navigation, performance and parameter editing are separate. Opening a page, selecting a lane or browsing does not change the sound, transport or project.
- Global control identities are stable; contextual labels are visible above physical keys. SHIFT shows secondary functions while held. No invisible or conflicting shortcuts.
- Audio is clean and audible before touching any control; STOP does not stop monitoring.
- Shared project state survives view changes. Menus are temporary overlays; pages are persistent workspaces. RETURN closes one overlay level, otherwise returns to LIVE. HOME shows page-specific controls, not another navigation tree.
- Preserve licensed factory data, original authored engines and native parameter IDs/storage formats where compatible. No unlicensed algorithms, graphics, preset content or other projects' code copied.

References: [pinned SDK hardware](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/HARDWARE.md), [UI guide](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/UI-GUIDE.md), [OberVave](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/tree/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/firmwares/obervave-src), [ECHOFIELD](https://philip-bos.github.io/echofield-vibe/), [PlayLoop](https://github.com/zentreq/playloop-fm), [JIANT](https://github.com/juanjiant-bit/JIANT). KRACHT is recommended by the SDK guide; no independent direct site inspection established in the review. Design influences from Blackbox (separate areas/four values), Ableton Move (single navigation encoder), H90 (performance versus edit), Model:Cycles (immediate controls), Circuit Tracks (visible state). These are interaction references, not source admission or a usability certification.

## 2. Permanent global map

| Key | Press | SHIFT + press | Target status |
|---|---|---|---|
| K1 | LIVE | LOOPER | LIVE 0.8; looper reserved 1.1 |
| K2 | BANK overlay | SAVE overlay | 0.8 |
| K3 | SETUP | CLOCK overlay | 0.8 |
| K4 | BYPASS | MIXER | bypass 0.8; mixer reserved 1.2 |
| K5 | FX | SOUNDS overlay | 0.8 |
| K6 | SEQ | SONG | SEQ 0.8; song reserved 1.3 |

Reserved actions are labeled unavailable or omitted until implemented; must not trigger the unshifted action. K4 bypass is an action, not a page. K2 is the primary BANK entry on every page, including FX and setup. No alternative encoder opens BANK. K1/K5/K6 return to their respective workspaces without changing playback or audition state. Repeated page presses are idempotent. Pressing the currently open overlay's own global key dismisses it without applying a merely highlighted item. Other navigation closes the overlay without applying it.

Physical K keys have no permanent Pocket FX print; communicate their roles via SDK captions, selected-area LEDs, on-screen guidance and HOME. The six F captions occupy the SDK bottom strip (y 282–319, six 80px fields, max seven characters for SDK labels). Held SHIFT replaces captions with actual available secondary actions, and releases restore the primary captions. Any dedicated K legend must not obscure the four value columns or active status.

### Encoders

| Encoder | Normal responsibility |
|---|---|
| A | Select effect lane without audition, except an explicit non-FX workspace has no lane context and may leave A inactive |
| B | Master wet/dry, 0–100%; never preset browse or individual sound selection |
| DATA turn / click | Navigate and confirm a menu; in SEQ turn selects a step and click toggles it; in FX step scope turn selects a step, click must not silently toggle it |
| 1–4 | Four labeled values in left-to-right screen order; finer adjustment while SHIFT is held where meaningful |
| VOLUME | Host-owned physical output level; not an FX parameter |

In LIVE and SEQ, 1/2 = selected effect primary controls, 3 = individual lane mix, 4 = manual BPM when internal clock permits. B exclusively owns master mix. In externally synchronized mode show source/lock and do not silently take over tempo. An explicit clock-source change is required. DATA is not a hidden preset shortcut in LIVE; outside lists it may be inactive when no step cursor is shown. During modal overlay browsing A/B and ordinary value encoders do not change the selection; suppress unrelated project edits until dismissal. Global transport/bypass remain available.

### Transport / host

| Key | Normal | SHIFT |
|---|---|---|
| PLAY | Start sequence or request host play | Align to next credible beat, local clock only |
| STOP | Stop sequence, clear manual held FX, retain dry monitoring | Panic: clear active/latched FX, tails and outgoing held notes; preserve dry |
| REC | Toggle FX performance/automation recording | Undo last recording take (reserved until undo exists) |
| − / + | Previous/next bar in step context | Rotate selected lane one step with its parameter data |
| RETURN | Close current overlay or return to LIVE | No custom action |
| HOME | Current page help, toggle/close | Host firmware library |
| SHIFT | Hold for secondary captions | No toggle or hidden mode |

Physical Box constraints: explicitly disable host Play Keys with the documented vibe_play_keys(0) before using SHIFT+K1–K6. Preserve host SHIFT+HOME and HOME long hold. SHIFT+DATA is consumed by SDK soft-key navigation; do not bind it to a custom operation. Do not rely on ENTER; where present it may alias DATA click. Verify real host behavior; a direct WASM event test is not sufficient. No implicit transport reset during page/menu changes. Host clock and position remain authoritative when selected; external clock loss policy is explicit and visible.

## 3. Workspaces

### LIVE (K1; startup and RETURN destination)

Full-screen performance identity: prominent active group/preset, BPM and source/confidence, input/output activity, transport, current bar, selected lane and real active effects. Original audio-reactive visual area; 0.8 may use simple metered activity/phase visualization; elaborate original animations are 1.0, audio deadlines take priority. Four values in aligned columns. No mandatory separate PERFORM page.

| F | Primary | SHIFT |
|---|---|---|
| F1 | Momentary assigned FX 1 (actual FX name/color) | Assign selected FX to trigger 1 |
| F2 | Momentary assigned FX 2 | Assign selected FX to trigger 2 |
| F3 | Momentary assigned FX 3 | Assign selected FX to trigger 3 |
| F4 | HOLD: toggle selected lane latch | Release all latches |
| F5 | ASSIGN overlay | — |
| F6 | TAP tempo | AUTO BPM toggle (respect clock source) |

Record triggers/latches using global REC, including simultaneous trigger presses; releases must release the lane captured at press time, even across a page transition. Assignment is not activation. Overlay opening must not clear current latches or interrupt audio. Explicit STOP/panic or a committed project transition defines when state is cleared.

### SEQ (K6)

Dedicated 19-lane multibar step grid, visible selected cell and playhead, 16 steps per visible bar, 1–64 bars. A lane, DATA step and click toggle; minus/plus bar, SHIFT minus/plus rotate. One-bar minus/plus is a no-op, not an implicit rotation. Four values as specified above; exact state ranges. Do not modify step automation just by navigating.

| F | Primary |
|---|---|
| F1 | LENGTH overlay |
| F2 | TOOLS overlay (available tools only) |
| F3 | PAINT hold at running playhead; stopped paint selected cell |
| F4 | ERASE hold at running playhead; stopped erase selected cell |
| F5 | MUTE/UNMUTE selected sequenced lane |
| F6 | TAP tempo |

SHIFT+F6 AUTO as in LIVE. Length change shows selected/actual bar counts and applies only after confirmation; destructive truncation confirmation. TOOLS is the home for copy/paste/clear, undo/redo, probability, ratchet, swing, fills and automation tools as implemented. Unimplemented items are not actionable. Mute is non-destructive; distinguish sequence mute from manual trigger, which remains usable (explicit acceptance test).

### FX (K5)

Selected effect, sound identity, parameter-bank position, scope and value units; four parameters per bank; no automatic audition on entry, lane change or browse. B remains master mix, never sound browse. DATA selects step in STEP scope. ALL/STEP semantics remain: controls with per-step automation modify selected step/default or all painted cells; other controls remain lane-wide and show that limitation. Fine adjustment uses SHIFT+1–4; no hidden toggle. Explicit audition never records unless recording of a performance trigger is intended.

| F | Primary |
|---|---|
| F1 | Previous parameter bank |
| F2 | Next parameter bank |
| F3 | ALL/STEP |
| F4 | AUDIT: explicit audition toggle |
| F5 | SOUND overlay |
| F6 | TAP tempo |

SHIFT+F6 AUTO; other SHIFT actions not assigned unless specified. Individual sound recall affects only selected lane and its compatible automation; no accidental multi-FX recall. Save user sound via contextual SOUNDS save action.

### SETUP (K3)

Six sections on F1–F6, visible at all times in SETUP:
1. AUDIO — input type/link, signal status, explicit INPUT retry, quiet output-only test; supported gain/monitoring controls.
2. CLOCK — clock source, effective BPM, tap/auto/internal/host/MIDI where supported, confidence, phase and explicit beat/bar align, half/double, quantization and swing as implemented.
3. MIDI — input/output routing, channel, raw fallback opt-in, clock loop prevention, panic.
4. CTRL — controller profiles, MIDI learn, pad map and LED feedback, future multiple independently routed devices.
5. CV/PED — supported clock/CV/pedal mappings and capability state.
6. SYSTEM — storage, display, diagnostics, about, guarded defaults.

DATA turns to navigate setting rows and clicks to edit/confirm; RETURN backs out, then LIVE. In setup subviews use named on-screen actions for input retry/test (not global F6), and assign any 1–4 values visibly. Retain the half-second quiet test tone exclusively on explicit request. Show WAIT/NO IN/SILENT/active signal and input/output meters. Browser firmware cannot force reopening an already-open MediaStream. Host-owned routing/pairing stays in host; do not fabricate BLE discovery, actual controller identity or generic SMC LED protocol. Do not present unavailable controls as working.

## 4. Overlays and transactions

BANK, SOUNDS, CLOCK, SAVE, LENGTH, ASSIGN, TOOLS and confirmations use one common navigation model. Open via explicit button; draw underlying workspace and a compact readable overlay; preserve audio, meters, transport, active preset and cursor context. DATA turns highlight, click confirms; RETURN cancels without mutation. Optional labeled F buttons may jump category, confirm, save or cancel but no other encoder participates in browse/confirm. ENTER is an optional browser/controller alias, not a required Box control.

BANK: K2 opens at current applied preset. Continuous browsing across all 440 entries; optional category−/+ buttons; show group, group-local index/count, highlighted name, active name and dirty marker separately. Future favorites. A click when stopped loads and closes without starting transport. While running, target default next-bar commit with visible QUEUED identity and immediate option in CLOCK; if quantized commit not yet implemented, explicitly label immediate behavior and do not claim queued switching. Pending recall must not show ACTIVE before actual audio-state commit. Keep browsing and applying separate. Returning from a canceled browse leaves both audio and project unchanged. Provide explicit cancellation of a queued recall (BANK overlay cancel-queue action) without conflating it with RETURN canceling browse.

SOUNDS: SHIFT+K5 or FX F5, six authored sounds per original family, user slots and INIT, DATA-only selection; no preview just by browsing. Explicit AUDIT after selection. SAVE: SHIFT+K2, choose user destination, confirm overwrite; distinguish host-persisted from RAM-only. Do not rename project/preset identities on failed write. Keep 32 pattern and four sound slots per lane and their validation. Factory recall retains current sequence length as existing behavior; user recall restores stored length. Preserve existing project/preset settings and stable host parameter IDs. If a format must change, version/migrate and test legacy reload.

CLOCK overlay (SHIFT+K3): source, effective tempo, confidence, internal BPM, beat/bar alignment and quantization. Change clock source only explicitly. LENGTH overlay (SEQ F1): valid powers of two through 64; confirm. ASSIGN overlay (LIVE F5): select trigger slot then lane via DATA turn/click; visible current assignment, commit/cancel. TOOLS: list of implemented tools, destructive actions require confirmation; undo history belongs to later implementation.

## 5. Display and state

Common header: workspace name, active preset/group (full name or readable scroll/truncate), dirty/queued distinction, BPM/source/lock, input/output signal and transport. Four values directly aligned above F strip, each with value, unit, selected state and bank when relevant. Contextual LEDs/captions track actual state; reserved functions marked unavailable. Current page help reflects current SHIFT layer, uses correct Box control names. No pseudo-LED rings physically on Box; SDK ring feedback is for remote UI. Touch areas must agree with displayed labels and invoke same action as hardware, never duplicate it.

Implementation boundaries: shared audio/project state, base-page state, overlay stack/draft selection, queued commit and physical held-input ownership are separate. Use a single action dispatcher and a single source for captions/help/action availability. Audio callback consumes bounded commands; no storage/host UI operations in audio callback. Release events are handled globally before modal/page routing. View change must not alter DSP, held note ownership or parameter values. UI redraw cannot cause audio-state changes.

## 6. Release discipline

This document defines assignments, not delivery status. [Migration plan](MIGRATION-0.8.md) lists gates and staging; [roadmap](ROADMAP.md) owns milestone scope. Any future feature must fit existing assigned areas; do not silently repurpose global keys. Maintain one current user control guide and archive older versions. Validate with native, actual browser worklet, actual public host where available, and physical Box-only acceptance separately. Do not mark hardware or external device qualification passed based on simulations. No unlicensed engines or copied reference assets.
