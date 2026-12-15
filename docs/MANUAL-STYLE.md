# Operation manual visual system

I want a quiet, readable guide, with the original VIBE Box hardware identity and the typographic restraint of the TE guides. The Wiki remains the canonical published manual.

## Typography

- The TE40L font supplied for reference identifies itself as Univers TE40 Light, based on the Linotype Univers family designed by Adrian Frutiger. Its embedded license limits use/redistribution; do not copy, embed, convert, subset, or publish the supplied font binary. No font files are included.
- Use the locally available Univers Light family first in SVG explanatory labels, followed by Helvetica Neue, Arial and sans-serif. This is a preference, not a guarantee of exact Univers rendering on every device. Native GitHub Wiki Markdown uses GitHub's own typography and cannot install custom page CSS. Do not replace accessible prose with images of text to evade this limitation.
- Inside simulated displays use the independent 7-row pixel alphabet in tools/draw_manual.mjs. Reviewed reference: [SIDEKICK typography](https://github.com/zentreq/SIDEKICK/blob/506aad82a4c773919c037bb899c504a08dffb0a5/docs/TYPOGRAPHY.md) and its TX-6-style 7px reference. It contains observed glyph data from the TX-6 guide; no source glyphs or font files from that repository are imported. The manual's pixel lettering is not the native firmware font.

## Diagram appearance

Transparent canvas, not white/light paper cards on dark mode or dark cards on light mode. Only actual hardware enclosure, button faces, displays and necessary indicators have solid fills. Device body #292a2b; display #414449 (neutral gray, brighter than chassis); ivory #efeee8; wood #b89a6d; pastel K keys pink, pale rose, cyan, yellow, mint and ivory. No shadows, gradients, filters or 3D rendering. External labels and outline strokes adapt to prefers-color-scheme. Keep sufficient spacing and avoid redundant copy within the image; long explanations belong in Markdown. All text outside simulated displays is searchable SVG text with accessible titles.

## Maintenance and verification

Run `node tools/draw_manual.mjs` to regenerate the diagrams from the canonical source; do not hand-edit generated files. Use `--check` to verify reproducibility. The manual workflow validates links, versions and update rules, then checks every SVG label's browser bounds and pairwise overlaps in both themes and renders mobile (390px) and desktop (900px) proofs. Inspect the proofs when changing graphics. A geometry pass does not prove perfect font rendering on every platform or inspect actual GitHub host chrome. Keep diagram controls consistent with the currently implemented version and revise affected chapters in the same commit.

No operational change: this visual system changes documentation only, not the native firmware display theme.

## Complete display illustrations (0.8.1)

Every explanation of a firmware display must show the entire 480 × 320 logical screen, 3:2 aspect ratio, with its header, content area, active preset strip, all four parameter columns and six soft-key captions. A modal must show the visible underlying workspace. Use the same complete display inside a Box schematic, uniformly scaled. No cropped or stretched screen fragments. Use Markdown for legends instead of low-contrast tiny external text. Neutral fallback labels improve contrast against GitHub's dark background even if the image's prefers-color-scheme reflects a different system theme. Visual tests enforce display dimensions and transformed text bounds. Illustrations are examples, not exact captures.
