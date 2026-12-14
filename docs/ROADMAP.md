# Hardware-first roadmap

I want Pocket FX to retain its own performance identity and work entirely on the VIBE Box. External pads and keys are accelerators only. Fix audibility, sound selection, tempo and sequencing first.

## References (behavior/design inspiration only)

[PlayLoop FM](https://github.com/zentreq/playloop-fm): the README describes context-sensitive setup pages, USB modes, Launchpad/grid control, MIDI clock in/out, Bluetooth clock roles, live punch-ins, per-step editing, undo/redo, patterns/song mode and autosave. Adopt the idea of discoverable contextual menus and safe transport; no PlayLoop code, animations, graphics, presets or BLE implementation imported. FM-1-specific USB/BLE drivers are not native VIBE APIs.

[JIANT](https://github.com/juanjiant-bit/JIANT): the README describes full-size visual pages, four aligned parameter values and animations tied to sound, distinct section pages, arrangement and controller routing. Future Pocket FX visuals should be original: audio-reactive waveforms, motion traces or spectral shapes driven by actual effect activity, without copied characters, animations or assets. Keep the pattern grid and parameter feedback readable on 480x320. Do not copy external source or assets.

## Connectivity menu proposal

K3 MIDI/SETUP opens a page: F1 INPUT, F2 OUTPUT, F3 CLOCK, F4 MAP, F5 STATUS, F6 BACK/INPUT recovery. DATA browses settings, encoders 1–4 change context values; physical RETURN returns. Possible settings: host-managed USB/DIN input and output channel, controller learn/profile selection in supported host, clock source and output, transport/clock loop protection, controller LED feedback, panic/all-notes-off, connection status. Bluetooth availability and scanning/pairing are host/platform dependent: do not claim firmware can select BLE devices with current SDK. Browser Web MIDI and OS Bluetooth MIDI routing, physical USB-A HOST/DIN, and DAW MIDI routing have distinct capabilities. The pinned SDK provides MIDI events/output, host transport, controller mappings, CV/clock/pedal; it does not document a general BLE discovery API. Keep raw fallback opt-in and avoid duplicate events/clock loops.

Later: separate full-screen LIVE FX visual page, dedicated sequencer with multibar patterns, scene recall, undo/redo, assignable physical triggers, and state-preserving parameter banks. Only after basic reliability. All code independently authored or source-provenance verified. No changes to reference repositories.
