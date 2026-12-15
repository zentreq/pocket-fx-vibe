# 03 / get started

[Index](Home.md) · [Previous](02-Controls.md) · [Next](04-Presets.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 3.1 load pocket fx

Get a versioned archive from the [repository](https://github.com/zentreq/pocket-fx-vibe). Unpack the outer archive. Load the WASM in the native [Firmware Hub playground](https://thefirmwarehub.com/lab/) or use the inner firmware ZIP with a compatible VIBE plugin. This candidate is not yet a qualified release; check CI and use matching instructions. Do not flash an FM-1 or Pocket device with this native module.

## 3.2 hear your input

![Audio routing](assets/audio-routing.svg)

Set monitoring volume low. Select physical speaker/headphone output and audio input in the host, then start source playback. IN and OUT should move even when stopped. For Common on macOS, send Common to BlackHole 2ch and select BlackHole 2ch as browser input; browser output must go to speakers/headphones. If silent, K3 SETUP → F1 AUDIO → F1 INPUT requests input; F2 TEST plays a quiet output-only tone.

## 3.3 first rhythmic effect

![Preset selection sequence](assets/bank.svg)

1. Press K2 BANK.
2. Turn DATA one step from fresh INIT to GLITCH GRID.
3. Click DATA to load; the overlay closes. Check active preset identity.
4. Press PLAY.
5. Turn B to reduce overall wet mix; K4 bypasses. STOP stops sequence, not monitoring.

Browse another pattern while playing; it should not change audio until confirmed. This candidate applies immediately, not next-bar quantized.

---

[Index](Home.md) · [Previous chapter](02-Controls.md) · [Next chapter](04-Presets.md)
