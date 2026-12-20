# Source provenance

Audit date: 2026-12-14. This is a candidate-source register, not a declaration that all dependencies have been cleared. The narrow imported Pendel subset below is licensed and pinned; no private overlay or OberVave code is imported.

| Candidate | Pin | License evidence | Scope / status |
|---|---|---|---|
| Pendel | [be86aebf74c1342734f8c9b411170b4562b82667](https://github.com/hugelton/Pendel/commit/be86aebf74c1342734f8c9b411170b4562b82667) | [LICENSING.md](https://github.com/hugelton/Pendel/blob/be86aebf74c1342734f8c9b411170b4562b82667/LICENSING.md), GPL-3.0-only file headers | Public DSP only; candidate for dependency closure and import |
| VIBE FM SDK | [af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/commit/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324) | [LICENSE](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/LICENSE), [NOTICE](https://github.com/Vibe-FM-SDK/vibe-fm-sdk/blob/af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324/NOTICE), Apache-2.0 | Native ABI/build tools; candidate, inspect SDK subdirectory and bundled font licenses |
| Felucca | [public repository](https://github.com/hugelton/Felucca) | GPL-3.0-only declared by Pendel's licensing document | No direct import planned |
| pendel-bsp | [public repository](https://github.com/hugelton/pendel-bsp) | MPL-2.0 declared by Pendel's licensing document | Not needed for native target; exclude |

Pendel copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments. SDK copyright 2026 Sven Trogus (zvenson). Preserve full original notices, change notices and corresponding source in distributed builds. Apache-2.0 material may be combined with GPLv3 code subject to both licenses; do not strip its notices. SDK fonts require separate SIL OFL 1.1 review; no artwork or fonts imported. Follow SDK trademark restrictions.

## Initial DSP file screening

The following public Pendel files were checked for GPL-3.0-only headers and original copyright. Blob identifiers are from the pinned revision. They are candidates, not an approved complete dependency graph.

| Path under src/dsp/ | Git blob |
|---|---|
| pd_dsp.h | e6628b959f17312f1d0df7a3080e4e1496a3a438 |
| pd_core.c | b7b85bc446b1457799ee127ded3d8461295a2225 |
| pd_effects.h | 6caafefd2ea947bdae862b8d6fd76cf8c7fff0b8 |
| pd_effects.c | b808572947d9720d979591aa29bf7fc70902765a |
| pd_rack.h | dfa252ef604f3d7b4d8faec6f7d338676f92a400 |
| pd_rack.c | dc4fcaf56c0d9450c6554a24432fdf0f4cec4938 |
| pd_modules.h | 6362473cc56960ae8f401753d8ad367d57cf97de |
| pd_modules.c | 0a6d32f2b0c4953c552b35f1f904dd976604f1bc |
| pd_looper.h | 1b53e3be89f47087679feec634f6a11d82c08c80 |
| pd_looper.c | 3026e99ffbf9b3715e6d5f744b20ac6aa2483c63 |
| pd_osc.c | 12e732be63670ba80bdef0e07cb8db4b8b4bcd95 |
| pd_metro.c | 9cec14291ba3cdc8c9fefde5f64f396541363253 |
| pd_tuner.c | 616ef3d0aae1bb32af567337c3c71b79739ee80f |

Remaining dependencies include oscillator headers, generated pd_tables.h and its generator tools/gen_tables.py. Review [upstream credits](https://github.com/hugelton/Pendel/blob/be86aebf74c1342734f8c9b411170b4562b82667/CREDITS.md) and generator inputs before importing. Preserve attribution for algorithm references.

## Admission rule

For each imported file, record repository, immutable commit, original path, blob hash, SPDX identifier, copyright, dependencies and modifications. Verify rights to distribute generated data, presets, fonts and other assets separately. Unknown or mixed provenance is a blocker; independently authored replacements must not rely on excluded source or design material. Do not copy private repository history or content wholesale.

## Release gate

Include complete corresponding source, build instructions, dependency pins, full license texts, notices, and a reproducible build recipe with every public binary. No public binary until source audit and build/test gates pass.

## First native subset (2026-12-14)

The following exact public Pendel blobs are imported unchanged under vendor/pendel/; each has the original GPL-3.0-only notice and copyright. Includes close within this subset except generated pd_tables.h. The generator is GPL-3.0-only, uses Python's math library and formulas rather than external data, and upstream credits document algorithm references. The port will generate its own rate-specific tables from this unchanged generator.

| Original path | Git blob SHA |
|---|---|
| src/dsp/pd_core.c | b7b85bc446b1457799ee127ded3d8461295a2225 |
| src/dsp/pd_dsp.h | e6628b959f17312f1d0df7a3080e4e1496a3a438 |
| src/dsp/pd_effects.c | b808572947d9720d979591aa29bf7fc70902765a |
| src/dsp/pd_effects.h | 6caafefd2ea947bdae862b8d6fd76cf8c7fff0b8 |
| src/dsp/pd_modules.c | 0a6d32f2b0c4953c552b35f1f904dd976604f1bc |
| src/dsp/pd_modules.h | 6362473cc56960ae8f401753d8ad367d57cf97de |
| src/dsp/pd_osc.c | 12e732be63670ba80bdef0e07cb8db4b8b4bcd95 |
| src/dsp/pd_osc.h | ac9a91fe6f5f79a4f606c2b3b1c093f43a7544bb |
| tools/gen_tables.py | 8d45e53430034f8149ddbfc42be3df49f8227408 |

Original [CREDITS.md](https://github.com/hugelton/Pendel/blob/be86aebf74c1342734f8c9b411170b4562b82667/CREDITS.md) retained. The [local copy](../vendor/pendel/CREDITS.md) points its six licence links to this exact upstream revision. The credit text is unchanged. No upstream hardware/UI/assets or presets imported. Other screened files above remain candidates only.

The pinned SDK's **sdk/NOTICE**, **sdk/LICENSE-FONTS** and **sdk/src/vibe_font.c** agree on Roboto Condensed and Archivo (OFL-1.1); the root NOTICE is stale about the font. The actual SDK subdirectory notices are preserved under licenses/. Only the SDK and its open-source build/check tooling are needed, not the emulator or proprietary host.

[OberVave reference fork](https://github.com/zentreq/obervave/tree/9310ae5f19d1354a438600921638cc07ce69db80) (upstream zvenson/obervave, GPL-3.0 declared by GitHub); native implementation reference is the pinned SDK porting guide and GPL OberVave source in firmwares/obervave-src. Architecture only, no copied source, assets or presets. No changes or communications to upstream.

## Independently authored DSP and tempo (0.4.0-dev)

`firmware/pocket-fx-vibe/original.c/.h` implement a rhythmic gain envelope and captured circular-buffer repeat using general DSP principles. `tempo.c/.h` implement onset extraction, an interval-cluster fallback, mean-centered autocorrelation over compact onset history, and a hysteretic target selector. New project-authored code, GPL-3.0-only in this combined distribution. No external proprietary worker, source, binaries, assets, presets, or private DSP code copied or used as implementation input. The private project experiment supplied only functional selection requirements (credible fresh primary, grace, independent fallback, hold, manual priority); it is not redistributed. The two native detectors are new and must be calibrated independently. Prior external-worker benchmarks do not establish native accuracy or timing.

## 0.6.1 original rhythm library and new engines

Original project-owned factory rhythm catalog is explicitly documented as original GPL-3.0-only material. Source revision e95db5969a676d66370cf4e69c7a4d1404420ed2, blob c733b9ac3154ca50a2dce2b255792690ac01c41b, path firmware/src/pfx_presets.inc. Only 440 names, 25 factory categories and two-bar trigger masks extracted; original effect IDs remapped to native IDs. No original sound values, parameter motions, external preset archives, DSP or assets copied. New history/oscillator/tap/comb engines authored for this port; flanger/delay/room are from already admitted public Pendel blobs. New sound variations are independent and not original preset-equivalent. No third-party reference source used.

## 0.7.0 authored data and independent DSP

Source pin e95db5969a676d66370cf4e69c7a4d1404420ed2. The original Pocket FX GPL-3.0-only generator firmware/research/generate_fx_presets.py explicitly documents "Authored sound settings: no copied commercial presets, no sequence changes." Reuse only authored numeric settings/names from its generated firmware/src/pfx_fx_presets.inc, original factory records from firmware/src/pfx_presets.inc, state metadata from firmware/presets/parameters.json and unit migration data from firmware/src/pfx_compat.inc / mathematical frequency/ratio tables. The migration and phrase expansion are reimplemented data conversion; no private DSP implementation imported. Exact blob identities are recorded in parity_data.h and pattern_bank_full.h. Native full_dsp.c/.h, sequence.c/.h and UI/storage code are newly authored GPL-3.0-only. No commercial algorithms, preset archives, external worker, fonts, graphics or reference animations copied. The old independently authored 0.6 prototype modules remain in history but are not used by the core 0.7 engine.
