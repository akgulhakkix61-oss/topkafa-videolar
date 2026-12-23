// Altı tarifin çalışan hali. Her stil ciz(t) ile yalnız t'ye bağlı çizilir. Kendi sahneni eklemek için STIL.ad = (t) => {...} yaz.
const A = window.AYAR, S = A.sure || 5, c = document.getElementById('c').getContext('2d'), W = 1080, H = 1920, TAU = Math.PI * 2, STIL = {};
const cl = (x, a = 0, b = 1) => Math.max(a, Math.min(b, x)), sm = (a, b, x) => { x = cl((x - a) / (b - a)); return x * x * (3 - 2 * x); }, ka = (a, b, k) => a + (b - a) * k;
const rnd = (n) => { const s = Math.sin(n * 127.1 + 311.7) * 43758.5453; return s - Math.floor(s); };
const rgba = (h, a) => { const n = parseInt(h.slice(1), 16); return `rgba(${n >> 16},${n >> 8 & 255},${n & 255},${a})`; };
const isik = (x, y, r, h, a) => { const g = c.createRadialGradient(x, y, 0, x, y, r); g.addColorStop(0, rgba(h, a)); g.addColorStop(.35, rgba(h, a * .4)); g.addColorStop(1, rgba(h, 0)); c.save(); c.globalCompositeOperation = 'lighter'; c.fillStyle = g; c.fillRect(x - r, y - r, 2 * r, 2 * r); c.restore(); };
const zemin = (...k) => { const g = c.createLinearGradient(0, 0, 0, H); k.forEach((h, i) => g.addColorStop(i / (k.length - 1), h)); c.fillStyle = g; c.fillRect(0, 0, W, H); };
const yaz = (s, x, y, b, f, h, al = 'center') => { c.font = `${b}px ${f}`; c.textAlign = al; c.textBaseline = 'middle'; c.fillStyle = h; c.fillText(s, x, y); };

