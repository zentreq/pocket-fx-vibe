# 01 / hardware and signal flow

[Index](Home.md) · [Next](02-Controls.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 1.1 the box

![Control surface schematic](assets/box.svg)

The display is 480 × 320. Six white F buttons correspond to the bottom captions; six pastel RGB K buttons select permanent areas or bypass. DATA turns and clicks; A, B and 1–4 rotate. VOLUME belongs to the host. The charcoal enclosure, light wood side strips and white/pastel controls in this flat schematic follow the supplied VIBE Box reference. Dimensions are illustrative. No built-in pads or keyboard.

## 1.2 connections

Consult the [VIBE hardware guide](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/HARDWARE.md). Pocket FX requests linked stereo line input; mono is monitored on both channels. K3 SETUP opens connection information.

## 1.3 signal path

![Signal flow](assets/signal-flow.svg)

Active lanes process the input. Individual lane mixes precede B master wet/dry; K4 bypasses the rack. Steps and manual triggers decide which lanes are active. INIT should pass dry audio before any button press. The five licensed Pendel additions precede the independently authored core rack. No freely reorderable or parallel mixer exists yet.

---

[Index](Home.md) · [Next chapter](02-Controls.md)
