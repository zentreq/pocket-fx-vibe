# Pocket FX — VIBE control inventory (0.5.0-dev)

I want every existing function accessible on the VIBE Box without a keyboard, pad controller or encoder click to select sounds. The VIBE FM browser/plugin has 16 pads and 25 keys as additional inputs; they are not required. Hardware and ABI sources: [VIBE hardware](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/HARDWARE.md), [UI guide](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/UI-GUIDE.md). No private FM-1 source or presets imported.

## Observed issue and source audit

I found audio did not start until I turned the FX knob beside the display once. Previous 0.4.0-dev source indeed aliases VE_A with VE_1 for lane choice and VE_B with VE_2 for step selection in Grid/Live. VE_4 changes lane in Edit, tempo elsewhere; K4 duplicates REC; F4 duplicates PLAY/STOP. DATA was assigned to focus navigation, not direct step/preset selection. The rack itself passes dry input when no lanes are active, even at 100% master wet. CI 49374676267 succeeded, but the previous WASM test set a parameter before testing initial audio. Updated test sends audio immediately after init before any parameter, control or draw event. No browser startup/root-cause verification yet. Input state comes from actual audio callback pointers: WAIT = no callback; NO IN = callback without input; IN 1/IN 2/STEREO = buffers supplied, not a guarantee of nonzero samples or audible output. F6 explicitly requests audio; first user button/encoder/touch gesture retries once if input missing. Host may still require permission, audio engine activation or correct routing. No DSP/tempo/FX selection should be necessary to hear dry input.

## Physical inventory and assignment

| Control | SDK ID | Old mapping | 0.5.0-dev |
|---|---|---|---|
| Volume | host | output level | unchanged; no firmware event |
| A | VE_A | duplicate lane | effect lane all pages |
| B | VE_B | duplicate step | BASE / SOFT / HARD / USER sound |
| 1 | VE_1 | lane or parameter | selected FX parameter 1 |
| 2 | VE_2 | step or parameter | selected FX parameter 2 |
| 3 | VE_3 | wet | master wet |
| 4 | VE_4 | tempo or lane | manual BPM; leaves auto |
| DATA turn | VE_DATA | focus | step cursor, no press needed |
| DATA push / ENTER | VB_DATA_PUSH / VB_ENTER | focus | optional F3 action; long hold enters focus |
| F1 | VB_F1 | Grid | Grid |
| F2 | VB_F2 | Live | Live |
| F3 | VB_F3 | step/latch | Grid toggle, Live latch, Edit audition |
| F4 | VB_F4 | play/stop | mute/unmute selected pattern lane (non-destructive) |
| F5 | VB_F5 | Edit | Edit |
| F6 | VB_F6 | input request | explicit input/retry; status and LED |
| K1 | VB_K1 | tap | tap |
| K2 | VB_K2 | audio auto | audio auto |
| K3 | VB_K3 | raw MIDI | raw MIDI |
| K4 | VB_K4 | duplicate REC | master bypass; preserves wet amount |
| K5 | VB_K5 | Edit | FX Edit shortcut |
| K6 | VB_K6 | Grid | sequencer shortcut |
| - / + | VB_OCT_DOWN / VB_OCT_UP | unused | rotate selected lane left/right one step (wrap) |
| REC | VB_REC | overdub | live overdub |
| STOP / PLAY | VB_STOP / VB_PLAY | transport | dedicated transport |
| RETURN | VB_RETURN | Grid | Live start page; focus exits first |
| HOME | VB_HOME | help | short help; long/shift host library |
| SHIFT | VB_SHIFT | SDK | host Play Keys / focus walk retained |
| Touch | VIBE_EV_TOUCH | soft keys / dials | select lane; Grid tap cell; soft keys / dials |
| 16 pads | VIBE_EV_PAD | optional | Grid steps, Live hold first 10 lanes |
| 25 keys | VIBE_EV_KEY | unused | not necessary for effects; no synth |
| External LEFT/RIGHT | VB_LEFT / VB_RIGHT | cursor | cursor compatibility |

B cycles four session sound slots per lane; BASE original parameter defaults, SOFT/HARD new two-parameter variations, USER last manual/automation change. Selecting A does not change values. No presets saved to disk or imported. F1/K6, F5/K5 are intentional direct-page shortcuts, not duplicated encoder roles. F3 is a physical button for toggling, so DATA push is optional. Pattern mute does not mute manual audition/live trigger. Bypass affects processed sound, not recording or clock, and restores previous mix on release.

