# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(0,'ruzgar',.8,0),(0,'davul',.9,0),(.1,'s_hmm',.7,-.3),(1.35,'s_oo',.8,-.2),(2.0,'dolum',.4,0),(2.7,'hizli',.5,0),(2.8,'esinti',.7,0),(3.0,'tik',.5,-.4),(3.3,'tik',.5,0),(3.6,'tik',.5,.4),(4.2,'sonme',.6,0),(4.3,'s_nerede',.9,0),(5.3,'hizli_uzun',.5,0),(5.55,'tak',.8,-.3),(7.3,'hizli',.6,.1),(7.65,'vurus',.8,.1),(7.75,'bulus',.5,.2),(9.25,'iyi',.4,0),(9.30,'tik',.55,-0.5),(9.46,'tik',.55,-0.4),(9.62,'tik',.55,-0.3),(9.78,'tik',.55,-0.2),(9.94,'tik',.55,-0.1),(10.10,'tik',.55,0.0),(10.26,'tik',.55,0.1),(10.42,'tik',.55,0.2),(10.58,'tik',.55,0.3),(10.74,'tik',.55,0.4),(10.9,'s_vay',.6,-.3),(11.6,'ruzgar',1,0),(11.8,'dusme',.4,.3),(12.75,'metal',.5,.3),(12.9,'s_uf',.9,-.3),(14.15,'esinti',.7,0),(14.55,'kotu',.5,-.2),(14.7,'s_ay',.7,-.3),(16.5,'davul',.8,0),(16.8,'tak',.5,-.3),(17.1,'tak',.5,0),(17.4,'tak',.5,.3),(17.5,'s_hmm',.8,-.4),(18.3,'davul',.7,0),(19.1,'esinti',.8,-.5),(19.8,'s_tamam',.4,-.5),(21.0,'ruzgar',1.2,0),(21.25,'vurus',.6,.2),(22.3,'ruzgar',1,.3),(23.5,'dolum',.5,0),(23.75,'zipla',.5,0),(24.3,'buyu',.5,0),(24.4,'parilti',.4,.2),(24.7,'s_hihi',.5,-.3),(25.9,'ruzgar',.8,0),(26.25,'zap',.35,0),(26.6,'sonme',.9,0),(26.75,'davul',1.1,0),(27.9,'tik',.6,-.3),(28.4,'hizli',.5,-.3),(28.9,'hizli',.5,-.3),(29.4,'hizli',.5,-.3),(29.9,'hizli',.5,-.3),(28.1,'tik',.5,.3),(28.6,'tik',.5,.3),(29.1,'tik',.5,.3),(29.6,'tik',.5,.3),(30.1,'tik',.5,.3),(29.3,'s_uf',.8,0),(30.5,'esinti',.9,0),(30.8,'tak',.7,-.4),(31.85,'davul',1.1,0),(31.9,'s_aa',.9,-.2),(33.8,'hizli',.5,0),(33.85,'tak',.45,-0.20),(33.97,'tak',.45,-0.12),(34.09,'tak',.45,-0.04),(34.21,'tak',.45,0.04),(34.33,'tak',.45,0.12),(34.45,'tak',.45,0.20),(34.57,'tak',.45,0.28),(34.69,'tak',.45,0.36),(34.81,'tak',.45,0.44),(34.3,'s_oo',.7,-.4),(36.3,'tak',.6,.2),(36.6,'parilti',.35,.2),(37.3,'s_hmm',.8,-.4),(38.7,'dolum',.7,0),(38.85,'hizli_uzun',.9,0),(39.45,'davul',1.2,0),(39.5,'ruzgar',1,0),(39.95,'s_aa',1,0),(40.0,'vurus',.7,0),(41.40,'tak',.4,-0.5),(41.49,'tak',.4,-0.4),(41.58,'tak',.4,-0.3),(41.67,'tak',.4,-0.2),(41.76,'tak',.4,-0.1),(41.85,'tak',.4,0.0),(41.94,'tak',.4,0.1),(42.03,'tak',.4,0.2),(42.12,'tak',.4,0.3),(42.21,'tak',.4,0.4),(42.30,'tak',.4,0.5),(42.3,'s_oo',.7,0),(43.9,'esinti',1,0),(44.1,'ruzgar',.6,0),(45.2,'kotu',.45,0),(46.4,'davul',1,0),(46.75,'tik',.6,0),(46.95,'tik',.6,.2),(47.2,'tik',.6,.4),(48.2,'davul',.9,0),(48.45,'hizli',.7,.3),(48.75,'vurus',.7,.2),(48.8,'bulus',.4,.2),(48.9,'s_nerede',.7,-.2)]
MUZIK='gizemli'   # müzik burada hesapla üretilir, hazır kayıt yok: telifsiz
MGUC=.17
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
# ağır, ciddi fon: uzun alçak akorlar
u=np.arange(int(SR*5.4))/SR
for k in range(int(SN/4.8)+1):
    zarf=np.minimum(1,u/1.3)*np.minimum(1,(5.4-u)/1.3)
    x=sum(np.sin(2*np.pi*440*2**((m-69)/12)*u*(1+d))*g for m,g in zip([[33,45,52,57,60],[29,41,53,57,60],[26,38,50,57,65],[28,40,52,56,59]][k%4],[.5,.55,.4,.22,.18]) for d in (-.0016,.0016))*zarf*(1+.12*np.sin(2*np.pi*.6*u))*.045
    i=int(k*4.8*SR);x=x[:len(out)-i];out[i:i+len(x)]+=x[:,None]
y=out[:N].copy();y*=.89/max(1e-9,np.abs(y).max());f=int(.12*SR);y[-f:]*=np.linspace(1,0,f)[:,None];w.write('mix.wav',SR,(y*32767).astype(np.int16));print('mix.wav',SN,'sn')
