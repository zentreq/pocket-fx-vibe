# 03 / get started

[Index](Home.md) · [Previous](02-Controls.md) · [Next](04-Presets.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 3.1 load pocket fx

Get a versioned archive from the [repository](https://github.com/zentreq/pocket-fx-vibe). Unpack the outer archive. Load the WASM through the native [Firmware Hub playground](https://thefirmwarehub.com/lab/) or use the inner firmware ZIP with a compatible VIBE plugin according to that host's instructions. Do not flash an FM-1 or Pocket device with this native module. 0.7.5 has a known browser preset-selection regression; 0.7.3 is a browser-qualified fallback with a different browser interaction.

## 3.2 hear your input

1. Set output volume low and choose a physical speaker/headphone output.
2. Select your audio input in the host, then start playback of a source.
3. Confirm IN and OUT meters move. INIT passes dry audio without starting the sequencer.
4. If silent, press F6 INPUT. If still silent, follow [troubleshooting](12-Troubleshooting.md).

![Audio routing](assets/audio-routing.svg)

For Common on macOS, send Common to BlackHole 2ch and choose BlackHole 2ch as the browser input. Browser output must go to speakers/headphones, not back to BlackHole. Use the same sample rate when possible.

## 3.3 your first rhythmic effect

![Preset selection sequence](assets/bank.svg)

1. From LIVE, press **F1 BANK**.
2. Turn DATA one step from INIT to GLITCH GRID. The selected name appears in the overlay.
3. Click DATA to load it; the overlay closes. Check the active preset strip. If the wrong preset loads, stop and consult the known issue in [troubleshooting](12-Troubleshooting.md).
4. Press PLAY. The pattern now activates effects on its programmed steps.
5. Turn knob 3 to reduce overall wet mix. K4 bypasses the rack. STOP stops the effect sequence, not the input audio.

Try another pattern, then return to INIT for a clean starting point. A selected sound is not necessarily active: a step, manual trigger or audition must activate its lane.

---

[Index](Home.md) · [Previous chapter](02-Controls.md) · [Next chapter](04-Presets.md)
