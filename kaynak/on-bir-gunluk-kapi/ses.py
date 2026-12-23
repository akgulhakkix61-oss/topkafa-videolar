# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(0, 'kotu', 0.7, 0), (0.75, 'vurus', 0.9, 0), (0.8, 's_oo', 0.9, 0), (2.6, 'metal', 0.7, 0), (3.3, 'metal', 0.5, 0), (3.6, 'vurus', 0.9, 0), (4.2, 's_uf', 0.8, 0), (5.5, 'ruzgar', 0.5, 0), (6.4, 'zap', 0.35, 0.2), (6.6, 'parilti', 0.4, 0.2), (8.8, 'tak', 0.4, -0.3), (9.6, 'tak', 0.4, -0.1), (10.4, 'tak', 0.4, 0.1), (11.2, 'metal', 0.4, 0.3), (12.4, 'hizli', 0.4, 0), (12.8, 'bulus', 0.5, 0), (14.85, 'patlama', 0.8, 0), (14.95, 'metal', 1, 0), (15.4, 'sonme', 0.6, 0), (17.0, 'buyu', 0.4, 0.2), (18.35, 'sonme', 0.6, 0.2), (18.7, 's_uf', 0.7, 0), (19.7, 'tik', 0.5, 0), (20.1, 'tik', 0.5, 0), (20.5, 'tik', 0.5, 0), (20.9, 'tik', 0.5, 0), (21.3, 'tik', 0.5, 0), (21.7, 'vurus', 0.7, 0), (22.7, 'esinti', 0.5, -0.3), (23.6, 'zipla', 0.6, 0), (24.0, 's_hihi', 1, 0), (26.2, 'metal', 0.5, 0.3), (26.85, 'iyi', 0.5, 0.2), (27.2, 's_vay', 0.7, -0.2), (28.9, 'dusme', 0.5, 0), (29.9, 'dolum_uzun', 0.35, 0), (32.0, 'sonme', 0.8, 0), (33.1, 'zap', 0.35, 0), (34.9, 'tak', 0.4, 0.2), (35.5, 'tak', 0.4, 0.2), (36.15, 'zap', 0.8, 0.3), (37.9, 'zap', 0.5, 0.3), (38.6, 'tik', 0.5, 0), (39.2, 'tik', 0.5, 0), (39.8, 'tik', 0.5, 0), (40.9, 'dolum', 0.5, 0), (43.7, 'sonme', 0.7, 0), (44.1, 'ruzgar', 0.6, 0), (44.6, 'cam', 0.4, 0), (46.75, 'bip', 0.7, 0.3), (47.2, 'bip', 0.7, 0.3), (48.2, 'davul', 0.5, 0), (50.1, 'guc', 0.6, 0), (50.4, 'hata', 0.5, 0), (53.4, 'tik', 0.4, 0), (53.8, 'tik', 0.4, 0), (54.2, 'tik', 0.4, 0), (54.6, 'tik', 0.4, 0), (54.95, 'iyi', 0.4, 0), (58.8, 'para', 0.5, 0.2), (61.3, 'bulus', 0.6, 0), (62.8, 'tak', 0.6, 0), (65.6, 'kotu', 0.45, 0), (67.9, 'metal', 0.4, 0), (69.2, 'bip', 0.4, 0.2)]
MUZIK='gizemli'
MGUC=.15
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
