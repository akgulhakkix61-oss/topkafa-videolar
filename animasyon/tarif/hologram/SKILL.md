---
name: hologram
description: A glowing 3D projection of a product or object. Use when the user types /hologram or asks for a hologram style animation. Writes a single HTML file.
---

# /hologram

Render the user's subject (product, device, building, logo; default: a pair of headphones) as a cyan holographic projection.
- Dark navy background, a glowing elliptical projector base at the bottom third, a cone of soft light rising from it.
- Subject drawn as a 3D wireframe: build it from simple primitives (boxes, cylinders, tori) in your own small 3D projection code, rotate it slowly on the Y axis, slight bob.
- Colour #5CE1FF lines with additive glow (draw twice, once blurred), horizontal scanlines drifting up, an occasional 2-frame flicker.
- 2 or 3 callout tags with thin leader lines to parts of the subject (use the user's specs, or example data).

## Output rules (all styles)
- One self-contained `index.html`: inline CSS and JS, no external assets, no libraries unless the user asks.
- Draw with `<canvas>` (2D, or WebGL only if needed). Size to the window, handle devicePixelRatio and resize.
- Default canvas 1080x1920 (vertical, for reels) unless the user names another size; ask nothing else first.
- Animation loops seamlessly (8 to 12 s) and is driven by one `render(t)` function from requestAnimationFrame, so a frame at any time t is reproducible.
- Respect `prefers-reduced-motion`: show one still frame.
- Put every number and label the user gives into the scene. Mark made-up numbers "example data".
- When done, open the file (or tell the user the path) and list the 3 knobs they can change at the top of the script (colours, speed, text).
