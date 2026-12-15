# Pocket FX VIBE — controls

The authoritative target mapping for 0.8 and later is [INTERACTION-0.8.md](INTERACTION-0.8.md). The design was approved on 2026-12-15; it is the target of the 0.8.1-dev migration candidate, **not a qualified release**.

For the older 0.7.5-dev firmware use the [archived version-specific guide](archive/CONTROLS-0.7.5.md#075--explicit-bank-single-data-encoder-supersedes-prior-preset-mappings). Earlier mappings in that archive are historical only. For 0.7.3, see its dedicated [qualification report](QUALIFICATION-0.7.3.md). Implementation status and exact release gates: [MIGRATION-0.8.md](MIGRATION-0.8.md).

## 0.8 quick reference (candidate source)

| K key | Press | SHIFT |
|---|---|---|
| K1 | LIVE | LOOPER (reserved) |
| K2 | BANK | SAVE |
| K3 | SETUP | CLOCK |
| K4 | BYPASS | MIXER (reserved) |
| K5 | FX | SOUNDS |
| K6 | SEQ | SONG (reserved) |

A selects effect lane, B controls master wet/dry, DATA turns to navigate and clicks to confirm (or toggles selected SEQ step); 1–4 edit the four visible values. Global REC records FX performance, STOP stops sequence not monitoring, PLAY starts sequence. RETURN closes a menu or returns to LIVE. HOME shows current controls; host long HOME/SHIFT+HOME opens library. SHIFT+DATA belongs to SDK.

Multi-FX preset workflow: K2 → turn DATA → click DATA. No A/B required. RETURN cancels. See the [operation manual](wiki/Home.md) for implemented contextual keys and limitations; the architecture remains the target. Next-bar recall is default while running; CLOCK LOAD NOW selects immediate recall. BANK F5 UNQUEUE cancels; SHIFT+STOP is dry panic/reset. SEQ F2 TOOLS provides lane/bar copy, paste and clear; further tools remain pending.
