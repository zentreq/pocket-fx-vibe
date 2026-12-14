# Pocket FX VIBE 0.7.3-dev — performance workflow and input regression

Source `80ccab1951f7a7971e89c094ad3a8b3cd7b467e8`. [CI](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49415653975), [artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49415653975/artifacts/16821275054). ZIP SHA256 `146e01e3324e47f8224594276295913ec4881bc0436f9805663f8a95eb04fee6`, WASM SHA256 `531ed40f68f5f3f609746a4b29c8245fe17190ab0152c756e68b82200668a54b`. Download and inner manifest verified.

## Reported issues

The user reported no audio with BlackHole 2ch and no discoverable complete multi-FX presets or active preset/group overlay. The screenshot showed open stereo buffers, empty input/output peak meters and tempo SEARCH. This supports an absent or below-meter-threshold incoming signal, not a proven BlackHole or browser root cause. The pinned SDK host inputAsked() returns if the media stream is already open; firmware cannot force that stream to reopen. No changes were made to the public Firmware Hub host or Common.

## Changes

B opens the complete pattern bank directly from LIVE, GRID and PERFORM; in FX EDIT it retains individual sound recall. A changes group while browsing; B/DATA select an entry; F3 applies the complete pattern, second F3 closes, RETURN closes without applying a merely browsed entry. SHIFT+K5 opens the bank directly. GRID F1 BANK remains. Existing factory data, 440 entries, parameters, step automation and three assignments retained; recall clears lane mute mask as original firmware does. Applied factory pattern preserves length/clock; user recall restores saved length. PLAY starts playback if stopped. Visible group/name strip on GRID/LIVE/PERFORM; asterisk marks edits. Browser shows group-local index and count, factory lane count, active identity and only selected group's entries. Layout verified against actual SDK PNGs; not a timed modal animation.

SILENT explicitly distinguishes connected buffers without recent measurable input, NO IN means no input buffers, WAIT before callback. Initial line/stereo request and gesture retry; retry can rearm following observed signal on a user gesture. Explicit INPUT retries host request. SHIFT+F6 plays a quiet 0.5 s 440 Hz output-only tone (peak 0.04, ramped) only on request, independent of input and FX. No automatic test tone; the original monitoring path remains intact. No unlicensed source imported.

## Verified

Native host DSP and WASM regressions plus actual pinned SDK Chromium AudioWorklet, mock MIDI ports and IndexedDB tests all passed. New direct B browse/recall test checks original GLITCH GRID LOOP, CRUSH and FILTER values, group change and processed playback. Browser graph input gain set to zero then restored without reload; dry RMS 0.21905, silent RMS 0, restored 0.21854, test tone RMS 0.02821 while input silent, after tone RMS 0. Actual browser saved pattern and sound restored on reload. Initial passing run 49415118814 had a clipped preset strip in rendered screenshot; layout corrected and final CI repeated. Final screenshot shows GLITCH 1/19 GLITCH GRID 4 FX and active group/name on running grid.

This tests signal loss/return at the SDK worklet input, not real macOS BlackHole or the public player's getUserMedia stream. Physical routing/host issues remain unverified. If test tone is audible but SILENT remains, toggle the public player's Audio input off/on while BlackHole 2ch selected and verify Common's per-app output is BlackHole 2ch, browser system output goes to physical speakers/headphones. If tone is inaudible, check browser output path. No hardware equivalence claims.