// --- hologram: parçalardan kurulan nesne, ışıklı tel çizgi
STIL.hologram = (t) => {
  const R = A.renk || '#5CE1FF', CX = 540, CY = 820, a = t / S * TAU * .5 - .6, bob = Math.sin(t / S * TAU) * 10, tit = Math.floor(t * 30) % 47 < 2 ? .55 : 1;
  zemin('#050a1c', '#081634', '#030713'); isik(540, 1420, 620, R, .34);
  const kon = c.createLinearGradient(0, 520, 0, 1430); kon.addColorStop(0, rgba(R, 0)); kon.addColorStop(1, rgba(R, .22)); c.fillStyle = kon; c.beginPath(); c.moveTo(330, 1420); c.lineTo(120, 480); c.lineTo(960, 480); c.lineTo(750, 1420); c.fill();
  for (let i = 0; i < 4; i++) { c.strokeStyle = rgba(R, .9 - i * .2); c.lineWidth = 5 - i; c.beginPath(); c.ellipse(540, 1425 + i * 10, 215 + i * 34, 46 + i * 9, 0, 0, TAU); c.stroke(); }
  const P = (p) => { const x = p[0] * Math.cos(a) + p[2] * Math.sin(a), z = -p[0] * Math.sin(a) + p[2] * Math.cos(a), y = p[1] * .97 - z * .24, k = 2.05 * 900 / (900 + z); return [CX + x * k, CY + bob - y * k, z]; };
  const don = (p, d = [0, 0, 0]) => { let [x, y, z] = p; for (const [i, g] of d.entries()) { const r = g * Math.PI / 180, C = Math.cos(r), s = Math.sin(r); if (i === 0) [y, z] = [y * C - z * s, y * s + z * C]; if (i === 1) [x, z] = [x * C + z * s, -x * s + z * C]; if (i === 2) [x, y] = [x * C - y * s, x * s + y * C]; } return [x, y, z]; };
  const L = []; let nokta = 0, parlak = 1;
  for (const p of A.parcalar || []) { const o = p.olcu, ek = (l) => { L.push(l.map((q) => { const d = don(q, p.don); return [d[0] + p.yer[0], d[1] + p.yer[1], d[2] + p.yer[2]]; })); }, cem = (r, y, f = (q) => q) => ek(Array.from({ length: 41 }, (_, i) => f([r * Math.cos(i / 40 * TAU), y, r * Math.sin(i / 40 * TAU)])));
    if (p.tip === 'kutu') { const [x, y, z] = o.map((v) => v / 2); for (const s of [-1, 1]) { ek([[-x, s * y, -z], [x, s * y, -z], [x, s * y, z], [-x, s * y, z], [-x, s * y, -z]]); for (const q of [-1, 1]) ek([[s * x, -y, q * z], [s * x, y, q * z]]); } }
    if (p.tip === 'silindir') { for (const k of [-.5, -.17, .17, .5]) cem(o[0], o[1] * k); for (let i = 0; i < 14; i++) { const u = i / 14 * TAU; ek([[o[0] * Math.cos(u), -o[1] / 2, o[0] * Math.sin(u)], [o[0] * Math.cos(u), o[1] / 2, o[0] * Math.sin(u)]]); } }
    if (p.tip === 'kure') for (let i = 1; i < 7; i++) { cem(o[0] * Math.sin(i / 7 * Math.PI), o[0] * Math.cos(i / 7 * Math.PI)); const u = i / 6 * Math.PI; cem(o[0], 0, (q) => [q[0] * Math.cos(u), q[2], q[0] * Math.sin(u)]); }
    if (p.tip === 'halka') { for (let j = 0; j < 6; j++) { const v = j / 6 * TAU; cem(o[0] + o[1] * Math.cos(v), o[1] * Math.sin(v)); } for (let i = 0; i < 28; i++) { const u = i / 28 * TAU; ek(Array.from({ length: 9 }, (_, j) => { const v = j / 8 * TAU, r = o[0] + o[1] * Math.cos(v); return [r * Math.cos(u), o[1] * Math.sin(v), r * Math.sin(u)]; })); } } }
  const acil = sm(0, .7, t); c.save(); c.globalCompositeOperation = 'lighter'; c.lineJoin = 'round';
  const cizgi = () => { for (const l of L) { const q = l.map(P), z = q.reduce((s, v) => s + v[2], 0) / q.length; if ((nokta++ * .618) % 1 > acil) continue; c.globalAlpha = parlak * tit * cl(.75 - z / 260, .2, 1); c.beginPath(); q.forEach((v, i) => i ? c.lineTo(v[0], v[1]) : c.moveTo(v[0], v[1])); c.stroke(); } };
  c.strokeStyle = R; for (const [w, o] of [[20, .05], [11, .1], [6, .2]]) { c.lineWidth = w; parlak = o; nokta = 0; cizgi(); } c.lineWidth = 2.6; parlak = 1; nokta = 0; cizgi(); c.globalAlpha = 1;
  c.fillStyle = rgba(R, .055); for (let y = -(t * 60 % 12); y < H; y += 12) c.fillRect(0, H - y - 12, W, 3); c.restore();
  (A.etiketler || []).forEach(([s, x, y, z], i) => { const k = sm(.9 + i * .35, 1.3 + i * .35, t); if (!k) return; const [px, py] = P([x, y, z || 0]), sag = i % 2 === 0, ex = sag ? 905 : 175, ey = py - 150; c.globalAlpha = k; c.strokeStyle = R; c.lineWidth = 3; c.beginPath(); c.moveTo(px, py); c.lineTo(ka(px, ex, k), ka(py, ey, k)); c.stroke(); c.fillStyle = R; c.beginPath(); c.arc(px, py, 7, 0, TAU); c.fill();
    c.font = '38px Ince'; const g = c.measureText(s).width + 44, bx = cl(ex - g / 2, 50, 1030 - g); c.fillStyle = 'rgba(4,14,34,.85)'; c.fillRect(bx, ey - 68, g, 68); c.strokeRect(bx, ey - 68, g, 68); yaz(s, bx + g / 2, ey - 33, 38, 'Ince', '#eafcff'); c.globalAlpha = 1; });
};

