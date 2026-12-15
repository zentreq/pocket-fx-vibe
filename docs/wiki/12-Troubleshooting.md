# 12 / troubleshooting

[Index](Home.md) · [Previous](11-Connections.md) · [Next](13-Architecture-0.8.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 12.1 no audio

![Audio diagnostic flow](assets/diagnostics.svg)

| Status | Meaning |
|---|---|
| WAIT | No audio callback observed yet |
| NO IN | No input buffers connected |
| SILENT | Connected but no recent measurable signal |
| STEREO / IN 1 / IN 2 | Input channels present, signal detected |
| TEST OUT | Requested output-only test |

Keep listening volume low. Press SHIFT + F6 to request the brief 440 Hz tone. If it is audible but IN is empty, the output path works: check source playback, host input permissions and selected device. F6 requests input. Toggle the browser Audio input off/on if the stream is already open but silent. The firmware cannot force-reopen a browser MediaStream. If no tone is heard, check output selection, tab mute and physical volume. Never route the browser output back into BlackHole.

## 12.2 dry sound only

Check K4 bypass, master wet (knob 3 outside FX EDIT), lane mix, programmed steps and PLAY. A selected lane is not an active lane. Try an assigned trigger in PERFORM or F3 AUDIT in EDIT. Loop/grain effects may need prior audio history. Delay/reverb require time to develop a tail.

## 12.3 wrong preset

0.7.5 native tests passed, but the actual Chromium test returned different lane settings from the expected BANK selection. The cause remains open. Check the active preset name, not merely the highlighted candidate. If the wrong entry is loaded, report the exact steps and firmware version. Use the last browser-qualified 0.7.3 fallback if necessary (F1 BANK or B opens; A group, B/DATA browse, F3 APPLY then F3 closes). Do not apply 0.8 controls to either version.

## 12.4 report a reproducible issue

Include firmware version or commit, host/OS, input and output devices, screenshot of full screen and meters, exact keys/turn directions, expected and actual pattern or sound, and whether the explicit tone is audible. For timing, include a short recording with a known BPM if possible. Avoid uploading private music or credentials into the public issue tracker. [Issues](https://github.com/zentreq/pocket-fx-vibe/issues).

---

[Index](Home.md) · [Previous chapter](11-Connections.md) · [Next chapter](13-Architecture-0.8.md)
