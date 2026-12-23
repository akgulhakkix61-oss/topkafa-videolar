# Six animation skills for Claude

Six slash commands that turn Claude into a motion designer. Each one builds a single `index.html`: a 1080x1920 canvas animation that loops seamlessly and respects reduced motion.

| Command | What it makes |
|---|---|
| `/hologram` | your product as a glowing 3D projection |
| `/ink-doodle` | any idea as a hand-drawn ink sketch |
| `/deep-time` | space-scale scenes, like a black hole |
| `/contour-map` | your numbers as a 3D mountain |
| `/neon-silhouette` | a moody night scene with a countdown |
| `/particle-logo` | your logo from ten thousand dots |

## Install

**Claude Code:** copy the folders into `~/.claude/skills/`:

```bash
git clone https://github.com/Felixo-gif/animate-skills
cp -R animate-skills/*/ ~/.claude/skills/
```

**Claude app:** zip one folder and upload it under Settings > Capabilities > Skills.

Then type the command with your subject, for example `/hologram my product is a smart water bottle`.

MIT licensed.
