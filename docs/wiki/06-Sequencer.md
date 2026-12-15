# 06 / sequencer

[Index](Home.md) · [Previous](05-Live-performance.md) · [Next](07-FX-editor.md)

[0.8.1-dev · version notes](Home.md#versions-and-status)

## 6.1 grid

![Complete 480 × 320 sequencer display](assets/grid.svg)

K6 SEQ opens the 16-step view of the current bar. A selects lane, DATA selects step, click toggles. Colored cells are enabled, outline is edit cursor, line is playhead. All 19 lanes scroll.

## 6.2 edit

Load INIT, select CRUSH with A, turn DATA to step 5 and click. Add other steps, then PLAY. F5 MUTE toggles the selected lane's sequenced contribution without deleting cells; manual triggers remain usable. 1/2 primary values, 3 lane mix, 4 local tempo.

## 6.3 length and bars

F1 LENGTH overlay: turn DATA to choose 1/2/4/8/16/32/64, click to commit. A shorter length requires a second click. Growing repeats; shortening discards the tail. Minus/plus change bar; SHIFT minus/plus rotate selected lane with automation. In one bar ordinary minus/plus is a no-op.

## 6.4 paint and erase

In SEQ hold F3 PAINT or F4 ERASE while running to edit at playhead. When stopped these set/clear the selected cell. F2 TOOLS opens a DATA-operated menu.

## 6.5 pattern tools

| Tool | Scope |
|---|---|
| COPY LANE | Selected lane/bar; enabled cells and both automated values |
| PASTE LANE | Replace selected lane/bar from lane clipboard |
| CLEAR LANE | Clear selected lane/bar |
| COPY BAR | All 19 lanes in selected bar, including pairs |
| PASTE BAR | Replace selected bar from bar clipboard |
| CLEAR BAR | Clear all steps in selected bar |

Select source lane/bar, press F2, turn DATA to COPY LANE or COPY BAR and click. Navigate to the destination and choose matching PASTE. Click again to confirm replacement. CLEAR also requires a second click. RETURN cancels before confirmation. Copying does not modify the pattern; the temporary clipboard holds either a lane or bar and does not copy lane-wide values. Undo/redo, probability, ratchets and song chains remain planned.

---

[Index](Home.md) · [Previous chapter](05-Live-performance.md) · [Next chapter](07-FX-editor.md)
