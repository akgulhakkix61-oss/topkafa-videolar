# KAPAK: python3 kapak.py [kapak.json]  -> kapak1.jpg, kapak2.jpg (1080x1920) ve kapaklar.jpg (profildeki 3:4 kırpılmış hali, bakmak için)
# kapak.json:
# {"tur":"dizi" | "tek" | "meslek", "ad":"BİR SANDIK BİR ANAHTAR" (yalnız dizi), "bolum":2 (yalnız dizi), "final":false, "renk":"" , "koyu":"#1a0726",
#  "meslek":"LİMAN KILAVUZ KAPTANI" (yalnız meslek),
#  "kapak":[{"an":4.2 ya da "resim":"re/1.jpg", "y":120, "s1":"DÖRT KİŞİDEN", "s2":"BİRİ YALANCI"}, {...}]}
# an: film.c içindeki saniye, altyazısız temiz çizilir (klasik). resim: hazır resim (hikâye modu).
# y: resmi aşağı (artı) ya da yukarı (eksi) kaydırır; yüz, yazının altında ve rozetin solunda kalsın. koyu: sahnenin en koyu rengi.
# Meslekte s1 ve s2 yazılmaz: meslek adı ve "NE KADAR KAZANIYOR?" kendiliğinden gelir.
import json, os, re, subprocess as sp, sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont

W, H = 1080, 1920
SARI, MURE = '#ffd23f', '#0b0713'
YESIL = '#12a150'  # yalnız meslek
PALET = ['#ff4fa3', '#2f8cff', '#ff6b2c', '#8b5cf6', '#e5383b', '#00a3a3']
SABIT = {'BİR SANDIK BİR ANAHTAR': '#ff4fa3', 'HIRSIZ': '#2f8cff'}


def yazi_tipi(boy):
    f = yazi_tipi.yol
    if not f:
        f = sp.run(['fc-match', '-f', '%{family}|%{file}', 'Anton'], capture_output=True, text=True).stdout.split('|')
        if 'Anton' not in f[0]:
            sys.exit('HATA: Anton yazı tipi yok')
        f = yazi_tipi.yol = f[1]
    return ImageFont.truetype(f, boy)


yazi_tipi.yol = None


def hex3(h):
    return tuple(int(h[i:i + 2], 16) for i in (1, 3, 5))


def buyuk(s):
    return s.replace('i', 'İ').replace('ı', 'I').upper().strip()


def temiz(anlar):
    """film.c'yi değiştirmeden, sahneleri altyazısız çizer."""
    s = open('film.c').read()
    m = re.search(r'int main\(int (\w+),\s*char\s*\*\*\s*(\w+)\)', s)
    i = s.find('if(!strcmp(%s[1],"still"))' % m[2])
    if i < 0:
        i = s.rindex('if(!strcmp(%s[1],"cover"))' % m[2])
    ek = ('if(!strcmp(%s[1],"temiz")){for(int q_=2;q_<%s;q_++){char a_[80];sahne(c,atof(%s[q_]));'
          'sprintf(a_,"temiz%%d.png",q_-2);cairo_surface_write_to_png(s,a_);}return 0;}\n ') % (m[2], m[1], m[2])
    open('film-temiz.c', 'w').write(s[:i] + ek + s[i:])
    cf = sp.run(['pkg-config', '--cflags', '--libs', 'cairo'], capture_output=True, text=True).stdout.split()
    sp.run(['gcc', '-O3', '-march=native', '-ffast-math', '-w', 'film-temiz.c', '-o', 'film-temiz', *cf, '-lm'], check=True)
    sp.run(['./film-temiz', 'temiz', *map(str, anlar)], check=True)


def satir(d, metin, y, renk, en=950, boy=170):
    """harflerin tepesi y + pay çizgisine gelir (pay: İ, Ö noktaları). Taban çizgisini döndürür"""
    while boy > 40 and d.textlength(metin, font=yazi_tipi(boy)) > en:
        boy -= 2
    f = yazi_tipi(boy)
    taban = y + round(boy * .24) - d.textbbox((0, 0), 'H', font=f, anchor='ls')[1]
    d.text((W / 2, taban), metin, font=f, fill=renk, anchor='ms', stroke_width=11, stroke_fill=MURE)
    return taban