// --- murekkep: elle çizilmiş gibi titreyen, sırayla çizilen çizgiler. cizim: [{n:[[x,y],...], k:kalınlık, bas:saniye, sn:süre, dolu:'#renk'}]
const cember = (x, y, r, n = 26) => Array.from({ length: n + 1 }, (_, i) => [x + r * Math.cos(-1.2 + i / n * 6.6), y + r * Math.sin(-1.2 + i / n * 6.6)]);
window.cember = cember;
const ORNEK = [{ n: cember(540, 760, 150), bas: 0 }, { n: cember(490, 750, 10, 8), bas: .5, sn: .15, k: 9 }, { n: cember(595, 750, 10, 8), bas: .6, sn: .15, k: 9 }, { n: [[480, 825], [515, 846], [560, 848], [605, 822]], bas: .75, sn: .3 }, { n: [[540, 912], [538, 1230]], bas: 1 }, { n: [[538, 1010], [420, 1120], [395, 1060]], bas: 1.3 }, { n: [[540, 1010], [690, 1000], [760, 900]], bas: 1.5 }, { n: [[538, 1230], [450, 1460], [410, 1462]], bas: 1.8 }, { n: [[538, 1230], [620, 1460], [665, 1462]], bas: 2 }, { n: [[200, 1470], [880, 1466]], bas: 2.3, k: 5 }, { n: [[765, 890], [765, 640], [960, 640], [960, 780], [765, 780]], bas: 2.6, sn: .8 }];
STIL.murekkep = (t) => {
  c.fillStyle = '#F6F1E4'; c.fillRect(0, 0, W, H); for (let i = 0; i < 2600; i++) { c.fillStyle = `rgba(90,70,40,${rnd(i) * .09})`; c.fillRect(rnd(i + 5e3) * W, rnd(i + 9e3) * H, 3, 3); }
  const f = Math.floor(t * 10), L = A.cizim || ORNEK; c.lineCap = c.lineJoin = 'round';
  L.forEach((o, i) => { const k = cl((t - (o.bas ?? i * .3)) / (o.sn || .45)); if (!k) return; const sik = []; for (let j = 0; j < o.n.length - 1; j++) { const [a, b] = [o.n[j], o.n[j + 1]], m = Math.max(1, Math.ceil(Math.hypot(b[0] - a[0], b[1] - a[1]) / 34)); for (let q = 0; q < m; q++) sik.push([ka(a[0], b[0], q / m), ka(a[1], b[1], q / m)]); } sik.push(o.n.at(-1));
    const N = Math.max(2, Math.ceil(sik.length * k)), P = sik.slice(0, N).map((p, j) => [p[0] + (rnd(i * 91 + j + f * 13) - .5) * 5, p[1] + (rnd(i * 57 + j + f * 29) - .5) * 5]); c.beginPath(); c.moveTo(...P[0]); for (let j = 1; j < P.length - 1; j++) c.quadraticCurveTo(...P[j], (P[j][0] + P[j + 1][0]) / 2, (P[j][1] + P[j + 1][1]) / 2); c.lineTo(...P.at(-1));
    if (o.dolu && k === 1) { c.fillStyle = o.dolu; c.fill(); } c.strokeStyle = o.renk || '#1b1814'; c.lineWidth = o.k || 7; c.stroke(); });
  for (const [s, x, y, b, bas] of A.yazilar || [['HAYIR', 862, 712, 50, 3.4]]) if (t > bas) { c.save(); c.translate(x + (rnd(f) - .5) * 3, y); c.rotate((rnd(f + 7) - .5) * .02); yaz(s, 0, 0, b, 'Kalin', '#1b1814'); c.restore(); }
};

