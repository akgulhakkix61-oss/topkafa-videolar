# HİKÂYE MODU kurgusu. set/ kökünden çalışır: python3 hikaye/kur.py plan.json <ses.mp3 | yok> <sesli.mp4> <sessiz.mp4>
# plan.json: {"sure":20, "rozet":"2. BÖLÜM" ya da "", "muzik":"yok",
#  "sahneler":[{"klip":"kl/1.mp4" (uzun sahnede ["kl/4.mp4","kl/4b.mp4"]),"resim":"re/1.jpg","yazilar":["Gece üçte *telefon* çaldı."],"efekt":[["bip",0.1,0.6]]}],
#  "soru":{"ust":"SEN OLSAN","s1":"KALIR","s2":"MIYDIN?"} ya da null, "kapak":[{"sahne":1,"yazi":"..."},{"sahne":4,"yazi":"..."}]}
# efekt: [ses adı, sahne başından saniye, güç]. soru varsa son sahnenin üstünde, son 3 saniyede durur.
# Sahne süreleri SESTEN çıkar: her cümle bitmeden sahne değişmez. Görüntü 4 sn klipten uzarsa en çok 1.35 kat yavaşlar, kalanı son kare tutar.
import json,sys,subprocess as sp,os,shutil,re
P=json.load(open(sys.argv[1]));SES=sys.argv[2];O1,O2=sys.argv[3:5];SN=float(P['sure']);FPS=30;S=P['sahneler']
def ff(*a):sp.run(['ffmpeg','-v','error','-y',*map(str,a)],check=True)
def sure(f):return float(sp.run(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',f],capture_output=True,text=True,check=True).stdout)
os.makedirs('ara',exist_ok=True);cf=sp.run(['pkg-config','--cflags','--libs','cairo'],capture_output=True,text=True).stdout.split()
sp.run(['gcc','-O3','-ffast-math','hikaye/yaz.c','-o','yaz',*cf,'-lm'],check=True)
Y=[(i,y) for i,s in enumerate(S) for y in s['yazilar']];duz=[y.replace('*','') for _,y in Y]
if SES!='yok':
    json.dump([[0,1,y] for y in duz],open('ara/olc.json','w'),ensure_ascii=False);sp.run(['python3','seslendir.py',SES,'ara/olc.json','olc','ara/sur.json'],check=True);D=json.load(open('ara/sur.json'))
else:D=[max(1.3,sum(c.isalnum() for c in y)/13+.35) for y in duz]
son=3. if P.get('soru') else .6;bos=SN-son-.15-sum(D);n=len(Y)
if bos<n*.18:
    k=(SN-son-.15-n*.18)/sum(D)
    if k<.85:sys.exit(f'HATA: konuşma {sum(D):.1f} sn, {SN:.0f} saniyeye sığmıyor. Metin kısalmalı ya da süre uzamalı.')
    D=[d*k for d in D];bos=n*.18;print(f'uyarı: konuşma {1/k:.2f} kat hızlandı')
ara=min(.75,bos/n);art=bos-ara*n;t=.15;Z=[]
# artan zaman sahne sonlarına dağıtılır: görüntü nefes alır
for j,(i,_) in enumerate(Y):
    sonu=j==n-1 or Y[j+1][0]!=i;Z.append([round(t,3),round(t+D[j]+min(.35,ara*.8),3)]);t+=D[j]+ara+(art/len(S) if sonu else 0)
B=[0.]+[round(next(Z[j][0] for j in range(n) if Y[j][0]==i)-.12,3) for i in range(1,len(S))]+[SN];uz=[B[i+1]-B[i] for i in range(len(S))]
# SEN TARZI: words.json varsa söylenen kelime sesle birlikte sarı yanar. KW[j]=[(kelime, sahneye göre değil filme göre saniye)]
KW=None
if SES!='yok' and os.path.exists('words.json'):
    w=json.load(open('words.json'));w=w if isinstance(w,list) else w['words'];k=[];tag=False
    for x in w:
        q=x['text'].strip()
        if q.startswith('['):tag=True
        if q and not tag:k.append(x)
        if q.endswith(']'):tag=False
    if len(k)==sum(len(y.split()) for y in duz):
        KW=[];i=0
        for j,y in enumerate(duz):
            c=y.split();g=k[i:i+len(c)];i+=len(c);b,e=g[0]['start'],g[-1]['end'];KW.append([(u,Z[j][0]+.04+(x['start']-b)/max(.1,e-b)*D[j]) for u,x in zip(c,g)])
    else:print('uyarı: döküm kelimeleri metinle uyuşmadı, altyazı düz beyaz kalır')
print('sahne süreleri',[round(x,2) for x in uz]);[print('UYARI: sahne',i+1,f'{x:.1f} sn, tek klip için uzun; ikinci klip ya da daha çok sahne kullan') for i,x in enumerate(uz) if x>(5.6 if isinstance(S[i]['klip'],str) else 11)]
json.dump([[a,b,y] for (a,b),y in zip(Z,duz)],open('yazi.json','w'),ensure_ascii=False)
json.dump({'olay':[[round(B[i]+e[1],2),e[0],e[2],0] for i,s in enumerate(S) for e in s.get('efekt',[])],'muzik':P.get('muzik','yok')},open('olay.json','w'))
kare=[round(b*FPS) for b in B];L=[]
for i,s in enumerate(S):
    if isinstance(s['klip'],list):   # uzun sahnede iki klip arka arkaya
        ff(*[x for k in s['klip'] for x in('-i',k)],'-filter_complex',''.join(f'[{q}:v]scale=1080:1920:force_original_aspect_ratio=increase,crop=1080:1920,setsar=1,fps={FPS}[c{q}];' for q in range(len(s['klip'])))+''.join(f'[c{q}]' for q in range(len(s['klip'])))+f"concat=n={len(s['klip'])}[o]",'-map','[o]','-c:v','libx264','-crf','15','-preset','veryfast',f'ara/k{i}.mp4');s['klip']=f'ara/k{i}.mp4'
    N=kare[i+1]-kare[i];d=N/FPS;g=sure(s['klip']);h=min(1.35,max(1,(d+.05)/g));y=f'ara/s{i}.mp4';J=[j for j in range(n) if Y[j][0]==i];gir=[];f=f"[0:v]setpts={h:.4f}*PTS,fps={FPS},hqdn3d=1:1:3:3,scale=1080:1920:force_original_aspect_ratio=increase:flags=lanczos,crop=1080:1920,unsharp=7:7:0.9:5:5:0,tpad=stop_mode=clone:stop_duration=30[v0]";q='v0'
    for z,j in enumerate(J):
        sp.run(['./yaz','alt',f'ara/y{j}.png',Y[j][1]],check=True);a,b=Z[j][0]-kare[i]/FPS,min(Z[j][1]-kare[i]/FPS,d);gir+=['-loop','1','-framerate',FPS,'-t',d,'-i',f'ara/y{j}.png'];f+=f";[{z+1}:v]format=rgba,fade=in:st={max(0,a):.3f}:d=0.1:alpha=1,fade=out:st={b-.1:.3f}:d=0.1:alpha=1[a{z}];[{q}][a{z}]overlay=0:1190:enable='between(t,{a:.3f},{b:.3f})'[w{z}]";q=f'w{z}'
    k=len(J)+1
    if KW:   # her kelime için ayrı yanan altyazı
        gir=[];f=f.split(';')[0];q='v0';k=1
        for j in J:
            b=min(Z[j][1]-kare[i]/FPS,d)
            for z,(u,tw) in enumerate(KW[j]):
                c=[x for x,_ in KW[j]];c[z]='*'+c[z]+'*';png=f'ara/y{j}_{z}.png';sp.run(['./yaz','alt',png,' '.join(c)],check=True)
                a=max(0,(Z[j][0] if z==0 else tw)-kare[i]/FPS);son_=KW[j][z+1][1]-kare[i]/FPS if z+1<len(c) else b
                gir+=['-loop','1','-framerate',FPS,'-t',d,'-i',png];f+=f";[{q}][{k}:v]overlay=0:1190:enable='gte(t,{a:.3f})*lt(t,{min(son_,b):.3f})'[w{k}]";q=f'w{k}';k+=1
    if P.get('rozet'):
        if not i:sp.run(['./yaz','rozet','ara/rz.png',P['rozet']],check=True)
        gir+=['-loop','1','-framerate',FPS,'-t',d,'-i','ara/rz.png'];f+=f";[{q}][{k}:v]overlay=0:210[rz]";q='rz';k+=1
    if P.get('soru') and i==len(S)-1:
        shutil.rmtree('ara/soru',ignore_errors=True);os.makedirs('ara/soru');m=round(min(3,d)*FPS);r=P['soru'];sp.run(['./yaz','soru','ara/soru',str(m),r['ust'],r['s1'],r['s2']],check=True)
        gir+=['-framerate',FPS,'-i','ara/soru/%04d.png'];f+=f";[{k}:v]setpts=PTS+{d-m/FPS:.3f}/TB[sq];[{q}][sq]overlay=0:0:eof_action=pass[sr]";q='sr'
    ff('-i',s['klip'],*gir,'-filter_complex',f+f";[{q}]format=yuv420p[o]",'-map','[o]','-frames:v',N,'-r',FPS,'-c:v','libx264','-preset','veryfast','-crf','17','-maxrate',f'{max(2500,min(9000,int(27*8000/SN-200)))}k','-bufsize','9000k',y);L.append(f"file 's{i}.mp4'")
open('ara/l.txt','w').write('\n'.join(L));ff('-f','concat','-i','ara/l.txt','-c','copy','ara/v.mp4')
# sessiz sürüm: yalnız efektler
sp.run(['python3','ses.py',str(SN)],check=True);ff('-i','ara/v.mp4','-i','mix.wav','-map','0:v','-map','1:a','-c:v','copy','-af','volume=-9dB','-c:a','aac','-b:a','192k','-t',SN,'-movflags','+faststart',O2)
if SES!='yok':sp.run(['bash','sesli.sh',str(SN),O2,SES,'yazi.json',O1],check=True)
for i,k in enumerate(P['kapak']):
    r=S[k['sahne']-1]['resim'];ham=f'ara/k{i}.png';sp.run(['convert',r,'-filter','Lanczos','-resize','1080x1920^','-gravity','center','-extent','1080x1920','-unsharp','0x1','PNG32:'+ham],check=True);sp.run(['./yaz','kapak',f'kapak{i+1}.png',ham,k['yazi']]+([P['rozet']] if P.get('rozet') else []),check=True);sp.run(['convert',f'kapak{i+1}.png','-quality','90',f'kapak{i+1}.jpg'],check=True)
if os.path.exists('kapak.json'):sp.run(['python3','kapak.py'],check=True)
else:print('UYARI: yeni düzen kapak yok, kapak.json yazıp python3 kapak.py çalıştır')
an=[(B[i]+B[i+1])/2 for i in range(len(S))]
for i,a in enumerate(an):ff('-ss',f'{a:.2f}','-i',O2,'-frames:v',1,'-vf','scale=300:-1',f'ara/z{i:02d}.png')
ff('-ss',SN-.3,'-i',O2,'-frames:v',1,'-vf','scale=300:-1','ara/z98.png');z=sorted(f'ara/{x}' for x in os.listdir('ara') if re.match(r'z\d+\.png',x))
sp.run(['montage',*z,'kapak1.jpg','kapak2.jpg','-resize','300x','-tile','6x','-geometry','+6+6','-quality','86','son.jpg'],check=True);print('bitti:',O1 if SES!='yok' else '(ses yok)',O2,'son.jpg')
