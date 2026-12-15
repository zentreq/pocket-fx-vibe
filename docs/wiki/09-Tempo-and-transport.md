# 09 / tempo and transport

[Index](Home.md) · [Previous](08-Effects-reference.md) · [Next](10-Saving.md)

[0.8.1-dev · version notes](Home.md#versions-and-status)

## 9.1 clock modes

K3 SETUP → F2 CLOCK or SHIFT+K3 opens CLOCK. DATA selects MANUAL, AUTO AUDIO, ALIGN BEAT, ALIGN BAR, HALF BPM, DOUBLE BPM HOST (AUTO), LOAD NOW or LOAD NEXT BAR. Host transport is automatically authoritative when present; local changes are rejected while host controls tempo. Local manual range 40–240, automatic search approximately 60–240. MAN, SEARCH, PRIMARY, FALLBACK, HOLD, HOST indicate source/state.

## 9.2 tap

F6 TAP in LIVE/SEQ/FX: tap twice or more; SHIFT+F6 toggles AUTO. Knob 4 adjusts local BPM and leaves AUTO. Host tempo is not changed. HALF/DOUBLE sets corrected manual tempo.

## 9.3 align

![Beat launch timing](assets/clock.svg)

SHIFT+PLAY or CLOCK ALIGN BEAT starts bar 1 on next credible beat; ARM indicates waiting. ALIGN BAR attempts confident repeating four-beat accent, falling back to beat/manual launch. Not universal downbeat recognition.

## 9.4 transport

PLAY starts, REC records FX control, STOP stops sequence and clears holds/latches/audition. Dry input remains; use K4 to bypass retained tails. SHIFT+STOP cancels queued recall, stops transport, clears manual holds and immediately outputs dry input. DSP delay/capture memory is cleared in bounded audio-callback chunks; RESET indicates the brief reset. The stored sequence and lane settings are preserved. No outgoing musical notes are generated. LOAD NEXT BAR (default) changes presets at the next four-beat bar while playing; LOAD NOW selects immediate recall. Host transport is authoritative; non-4/4 bar handling and arbitrary host seeks are not yet qualified. Raw MIDI clock routing remains future work.

---

[Index](Home.md) · [Previous chapter](08-Effects-reference.md) · [Next chapter](10-Saving.md)
