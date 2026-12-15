# 11 / external connections

[Index](Home.md) · [Previous](10-Saving.md) · [Next](12-Troubleshooting.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 11.1 audio

Pocket FX accepts host-provided stereo or mono audio. For a Mac virtual loopback, use Common → BlackHole 2ch → VIBE input → physical output as shown in [getting started](03-Getting-started.md). Avoid routing output back into the virtual input. In a plugin, route an audio track through the effect and use the DAW's monitoring and transport controls.

## 11.2 raw MIDI

K3 enables raw MIDI fallback. It responds to MIDI channel 10, notes 36–51; note-on activates and note-off or velocity zero releases. CC120/123 on channel 10 clear raw holds. In LIVE/PERFORM these notes address lanes 0–15 in the order shown below; in GRID they select/toggle steps. Leave raw MIDI off when the host already translates your controller into pad events, to avoid duplicates.

| Notes | Lanes |
|---|---|
| 36–39 | CRUSH, TREM, FILTER, DRIVE |
| 40–43 | PHASER, WAH, FUZZ, NOISE |
| 44–47 | LEVEL, LOOP, VARSPEED, GRAIN |
| 48–51 | RING, VINYL, SPECTRUM, TONAL |

The remaining three lanes are available with A and assigned triggers.

## 11.3 Launchpad Mini MK3

Choose the controller using the host's supported mapping. The pinned SDK translator and LED SysEx output have been tested with simulated ports. Actual controller connection and LED behavior remain to be tested. The firmware's sixteen pad states show selected-lane steps in GRID or manual activity in LIVE.

## 11.4 M-VAVE SMC-PAD Pocket

Use the project's [configured profile](https://github.com/zentreq/pocket-fx-vibe/blob/main/controllers/smc-pad-pocket-configured.json) if your host supports it. Configure pads for channel 10 notes 36–51; profile notes 52/53 map PLAY/STOP. This is a chosen configuration, not verified factory mapping. Bluetooth pairing is managed by the host or OS; no firmware-specific BLE scanning/pairing or verified SMC LED protocol exists. Multiple independent controller routing belongs to milestone 0.9.

See [MIDI implementation notes](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIDI.md) for qualification and limitations.

---

[Index](Home.md) · [Previous chapter](10-Saving.md) · [Next chapter](12-Troubleshooting.md)
