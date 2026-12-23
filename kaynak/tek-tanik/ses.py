# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(0.1, 'cam', 1.2, -0.2), (0.25, 's_oo', 1, 0), (1.15, 'patlama', 0.6, -0.2), (1.3, 'hizli', 0.8, 0.4), (2.75, 'sonme', 0.6, 0), (3.2, 's_eyvah', 0.9, 0), (5.2, 'hizli_uzun', 0.7, 0.2), (8.1, 'tak', 0.7, -0.2), (8.5, 'tak', 0.7, 0.2), (8.95, 'tak', 0.7, -0.2), (9.4, 'tak', 0.7, 0.2), (10.3, 'bulus', 0.8, -0.1), (11.6, 'parilti', 0.8, 0.1), (13.6, 's_aa', 1, 0), (14.5, 'vurus', 0.7, 0), (16.25, 'vurus', 1, 0.3), (16.53, 'vurus', 1, 0.3), (16.81, 'vurus', 1.1, 0.3), (17.3, 'metal', 0.4, 0.3), (18.7, 's_hmm', 0.8, 0.2), (21.1, 's_uf', 0.9, 0), (22.1, 'dusme', 0.5, 0), (23.75, 'sonme', 0.8, 0), (25.6, 'esinti', 0.5, 0), (26.4, 'tik', 0.6, 0.3), (27.4, 'tik', 0.6, 0.3), (29.5, 'para', 0.6, 0.3), (30.6, 'para', 0.6, 0.3), (31.9, 'iyi', 0.8, 0), (32.2, 's_hihi', 0.8, 0), (34.2, 'buyu', 0.4, 0), (37.2, 'bip', 0.8, -0.4), (37.3, 's_aa', 1, 0), (38.2, 'bip', 0.7, -0.4), (40.15, 'kotu', 0.9, 0), (42.5, 'ruzgar', 0.5, 0), (45.5, 'dolum', 0.4, 0), (48.15, 'vurus', 0.8, 0), (50.5, 'esinti', 0.5, 0), (52.8, 'dolum_uzun', 0.4, 0), (55.8, 'bulus', 0.8, 0), (57.4, 'bip', 0.5, 0), (60.3, 'sonme', 0.5, 0), (63.2, 'metal', 0.6, -0.3), (64.0, 's_hmm', 0.8, 0)]
MUZIK='gizemli'
MGUC=.12
CIK='mix.wav'
import os,json
if os.path.exists('olay.json'):_o=json.load(open('olay.json'));OLAY=[tuple(x) for x in _o['olay']];MUZIK=_o['muzik']   # hikâye modu olayları kur.py'den alır
if len(sys.argv)>2:   # "sesli": konuşmalı sürüm. Karakter sesleri (s_...) ve müzik çıkar, efektler seyrekleşir
    MUZIK='yok';CIK='mix-sesli.wav';sec=[]
    for o in sorted((o for o in OLAY if not o[1].startswith('s_')),key=lambda o:-o[2]):
        if all(abs(o[0]-q[0])>=1.5 for q in sec):sec.append(o)
    OLAY=sorted(sec)
SN=float(sys.argv[1]);SR=48000;N=int(SR*SN);out=np.zeros((N+SR*7,2));C={}
def rd(n):
    b=subprocess.run(['ffmpeg','-loglevel','error','-i',f'banka/{n}.mp3','-f','f32le','-ac','2','-ar','48000','-'],capture_output=True,check=True).stdout
    x=np.frombuffer(b,np.float32).reshape(-1,2).astype(float);return x*.5/max(1e-6,np.abs(x).max())
for t,n,g,p in OLAY:
    x=C.setdefault(n,rd(n));i=int(t*SR);x=x[:len(out)-i];out[i:i+len(x)]+=x*g*np.array([min(1,1-p),min(1,1+p)])
def nota(t,m,g,d,tel=8,pan=0):
    f=440*2**((m-69)/12);n=int(SR*d*2.2);u=np.arange(n)/SR
    x=sum(np.sin(2*np.pi*f*h*u)*np.exp(-u*(1+.9*h)/d*2.2)/h**1.25 for h in range(1,tel) if f*h<9000)
    x*=np.minimum(1,u/.004)*np.minimum(1,(n-np.arange(n))/400);i=int(t*SR);x=x[:len(out)-i];out[i:i+len(x),0]+=x*g*min(1,1-pan);out[i:i+len(x),1]+=x*g*min(1,1+pan)
KAL={'neseli':(.25,[48,None,55,None,52,55,None,60, 45,None,52,None,48,52,None,57, 41,None,48,None,45,48,None,53, 43,None,50,None,47,50,55,None],.32,8),
 'gizemli':(.3,[45,None,None,52,None,51,None,None, 44,None,None,51,None,50,None,None],.6,5),
 'gergin':(.2,[40,40,None,40,41,None,40,None, 40,40,None,43,41,None,40,None],.2,10),
 'epik':(.25,[38,None,45,50,None,45,50,53, 34,None,41,46,None,41,46,50, 36,None,43,48,None,43,48,52, 33,None,40,45,None,49,52,57],.5,9),
 'sakin':(.4,[48,55,60,64,None,60,55,None, 45,52,57,60,None,57,52,None],.8,4)}
if MUZIK in KAL:
    ad,D,uz,tel=KAL[MUZIK]
    for k in range(int(SN/ad)):
        if D[k%len(D)]:nota(k*ad,D[k%len(D)],MGUC*(1.15 if k%8==0 else 1),uz,tel,-.15 if k%2 else .15)
        if D[k%len(D)] and k%8==4:nota(k*ad,D[k%len(D)]+24,MGUC*.4,uz,4,.3)
y=out[:N].copy();y*=.89/max(1e-9,np.abs(y).max());f=int(.12*SR);y[-f:]*=np.linspace(1,0,f)[:,None];w.write(CIK,SR,(y*32767).astype(np.int16));print(CIK,SN,'sn')
