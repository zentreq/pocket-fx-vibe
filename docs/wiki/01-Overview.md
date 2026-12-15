# 01 / hardware and signal flow

[Index](Home.md) · [Next](02-Controls.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 1.1 the box

![Control surface schematic](assets/box.svg)

The display is 480 × 320 pixels. The six F keys correspond to the captions along the bottom of the display. Six K keys provide frequently used actions. The large DATA encoder can be pressed. A, B and 1–4 are endless encoders. The physical output volume belongs to the host, not Pocket FX.

The Box has no built-in keyboard or grid of performance pads. A browser or connected controller may show more controls. Use the physical control inventory when following the guide.

## 1.2 connections

For physical hardware, consult the [VIBE hardware guide](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/HARDWARE.md). The host is responsible for input/output configuration, USB/DIN devices, CV/clock/pedal capabilities and power. Pocket FX requests line input and linked stereo. Single-channel input is monitored on both output channels.

## 1.3 signal path

![Signal flow](assets/signal-flow.svg)

Audio passes through active effect lanes. Each effect has an individual mix, followed by master wet/dry. Bypass returns clean monitoring. The sequencer and manual triggers decide which lanes are active; they do not generate music on their own. Delay/reverb can retain tails after a step. At startup with INIT and no triggers the output should be dry.

The diagram simplifies the serial order: five licensed Pendel additions are processed before the independently authored core rack. It is not a patch-routing interface.

---

[Index](Home.md) · [Next chapter](02-Controls.md)
