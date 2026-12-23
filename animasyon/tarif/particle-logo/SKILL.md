---
name: particle-logo
description: Ten thousand dots that form one word or logo. Use when the user types /particle-logo or asks for a particle logo style animation. Writes a single HTML file.
---

# /particle-logo

Form the user's word or logo (default: the user's business name) out of 10,000 particles.
- Render the text off-screen in a heavy font, sample filled pixels on a grid to get 10,000 target points.
- Particles start scattered (or swirling in a vortex), ease to their targets with slight overshoot, hold with tiny jitter, then burst and reform for the loop.
- Dark background, particles in one brand colour (default #3DFF8A) with a size and brightness variation; a soft glow.
- If the user gives an SVG logo, sample the SVG instead of text.

## Output rules (all styles)
- One self-contained `index.html`: inline CSS and JS, no external assets, no libraries unless the user asks.
- Draw with `<canvas>` (2D, or WebGL only if needed). Size to the window, handle devicePixelRatio and resize.
- Default canvas 1080x1920 (vertical, for reels) unless the user names another size; ask nothing else first.
- Animation loops seamlessly (8 to 12 s) and is driven by one `render(t)` function from requestAnimationFrame, so a frame at any time t is reproducible.
- Respect `prefers-reduced-motion`: show one still frame.
- Put every number and label the user gives into the scene. Mark made-up numbers "example data".
- When done, open the file (or tell the user the path) and list the 3 knobs they can change at the top of the script (colours, speed, text).
