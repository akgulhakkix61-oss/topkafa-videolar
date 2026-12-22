# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(.05,'domuz',1,0),(.75,'domuz',.6,0),(1.55,'zipla',.7,0),(1.65,'s_oo',1,0),(2.4,'domuz',.6,0),(2.8,'hizli',.7,0),
(3.75,'vurus',.9,-.2),(3.95,'s_hmm',.7,-.4),(4.25,'vurus',.9,.2),(4.45,'s_uf',.7,.4),
(6.2,'domuz',.9,.4),(7.1,'tak',.7,0),(7.4,'domuz',.8,.1),(7.65,'s_oo',1,-.4),(7.9,'tak',.6,0),(8.3,'domuz',.8,0),(8.7,'tak',.6,0),(9.1,'domuz',.7,0),
(9.6,'dolum',1,0),(9.7,'s_uf',.9,0),(10.85,'patlama',1.4,0),(11.5,'parilti',.9,0),(11.6,'buyu',.7,0),(12.0,'domuz',.35,0),(12.4,'kotu',.5,0),
(13.3,'hizli',.7,0),(13.8,'s_aa',.8,-.4),(14.35,'s_eyvah',.8,.4),(15.2,'s_uf',.8,-.4),(15.7,'s_aa',.6,.4),(16.05,'hizli',.7,0),
(16.4,'davul',.9,0),(18.4,'davul',.9,0),(18.6,'metal',.6,-.2),(18.85,'metal',.6,.2),(18.7,'vurus',.8,0),
(20.05,'hizli',.7,0),(20.6,'zipla',.6,-.4),(20.62,'bip',.5,0),(21.1,'zipla',.6,.4),(21.12,'bip',.55,0),(21.6,'zipla',.7,0),(21.62,'bip',.6,0),(22.1,'zipla',.7,-.4),(22.12,'bip',.65,0),(22.6,'zipla',.8,.4),(22.62,'bip',.7,0),(23.2,'s_vay',1,0),(23.4,'vurus',.9,0),(22.4,'davul',.7,0),
(24.6,'hizli',.8,-.4),(24.75,'metal',.7,-.3),(24.9,'metal',.7,.3),(25.0,'dolum_uzun',.6,0),(26.7,'esinti',.6,0),(27.0,'cirpir',.35,.3),(27.75,'s_hmm',.5,0),
(28.4,'tak',.9,0),(29.4,'vurus',1.1,-.2),(29.5,'s_vay',1,.3),(31.0,'kazandi',.8,0),(31.75,'hizli',.6,0),
(32.1,'s_hihi',.9,-.3),(32.9,'s_hihi',.8,.3),(33.9,'hizli_uzun',.6,0),(34.0,'tik',.7,0),(34.25,'tik',.7,0),(34.5,'tik',.7,0),(34.75,'tik',.7,0),(35.0,'tik',.7,0),(35.25,'tik',.7,0),(35.5,'bulus',.8,0),
(36.65,'dusme',1,-.4),(36.8,'para',.7,.2),(37.75,'hizli',.6,0),(38.3,'tak',.9,0),(38.5,'iyi',.6,0),(39.35,'vurus',1,0),(39.5,'domuz',.8,.3),(39.9,'kotu',.5,0),(40.75,'hizli',.7,0),
(41.2,'tak',.5,0),(41.6,'tak',.5,0),(41.9,'s_tamam',.9,0),(42.4,'tak',.5,0),(42.9,'metal',1,-.4),(43.0,'metal',1,.4),(42.92,'patlama',.5,0),(43.45,'domuz',.6,.4),(43.9,'s_eyvah',1.1,0),(44.0,'cam',.6,0),(44.45,'domuz',.7,.4)]
# (baş, son, müzik)
MUZIK=[(0,3,'gergin'),(3,9.6,'neseli'),(13.3,16.3,'neseli'),(16.3,26.7,'epik'),(28.4,32,'sakin'),(32,38,'neseli'),(38,41,'sakin'),(41,42.9,'neseli'),(42.9,45,'gergin')]
MGUC=.15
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
for bas,son,ADI in MUZIK:
    ad,D,uz,tel=KAL[ADI]
    for k in range(int((son-bas)/ad)):
        if D[k%len(D)]:nota(bas+k*ad,D[k%len(D)],MGUC*(1.15 if k%8==0 else 1),uz,tel,-.15 if k%2 else .15)
        if D[k%len(D)] and k%8==4:nota(bas+k*ad,D[k%len(D)]+24,MGUC*.4,uz,4,.3)
y=out[:N].copy();y*=.89/max(1e-9,np.abs(y).max());f=int(.12*SR);y[-f:]*=np.linspace(1,0,f)[:,None];w.write('mix.wav',SR,(y*32767).astype(np.int16));print('mix.wav',SN,'sn')
