# Pocket FX VIBE contributor guidance

- Read docs/INTERACTION-0.8.md before modifying UI, controls, navigation, transport or adding a feature. It is the maintainer-approved target contract, not the current binary's implemented map.
- Follow docs/MIGRATION-0.8.md and docs/ROADMAP.md. Do not repurpose permanent K keys, B master wet/dry or DATA-only browsing without explicit maintainer approval. Keep the physical VIBE Box baseline; no mandatory pads, keyboard, touch or ENTER.
- Maintain one action map for dispatch, visible captions and help; preserve SDK host-reserved gestures. Reserved features must not pretend to work. Don't change sound or transport from navigation alone.
- Preserve existing preset data, parameter IDs, compatible storage and audio monitoring. Regression-test native and actual SDK browser workflows; report limitations including real hardware separately. Never describe a failing or pending run as passed.
- Read docs/SOURCE_PROVENANCE.md before importing any code/data/assets. Independently authored or verified licensed sources only. Reference projects are behavioral inspiration, not permission to copy.
- Update docs/CONTROLS.md and release evidence when implementation changes. Historical documents in docs/archive are not normative. No external developer contact or upstream changes without maintainer instruction.
