"""Panel kayıtlarının özel yedeğini hazırlar. Panel verisi bu depoya KONMAZ, yalnız bu betik buradadır.
Kullanım: python3 yedek.py <çıktı klasörü> <varsa eski liste.json ya da -> koleksiyon=dosya koleksiyon=dosya ...
Dosyalar db_query as_file çıktısıdır (satır başına bir JSON kayıt). Boş koleksiyon: ad=-"""
import sys, json, os, time, html
from datetime import datetime, timezone, timedelta
cik, eski, *arg = sys.argv[1:]
TR = timezone(timedelta(hours=3)); s = datetime.now(TR); gun = s.strftime('%Y-%m-%d')
os.makedirs(cik + '/veri', exist_ok=True)
veri, say = {}, {}
for a in arg:
    ad, d = a.split('=', 1); veri[ad] = {}
    if d != '-':
        for l in open(d, encoding='utf-8'):
            l = l.strip()
            if not l.startswith('{'): continue
            o = json.loads(l)
            if 'id' not in o or 'data' not in o: continue
            if ad == 'settings' and o['id'] == 'lock': continue  # şifre özeti yedeğe girmez
            veri[ad][o['id']] = o['data']
    say[ad] = len(veri[ad])
top = sum(say.values())
liste = json.load(open(eski, encoding='utf-8')) if eski != '-' else []
onceki = next((x for x in sorted(liste, key=lambda x: x['gun'], reverse=True) if x['gun'] != gun), None)
if onceki and top < onceki['kayit'] * .6:
    print('DUR: kayıt sayısı', onceki['kayit'], 'iken', top, 'oldu; yedek yazılmadı'); sys.exit(3)
if not top or not say.get('videos') or not say.get('settings'):
    print('DUR: okuma eksik görünüyor'); sys.exit(3)
json.dump({'at': int(time.time() * 1000), 'kayit': top, 'sayilar': say, 'veri': veri}, open(f'{cik}/veri/{gun}.json', 'w', encoding='utf-8'), ensure_ascii=False)
liste = [x for x in liste if x['gun'] != gun] + [{'gun': gun, 'saat': s.strftime('%H:%M'), 'kayit': top}]
liste.sort(key=lambda x: x['gun'], reverse=True); sil = [x['gun'] for x in liste[14:]]; liste = liste[:14]
json.dump(liste, open(cik + '/liste.json', 'w', encoding='utf-8'), ensure_ascii=False)
AY = ' Ocak Şubat Mart Nisan Mayıs Haziran Temmuz Ağustos Eylül Ekim Kasım Aralık'.split(' ')
def t(g): y, a, d = g.split('-'); return f'{int(d)} {AY[int(a)]} {y}'
sat = ''.join(f'<li><b>{t(x["gun"])}</b><span>{html.escape(x["saat"])}, {x["kayit"]} kayıt</span></li>' for x in liste)
open(cik + '/index.html', 'w', encoding='utf-8').write(f'''<!DOCTYPE html><html lang="tr"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Video paneli yedeği</title><style>:root{{color-scheme:light dark;--z:light-dark(#fff,#15110d);--y:light-dark(#1c140d,#f6ede3);--c:light-dark(#e6dcd0,#352c24);--m:light-dark(#6d6054,#b3a595)}}body{{margin:0;background:var(--z);color:var(--y);font:17px/1.5 system-ui,sans-serif}}main{{max-width:560px;margin:auto;padding:28px 18px}}h1{{font-size:26px;margin:0 0 6px}}p{{color:var(--m);margin:0 0 20px}}ul{{list-style:none;margin:0;padding:0}}li{{display:flex;justify-content:space-between;gap:12px;flex-wrap:wrap;padding:14px 0;border-top:1px solid var(--c)}}span{{color:var(--m)}}</style></head><body><main><h1>Video paneli yedeği</h1><p>Panelin kayıtlarının kopyası burada durur. En yeni 14 yedek saklanır. Bu sayfayı kimseyle paylaşma ve silme.</p><ul>{sat}</ul></main></body></html>''')
print('TAMAM', gun, top, json.dumps(say, ensure_ascii=False)); print('SILINECEK', ' '.join(f'veri/{g}.json' for g in sil) or '-')