// --- karadelik: dönen parçacık diski, kıvrılan ışık halkası, yıldızlar
STIL.karadelik = (t) => {
  const z = 1 + .1 * t / S, X = 540, Y = 860, R = 175 * z; zemin('#05030a', '#0a0610', '#040208');
  for (let i = 0; i < 420; i++) { const d = 1 + i % 3; c.fillStyle = `rgba(255,${220 + rnd(i) * 35},${190 + rnd(i + 3) * 65},${.25 + .5 * rnd(i + 8) * (.6 + .4 * Math.sin(t * (1 + rnd(i) * 3) + i))})`; const x = (rnd(i + 70) * W + t * d * 3) % W; c.fillRect(x, rnd(i + 900) * H, d, d); }
  isik(X, Y, 760, '#ff8a3d', .4); const N = 5200; c.save(); c.globalCompositeOperation = 'lighter'; c.lineCap = 'round';
  const disk = (on) => { for (let i = 0; i < N; i++) { const q = rnd(i), r = R * (1.35 + 2 * q * q), w = TAU * Math.max(1, Math.round(3.4 / Math.pow(r / R, 1.5))) / S, a = rnd(i + 1e4) * TAU + t * w, s = Math.sin(a); if (s > 0 !== on) continue; const y = (r + (rnd(i + 2e4) - .5) * 14) * .2, d = .05 + .05 * rnd(i + 5); c.strokeStyle = `rgba(255,${Math.round(ka(225, 95, Math.sqrt(q)))},${Math.round(ka(150, 35, Math.sqrt(q)))},${.4 * (1 - q * .8) * (1 - .45 * Math.cos(a))})`; c.lineWidth = 2.4; c.beginPath(); c.ellipse(X, Y, r, y, -.1, a - d, a); c.stroke(); } };
  disk(false); for (let i = 0; i < 26; i++) { const r = R * (1.05 + i * .017); c.strokeStyle = `rgba(255,${215 - i * 4},${140 - i * 4},${.42 * (1 - i / 27)})`; c.lineWidth = 5; c.beginPath(); c.ellipse(X, Y, r, r * .98, 0, 0, TAU); c.stroke(); } c.restore();
  c.fillStyle = '#020104'; c.beginPath(); c.arc(X, Y, R * 1.01, 0, TAU); c.fill(); c.save(); c.globalCompositeOperation = 'lighter'; c.lineCap = 'round'; disk(true); c.restore();
};

