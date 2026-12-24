# HIZLI MERAK dizgisi: konuşmadaki bütün boşlukları kısaltır, hızı artırır, kelime saniyelerini filme verir.
# satir.json + ses.mp3 + words.json -> konusma_ham.wav, zaman.h, yazi.json     python3 hizli.py [hız=1.12]
import json,subprocess,sys,re,numpy as np,scipy.io.wavfile as w
HIZ=float(sys.argv[1]) if len(sys.argv)>1 else 1.12;SR=48000;ARA=.09
S=json.load(open('satir.json'));W=json.load(open('words.json'));W=W if isinstance(W,list) else W['words']
K=[];tag=False
for x in W:
    s=x['text'].strip()
    if not s:continue
    if s[0] in '[(':tag=True
    if not tag:K.append([x['start'],x['end'],s])
    if s[-1] in '])':tag=False
D=[(i,q) for i,s in enumerate(S) for q in s['soz'].split()]
if len(K)!=len(D):
    print('metin',len(D),'döküm',len(K));print([d[1] for d in D]);print([k[2] for k in K]);sys.exit('HATA: kelime sayısı farklı')
v=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i','ses.mp3','-f','f32le','-ac','1','-ar',str(SR),'-'],capture_output=True,check=True).stdout,np.float32).astype(float)
h=SR//200;e=np.sqrt(np.convolve(v**2,np.ones(h*3)/(h*3),'same'))
sus=e<10**(-42/20)                                  # sessiz örnekler
bol=[];i=0;n=len(v);par=[]                          # konuşulan parçalar
d=np.diff(np.r_[0,(~sus).astype(int),0]);A=np.flatnonzero(d==1);B=np.flatnonzero(d==-1)
for a,b in zip(A,B):
    a=max(0,a-int(.02*SR));b=min(n,b+int(.05*SR))
    if par and a-par[-1][1]<int(.10*SR):par[-1][1]=b
    elif b-a>int(.09*SR):par.append([a,b])
out=[];har=[];t=0                                   # har: (eski baş, eski son, yeni baş)
def sat(x):                                         # x anından önce biten son kelimenin satırı
    j=max([k for k in range(len(K)) if K[k][0]<x] or [0]);return j
out.append(np.zeros(int(.06*SR)));t=len(out[0])
for q,(a,b) in enumerate(par):
    p=v[a:b].copy();f=int(.008*SR);p[:f]*=np.linspace(0,1,f);p[-f:]*=np.linspace(1,0,f);har.append((a,b,t));out.append(p);t+=len(p)
    if q+1<len(par):
        j=sat(b/SR);son=j+1<len(D) and D[j+1][0]!=D[j][0] and K[j+1][0]*SR>b-int(.12*SR)
        g=int((S[D[j][0]].get('bos',ARA) if son else ARA)*HIZ*SR);out.append(np.zeros(g));t+=g
def yeni(x):
    x*=SR
    for a,b,c in har:
        if x<=b:return (c+max(0,x-a))/SR/HIZ
    a,b,c=har[-1];return (c+b-a)/SR/HIZ
o=np.concatenate(out+[np.zeros(int(.45*SR))]);w.write('t.wav',SR,o.astype(np.float32))
subprocess.run(['ffmpeg','-v','error','-y','-i','t.wav','-af',f'atempo={HIZ}','-ar',str(SR),'-c:a','pcm_f32le','konusma_ham.wav'],check=True)
r,o=w.read('konusma_ham.wav');SN=np.ceil(len(o)/SR*30)/30;o=np.r_[o,np.zeros(int(SN*SR)+400-len(o))];w.write('konusma_ham.wav',SR,o.astype(np.float32))
T=[(yeni(k[0]),yeni(k[1])) for k in K];P=[];c=[]
for i,(s,q) in enumerate(D):
    c.append(i);z=q[-1] in '.!?,:' ;
    if z or len(c)==3 or i+1==len(D) or D[i+1][0]!=s:P.append(c);c=[]
i=0
while i<len(P)-1:                                   # tek kısa kelimeyi komşusuna kat
    a,b=P[i],P[i+1]
    if len(a)==1 and D[a[0]][1][-1] not in '.!?' and len(b)<=2 and D[a[0]][0]==D[b[0]][0]:P[i:i+2]=[a+b]
    else:i+=1
for i in range(len(P)-1,0,-1):                      # cümle sonunda tek kalan kelimeyi öncekine kat
    a,b=P[i-1],P[i]
    if len(b)==1 and D[a[0]][0]==D[b[0]][0] and D[a[-1]][1][-1] not in '.!?:' and len(a)<=3:P[i-1:i+1]=[a+b]
with open('zaman.h','w') as f:
    f.write(f'#define SURE {SN:.3f}\n#define NK {len(D)}\nstatic const double KT[]={{{",".join(f"{a:.3f}" for a,b in T)},{SN:.3f}}};\n')
    f.write('typedef struct{const char*m;double a;}Kel;typedef struct{double a,b;int n;Kel w[14];}Par;\nstatic const Par PAR[]={\n');Y=[]
    for j,c in enumerate(P):
        a=T[c[0]][0]-.03;b=min(T[c[-1]][1]+.3,T[P[j+1][0]][0]-.03 if j+1<len(P) else SN);Y.append([round(a,3),round(b,3),' '.join(D[i][1] for i in c)])
        f.write(f'{{{a:.3f},{b:.3f},{len(c)},{{{",".join("{%s,%.3f}"%(json.dumps(D[i][1],ensure_ascii=False),T[i][0]) for i in c)}}}}},\n')
    f.write('};\n')
json.dump(Y,open('yazi.json','w'),ensure_ascii=False)
print('SURE %.2f, %d kelime, %.2f kelime/sn, %.1f harf/sn'%(SN,len(D),len(D)/SN,sum(len(s['soz'])+1 for s in S)/SN))
print(' '.join(f'{i}:{D[i][1]}@{T[i][0]:.2f}' for i in range(len(D)) if i==0 or D[i][0]!=D[i-1][0]))
