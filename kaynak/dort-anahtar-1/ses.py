# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(0, 'vurus', 0.9, 0), (0.05, 's_hmm', 0.8, -0.4), (0.35, 'tik', 0.7, -0.5), (0.7, 'tik', 0.7, 0.3), (1.05, 'tik', 0.7, 0), (1.4, 'tik', 0.7, 0.6), (2.3, 'dolum', 0.5, 0), (3.35, 'metal', 0.8, 0), (3.4, 'para', 1, 0), (3.45, 's_vay', 1, -0.3), (3.6, 'parilti', 0.7, 0.2), (4.4, 'para', 0.8, 0.2), (5.0, 's_hihi', 0.7, 0.3), (6.0, 'esinti', 0.9, -0.2), (6.6, 's_oo', 0.9, -0.2), (7.2, 'hizli', 0.4, 0.2), (7.85, 'tak', 0.6, 0.3), (8.0, 'parilti', 0.6, 0.3), (9.45, 'hizli', 0.7, 0), (9.5, 's_uf', 1.1, 0), (9.75, 'cirpir', 0.7, 0.3), (10.6, 'cirpir', 0.6, 0.4), (11.0, 's_eyvah', 0.7, 0), (11.9, 'tak', 0.5, 0), (12.5, 'buyu', 0.9, 0), (12.6, 'bulus', 0.7, 0), (13.0, 's_vay', 0.9, 0), (13.4, 'parilti', 0.7, 0), (14.9, 'yagmur', 0.7, 0), (14.95, 'ruzgar', 0.8, 0), (16.45, 'patlama', 1.2, -0.2), (16.6, 'davul', 0.9, 0), (16.7, 's_ay', 0.9, 0), (18.05, 'tak', 0.6, -0.3), (18.75, 'davul', 0.8, -0.3), (18.9, 's_aa', 0.9, 0), (19.15, 'davul', 0.9, 0), (19.55, 'davul', 1, 0.3), (20.7, 'hizli_uzun', 0.5, 0), (20.95, 'tak', 0.5, -0.4), (21.0, 's_hihi', 1.1, 0.1), (21.9, 's_hihi', 1, 0), (22.05, 'kotu', 0.5, -0.6), (22.8, 's_hihi', 0.9, 0.2), (23.85, 'vurus', 0.9, 0), (24.0, 's_uf', 0.9, 0), (24.55, 'vurus', 0.9, 0), (25.25, 'vurus', 1, 0), (25.3, 's_aa', 0.6, 0), (25.95, 'vurus', 1, 0), (26.3, 'esinti', 1, 0), (27.1, 'zap', 0.6, 0), (27.15, 'davul', 0.8, 0), (27.8, 'zap', 0.6, 0), (27.85, 'davul', 0.9, 0), (28.4, 'zap', 0.7, 0), (28.45, 'davul', 1.2, 0), (28.5, 'kotu', 0.6, 0), (29.3, 'hizli', 0.5, -0.6), (29.75, 'metal', 0.9, -0.4), (30.25, 'metal', 0.9, -0.15), (30.75, 'metal', 0.9, 0.15), (31.25, 'metal', 1, 0.4), (31.35, 'dolum', 0.8, 0), (32.3, 'patlama', 0.8, 0), (32.32, 'kazandi', 0.9, 0), (32.4, 'para', 1.1, 0), (32.7, 's_vay', 1, -0.3), (33.2, 'para', 1, 0.3), (33.6, 's_hihi', 0.8, 0.2), (34.82, 'sonme', 1.2, 0), (35.0, 'zap', 0.6, 0), (35.1, 's_eyvah', 0.8, -0.3), (35.5, 'esinti', 0.8, 0), (36.2, 'kotu', 0.9, -0.4), (36.7, 's_nerede', 0.7, 0.2), (38.1, 'dolum_uzun', 0.6, 0), (38.2, 'buyu', 0.6, -0.2), (39.0, 'buyu', 0.6, 0.2), (40.35, 'davul', 1.2, 0), (40.6, 's_oo', 0.8, -0.2), (41.6, 'davul', 0.8, 0), (42.9, 'iyi', 0.8, 0), (43.0, 'para', 1, 0), (43.5, 's_hihi', 0.7, -0.2), (44.1, 'para', 0.9, 0.3), (44.8, 'parilti', 0.6, 0), (45.7, 'hizli_uzun', 0.8, 0), (46.65, 's_aa', 0.9, -0.3), (46.9, 'vurus', 1.3, 0), (46.95, 'metal', 0.8, 0), (47.2, 'hizli_uzun', 0.7, 0), (47.5, 's_eyvah', 0.9, -0.2), (48.6, 'bip', 0.6, -0.5), (49.15, 'bip', 0.6, -0.2), (49.7, 'bip', 0.6, 0.2), (50.25, 'bip', 0.7, 0.5), (50.6, 's_hmm', 0.8, -0.4), (50.9, 'dolum', 0.7, 0), (51.2, 'patlama', 1.1, 0), (51.22, 'davul', 1.3, 0), (51.5, 'kotu', 0.9, 0), (51.7, 's_eyvah', 1.1, -0.3), (52.5, 'davul', 0.9, 0), (53.2, 'davul', 0.9, 0), (54.0, 'tik', 0.8, -0.4), (54.62, 'tik', 0.8, 0.3), (55.24, 'tik', 0.8, 0), (55.86, 'tik', 0.8, 0.5), (56.7, 'zipla', 0.7, 0), (57.0, 'iyi', 0.7, 0), (57.6, 's_hmm', 0.8, -0.3), (58.6, 's_oo', 0.9, -0.3), (59.2, 'dolum', 0.5, 0)]
MUZIK='gizemli'   # neseli, gizemli, gergin, epik, sakin, yok
MGUC=.2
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
y=out[:N].copy();y*=.89/max(1e-9,np.abs(y).max());f=int(.12*SR);y[-f:]*=np.linspace(1,0,f)[:,None];w.write('mix.wav',SR,(y*32767).astype(np.int16));print('mix.wav',SN,'sn')