## Feature inventory and remaining work

Implemented: eight licensed Pendel DSP lanes (Crush, Tremolo, Filter, Drive, Phaser, Auto-wah, Fuzz, Noise), original Gate and Repeat; stereo input, master wet, dry monitor, per-lane two params, one-bar 16-step pattern, live hold/latch, overdub, host transport, tap/manual/auto BPM and confidence, RGB SDK feedback, mapped controller plus opt-in raw ch10 input, audio meters, touch/focus, session sound variants, mute, bypass and rotation.

Present in public vendored DSP but not exposed: flanger, tape wobble, pitch, room, amp, delay, input conditioning, gain, synth. Require arena/memory/sample-rate/parameter audits before integrating; amp/filter multi-parameter control needs more than two controls. Not yet implemented: reverse, multibar patterns/scenes, saved presets, persistent patterns, audio looper, parameter recording, direct pad LED protocol, multiple independent raw controller sources, pedal/CV features. Original private firmware features are not automatically transferable; public source admission still applies. No hardware claims from UI renderings. Native CI passed; real host startup test pending.

Safety follow-up: STOP, INPUT and master bypass remain directly accessible while help or focus is active. The initial automatic retry also recognizes a physical pad/key press. An external lane parameter change in EDIT ends the old audition. The WASM tests use a fresh missing-input instance to verify exactly one automatic retry, explicit F6 recovery and dry audio when input first arrives, without any FX selection. Real browser permission/activation still needs a manual test.

## Verification (14 December 2026)

[Native CI run 49379373565](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49379373565) passed all host DSP tests, SDK stage-1 and WASM regression tests at 44100, 44118, 48000, 88200 and 96000 Hz, including the fresh-instance startup/retry, help STOP/bypass, separate A/B/1–4/DATA roles, lane mute, pattern rotation, live overdub and stereo routing. [Verified development artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49379373565/artifacts/16803047267) for source 852ed71d2c36ab37cc50cbbc2f1900728978d73b. Browser/physical hardware audio activation and audible operation remain unverified. No new effect algorithms or persisted storage introduced.

## Next feature assignments (design, not implemented)

| Feature from Pocket FX | Box-first route |
|---|---|
| Multibar editing | K6 SEQ, DATA step; -/+ page once multibar implemented; SHIFT -/+ retain rotation |
| Pattern presets and length | SEQ page soft-key submenu; DATA browses, F key applies/saves, RETURN closes |
| FX presets | B remains direct sound selection; FX page F keys browse categories/save/confirm |
| Step versus whole-lane edits | FX editor F key switches ALL/STEP; encoders 1–2 remain values |
| Live painting and erase | LIVE F keys paint/erase at current playhead; keep explicit REC overdub and STOP |
| Three simultaneous performance triggers | Dedicated PERFORM page soft keys; assign selected lane to each key, pads optional |
| Tempo page | K1 TAP, K2 AUTO, 4 manual; SHIFT+PLAY local bar mark; future half/double and lock-hold controls |
| New DSP parameters | FX page, four physical encoders per parameter bank; future page keys, no encoder click dependency |
| Persistent patterns and sounds | Save/load menus, SDK storage; no imported presets |
| CV/clock/pedal | Optional mappings, never required for core operation |

These are proposed routes, not an assertion of feature parity. Dedicated STOP, PLAY, REC, output VOLUME and input recovery remain global. VIBE Box is the acceptance baseline; external controllers are additional controls, not a prerequisite.

### Proposed final soft-key allocation (next implementation stages)

K1 TAP, K2 AUTO, K3 MIDI/settings, K4 BYPASS, K5 FX, K6 SEQ are global direct keys. F6 INPUT remains available from every main page and Help. No repeated encoder roles. The future page actions below are a design contract, not current controls:

| Page | F1 | F2 | F3 | F4 | F5 | F6 |
|---|---|---|---|---|---|---|
| SEQ | BANK (pattern browser) | LIVE | STEP | MUTE | LENGTH | INPUT |
| LIVE | PERFORM | GRID | PAINT (hold) | ERASE (hold) | LATCH | INPUT |
| PERFORM | TRIG 1 | TRIG 2 | TRIG 3 | ASSIGN | LIVE | INPUT |
| FX | SOUND | BANK- | AUDIT | ALL/STEP | BANK+ | INPUT |
| Pattern/sound browser | CATEGORY- | CATEGORY+ | APPLY | SAVE | CANCEL | INPUT |
| LENGTH | 1/2 | 4/8 | 16/32 | 64 | APPLY | INPUT |
| TEMPO/settings | TAP | AUTO | HALF | DOUBLE | BAR 1 | INPUT |

