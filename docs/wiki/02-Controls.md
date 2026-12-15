# 02 / controls and conventions

[Index](Home.md) · [Previous](01-Overview.md) · [Next](03-Getting-started.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 2.1 encoders

![DATA navigation](assets/data.svg)

| Control | Responsibility |
|---|---|
| A | Select effect lane, no automatic audition |
| B | Master wet/dry outside modal menus |
| DATA | Turn menu, click confirm; SEQ turn step, click toggle; FX STEP turn selects cell |
| 1–4 | Four labeled values; SHIFT fine adjustment |
| VOLUME | Host output level |

LIVE/SEQ: 1/2 primary values, 3 lane mix, 4 local BPM. FX: current parameter bank. Menus suspend unrelated encoder edits. Master wet is displayed in the common header.

## 2.2 permanent K keys

![Permanent K keys](assets/architecture.svg)

| Key | Press | SHIFT |
|---|---|---|
| K1 | LIVE | Reserved looper |
| K2 | BANK | SAVE |
| K3 | SETUP | CLOCK |
| K4 | BYPASS | Reserved mixer |
| K5 | FX | SOUNDS |
| K6 | SEQ | Reserved song |

Reserved SHIFT actions do nothing. Firmware disables SDK Play Keys; physical host verification remains open. SDK SHIFT+DATA remains reserved. HOME shows contextual captions; RETURN backs out, otherwise LIVE.

## 2.3 soft keys

| Workspace | F1 | F2 | F3 | F4 | F5 | F6 |
|---|---|---|---|---|---|---|
| LIVE | Assigned FX 1 | Assigned FX 2 | Assigned FX 3 | HOLD | ASSIGN | TAP |
| SEQ | LENGTH | TOOLS | PAINT | ERASE | MUTE | TAP |
| FX | BANK− | BANK+ | ALL/STEP | AUDIT | SOUND | TAP |
| SETUP | AUDIO | CLOCK | MIDI | CTRL | CV/PED | SYSTEM |

LIVE SHIFT+F1–3 assigns selected lane; SHIFT+F4 releases latches. SHIFT+F6 toggles AUTO in LIVE/SEQ/FX. In BANK use DATA or F3 LOAD; F1/F2 jump groups and F6 BACK cancels.

## 2.4 transport and SHIFT

REC records effect activations, STOP ends sequence and holds but retains input monitoring, PLAY starts playback. SHIFT+PLAY attempts local next-beat alignment. SEQ/FX minus/plus selects bar; SHIFT rotates its selected lane. SHIFT+REC undo is reserved. SHIFT+STOP currently stops/clears holds like STOP; full DSP-tail/outgoing-note panic is pending. Host owns long HOME and SHIFT+HOME.

---

[Index](Home.md) · [Previous chapter](01-Overview.md) · [Next chapter](03-Getting-started.md)
