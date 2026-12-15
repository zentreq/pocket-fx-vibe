# 06 / sequencer

[Index](Home.md) · [Previous](05-Live-performance.md) · [Next](07-FX-editor.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 6.1 the grid

![Step grid legend](assets/grid.svg)

Press K6 SEQ. Each lane represents an effect, and each column a sixteenth-note step within the visible bar. Colored cells are enabled, the outline marks the edit cursor and the moving light marks the playhead. A scrolls through 19 lanes. DATA selects a step.

## 6.2 make a pattern

1. Load INIT and press K6.
2. Turn A to CRUSH. Turn DATA to step 5 and click DATA (or F3 STEP).
3. Move to step 13 and click again. Choose another lane and add steps.
4. Press PLAY. Adjust 1/2 for the selected effect. In EDIT use STEP scope for individual painted values.
5. F4 MUTE/UNMUTE switches the selected lane's pattern contribution. The current implementation also masks that lane's manual activation; 0.8 will separate these behaviors.

## 6.3 length and bars

SHIFT + K6, or SHIFT + F1 from GRID, opens LENGTH. Turn DATA to choose 1, 2, 4, 8, 16, 32 or 64 bars; F3 APPLY commits. Growing repeats the existing pattern, shortening removes the discarded tail. Save first if you need to preserve longer material. Minus/plus move among bars. SHIFT + minus/plus rotates the selected bar's lane including automated values. In a one-bar sequence, unshifted minus/plus also rotate in this build.

## 6.4 paint and erase

Return to LIVE and choose a lane. Start PLAY. Hold F3 PAINT to add steps at the moving playhead; hold F4 ERASE to remove steps. Release to stop the edit. These actions operate on a running sequence in 0.7.5. For stopped editing, use GRID and DATA click.

Copy/paste, undo, probability, ratchets and song chains are planned, not current functions.

---

[Index](Home.md) · [Previous chapter](05-Live-performance.md) · [Next chapter](07-FX-editor.md)
