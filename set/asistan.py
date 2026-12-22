# Panel asistanı: Metricool cevaplarından panel kayıtlarını hesaplar. Sayıları bu betik üretir, elle yazılmaz.
# kullanım: python3 asistan.py  (çalışma klasöründe ham/ ve eski/ bulunur, sonuç cikti/ içine yazılır)
#   ham/olcum.json : getAnalyticsDataByMetrics cevabı, bütün ölçüler tek çağrıda (liste: --olculer) | ham/<p>-saat.json : getBestTimeToPostByNetwork cevabı
#   eski/hesap-<p>.json, eski/yayin-<p>.json : panelde duran kayıt (yoksa dosya olmaz)
# Eksik ya da bozuk ham dosya eski değeri silmez. Boş gelen sayı null kalır, sıfır sayılmaz.
import json,os,sys,time,math
from datetime import datetime,timedelta,timezone
TR=timezone(timedelta(hours=3));now=datetime.fromtimestamp(float(os.environ.get('SIMDI',time.time())),TR);ms=int(now.timestamp()*1000);bugun=now.strftime('%Y%m%d')
GUN={'instagram':dict(f='IGEV01',v='IGEV05',r='IGEV06',e='IGEV38',s='IGEV29',c='IGEV37'),'tiktok':dict(f='TKEV07',v='TKEV12',e='TKEV06',c='TKEV01'),'youtube':dict(f='YTEV01',v='YTEV02',l='YTEV14',m='YTEV16',h='YTEV18',c='YTEV04')}
VID={'instagram':dict(on='IGRE02',t='IGRE03',u='IGRE06',v='IGRE23',l='IGRE10',m='IGRE07',h='IGRE21',s='IGRE12',w='IGRE24',k='IGRE28'),'tiktok':dict(on='TKPO02',t='TKPO05',u='TKPO03',v='TKPO07',l='TKPO08',m='TKPO09',w='TKPO15',k0='TKPO13'),'youtube':dict(on='YTVP02',t='YTVP17',u='YTVP05',v='YTVP06',l='YTVP09',m='YTVP11',h='YTVP12',w='YTVP08')}
if '--olculer' in sys.argv:
    print(json.dumps([m for p in GUN for g in(GUN,VID) for m in g[p].values()]))
    sys.exit()
def oku(f):
    try:d=json.load(open(f,encoding='utf-8'))
    except Exception:return None
    for _ in range(4):
        if isinstance(d,list) and d and isinstance(d[0],dict) and 'text' in d[0]:d=d[0]['text']
        elif isinstance(d,dict) and isinstance(d.get('content'),list):d=d['content']
        elif isinstance(d,str):
            try:d=json.loads(d)
            except Exception:return None
        else:break
    return d
def say(x):
    try:y=float(x)
    except (TypeError,ValueError):return None
    if not math.isfinite(y) or y<0:return None
    return int(y) if y==int(y) else round(y,3)
def satir(d,ad):
    # ad ölçüsünü taşıyan bölümün satırları; bölüm hiç yoksa None (veri alınamadı)
    if not isinstance(d,dict) or 'headers' not in d or 'rows' not in d:return None
    o=None;i=0
    for h in d['headers']:
        R=d['rows'][i:i+h['rowCount']];i+=h['rowCount']
        if ad in h['columns']:o=(o or [])+[r if isinstance(r,dict) else dict(zip(h['columns'],r)) for r in R]
    return o
def tr(x):
    x=str(x or '')
    if len(x)==14 and x.isdigit():return (datetime.strptime(x,'%Y%m%d%H%M%S')+timedelta(hours=3)).strftime('%Y%m%d%H%M%S')
    return x