A selects lane; B selects FX sound. DATA selects step in SEQ; in menus it browses choices. Encoders 1–4 select parameter bank values in FX, while default LIVE/SEQ retain 1/2 effect parameters, 3 wet, 4 BPM. Global output volume always belongs to host. Future multi-bar -/+ navigates bar/page, SHIFT -/+ rotates. Dedicated REC/STOP/PLAY do not depend on these pages. RETURN closes a submenu to its previous page; short HOME shows page-specific controls. All mandatory operations are reachable using physical controls even with touch disabled. Exact UI implementation and state-preservation testing remain future work.

0.5.2 verified addition: SHIFT+PLAY marks the local bar start (host position unchanged), and the dedicated REC/STOP/PLAY keys work outside normal page/focus routing. First gesture retry also covers a silent input buffer, without repeating requests on every action. Native regression tests perform recording, replay and bar re-mark using only physical Box button events, no keyboard/pads/touch. [CI 49382767147](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49382767147) passed all five rates. The proposed future pages remain unimplemented.

## 0.5.3-dev changes

I confirmed audio now starts immediately in the browser. B accumulates fractional detents (the browser sends increments as small as 0.25) before changing sound; matching host parameter echoes no longer mark the sound USER. B previews for 1.5 seconds while stopped in LIVE/EDIT; entering FX also previews. F3 toggles a sustained audition/latch, STOP and lane/page changes cancel preview. Preview is not recorded. Wet 100% alone does not activate a lane; DRY/FX ON/BYPASS indicates effective routing. Correct 270-degree on-display knob sweep and explicit SDK Link values. The pinned browser panel.js rotates outer virtual knobs freely with detents and does not apply the absolute ring values; their angle is host-owned, not an absolute percentage. SHIFT+PLAY uses the nearest credible detected beat in auto mode, with small bounded ongoing phase trim while fresh; without credible phase it remains a manual mark. No automatic bar/downbeat recognition; user chooses which beat is bar 1. Host transport is unchanged.

0.5.3 verification: [CI and artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49385414029) passed. Private source-song offline replay confirms stable BPM and actual stopped preset processing; live browser UI and host knob feedback still need retest. See IMPLEMENTATION.md for quantitative results and limitations.

0.6.1: K6 GRID → F1 BANK, F1 CAT, DATA/B browse, F3 APPLY, F2 SAVE user slot, F4/F5 PREV/NEXT, RETURN close. K5 FX → F5 SOUND uses same browse/apply/save. Factory patterns have two bars; −/+ navigates, SHIFT −/+ rotates. See PARITY.md.

## 0.7.0 Box control map (supersedes earlier versions)

| Page | F1 | F2 | F3 | F4 | F5 | F6 |
|---|---|---|---|---|---|---|
| GRID | BANK | LIVE | STEP | MUTE | EDIT | INPUT |
| LIVE | PERFORM | GRID | PAINT hold | ERASE hold | LATCH | INPUT |
| PERFORM | TRIG 1 hold | TRIG 2 hold | TRIG 3 hold | ASSIGN last trigger | LIVE | INPUT |
| EDIT | BANK- | ALL/STEP | AUDIT | BANK+ | SOUND | INPUT |
| BANK | CAT | SAVE | APPLY | PREV | NEXT | INPUT |
| SOUND | — | SAVE | APPLY | PREV | NEXT | INPUT |
| LENGTH | — | — | APPLY | PREV | NEXT | INPUT |

