# 04 / patterns and sounds

[Index](Home.md) · [Previous](03-Getting-started.md) · [Next](05-Live-performance.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 4.1 multi-FX patterns

A pattern contains active steps, each lane's settings, the first two automated values per painted cell and three performance trigger assignments. A sound is only an individual lane's setting. Loading one is not equivalent to loading the other.

Press F1 BANK from LIVE or GRID. DATA rotates through all entries; F1 CAT and F4/F5 CAT−/+ jump categories. The overlay displays the highlighted entry and group-local position; the strip underneath indicates the active entry. Click DATA or F3 LOAD to recall and close. RETURN cancels an unconfirmed browse. A/B do not browse the multi-FX list. While stopped, press PLAY to hear the sequence; current recall is immediate rather than guaranteed next-bar quantized.

![Preset overlay](assets/bank.svg)

## 4.2 groups

The bank contains 440 factory entries including INIT plus 32 user slots. The group counts are taken from the firmware data.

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

BASIC contains INIT, which clears the factory sequence. Factory phrases expand or truncate to the selected length; loading a user slot restores its saved length.

## 4.3 individual sounds

Press K5 FX, choose a lane using A, then F5 SOUND. Turn DATA (or B in this older menu) to highlight a sound, press F3 APPLY to load it, RETURN to leave. B also cycles sounds in EDIT. Each core family has six named factory sounds, four user slots and INIT. The five additional effects have their own simple variations. Individual sounds change lane-wide settings and the two automated values on painted steps for that lane. They do not replace the complete pattern. Preview can occur while stopped.

See [effect reference](08-Effects-reference.md) for factory sound names.

---

[Index](Home.md) · [Previous chapter](03-Getting-started.md) · [Next chapter](05-Live-performance.md)
