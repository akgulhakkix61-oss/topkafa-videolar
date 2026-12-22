# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(.05,'dolum',.7,0),(.05,'s_eyvah',.8,0),(.35,'s_uf',.8,-.4),(.55,'zipla',.6,0),(1.0,'s_aa',.8,.4),(1.5,'vurus',.9,0),(1.6,'tak',.8,0),(2.0,'s_uf',.7,-.4),(2.4,'s_uf',.7,.4),(2.85,'hizli',.7,0),
(3.15,'domuz',.8,0),(3.6,'iyi',.4,0),(4.6,'davul',.9,0),(4.8,'s_oo',.9,0),(5.5,'davul',.6,0),
(6.7,'hizli',.6,0),(6.9,'zipla',.6,-.2),(7.6,'zipla',.6,.2),(7.1,'cirpir',.4,0),(8.75,'s_tamam',.9,.3),(8.75,'bulus',.7,0),
(10.05,'hizli',.7,0),(10.4,'tik',.7,0),(10.65,'tik',.7,0),(10.9,'tik',.7,0),(11.15,'tik',.7,0),(11.4,'tik',.7,0),(11.65,'tik',.7,0),(11.9,'tik',.7,0),(12.15,'tik',.7,0),(12.4,'tik',.7,0),(12.65,'tik',.7,0),(12.9,'tik',.7,0),(13.05,'s_hmm',1,0),(11.6,'cirpir',.6,-.4),(12.3,'cirpir',.6,.4),
(13.8,'kazandi',.6,0),(13.95,'patlama',.5,-.3),(14.7,'patlama',.5,.3),(14.4,'s_hihi',.8,-.3),(15.45,'patlama',.5,0),(15.9,'s_hihi',.8,.3),(16.2,'patlama',.5,.2),
(17.3,'hizli',.7,0),(17.6,'zipla',.6,0),(18,'zipla',.6,-.2),(18.4,'zipla',.6,.2),(18.75,'zipla',.6,0),(18.6,'domuz',.7,-.5),(19.0,'s_ay',1,0),(19.35,'dusme',1,0),(19.65,'kazandi',.8,.2),(19.9,'domuz',.9,.3),
(20.85,'hizli',.7,0),(21.15,'davul',.7,0),(22.1,'s_hmm',1,0),(23.0,'hizli',.7,0),(23.45,'bulus',.8,0),
(25,'tak',.6,0),(25.3,'tik',.6,0),(25.6,'tak',.5,-.2),(25.9,'tik',.6,0),(26.2,'tak',.5,.2),(26.5,'tik',.6,0),(26.8,'tak',.5,0),(27.1,'s_uf',.9,.4),(27.4,'tik',.6,0),(27.7,'tak',.5,0),(28,'tik',.6,0),
(28.55,'hizli',.7,0),(28.9,'dolum_uzun',.8,0),(29.0,'davul',.7,0),(30.55,'patlama',.9,0),(30.6,'kazandi',1,0),(30.75,'s_vay',1,0),(31.4,'para',.5,.4),(31.7,'s_uf',.6,-.4),
(32.6,'hizli',.6,0),(32.9,'esinti',.6,.3),(33.4,'tak',.5,-.3),(33.8,'tak',.5,-.2),(34.2,'tak',.5,-.1),(34.6,'tak',.5,0),(35.0,'tak',.5,.1),(35.4,'tak',.5,.2),
(36.2,'hizli',.5,0),(36.5,'hata',1,0),(36.65,'s_nerede',1,-.3),(37.0,'bip',.4,0),(38.2,'tak',.8,0),(38.4,'s_hihi',1,-.2),(38.9,'ruzgar',.4,0),(39.3,'s_hihi',.8,.3),
(40.2,'hizli',.7,0),(40.8,'s_uf',1,-.2),(41.6,'s_uf',.7,-.2),(42.3,'domuz',.9,-.4),(42.75,'buyu',.9,0),(42.8,'patlama',.6,0),(42.9,'s_vay',.9,0),(43.45,'domuz',1,-.4),(43.6,'parilti',.8,0),(44.2,'s_hihi',.9,-.1)]
# (baş, son, müzik)
MUZIK=[(0,3,'gergin'),(3.1,6.6,'epik'),(6.7,10.2,'neseli'),(10.3,13.7,'sakin'),(13.8,21,'neseli'),(21.1,25,'epik'),(25,28.7,'gizemli'),(28.8,30.5,'gergin'),(30.6,36.2,'neseli'),(38.2,40.4,'neseli'),(40.5,42.6,'sakin'),(42.75,45,'neseli')]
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