// --- tepe: değer büyüdükçe yükselen, eş yükselti çizgili dağ
STIL.tepe = (t) => {
  zemin('#EFE8DC', '#E4DBCB', '#D9CFBF'); const D = A.degerler, m = Math.max(...D), k = sm(.2, S * .78, t) * (D.length - 1), i = Math.min(D.length - 2, Math.floor(k)), v = ka(D[i], D[i + 1], k - i), h = v / m, G = 90, gen = 1;
  const Z = (x, y) => { const d = Math.hypot(x * 1.05, y), e = Math.exp(-d * d * 5.2), n = .5 + .28 * Math.sin(x * 7 + 1) * Math.cos(y * 6) + .16 * Math.sin(x * 15 + y * 11); return h * e * (.82 + .3 * n) + .035 * n; }, P = (x, y, z) => [520 + x * 610, 1330 + y * 190 - z * 760];
  for (let j = 0; j <= G; j++) { const y = -1 + 2 * j / G; c.beginPath(); for (let q = 0; q <= 120; q++) { const x = -1 + q / 60, p = P(x, y, Z(x, y)); q ? c.lineTo(...p) : c.moveTo(...p); } c.lineTo(...P(1, 1.5, 0)); c.lineTo(...P(-1, 1.5, 0)); c.closePath(); c.fillStyle = `rgb(${232 - j * .25},${222 - j * .3},${205 - j * .35})`; c.fill(); if (j % 3 === 0) { c.beginPath(); for (let q = 0; q <= 120; q++) { const x = -1 + q / 60, p = P(x, y, Z(x, y)); q ? c.lineTo(...p) : c.moveTo(...p); } c.strokeStyle = 'rgba(60,46,32,.75)'; c.lineWidth = 2.6; c.stroke(); } }
  const sis = c.createLinearGradient(0, 1450, 0, 1640); sis.addColorStop(0, 'rgba(222,212,196,0)'); sis.addColorStop(1, 'rgba(222,212,196,1)'); c.fillStyle = sis; c.fillRect(0, 1450, W, 470);
  const X = 985, y0 = 1330, yv = y0 - .92 * h * 760; c.strokeStyle = '#4a3a2a'; c.lineWidth = 3; c.beginPath(); c.moveTo(X, y0); c.lineTo(X, y0 - 720); c.stroke(); for (let q = 0; q <= 10; q++) { c.beginPath(); c.moveTo(X, y0 - q * 70); c.lineTo(X - (q % 5 ? 14 : 28), y0 - q * 70); c.stroke(); }
  const tp = P(0, 0, Z(0, 0)); c.setLineDash([6, 12]); c.beginPath(); c.moveTo(tp[0] + 20, tp[1]); c.lineTo(X - 30, tp[1]); c.stroke(); c.setLineDash([]); c.fillStyle = '#e8622a'; c.beginPath(); c.arc(tp[0], tp[1], 16, 0, TAU); c.fill();
  const s = (A.birim === '%' ? '%' : '') + Math.round(v).toLocaleString('tr-TR') + (A.birim && A.birim !== '%' ? ' ' + A.birim : ''); c.font = '64px Kalin'; const g = c.measureText(s).width + 60; c.fillRect(tp[0] - g / 2, tp[1] - 150, g, 100); yaz(s, tp[0], tp[1] - 98, 64, 'Kalin', '#fff');
};

// --- neon: gece odası, pencerede şehir, masada gölge, geri sayım
STIL.neon = (t) => {
  zemin('#120a24', '#1A1030', '#0a0616'); const son = A.basla || 5, kal = Math.max(0, son - t * son / (S * .8)), pat = kal <= 0 ? Math.exp(-3 * (t - S * .8)) : 0;
  c.save(); c.beginPath(); c.rect(90, 330, 900, 720); c.clip(); const g = c.createLinearGradient(0, 330, 0, 1050); g.addColorStop(0, '#2a1560'); g.addColorStop(.6, '#8a2f9c'); g.addColorStop(1, '#ff5fa8'); c.fillStyle = g; c.fillRect(90, 330, 900, 720);
  for (let k = 0; k < 3; k++) for (let i = 0; i < 12; i++) { const w = 70 + rnd(i + k * 40) * 70, x = 60 + i * 84 + k * 22, h = 160 + rnd(i * 3 + k * 9) * (420 - k * 90); c.fillStyle = ['#4a2580', '#2c1658', '#170b34'][k]; c.fillRect(x, 1050 - h, w, h); for (let a = 0; a < 5; a++) for (let b = 0; b < h / 36; b++) if (rnd(i * 97 + a * 13 + b * 7 + k) > .62) { c.fillStyle = rnd(a + b * 3 + i) > .5 ? 'rgba(255,214,140,.85)' : 'rgba(255,120,200,.75)'; c.fillRect(x + 10 + a * (w - 20) / 5, 1064 - h + b * 36, 8, 14); } }
  for (let i = 0; i < 90; i++) { const y = (rnd(i) * 900 + t * (500 + rnd(i + 5) * 500)) % 900 + 250; c.strokeStyle = 'rgba(210,190,255,.28)'; c.lineWidth = 2; c.beginPath(); c.moveTo(rnd(i + 50) * W, y); c.lineTo(rnd(i + 50) * W - 6, y + 46); c.stroke(); } c.restore();
  c.strokeStyle = '#0b0618'; c.lineWidth = 26; c.strokeRect(90, 330, 900, 720); c.lineWidth = 14; c.beginPath(); c.moveTo(540, 330); c.lineTo(540, 1050); c.stroke();
  const tit = .8 + .2 * Math.sin(t * 40) * (rnd(Math.floor(t * 12)) > .85); isik(540, 1000, 900, '#FF4FA3', .22 * tit + .5 * pat); isik(160, 700, 600, '#7B4DFF', .3 * tit);
  c.fillStyle = '#080412'; c.fillRect(0, 1500, W, 420); c.fillRect(150, 1460, 780, 44); const n = Math.sin(t * 2) * 4; c.beginPath(); c.arc(540, 1165 + n, 86, 0, TAU); c.fill(); c.beginPath(); c.moveTo(360, 1465); c.quadraticCurveTo(370, 1265 + n, 540, 1260 + n); c.quadraticCurveTo(710, 1265 + n, 720, 1465); c.fill(); c.strokeStyle = `rgba(255,110,190,${.75 * tit})`; c.lineWidth = 5; c.beginPath(); c.arc(540, 1165 + n, 86, -2.6, -.5); c.stroke();
  const m = Math.floor(Math.ceil(kal) / 60), sn = Math.ceil(kal) % 60, s = `${String(m).padStart(2, '0')}:${String(sn).padStart(2, '0')}`; c.save(); c.shadowColor = '#ffb070'; c.shadowBlur = 40 + 60 * pat; yaz(s, 540, 1640, 150, 'Mono', '#ffe9c8'); c.restore();
};

