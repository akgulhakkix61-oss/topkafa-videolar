import path from "node:path";
import fs from "node:fs";
import { Config } from "@remotion/cli/config";

Config.setVideoImageFormat("jpeg");
Config.setJpegQuality(95);
Config.setOverwriteOutput(true);
Config.setMuted(true);
// Bulutta hazır duran Chrome kullanılır, yeniden indirilmez. Ekran kartı yok: 3 boyut işlemciyle çizilir.
const chrome = [process.env.CHROME, "/usr/bin/google-chrome", "/usr/bin/chromium"].find((p) => p && fs.existsSync(p));
if (chrome) Config.setBrowserExecutable(chrome);
Config.setChromiumOpenGlRenderer("swangle");
Config.setDelayRenderTimeoutInMilliseconds(180000);
Config.overrideWebpackConfig((c) => ({ ...c, resolve: { ...c.resolve, alias: { ...(c.resolve?.alias ?? {}), "@remotion/google-fonts": path.join(process.cwd(), "src/yazi") } } }));
