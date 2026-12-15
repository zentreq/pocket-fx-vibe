# Pocket FX VIBE — hardware-first roadmap

The permanent interaction architecture was approved on 2026-12-15: [INTERACTION-0.8.md](INTERACTION-0.8.md). This roadmap reserves controls and workspaces; it does not imply implementation. Current firmware baseline is 0.7.5-dev. [Migration and acceptance gates](MIGRATION-0.8.md).

| Milestone | Designated destination | Scope |
|---|---|---|
| 0.8 Workflow foundation | K1 LIVE, K2 BANK, K3 SETUP, K4 BYPASS, K5 FX, K6 SEQ | Stable controls, contextual SHIFT captions, single DATA overlays, integrated live triggers, clock/input diagnostics, no navigation side effects, quantized preset switching when tested |
| 0.9 Connectivity | K3 SETUP; SHIFT+K3 CLOCK | MIDI learn, multiple controllers, independent routing and LED feedback, clock I/O, host-supported USB/Bluetooth, CV/pedal; explicit capabilities |
| 1.0 Performance instrument | K1 LIVE | Original full-screen audio-reactive visuals, macros and quantized performance, CPU-aware redraw |
| 1.1 Looper / sampling | SHIFT+K1 LOOPER | Quantized audio capture, loop slots, overdub, reverse, half-speed, freeze; visible capture button, global REC remains FX recording |
| 1.2 Mixer / routing | SHIFT+K4 MIXER | Levels, pan, routing, input assignments, future parallel FX |
| 1.3 Arrangement | SHIFT+K6 SONG | Scenes, pattern chains, arrangement recording, song editor |
| Cross-cutting sequencing tools | K6 F2 TOOLS | Copy/paste, clear, undo/redo, probability, ratchets, fills, swing, automation; SHIFT+REC reserved for undo last take |

Keep the Box the baseline. Add no new permanent key assignments without revisiting the approved architecture. Reserved keys are inert until their features exist. SAVE and individual SOUNDS remain overlays (SHIFT+K2 and SHIFT+K5). No hardware claim from simulated port results.

Behavior/design references: PlayLoop FM (sync, routing, performance and undo), JIANT (original visual direction, four values), native SDK UI guide, OberVave, ECHOFIELD. No reference code, unlicensed engines, preset content or assets imported; use verified provenance. The pinned SDK does not expose a documented generic BLE discovery API; physical Bluetooth pairing is host-dependent. See [source provenance](SOURCE_PROVENANCE.md).

Historical pre-0.8 roadmap: [archive](archive/ROADMAP-pre-0.8.md).
