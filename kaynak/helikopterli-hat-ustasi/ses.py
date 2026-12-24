# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(.3,'para',.8,.4),(1.5,'s_hmm',.8,-.2),(3.85,'metal',.8,.3),(4.55,'zap',.8,.2),(4.6,'s_oo',.8,-.3),(6.6,'dolum_uzun',.6,0),(8.2,'zap',.9,0),(9.3,'s_eyvah',.7,0),(11.4,'parilti',.9,0),(11.5,'zipla',.5,0),(13.7,'guc',.6,0),(15.3,'bulus',.6,.2),(17.5,'hizli',.6,-.3),(17.85,'dusme',.7,0),(18.6,'ruzgar',.45,0),(21.0,'esinti',.4,0),(22.0,'zap',1.1,.4),(22.05,'patlama',.7,.3),(22.2,'s_ay',.9,-.2),(24.0,'hizli_uzun',.6,0),(25.4,'tak',.7,0),(28.1,'bulus',.8,0),(28.3,'s_aa',.7,0),(30.2,'isinlan',.5,0),(31.3,'hata',.9,0),(32.8,'yagmur',.7,0),(33.0,'zap',.7,-.3),(34.4,'zap',.8,.3),(34.6,'ruzgar',.6,0),(37.5,'sonme',1,0),(37.7,'vurus',.7,0),(40.9,'iyi',.8,0),(42.95,'bip',.6,0),(43.7,'bip',.6,0),(44.4,'bip',.6,0),(45.0,'s_uf',.8,-.3),(47.45,'tik',.7,.2),(47.9,'tik',.7,.4),(48.35,'tik',.7,.2),(48.8,'tik',.7,.4),(49.6,'s_tamam',.6,-.2),(50.7,'esinti',.5,0),(52.3,'s_hihi',.6,0),(56.0,'vurus',.9,.2),(58.2,'para',.6,0),(60.8,'para',1,0),(62.8,'kazandi',.6,0),(64.85,'tak',.6,-.4),(65.2,'para',.5,-.4),(66.4,'tak',.6,.4),(66.6,'sonme',.4,.4),(70.95,'parilti',.7,.3),(73.0,'s_hihi',.7,0)]
MUZIK='epik'   # neseli, gizemli, gergin, epik, sakin, yok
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
