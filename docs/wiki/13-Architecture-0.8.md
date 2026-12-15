# 13 / next: version 0.8

[Index](Home.md) · [Previous](12-Troubleshooting.md) · [Next](Revision-history.md)

**Preview only — approved 2026-12-15; not current operating instructions.** The current build is described in chapters 1–12. This chapter reserves controls for future versions.

![Approved global map](assets/architecture.svg)

## 13.1 permanent keys

| Key | Normal | SHIFT |
|---|---|---|
| K1 | LIVE | LOOPER (1.1) |
| K2 | BANK | SAVE |
| K3 | SETUP | CLOCK |
| K4 | BYPASS | MIXER (1.2) |
| K5 | FX | SOUNDS |
| K6 | SEQ | SONG (1.3) |

A selects a lane; B becomes master wet/dry; DATA alone navigates/commits; 1–4 edit visible values. Global REC records FX automation, STOP retains dry monitoring, RETURN closes overlays/returns LIVE. Unimplemented future actions remain inert. The SDK's SHIFT+DATA and host library shortcuts must be preserved.

## 13.2 workspaces and overlays

LIVE integrates F1–3 assigned momentary triggers; F4 HOLD, F5 ASSIGN, F6 TAP. SEQ has LENGTH, TOOLS, PAINT, ERASE, MUTE, TAP. FX has BANK−, BANK+, ALL/STEP, AUDIT, SOUND, TAP. SETUP has AUDIO, CLOCK, MIDI, CTRL, CV/PED and SYSTEM. SHIFT captions reveal available secondary functions. BANK is always K2 → turn DATA → click. Browse without changing sound; queued next-bar recall is planned, not delivered.

## 13.3 milestones

0.8 interaction foundation; 0.9 connectivity; 1.0 original audio-reactive performance visuals; 1.1 audio looper; 1.2 mixer/routing; 1.3 arrangement. These are not available today. See [approved design](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/INTERACTION-0.8.md) and [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

---

[Index](Home.md) · [Previous chapter](12-Troubleshooting.md) · [Next chapter](Revision-history.md)
