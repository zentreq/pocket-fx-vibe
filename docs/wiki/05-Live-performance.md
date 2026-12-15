# 05 / live performance

[Index](Home.md) · [Previous](04-Presets.md) · [Next](06-Sequencer.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 5.1 play three triggers

![Performance buttons](assets/triggers.svg)

Press F2 PERFORM from LIVE. Hold F1, F2 or F3 to activate the assigned lane. Release to stop the manual hold. Multiple buttons can be held together. A sequenced lane may remain audible after release if its step is active.

## 5.2 assign an effect

Turn A to select the desired effect. Hold SHIFT and press the trigger button to assign that lane, or press a trigger then F4 ASSIGN to assign the last trigger slot to the selected lane. Assignments are part of saved patterns. Press F5 LIVE to return.

## 5.3 latch

In LIVE, choose an effect with A, then F5 LATCH to toggle its sustained activation. Turn A and latch other lanes if desired. STOP clears holds/latches and stops the sequence. K4 bypasses processed output without erasing steps.

## 5.4 record a performance

REC records effect activations and their primary parameter pair, not the incoming waveform. Start from INIT or another pattern, press REC to arm/start, enter PERFORM and hold trigger buttons in rhythm. Press REC again to leave recording, or STOP to finish. PLAY replays the recorded steps. Existing steps can be overdubbed.

Practice at a moderate mix; multiple effects can compound. The approved 0.8 design will put the three triggers directly in LIVE, eliminating the extra PERFORM page.

---

[Index](Home.md) · [Previous chapter](04-Presets.md) · [Next chapter](06-Sequencer.md)
