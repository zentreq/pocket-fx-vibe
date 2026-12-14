# MIDI controllers and transport

PLAY starts the internal sequencer from step 1 after STOP. STOP stops the pattern, disarms recording, clears held/latched live effects and returns the local clock to the start. REC arms live overdub, selects LIVE and starts the internal clock if stopped; REC again disarms without stopping. Hold a lane pad while recording to paint crossed steps; a short tap is captured at the next audio callback while still recording. Recorded hits are ORed into the pattern; manually toggle cells in GRID to erase. Pattern state is audio-owned with a bounded 128-entry single-producer/single-consumer queue for edits and taps. No audio-file recording, storage, multi-bar patterns or parameter recording yet.

When a host supplies valid transport tempo/position, the host position is authoritative, including a stopped host. PLAY/STOP requests are sent via the SDK session API (a DAW may ignore them); STOP locally inhibits pattern playback while a running host continues. A new host PLAY event or pressing PLAY clears the inhibit. Local controls do not force a DAW to start/stop. MIDI clock and song position are followed through the host's SDK 27+ clock implementation, not a second parser. No raw MIDI clock transmission is enabled.

## Launchpad Mini MK3

The pinned [VIBE controller documentation](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/CONTROLLERS.md) describes built-in support in the browser and hardware host: programmer mode, upper-left 4x4 pads, upper-right PLAY/STOP/REC/HOME, other controls and host-managed LEDs. Connect USB, enable MIDI in Playground, select Launchpad in the controller settings, grant MIDI/SysEx permissions if requested, use the built-in profile. GRID: pads toggle 16 steps of selected lane. LIVE: first eight pads momentarily trigger the eight lanes; F3 latches selected lane. The native firmware publishes RGB pad and transport button states via SDK. No Launchpad-specific SysEx is embedded. Physical Mini MK3 test outstanding; older Mini revisions have no confirmed built-in support.

## M-VAVE SMC-PAD Pocket

Use USB initially, Note mode, and a dedicated bank. The supplied profile (../controllers/smc-pad-pocket-configured.json) is a starting template for a deliberately configured bank, **not an assertion of factory mappings**. Configure channel 10 and notes 36–51 sequentially top-down. Optional separate bank buttons can use notes 52–63 per the profile. Use the host Setup wizard to learn actual mappings and export a profile; match the actual port name. Host profile installation/LED output capabilities vary by host; do not assume generic profile RGB feedback. Alternatively enable K3 MIDI raw fallback (channel 10 notes 36–51, no mapped profile simultaneously), with normal note-off and note-on velocity zero releases. The fallback is off by default to avoid duplicate mapped/raw events. No SMC-PAD device-specific LED protocol or Bluetooth pairing implemented. Validate hardware input and LED response separately.

## BlackHole monitoring

Select BlackHole 2ch as the browser input, route only the music source to BlackHole, and send browser output to physical speakers/headphones. Avoid routing the browser back into BlackHole. Input/output peak meters show signal activity, not actual speaker output. Mono IN 1 feeds dual mono output for now.
