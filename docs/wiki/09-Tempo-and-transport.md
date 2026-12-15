# 09 / tempo and transport

[Index](Home.md) · [Previous](08-Effects-reference.md) · [Next](10-Saving.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 9.1 clock modes

K3 SETUP → F2 CLOCK or SHIFT+K3 opens CLOCK. DATA selects MANUAL, AUTO AUDIO, ALIGN BEAT, ALIGN BAR, HALF BPM, DOUBLE BPM or HOST (AUTO). Host transport is automatically authoritative when present; local changes are rejected while host controls tempo. Local manual range 40–240, automatic search approximately 60–240. MAN, SEARCH, PRIMARY, FALLBACK, HOLD, HOST indicate source/state.

## 9.2 tap

F6 TAP in LIVE/SEQ/FX: tap twice or more; SHIFT+F6 toggles AUTO. Knob 4 adjusts local BPM and leaves AUTO. Host tempo is not changed. HALF/DOUBLE sets corrected manual tempo.

## 9.3 align

![Beat launch timing](assets/clock.svg)

SHIFT+PLAY or CLOCK ALIGN BEAT starts bar 1 on next credible beat; ARM indicates waiting. ALIGN BAR attempts confident repeating four-beat accent, falling back to beat/manual launch. Not universal downbeat recognition.

## 9.4 transport

PLAY starts, REC records FX control, STOP stops sequence and clears holds/latches/audition. Dry input remains; use K4 to bypass retained tails. SHIFT+STOP does not yet reset all tails/outgoing notes. Recall immediate; next-bar queue and raw MIDI clock routing pending.

---

[Index](Home.md) · [Previous chapter](08-Effects-reference.md) · [Next chapter](10-Saving.md)
