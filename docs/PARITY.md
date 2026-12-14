# Pocket FX 1.7 to VIBE parity audit

Original inventory: 14 families, 116 controls, 440 original factory patterns (including INIT), 84 factory sounds, 32 session pattern slots, four session FX sound slots per effect, 1–64 bars and two per-step parameter values. VIBE 0.5.3 was only a ten-lane prototype, not a feature-complete port.

## 0.6.1

| Original family | Native VIBE lane | Implementation |
|---|---|---|
| LOOP | Repeat | Existing original repeat; reverse and full division modes pending |
| VARSPEED | Varspeed | New variable-rate history reader |
| GRAIN | Grain | New two-grain overlap engine |
| RING | Ring | New bipolar oscillator multiplier |
| VINYL | Vinyl | New slowing/starting history reader |
| SPECTRUM | Spectrum | New spaced taps, not full spectral processor |
| TONAL | Tonal | New tuned feedforward comb |
| CRUSH | Crush | Public Pendel |
| FILTER | Filter | Public Pendel; extended modes pending |
| PHASER | Phaser | Public Pendel |
| MOD | Mod | Public Pendel flanger, other modes pending |
| DELAY | Delay | Public Pendel delay |
| REVERB | Reverb | Public Pendel room |
| LEVEL | Gate | Original rhythmic gate; tremolo separate, pan/level modes pending |

Tremolo, Drive, Wah, Fuzz and Noise remain extra lanes. 19 lanes total, two values each; these are not the complete 116-control engines. Original 440 rhythm names, categories and both 16-step masks retained exactly, remapped to native lane IDs. Only these authored GPL rhythm data are reused; old sound values, motions and assignments are **not** imported. The applied native sounds differ. 6 native factory variations, INIT and 4 RAM user slots per lane; not the original 84 FX presets. 32 RAM user pattern slots save both masks and lane values. One bar at startup, two on factory recall; 4–64 bars and per-step automation pending. No power-loss persistence. 

Controls: K6 GRID then F1 BANK; F1 category, B/DATA browse, F3 APPLY, F2 SAVE in user slot (stopped), F4/F5 prev/next, RETURN close. K5 FX then F5 SOUND; B/DATA browse, F3 APPLY, F2 SAVE in user slot (repeat to overwrite), RETURN close. In two-bar grid −/+ choose bar; SHIFT −/+ rotate. A scrolls rack. F3 LIVE latches selected lane. Stop/bypass/input remain global. 

Build validation: [CI 49390375596](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49390375596) passed native SDK and five-rate WASM tests. Local downloaded WASM test with screen draws between physical button down/up events: FX browser applied 25/5 Crush variation, produced nonzero wet difference, saved USER 1, applied another preset, recalled USER 1 exactly; walked through all 440 factory recall events with finite output; final factory pattern produced nonzero wet output across two bars. This is a recall-path smoke test, not individual listening tests or proof of exact parameter parity. [Artifact](https://github.com/zentreq/pocket-fx-vibe/actions/runs/49390375596/artifacts/16808236839). Real hardware/browser retest required. No claim of identical audio or complete control/preset parity.
