// Sayfa -> mp4. Saati biz ilerletiriz, her kareyi fotoğraflarız; bilgisayar yavaş olsa da video akıcı çıkar.
//   node cek.mjs <klasör ya da index.html> <cikti.mp4> <saniye> [--fps 30] [--isci 2] [--an 1.5,3 (yalnız kare: cikti-1.5.jpg)] [--en 1080 --boy 1920]
// Sayfa şunlardan birini sunar: window.render(t) | window.renderAt(t) | window.renderFrame(kare) | 'hf-seek' olayı | window.__timelines (gsap). t saniyedir.
import { createRequire } from 'node:module';
import http from 'node:http'; import fs from 'node:fs'; import path from 'node:path'; import { spawn } from 'node:child_process'; import { once } from 'node:events';
const here = path.dirname(new URL(import.meta.url).pathname);
const { chromium } = createRequire(path.join(here, 'sahne/kit/package.json'))('playwright-core');
const A = process.argv.slice(2), opt = (k, d) => { const i = A.indexOf('--' + k); return i < 0 ? d : A.splice(i, 2)[1]; };
const fps = +opt('fps', 30), isci = +opt('isci', 2), an = opt('an', ''), W = +opt('en', 1080), H = +opt('boy', 1920);
let [src, out, sn] = A; src = path.resolve(src);
const kok = fs.statSync(src).isDirectory() ? src : path.dirname(src), sayfa = fs.statSync(src).isDirectory() ? 'index.html' : path.basename(src);
const TIP = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.mjs': 'text/javascript', '.css': 'text/css', '.json': 'application/json', '.woff2': 'font/woff2', '.png': 'image/png', '.jpg': 'image/jpeg', '.svg': 'image/svg+xml' };
const srv = http.createServer((q, r) => {
  const f = path.join(kok, decodeURIComponent(q.url.split('?')[0])); if (!f.startsWith(kok)) return r.writeHead(403).end();
  fs.readFile(f, (e, d) => e ? r.writeHead(404).end() : r.writeHead(200, { 'content-type': TIP[path.extname(f)] || 'application/octet-stream' }).end(d));
}).listen(0, '127.0.0.1'); await once(srv, 'listening');
const chrome = process.env.CHROME || ['/usr/bin/google-chrome', '/usr/bin/chromium'].find(fs.existsSync);
const ac = () => chromium.launch({ executablePath: chrome, args: ['--no-sandbox', '--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist', '--hide-scrollbars', '--force-color-profile=srgb'] });
async function hazir(b) {
  const p = await b.newPage({ viewport: { width: W, height: H } });
  p.on('console', (m) => process.env.KONUS && console.log(m.text()));
  p.setDefaultTimeout(240000);
  p.on('pageerror', (e) => { console.error('sayfa hatası:', e.message); process.exitCode = 1; });
  await p.goto(`http://127.0.0.1:${srv.address().port}/${sayfa}?render=1`, { waitUntil: 'load' });
  await p.evaluate(async () => { await document.fonts.ready; await window.ready; await Promise.all(Object.values(window.__hf?.buildReady || {})); });
  await p.evaluate(() => { window.__git = (t) => { window.__hfThreeTime = t; for (const f of ['render', 'renderAt']) if (typeof window[f] === 'function') window[f](t); if (typeof window.renderFrame === 'function') window.renderFrame(Math.round(t * 30));
    window.dispatchEvent(new CustomEvent('hf-seek', { detail: { time: t } })); for (const k in window.__timelines || {}) window.__timelines[k].totalTime(t, false); }; });
  await p.evaluate(async () => { window.__git(0); await document.fonts.ready; });
  return p;
}
const kare = async (p, t) => { await p.evaluate((t) => window.__git(t), t); return p.screenshot({ type: 'jpeg', quality: 95, timeout: 240000 }); };
const bas = Date.now();
if (an) { const b = await ac(), p = await hazir(b); for (const t of an.split(',')) { const f = out.replace(/\.\w+$/, '') + `-${t}.jpg`; const s = Date.now(); fs.writeFileSync(f, await kare(p, +t)); console.log(f, Date.now() - s, 'ms'); } await b.close(); }
else {
  const N = Math.round(sn * fps), ff = spawn('ffmpeg', ['-v', 'error', '-y', '-f', 'image2pipe', '-c:v', 'mjpeg', '-r', fps, '-i', '-', '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '15', '-r', '30', '-vf', 'scale=1080:1920:flags=lanczos', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', out], { stdio: ['pipe', 'inherit', 'inherit'] });
  const bek = new Map(); let sira = 0, yaz = 0;
  const bs = await Promise.all(Array.from({ length: isci }, ac));
  let kuyruk = Promise.resolve();
  const bosalt = () => (kuyruk = kuyruk.then(async () => { while (bek.has(yaz)) { const d = bek.get(yaz); bek.delete(yaz++); if (!ff.stdin.write(d)) await once(ff.stdin, 'drain'); } }));
  await Promise.all(bs.map(async (b) => { const p = await hazir(b); while (sira < N) { const i = sira++; bek.set(i, await kare(p, i / fps)); await bosalt(); } await b.close(); }));
  await kuyruk; ff.stdin.end(); const [kod] = await once(ff, 'close'); if (kod) process.exit(kod);
  console.log(`${out} hazır: ${sn} sn, ${((Date.now() - bas) / 1000).toFixed(0)} saniyede çizildi`);
}
srv.close(); process.exit(process.exitCode || 0);
