# 09 / tempo and transport

[Index](Home.md) · [Previous](08-Effects-reference.md) · [Next](10-Saving.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 9.1 clock modes

| Display | Meaning |
|---|---|
| MAN | Manual internal tempo |
| SEARCH | Estimator is looking for a periodic signal |
| PRIMARY | Primary detector has confidence |
| FALLBACK | Interval fallback supports an established lock |
| HOLD | Last credible tempo retained |
| HOST | Host transport/tempo takes precedence |

K2 toggles automatic tempo. Turn knob 4 outside FX EDIT to set manual BPM (40–240); this disables AUTO and may request host tempo if a host transport exists. Automatic detection estimates tempo from audio, not MIDI clock input. A stable tempo is not proof of correct bar phase. The measured detector range is approximately 60–240 BPM; complex music and half/double-time ambiguity remain possible.

## 9.2 tap

Press K1 twice or more in time with the music to set internal tempo. K2 returns to automatic detection. If host transport is authoritative, the host may determine effective timing.

## 9.3 align to a beat

![Beat launch timing](assets/clock.svg)

With a credible beat estimate, SHIFT + PLAY arms the next beat as bar 1. ARM indicates waiting. SHIFT + K1 attempts a confident four-beat accent cycle; if unavailable it falls back to beat alignment, then manual launch if no beat is credible. These are local-clock actions, and may be intercepted by a physical host's SHIFT+K policy. They are not universal downbeat recognition.

## 9.4 transport

PLAY starts the sequence. REC toggles FX performance recording, starting transport when needed. STOP stops sequence/recording and clears manual holds. Dry monitoring remains. Delay/reverb tails can persist; use bypass if you need a clean signal immediately. Host transport is authoritative when available. No raw MIDI clock-in/out routing or dedicated panic is implemented in this version.

---

[Index](Home.md) · [Previous chapter](08-Effects-reference.md) · [Next chapter](10-Saving.md)
