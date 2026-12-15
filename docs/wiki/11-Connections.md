# 11 / external connections

[Index](Home.md) · [Previous](10-Saving.md) · [Next](12-Troubleshooting.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 11.1 audio

K3 SETUP offers AUDIO, CLOCK, MIDI, CTRL, CV/PED and SYSTEM. AUDIO F1 INPUT / F2 TEST. Host manages routing. CTRL displays mapping information; CV/PED is informational. RETURN returns to SETUP, then LIVE.

## 11.2 raw MIDI

K3 → F3 MIDI → F1 RAW ON/OFF. Raw fallback channel 10, notes 36–51; note-on activates, note-off or velocity zero releases. CC120/123 clear raw holds. LIVE notes map lanes 0–15; SEQ notes toggle steps. Use host mapping OR raw fallback.

| Notes | Lanes |
|---|---|
| 36–39 | CRUSH, TREM, FILTER, DRIVE |
| 40–43 | PHASER, WAH, FUZZ, NOISE |
| 44–47 | LEVEL, LOOP, VARSPEED, GRAIN |
| 48–51 | RING, VINYL, SPECTRUM, TONAL |

## 11.3 Launchpad Mini MK3

Host controller mapping. Prior pinned SDK tests verified translated input and LED SysEx with simulated ports, not a physical device. Pads show selected-lane steps in SEQ or manual activity in LIVE.

## 11.4 M-VAVE SMC-PAD Pocket

[Configured profile](https://github.com/zentreq/pocket-fx-vibe/blob/main/controllers/smc-pad-pocket-configured.json): channel 10, notes 36–51, 52/53 PLAY/STOP. Not verified factory mapping or device-specific LED protocol. Pair in host/OS. Multiple controller routing, MIDI learn, clock output and CV/pedal mapping remain future work.

---

[Index](Home.md) · [Previous chapter](10-Saving.md) · [Next chapter](12-Troubleshooting.md)
