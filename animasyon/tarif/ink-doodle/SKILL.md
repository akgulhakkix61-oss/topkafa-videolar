---
name: ink-doodle
description: Hand-drawn, wobbling line art. Use when the user types /ink-doodle or asks for a ink doodle style animation. Writes a single HTML file.
---

# /ink-doodle

Draw the user's idea (default: a small business owner at a desk, before and after AI) as a hand-drawn sketch.
- Cream paper (#F6F1E4) with faint grain, black ink lines 3 to 5 px, rounded caps.
- Every stroke is a polyline with small random offsets; re-randomise the offsets every 3 frames ("line boil") so the drawing wobbles like a hand-drawn cartoon.
- Strokes draw on in order with a pen-speed reveal, then hold. Simple stick figures with round heads, doodled clouds, a hand-lettered sign.
- One change mid-loop (a sign flips, a character reacts) so the sketch tells a tiny story.

## Output rules (all styles)
- One self-contained `index.html`: inline CSS and JS, no external assets, no libraries unless the user asks.
- Draw with `<canvas>` (2D, or WebGL only if needed). Size to the window, handle devicePixelRatio and resize.
- Default canvas 1080x1920 (vertical, for reels) unless the user names another size; ask nothing else first.
- Animation loops seamlessly (8 to 12 s) and is driven by one `render(t)` function from requestAnimationFrame, so a frame at any time t is reproducible.
- Respect `prefers-reduced-motion`: show one still frame.
- Put every number and label the user gives into the scene. Mark made-up numbers "example data".
- When done, open the file (or tell the user the path) and list the 3 knobs they can change at the top of the script (colours, speed, text).
