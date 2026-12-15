# 12 / troubleshooting

[Index](Home.md) · [Previous](11-Connections.md) · [Next](13-Architecture-0.8.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 12.1 no audio

![Audio diagnostic flow](assets/diagnostics.svg)

| Status | Meaning |
|---|---|
| WAIT | No audio callback observed |
| NO IN | No input buffers |
| SILENT | Open buffers, no recent measurable signal |
| STEREO / IN 1 / IN 2 | Active signal |
| TEST OUT | Explicit output-only tone |

Keep volume low. K3 SETUP → F1 AUDIO → F2 TEST requests a quiet half-second tone. If audible but IN empty, check source/input; F1 INPUT requests stream. Toggle browser Audio input off/on if already open but silent. Firmware cannot force reopening a browser MediaStream. If no tone, inspect output, mute and volume. Never route output back into BlackHole.

## 12.2 dry only

Check K4 bypass, B master wet, lane mix, enabled step and PLAY. Try LIVE trigger or FX F4 AUDIT. Loops/grains require input history; delays/reverb need time.

## 12.3 wrong preset

0.7.5 browser CI failed a recall assertion. Candidate changes snapshot handoff to address outstanding queued edits; actual browser regression must verify the correction. BANK shows highlighted vs active identity. Report exact version/group/name/actions if wrong. Do not mix 0.7 and 0.8 controls.

## 12.4 reporting

Include firmware version/commit, host/OS, input/output, screen/meters, exact actions, expected and actual names. [Issues](https://github.com/zentreq/pocket-fx-vibe/issues). Avoid public private audio or credentials.

---

[Index](Home.md) · [Previous chapter](11-Connections.md) · [Next chapter](13-Architecture-0.8.md)
