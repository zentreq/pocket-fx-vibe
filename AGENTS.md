# Pocket FX VIBE contributor guidance

Follow the [ZenTreq standard](https://github.com/zentreq/occean#principles) alongside the project-specific requirements below.

- Read docs/INTERACTION-0.8.md before modifying UI, controls, navigation, transport or adding a feature. It is the maintainer-approved target contract, not the current binary's implemented map.
- Follow docs/MIGRATION-0.8.md and docs/ROADMAP.md. Do not repurpose permanent K keys, B master wet/dry or DATA-only browsing without explicit maintainer approval. Keep the physical VIBE Box baseline; no mandatory pads, keyboard, touch or ENTER.
- Maintain one action map for dispatch, visible captions and help; preserve SDK host-reserved gestures. Reserved features must not pretend to work. Don't change sound or transport from navigation alone.
- Preserve existing preset data, parameter IDs, compatible storage and audio monitoring. Regression-test native and actual SDK browser workflows; report limitations including real hardware separately. Never describe a failing or pending run as passed.
- Read docs/SOURCE_PROVENANCE.md before importing any code/data/assets. Independently authored or verified licensed sources only. Reference projects are behavioral inspiration, not permission to copy.
- Update docs/CONTROLS.md and release evidence when implementation changes. Historical documents in docs/archive are not normative. No external developer contact or upstream changes without maintainer instruction.

## Operation manual — mandatory for every firmware change

Maintain the user-facing [operation manual](docs/wiki/Home.md) in `docs/wiki/`, published to the GitHub Wiki. In the same commit/PR as every added, changed, removed or extended user-visible feature, update the affected chapter(s), original SVG diagrams if needed, sidebar/index, version banner and `Revision-history.md`. Describe actual behavior, limitations and migration, not merely engineering implementation. Do not postpone documentation to a later release. Internal-only firmware changes must explicitly record no operational impact in Revision-history.md. The Wiki publisher validates and synchronizes the reviewed source on main; check its result and report blockers. Do not make manual-only changes directly on the generated Wiki. Keep preview material separate from implemented features. No copied reference graphics/text.

Follow [the operation manual visual system](docs/MANUAL-STYLE.md): transparent SVG canvas, neutral gray displays, Univers-first external labels, independently drawn pixel display lettering, no font redistribution. Regenerate and verify SVGs with tools/draw_manual.mjs and review both-theme browser proofs. Keep prose as accessible Markdown.