def etiket(im, metin, renk, tek):
    f = yazi_tipi(48 if tek else 62)
    b = f.getbbox(metin)
    w, h = b[2] - b[0] + 68, (90 if tek else 104)
    e = Image.new('RGBA', (w + 40, h + 40))
    d = ImageDraw.Draw(e)
    if not tek:
        d.rounded_rectangle((20, 28, 20 + w, 28 + h), 14, fill=(0, 0, 0, 130))
    d.rounded_rectangle((20, 20, 20 + w, 20 + h), 14, fill='#14101c' if tek else renk, outline=renk, width=5)
    d.text((20 + w / 2, 20 + h / 2), metin, font=f, fill=renk if tek else 'white', anchor='mm')
    e = e.rotate(2, Image.BICUBIC, expand=True)
    if e.width > 960:
        e = e.resize((960, round(e.height * 960 / e.width)), Image.LANCZOS)
    im.alpha_composite(e, ((W - e.width) // 2, 318 - e.height // 2))


def rozet(im, sayi, alt, renk):
    k = 3
    r = Image.new('RGBA', (330 * k, 360 * k))
    d = ImageDraw.Draw(r)
    d.ellipse((15 * k, 0, 315 * k, 300 * k), fill=MURE)
    d.ellipse((25 * k, 10 * k, 305 * k, 290 * k), fill=renk)
    d.ellipse((41 * k, 26 * k, 289 * k, 274 * k), fill='#fffdf4')
    d.text((165 * k, 126 * k), sayi, font=yazi_tipi((170 if len(sayi) < 3 else 120) * k), fill=MURE, anchor='mm')
    d.rounded_rectangle((20 * k, 232 * k, 310 * k, 348 * k), 18 * k, fill=MURE)
    d.rounded_rectangle((28 * k, 240 * k, 302 * k, 340 * k), 11 * k, fill=renk)
    d.text((165 * k, 290 * k), alt, font=yazi_tipi((72 if len(alt) < 6 else 66) * k), fill='white', anchor='mm')
    im.alpha_composite(r.resize((330, 360), Image.LANCZOS), (708, 1306))


def gecis(duraklar):
    """dikey saydamlık şeridi: [(y, 0-255), ...]"""
    m = Image.new('L', (1, H))
    for y in range(H):
        for (a, p), (b, q) in zip(duraklar, duraklar[1:]):
            if a <= y <= b:
                m.putpixel((0, y), round(p + (q - p) * (y - a) / max(1, b - a)))
                break
    return m.resize((W, H))


def ciz(P, k, resim):
    tur = P['tur']
    if tur not in ('dizi', 'tek', 'meslek'):
        sys.exit('HATA: tur dizi, tek ya da meslek olmalı')
    ad = buyuk(P.get('ad', ''))
    if tur == 'dizi' and (not ad or not P.get('bolum')):
        sys.exit('HATA: dizi kapağında ad ve bolum gerekir')
    renk = {'tek': SARI, 'meslek': YESIL}.get(tur) or P.get('renk') or SABIT.get(ad) or PALET[sum(map(ord, ad)) % len(PALET)]
    koyu = P.get('koyu') or '#14101c'
    y = int(k.get('y', 0))
    a = Image.open(resim).convert('RGB')
    z = max(W / a.width, H / a.height)
    a = a.resize((round(a.width * z), round(a.height * z)), Image.LANCZOS)
    x0, y0 = (a.width - W) // 2, (a.height - H) // 2
    a = a.crop((x0, y0, x0 + W, y0 + H))
    im = Image.new('RGB', (W, H), koyu)
    kat = Image.new('RGB', (W, H), koyu)
    kat.paste(a, (0, y))
    ust = max(0, y)
    im.paste(kat, (0, 0), gecis([(0, 0), (ust, 0), (ust + 300, 255), (H, 255)] if y >= 0 else [(0, 255), (H + y - 200, 255), (H + y, 0), (H, 0)]))
    im.paste(Image.new('RGB', (W, H), koyu), (0, 0), gecis([(0, 255), (440, 235), (640, 150), (860, 0), (1500, 0), (H, 190)]))
    im = im.convert('RGBA')
    etiket(im, {'tek': 'TEK BÖLÜMLÜK HİKÂYE', 'meslek': 'MESLEKLER'}.get(tur, ad), renk, tur == 'tek')
    s1, s2 = (P['meslek'], 'NE KADAR KAZANIYOR?') if tur == 'meslek' else (k['s1'], k['s2'])
    d = ImageDraw.Draw(im)
    alt = satir(d, buyuk(s1), 386, 'white')
    satir(d, buyuk(s2), alt + 12, SARI)
    if tur == 'dizi':
        rozet(im, str(P['bolum']), 'FİNAL' if P.get('final') else 'BÖLÜM', renk)
    elif tur == 'meslek':
        rozet(im, '?', 'KAZANÇ', renk)
    return im.convert('RGB')


def ana():
    P = json.load(open(sys.argv[1] if len(sys.argv) > 1 else 'kapak.json'))
    K = P['kapak'][:2]
    anlar = [k['an'] for k in K if 'an' in k]
    if anlar:
        temiz(anlar)
    n = 0
    onizleme = Image.new('RGB', (len(K) * 546 - 6, 720), '#0c0f14')
    for i, k in enumerate(K):
        if 'an' in k:
            r, n = f'temiz{n}.png', n + 1
        else:
            r = k['resim']
        im = ciz(P, k, r)
        im.save(f'kapak{i + 1}.jpg', quality=92)
        onizleme.paste(im.crop((0, 240, W, 1680)).resize((540, 720), Image.LANCZOS), (i * 546, 0))
    onizleme.save('kapaklar.jpg', quality=88)
    print('kapaklar hazır, kapaklar.jpg resmine bak')


ana()
