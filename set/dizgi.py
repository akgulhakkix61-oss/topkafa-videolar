# SEN TARZI seslendirme dizgisi (SEN.md). Konuşmayı satırlara böler, araya nefes koyar, kelime saniyelerini filme verir.
# satir.json: [{"isaret":"low, hushed","soz":"Gece yarısı. Bankta bir telefon çalıyor.","bos":0.45,"ses":"telefon"}]
#   bos: satırdan sonraki sessizlik (sn). ses (isteğe bağlı): "telefon" ya da "telsiz" ise o satır dar banttan gelir.
#   "bol": false verilirse satırın cümleleri tek altyazıda kalır; yoksa her cümle ayrı altyazıdır.
# python3 dizgi.py metin          -> ses.txt (creative_generate_speech metni) ve harf sayısı
# python3 dizgi.py                -> ses.mp3 + words.json okur; zaman.h, yazi.json, konusma_ham.wav yazar, süreyi söyler
import json,subprocess,sys,re,numpy as np
S=json.load(open('satir.json'))
if sys.argv[1:]==['metin']:
    m='\n'.join(f"[{s['isaret']}] {s['soz']}" for s in S);open('ses.txt','w').write(m);print(m);print(len(m),'harf');sys.exit()
import scipy.io.wavfile as w
from scipy.signal import butter,sosfilt
SR=48000;W=json.load(open('words.json'));W=W if isinstance(W,list) else W['words']
L=[];tag=False
for x in W:
    s=x['text'].strip()
    if not s:continue
    if s.startswith('['):
        if not tag:L.append([])
        tag=True
    if not tag:
        if not L:L.append([])
        L[-1].append([s,x['start'],x['end']])
    if s.endswith(']'):tag=False
L=[l for l in L if l];sade=lambda q:re.sub(r'[^\wçğıöşüÇĞİÖŞÜ]','',q).lower()
if [sade(''.join(x[0] for x in l)) for l in L]!=[sade(s['soz']) for s in S]:
    # etiketler dökümde yoksa ya da kaymışsa: kelimeler satırlara sayıyla dağıtılır
    K=[x for l in L for x in l];n=[len(s['soz'].split()) for s in S]
    if len(K)!=sum(n):sys.exit(f'HATA: metinde {sum(n)}, dökümde {len(K)} kelime var. Eski yol: YAPIM.md Otomatik seslendirme.')
    L=[];i=0
    for q in n:L.append(K[i:i+q]);i+=q
for l,s in zip(L,S):
    for x,y in zip(l,s['soz'].split()):x[0]=y
v=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i','ses.mp3','-f','f32le','-ac','1','-ar',str(SR),'-'],capture_output=True,check=True).stdout,np.float32).astype(float)
h=SR//200;e=np.sqrt(np.convolve(v**2,np.ones(h*3)/(h*3),'same'));cut=[0]
for a,b in zip(L,L[1:]):
    i=int((a[-1][2]-.30)*SR);j=int((b[0][1]+.10)*SR);cut.append(i+int(np.argmin(e[i:j])));d=20*np.log10(e[cut[-1]]+1e-6)
    if d>-48:print(f'UYARI: "{a[-1][0]} | {b[0][0]}" arası tam sessiz değil ({d:.0f} dB)')
cut.append(len(v));t=.12;LS=[];LE=[];WW=[];seg=[]
for k,l in enumerate(L):
    p=v[cut[k]:cut[k+1]].copy();ee=np.flatnonzero(e[cut[k]:cut[k+1]]>10**(-46/20));a0=max(0,ee[0]-int(.03*SR));a1=min(len(p),ee[-1]+int(.08*SR));p=p[a0:a1]
    f=int(.01*SR);p[:f]*=np.linspace(0,1,f);p[-3*f:]*=np.linspace(1,0,3*f);r=20*np.log10(np.sqrt(np.mean(p**2))+1e-9)
    if S[k].get('ses') in('telefon','telsiz'):
        q=sosfilt(butter(3,[330,3300] if S[k]['ses']=='telefon' else [450,2700],'band',fs=SR,output='sos'),p);q=np.tanh(q*(5 if S[k]['ses']=='telefon' else 9))/3;p=q*10**((r+1-20*np.log10(np.sqrt(np.mean(q**2))+1e-9))/20)
    p*=10**((-20-r)*.65/20);off=t-(cut[k]+a0)/SR;LS.append(t);LE.append(t+len(p)/SR);seg.append((t,p));WW.append([[s,x+off,y+off] for s,x,y in l]);t=LE[-1]+S[k].get('bos',.45)
SN=np.ceil(t*30)/30;O=np.zeros(int((SN+.01)*SR))
for t0,p in seg:i=int(t0*SR);O[i:i+len(p)]+=p[:len(O)-i]
w.write('konusma_ham.wav',SR,O.astype(np.float32));P=[]
for k,l in enumerate(WW):
    c=[]
    for x in l:
        c.append(x)
        if x is l[-1] or (S[k].get('bol',True) and x[0].rstrip('”').endswith(('.','!','?'))):P.append(c);c=[]
B=[[c[0][1]-.05,min(c[-1][2]+.45,P[i+1][0][1]-.06 if i+1<len(P) else SN)] for i,c in enumerate(P)]
with open('zaman.h','w') as f:
    f.write(f'#define SURE {SN:.3f}\n#define NL {len(L)}\nstatic const double LS[]={{{",".join(f"{x:.3f}" for x in LS)}}};\nstatic const double LE[]={{{",".join(f"{x:.3f}" for x in LE)}}};\ntypedef struct{{const char*m;double a;}}Kel;typedef struct{{double a,b;int n;Kel w[14];}}Par;\nstatic const Par PAR[]={{\n')
    for (a,b),c in zip(B,P):f.write(f'{{{a:.3f},{b:.3f},{len(c)},{{{",".join("{%s,%.3f}"%(json.dumps(x[0],ensure_ascii=False),x[1]) for x in c)}}}}},\n')
    f.write('};\n')
json.dump([[round(a,3),round(b,3),' '.join(x[0] for x in c)] for (a,b),c in zip(B,P)],open('yazi.json','w'),ensure_ascii=False)
print('SURE',SN,'satır',len(L),'altyazı',len(P));print(' '.join(f'{k}:{a:.2f}' for k,a in enumerate(LS)))
