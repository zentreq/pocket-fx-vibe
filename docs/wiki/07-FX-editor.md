# 07 / effect editing

[Index](Home.md) · [Previous](06-Sequencer.md) · [Next](08-Effects-reference.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 7.1 edit a sound

![Parameter banks](assets/editor.svg)

Press K5 FX. A selects a lane; encoders 1–4 control four occupied parameters at a time. F1 BANK− and F4 BANK+ select the parameter bank. Read each label and its value before turning. Some parameters use musical note divisions, frequency, pitch, mode or signed amounts rather than percentages. MIX/WET is an individual lane's mix; master mix is knob 3 outside EDIT.

## 7.2 scope

F2 toggles ALL/STEP. ALL edits the primary parameter value on every painted step in the selected lane and its default. STEP edits that selected painted cell and paint default for the first two parameters. Other parameters remain lane-wide. DATA selects the cell; minus/plus selects the bar. SHIFT + F2 toggles fine/coarse adjustment in this version. Some controls are discrete choices; fine changes mean one state at a time.

## 7.3 audition

F3 AUDIT toggles explicit audition. Opening EDIT or applying a sound while stopped can also generate a short preview in this version. Use STOP and K4 if unexpected processing remains. 0.8 removes automatic audition on navigation.

When designing a sound, start with one lane and a moderate mix, compare with bypass, then add other lanes. Editing an individual sound marks it EDITED; save to a user sound slot if you want to recall it later.

---

[Index](Home.md) · [Previous chapter](06-Sequencer.md) · [Next chapter](08-Effects-reference.md)
