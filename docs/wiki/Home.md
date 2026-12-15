# pocket fx vibe — operation manual

![Pocket FX VIBE manual cover](assets/cover.svg)

0.8.1-dev · operation guide · 15 December 2026

Pocket FX turns incoming sound into rhythmic, playable effects. Work with a live input, arrange effects in a step pattern, and perform changes without recording the incoming audio itself.

Start with a low monitoring volume. Use the VIBE host's documented power, audio and connection requirements; this manual covers the Pocket FX firmware rather than electrical specifications or warranty for the hardware.

The physical VIBE Box is the reference. All instructions use its own buttons and encoders. External pads and keys are optional.

## index

- [01 / hardware and signal flow](01-Overview.md)
  - 1.1 the box · 1.2 connections · 1.3 signal path
- [02 / controls and conventions](02-Controls.md)
  - 2.1 encoders · 2.2 global keys · 2.3 soft keys · 2.4 shift
- [03 / get started](03-Getting-started.md)
  - 3.1 load the firmware · 3.2 hear audio · 3.3 first preset
- [04 / patterns and sounds](04-Presets.md)
  - 4.1 multi-FX bank · 4.2 groups · 4.3 individual sounds
- [05 / live performance](05-Live-performance.md)
  - 5.1 triggers · 5.2 assignment · 5.3 latch · 5.4 record
- [06 / sequencer](06-Sequencer.md)
  - 6.1 grid · 6.2 steps · 6.3 length · 6.4 paint and erase · 6.5 pattern tools
- [07 / effect editing](07-FX-editor.md)
  - 7.1 parameter banks · 7.2 ALL / STEP · 7.3 audition
- [08 / effects reference](08-Effects-reference.md)
  - 8.1 time · 8.2 texture · 8.3 tone · 8.4 space and level · 8.5 extra FX
- [09 / tempo and transport](09-Tempo-and-transport.md)
  - 9.1 clock modes · 9.2 tap · 9.3 align · 9.4 transport
- [10 / saving and restoring](10-Saving.md)
  - 10.1 pattern slots · 10.2 sound slots · 10.3 storage limits
- [11 / external connections](11-Connections.md)
  - 11.1 audio · 11.2 MIDI · 11.3 Launchpad · 11.4 SMC-PAD
- [12 / troubleshooting](12-Troubleshooting.md)
  - 12.1 no sound · 12.2 no FX · 12.3 presets · 12.4 reporting
- [13 / next: version 0.8](13-Architecture-0.8.md)
  - 13.1 permanent controls · 13.2 new pages · 13.3 roadmap
- [14 / manual revision history](Revision-history.md)
  - version status · maintenance policy

## versions and status

| Version | Status |
|---|---|
| 0.8.1-dev | Native and pinned SDK Chromium software qualification passed; physical qualification remains separate |
| 0.8.0-dev | First integration passed native and Chromium CI |
| 0.7.5-dev | Older native-tested candidate; browser preset recall regression |
| 0.7.3-dev | Browser-qualified fallback; older controls |
| 0.8 release | Approved architecture; remaining gates open |

[Source and downloads](https://github.com/zentreq/pocket-fx-vibe) · [Qualification reports](https://github.com/zentreq/pocket-fx-vibe/tree/main/docs) · [Current control contract](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/INTERACTION-0.8.md)

Next-bar recall is default while playing; CLOCK has an immediate option. SEQ includes copy/paste/clear and SHIFT+STOP performs dry panic and DSP-memory reset. Further tools and physical qualification remain open. [Implementation and qualification gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## reading this guide

Bold key names refer to physical controls or on-screen labels. **Turn DATA** means rotate the large encoder. **Click DATA** means press it once. **SHIFT + key** means hold SHIFT while pressing that key. The illustrations are transparent, theme-aware SVG schematics; display lettering is original 7-row pixel geometry. Display illustrations retain all 480 × 320 logical pixels, 3:2, including header, preset strip, four values and soft keys. Example values are illustrative. Actual host and device behavior may differ where noted.

This manual is maintained with the firmware. [Revision history](Revision-history.md) records each operational change.