os.makedirs('cikti',exist_ok=True);OLCUM=oku('ham/olcum.json');OZET={'simdi':now.strftime('%Y-%m-%d %H:%M'),'hesaplar':{}};uyari=[]
for p in GUN:
    E=oku(f'eski/hesap-{p}.json') or {};gunler=dict(E.get('days') or {});vids={v['u']:v for v in E.get('vids') or [] if v.get('u')};tamam={}
    G=satir(OLCUM,GUN[p]['c']);tamam['gun']=G is not None
    for w in G or []:
        d=str(w.get('evdate',''))
        if len(d)!=8 or not d.isdigit() or d>bugun:continue
        y=dict(gunler.get(d) or {})
        for k,m in GUN[p].items():
            z=say(w.get(m))
            if z is not None:y[k]=z
        gunler[d]=y
    V=satir(OLCUM,VID[p]['u']);tamam['video']=V is not None
    for w in V or []:
        u=w.get(VID[p]['u'])
        if not u:continue
        # tiktok linkindeki kaynak eki değişebilir: aynı video iki kez yazılmasın
        kok=str(u).split('?utm_')[0];ayni=next((a for a in vids if a.split('?utm_')[0]==kok),None);e=vids.pop(ayni,{}) if ayni else {};n={'u':u,'t':str(w.get(VID[p]['t']) or '').split('\n')[0][:140],'on':tr(w.get(VID[p]['on']))}
        for k,m in VID[p].items():
            if k in('u','t','on'):continue
            z=say(w.get(m));n[k]=z if z is not None else e.get(k)
        if e.get('v') is not None and n.get('v') is not None:n['v']=max(n['v'],e['v'])  # izlenme geri gitmez, eksik cevap eskisini silmez
        vids[u]=n
    L=sorted(vids.values(),key=lambda v:v.get('on',''),reverse=True)[:150]
    json.dump({'at':ms,'days':dict(sorted(gunler.items())[-400:]),'vids':L,'aud':E.get('aud') or {}},open(f'cikti/hesap-{p}.json','w'),ensure_ascii=False)
    # ortalamalar: son 30 günde çıkan videolar
    A=[]
    for v in L:
        try:t=datetime.strptime(v['on'][:8],'%Y%m%d').replace(tzinfo=TR)
        except ValueError:continue
        if (now-t).days<30:A.append((v,t))
    iz=[v['v'] for v,_ in A if v.get('v')];ort=None
    if iz:ort={'gun':round(sum(iz)/max(1,(now.date()-min(t for _,t in A).date()).days+1)),'video':round(sum(iz)/len(iz)),'adet':len(A)}
    # saatler: Metricool tahmini, aynı dilimde en az 3 videosu olan hesapta kendi sonucu da eklenir
    Y=oku(f'eski/yayin-{p}.json') or {};S=oku(f'ham/{p}-saat.json');saat={}
    if isinstance(S,dict) and isinstance(S.get('data'),list):
        for d in S['data']:
            h=[0]*24
            for x in d.get('bestTimesByHour') or []:h[int(x['hourOfDay'])]=say(x.get('value')) or 0
            if any(h):saat[str(d['dayOfWeek'])]=h
    tamam['saat']=len(saat)==7
    if not tamam['saat']:saat=Y.get('saat') or saat
    dil=lambda h:0 if h<12 else 1 if h<17 else 2;ortv=sum(iz)/len(iz) if iz else 0;kat=[1,1,1]
    for i in range(3):
        q=[min(3,v['v']/ortv) for v,_ in A if v.get('v') and len(v['on'])>=10 and dil(int(v['on'][8:10]))==i]
        if len(q)>=3:kat[i]=1+(sum(q)/len(q)-1)*len(q)/(len(q)+6)
    oner={g:max(range(8,23),key=lambda h:s[h]*kat[dil(h)]) for g,s in saat.items()}
    json.dump({'at':ms,'gun':bugun,'ort':ort or Y.get('ort'),'saat':saat,'oner':oner,'not':''},open(f'cikti/yayin-{p}.json','w'),ensure_ascii=False)
    for k,ok in tamam.items():
        if not ok:uyari.append(f'{p} {k} alınamadı, eski veri korundu')
    AD=['','Pazartesi','Salı','Çarşamba','Perşembe','Cuma','Cumartesi','Pazar']
    OZET['hesaplar'][p]={'ortalama':ort,'onerilen_saatler':{AD[int(g)]:f'{h}:00' for g,h in sorted(oner.items())},'son_gunler':{d:x for d,x in sorted(gunler.items())[-7:] if any(x.values())},'videolar':[{'baslik':v['t'][:70],'cikis':v['on'][:12],'izlenme':v.get('v'),'ortalama_saniye':v.get('w'),'ilk_3_saniyeyi_gecen_yuzde':v.get('k'),'begeni':v.get('l'),'yorum':v.get('m')} for v in L[:15]]}
    if V and all(say(w.get(VID[p]['v'])) is None for w in V):uyari.append(f'{p} izlenmeleri bu sefer boş geldi, son bilinen sayılar duruyor')
OZET['uyari']=uyari;json.dump(OZET,open('cikti/ozet.json','w'),ensure_ascii=False,indent=1);print(json.dumps(OZET,ensure_ascii=False,indent=1))
