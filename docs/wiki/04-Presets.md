# 04 / patterns and sounds

[Index](Home.md) · [Previous](03-Getting-started.md) · [Next](05-Live-performance.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 4.1 multi-FX patterns

A pattern contains enabled steps, lane settings, first two automated values per painted cell and three performance assignments. A sound is one lane's settings.

K2 BANK opens an overlay on the current workspace. Turn DATA through entries; F1 CAT− / F2 CAT+ jump categories. Highlighted candidate is separate from active name. Click DATA or F3 LOAD to apply and close, RETURN cancels. A/B inactive inside browser. Confirmed recall replaces preceding queued edits and clears latch/audition; momentary trigger releases retain their original lane. Recall is immediate, not next-bar quantized.

![Preset overlay](assets/bank.svg)

## 4.2 groups

440 factory entries including INIT plus 32 user slots.

| Group | Entries |
|---|---:|
| GLITCH | 19 |
| STUTTER | 18 |
| BEAT REPEAT | 18 |
| BREAKBEAT | 19 |
| TAPE | 19 |
| REVERSE | 18 |
| VINYL | 18 |
| GRANULAR | 19 |
| AMBIENT | 19 |
| DRONE | 18 |
| DUB | 19 |
| DELAY | 18 |
| REVERB | 18 |
| ACID | 19 |
| FILTER | 18 |
| DISTORTION | 18 |
| LO FI | 18 |
| INDUSTRIAL | 18 |
| PERCUSSION | 18 |
| STEREO | 18 |
| MODULATION | 18 |
| TRANSITIONS | 18 |
| EXPERIMENTAL | 18 |
| MULTI FX | 18 |
| USER | 32 |
| BASIC | 1 |


BASIC contains INIT. Factory phrases adapt to current length; user recall restores saved length.

## 4.3 individual sounds

Select lane with A. SHIFT+K5 or FX F5 SOUND: turn DATA, click to load/close, RETURN cancels. No automatic audition; FX F4 AUDIT explicitly toggles selected lane. Six factory sounds per core family, four user slots and INIT. Extras have simple variations. Individual sounds change the selected lane and its painted primary pairs. F2 SAVE in sound overlay saves USER 1–4; second SAVE confirms overwrite.

---

[Index](Home.md) · [Previous chapter](03-Getting-started.md) · [Next chapter](05-Live-performance.md)
