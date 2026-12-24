# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(0.1,'esinti',.5,0),(0.4,'cirpir',.35,-.3),(0.6,'s_hmm',.8,0),(2.7,'patlama',.8,-.4),(3.0,'s_oo',1,0),(3.2,'hizli',.7,-.3),(5.4,'metal',.6,-.3),(5.6,'hizli_uzun',.6,0),(6.6,'s_eyvah',.9,0),(9.3,'s_aa',.7,0),(9.6,'hizli',.4,0),(10.4,'zap',.8,0),(10.7,'s_oo',1,0),(11.7,'isinlan',.8,0),(14.0,'parilti',.5,0),(15.8,'cam',.5,0),(17.6,'hizli',.6,0),(18.2,'tik',.6,-.2),(18.8,'tik',.6,.2),(19.3,'tik',.6,0),(20.3,'tak',.5,-.2),(20.7,'tak',.5,.2),(21.1,'tak',.5,-.2),(21.5,'tak',.5,.2),(22.0,'s_vay',.8,0),(23.4,'hizli_uzun',.7,0),(25.9,'s_aa',1,0),(25.95,'bulus',.6,0),(27.0,'kotu',.6,0),(29.4,'bip',.6,0),(29.7,'bip',.6,0),(30.0,'bip',.8,0),(31.1,'dolum',.5,0),(32.3,'sonme',.5,0),(33.9,'guc',.8,0),(34.6,'tik',.9,0),(35.3,'tik',.9,0),(36.05,'tik',1,0),(36.75,'tik',1,0),(37.7,'buyu',.5,0),(39.2,'tik',.9,0),(40.55,'davul',.7,0),(41.75,'hizli_uzun',.7,-.2),(42.8,'metal',.5,0),(43.8,'patlama',1,0),(43.85,'s_tamam',.8,0),(45.85,'cam',1,-.3),(46.0,'dusme',.7,0),(46.1,'cam',.8,-.1),(46.5,'metal',.5,.2),(48.6,'hizli',.5,0),(49.3,'s_nerede',.9,0),(50.2,'kotu',.6,0),(52.15,'tak',.7,.3),(52.6,'s_oo',.9,0),(54.1,'iyi',.8,0),(56.3,'hizli',.6,0),(56.8,'bulus',.8,0),(57.9,'parilti',.7,0),(58.2,'s_hihi',.8,-.3),(59.4,'buyu',.4,0),(61.2,'tik',.6,0),(63.9,'metal',.4,-.4),(64.1,'s_eyvah',.9,0)]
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