// --- parcacik: yazı binlerce noktadan toplanır
let hedef; STIL.parcacik = (t) => {
  const R = A.renk || '#3DFF8A'; if (!hedef) { const o = new OffscreenCanvas(W, 700), g = o.getContext('2d'), s = A.yazi; let b = 330; g.font = `${b}px Kalin`; b = Math.min(330, b * 900 / g.measureText(s).width); g.font = `${b}px Kalin`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(s, 540, 350); const d = g.getImageData(0, 0, W, 700).data, n = []; for (let y = 0; y < 700; y += 4) for (let x = 0; x < W; x += 4) if (d[(y * W + x) * 4 + 3] > 128) n.push([x, y + 510]); hedef = n.map((p, i) => [rnd(i), p]).sort((a, b) => a[0] - b[0]).map((p) => p[1]).slice(0, 10000); }
  zemin('#04070a', '#07110d', '#030506'); isik(540, 860, 800, R, .16 * sm(.8, 1.8, t)); c.save(); c.globalCompositeOperation = 'lighter'; const N = hedef.length;
  for (let i = 0; i < N; i++) { const a0 = rnd(i + 7) * TAU, r0 = 300 + rnd(i + 3) * 800, d = rnd(i + 11) * .7, g = cl((t - d) / 1.2), k = g >= 1 ? 1 : 1 + 2.2 * Math.pow(g - 1, 3) + 1.2 * Math.pow(g - 1, 2), p = sm(S - .9, S, t), a = a0 + (1 - k) * 2.4, dx = 540 + r0 * Math.cos(a), dy = 860 + r0 * Math.sin(a) * 1.3, [hx, hy] = hedef[i], x = ka(ka(dx, hx, k), dx, p) + Math.sin(t * 6 + i) * 1.3, y = ka(ka(dy, hy, k), dy, p) + Math.cos(t * 5 + i * 2) * 1.3, b = 2.4 + rnd(i + 31) * 3.2; c.fillStyle = rgba(rnd(i + 90) > .9 ? '#ffffff' : R, .45 + .5 * rnd(i + 17)); c.fillRect(x - b / 2, y - b / 2, b, b); } c.restore();
};
window.ready = Promise.all(['Kalin', 'Ince', 'Mono'].map((f) => document.fonts.load(`40px ${f}`, 'aşğıİŞ0')));
window.render = (t) => { c.setTransform(1, 0, 0, 1, 0, 0); c.globalAlpha = 1; c.filter = 'none'; c.setLineDash([]); (STIL[A.stil] || (() => { throw new Error('böyle stil yok: ' + A.stil); }))(t); };
window.STIL = STIL;
