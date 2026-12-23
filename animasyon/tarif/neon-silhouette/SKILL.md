---
name: neon-silhouette
description: A moody neon night scene with a live countdown. Use when the user types /neon-silhouette or asks for a neon silhouette style animation. Writes a single HTML file.
---

# /neon-silhouette

Render a cinematic night scene (default: a founder at a desk before a launch).
- Dark room, a large window showing a purple-pink city skyline with lit windows and neon signs; neon glow spills onto the room.
- A person's silhouette at a desk in the foreground, a desk lamp cone.
- A digital countdown under the window (default 00:10 to 00:00, or the user's time), seven-segment style in warm white; at zero the neon pulses once.
- Gentle neon flicker, rain streaks on the glass optional. Palette #7B4DFF, #FF4FA3, #1A1030.

## Output rules (all styles)
- One self-contained `index.html`: inline CSS and JS, no external assets, no libraries unless the user asks.
- Draw with `<canvas>` (2D, or WebGL only if needed). Size to the window, handle devicePixelRatio and resize.
- Default canvas 1080x1920 (vertical, for reels) unless the user names another size; ask nothing else first.
- Animation loops seamlessly (8 to 12 s) and is driven by one `render(t)` function from requestAnimationFrame, so a frame at any time t is reproducible.
- Respect `prefers-reduced-motion`: show one still frame.
- Put every number and label the user gives into the scene. Mark made-up numbers "example data".
- When done, open the file (or tell the user the path) and list the 3 knobs they can change at the top of the script (colours, speed, text).
