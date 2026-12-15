# 14 / manual revision history

[Index](Home.md) · [Previous](13-Architecture-0.8.md)

## 0.8.0-dev migration candidate — 2026-12-15

Permanent K map, DATA-only overlays, direct LIVE triggers, B master wet, SEQ/FX separation, contextual SHIFT captions, SETUP audio/clock/MIDI and user save overlays in candidate source. Recall can replace preceding queued edits. Immediate recall only; full panic, quantized recall, advanced tools and hardware qualification remain open. Flat VIBE Box reference artwork: charcoal enclosure, wood sides, ivory controls and pastel K keys. All affected chapters updated in the same change; CI qualification pending.

## 0.8 display refinement

The shared header now shows B master wet on every workspace; removed the duplicate AUDIO signal status that overlapped the active preset strip. Native and actual Chromium worklet qualification of the preceding candidate passed, including ordered BANK/GLITCH GRID recall and IndexedDB reload. The refined display is checked again by CI.

## manual revision 2026-12-15

Initial numbered operation manual based on firmware 0.7.5-dev (source commit `64c5a69f5c72fd3f850b49061f7f4cda5d68aa6f`), 0.7.3 qualification notes, the pinned SDK and approved 0.8 architecture (commit `7b9b6f60388416cc3f824d365ef95fba79079414`). Covers current functions separately from future design. Known 0.7.5 browser preset recall failure remains open. Diagrams are independently drawn explanatory schematics, not hardware measurements or captured screen images.

The editorial approach is inspired by the [OP–XY user guide](https://teenage.engineering/guides/op-xy/): numbered chapters, clear control labels, visual explanations and tasks. No text, graphics or other assets from that guide are reproduced.

## maintenance

The source of the manual is [docs/wiki](https://github.com/zentreq/pocket-fx-vibe/tree/main/docs/wiki) in the main repository. Each feature addition, removal, changed control, parameter, workflow or compatibility change updates the affected chapters, diagrams, index and this revision history in the same change. A firmware-only internal change still records a dated statement if it has no operational impact. The version banner must match actual implemented behavior. Keep the 0.8 preview separate until its gates pass. Publish via the Wiki workflow; never claim it succeeded until the push is verified.

Do not edit generated pages directly in the Wiki: the next publish can replace them. Submit a repository change instead. For new chapters update the sidebar and index. No unlicensed source or private research/music goes into the public manual.

---

[Index](Home.md) · [Previous chapter](13-Architecture-0.8.md)