K1 TAP, K2 AUTO, K3 raw MIDI, K4 BYPASS, K5 FX, K6 GRID. SHIFT+K6 opens 1/2/4/8/16/32/64 bars. −/+ selects bar, SHIFT −/+ rotates the selected lane with its step automation. A selects lane, B changes sound (or browses in menus), DATA selects step/menu entry. Encoders 1–4 edit occupied controls in EDIT (4 controls per bank), elsewhere 1/2 first two parameters, 3 master wet, 4 BPM. SHIFT+F2 in EDIT toggles fine/coarse; F2 toggles ALL/STEP. STEP modifies the selected painted cell and paint default for controls 1/2; lane-wide controls remain common. ALL modifies the corresponding value on every painted cell. Sound recall sets all settings and both automated values across painted cells. In PERFORM, SHIFT+F1–3 assigns the selected lane; alternatively F4 assigns the last pressed trigger. Dedicated transport stays global. Rec overdubs active FX; LIVE paint/erase holds follow current audio playhead. RETURN closes a menu or returns from EDIT to its prior page. HOME help. Pads/touch are optional. 

Factory patterns open at GLITCH and retain length, page, clock and edit cursor; repeating/truncating preserves original two-bar phrases. Since 0.7.1, user patterns restore their saved length automatically. User slots save while stopped after queued edits drain; overwriting requires confirmation. Host storage success is explicitly shown; unsupported host or full storage leaves a RAM-only copy. Each original lane has six original factory sounds and INIT, four user slots. The five bonus Pendel effects retain independently authored variations. Numeric display is unit-converted, host automation uses exact discrete state indices. Not all physical units are printed alongside the value on the compact display.

## 0.7.2 timing

SHIFT+PLAY: arm bar 1 on the next credible beat (ARM until launch). SHIFT+K1/TAP: try confident repeating four-beat accent, falling back to beat alignment when accent evidence is absent. If no credible beat exists, manual launch. Host tempo/position remains authoritative. See QUALIFICATION-0.7.2.md.

## 0.7.3 preset workflow (supersedes earlier B mapping)

| Mode | A | B | DATA |
|---|---|---|---|
| LIVE / GRID / PERFORM | Select effect lane | Open multi-FX browser | Step |
| Multi-FX browser | Select group | Select preset | Select preset |
| FX EDIT | Select effect lane | Recall individual FX sound | Step |

SHIFT+K5 (FX) opens the multi-FX bank directly. GRID F1 BANK still works. F3 APPLY replaces all stored lanes, parameters, step automation and assignments; another F3 closes. RETURN closes without applying a merely browsed entry. Recall keeps the existing clock and factory length; user length is restored. Press PLAY if stopped. The visible active preset strip tracks group/name; `*` indicates editing. F1 CAT and F4/F5 PREV/NEXT remain available. No keyboard/pads required. F6 INPUT requests the host input, SHIFT+F6 outputs an explicitly requested quiet 0.5 s 440 Hz diagnostic tone. SILENT means input buffers are open but no recent measurable samples; toggle the host Audio input off/on to reopen its stream if needed.

## 0.7.4 — single-encoder preset workflow (supersedes 0.7.3)

In LIVE/PERFORM, turn the large DATA encoder to open the floating preset overlay and browse; click that same encoder to load and close. Click DATA from the closed view to open at the current preset (first GLITCH entry on INIT). DATA browses continuously across group boundaries. A or F1 CAT jumps groups; B browse is optional. SHIFT+DATA is reserved by the SDK for soft-key navigation. ENTER confirms; RETURN dismisses without applying the highlighted entry. F3 APPLY still supports the previous apply-then-close workflow. GRID/EDIT keep DATA step editing; GRID F1 BANK or SHIFT+K5 opens the preset overlay, then DATA browses and confirms. LIVE latch remains F5. The underlying view, meters, transport and active preset identity remain visible; browsing does not load a preset. Existing audio and DSP unchanged. Native regression covers same-encoder browse/confirm, group change, cancellation and GRID step control; physical encoder behavior still needs direct verification.

## 0.7.5 — explicit BANK, single DATA encoder (supersedes prior preset mappings)

Press F1 BANK in LIVE or GRID to open the floating multi-FX overlay at the currently loaded preset (INIT when fresh). Turn DATA to highlight any preset, continuously across groups; press DATA once to load and close. ENTER and F3 LOAD are equivalent confirms; RETURN cancels without changing the preset. A and B do not control the multi-FX overlay. CAT / CAT- / CAT+ are optional group-jump buttons, not required for browsing. Outside the overlay DATA retains step navigation; in GRID clicking DATA toggles the step. B is reserved for individual sounds in FX EDIT. LIVE F2 now opens PERFORM; K6 opens GRID; SHIFT+K5 remains an alternate explicit bank-opening gesture, including from PERFORM. SHIFT+DATA remains SDK-reserved. No audio or DSP changes. 
