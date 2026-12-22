# kullanım: python3 ses.py <saniye>  -> mix.wav. Yalnız OLAY ve MUZIK satırlarını kendi videona göre değiştir.
import numpy as np, subprocess, sys
import scipy.io.wavfile as w
# (saniye, ses adı, güç 0-1.5, yön -1 sol .. 1 sağ). Sesler banka/ klasöründe, listesi YAPIM.md içinde.
OLAY=[(0.05, 's_hihi', 0.9, 0), (0.1, 'zipla', 0.6, 0), (0.5, 'parilti', 0.6, 0), (2.5, 'hizli_uzun', 0.8, 0.3), (2.7, 'iyi', 0.8, 0.3), (4.3, 'esinti', 0.7, 0), (5.0, 's_hmm', 1, -0.3), (6.95, 'bulus', 1, -0.3), (7.4, 'zipla', 0.6, -0.3), (9, 'hizli', 0.8, 0), (9.6, 'tik', 0.45, 0.2), (9.73, 'tik', 0.45, 0.2), (9.86, 'tik', 0.45, 0.2), (9.99, 'tik', 0.45, 0.2), (10.12, 'tik', 0.45, 0.2), (10.25, 'tik', 0.45, 0.2), (10.379999999999999, 'tik', 0.45, 0.2), (10.51, 'tik', 0.45, 0.2), (10.64, 'tik', 0.45, 0.2), (10.77, 'tik', 0.45, 0.2), (10.9, 'tik', 0.45, 0.2), (11.03, 'tik', 0.45, 0.2), (11.16, 'tik', 0.45, 0.2), (11.29, 'tik', 0.45, 0.2), (12.1, 'tak', 0.9, 0.2), (12.6, 'kazandi', 0.7, 0.2), (14, 'hizli', 0.8, 0.2), (14.4, 'tik', 0.4, 0.2), (14.52, 'tik', 0.4, 0.2), (14.64, 'tik', 0.4, 0.2), (14.76, 'tik', 0.4, 0.2), (14.88, 'tik', 0.4, 0.2), (15.0, 'tik', 0.4, 0.2), (15.120000000000001, 'tik', 0.4, 0.2), (15.24, 'tik', 0.4, 0.2), (15.36, 'tik', 0.4, 0.2), (15.75, 'tak', 0.9, 0.3), (16.9, 's_hmm', 0.9, -0.3), (18, 'bip', 0.5, 0.3), (19.2, 'bip', 0.6, 0.3), (19.8, 's_oo', 1, -0.3), (20.5, 'hizli_uzun', 0.7, 0), (21.2, 'tak', 0.8, 0.3), (22.7, 'tik', 1, -0.3), (23.12, 'tik', 1, -0.3), (23.54, 'tik', 1, -0.3), (23.96, 'tik', 1, -0.3), (25.2, 'dolum', 0.6, 0.2), (26.6, 'iyi', 0.8, 0.2), (26.9, 's_vay', 0.9, -0.3), (28.2, 'hizli', 0.8, 0), (28.95, 'vurus', 1, 0), (29, 'kazandi', 0.8, 0), (30.6, 'hizli', 0.8, 0.4), (31.1, 'domuz', 1, 0.4), (33.4, 'hizli', 0.8, -0.4), (33.7, 's_eyvah', 1, -0.3), (35.6, 'hizli', 0.8, 0.4), (36, 's_aa', 1, -0.3), (38, 'esinti', 0.8, 0), (38.7, 'dolum', 0.8, 0), (39.7, 'parilti', 1, 0), (39.3, 's_vay', 1, 0), (40.7, 'isinlan', 0.6, 0), (41.55, 'isinlan', 0.6, 0), (42.4, 'isinlan', 0.6, 0), (43.4, 'hizli', 0.7, 0.2), (44.5, 'tak', 0.9, 0.3), (44.95, 'bulus', 0.7, -0.3), (45.6, 's_oo', 0.8, -0.3), (47.8, 'hizli', 0.8, 0.2), (48.75, 'tak', 0.9, 0.2), (48.95, 'bip', 0.7, -0.3), (49.55, 'tak', 0.9, 0.2), (49.75, 'bip', 0.75, -0.3), (50.35, 'tak', 0.9, 0.2), (50.55, 'bip', 0.8, -0.3), (50.9, 'kazandi', 0.8, 0.2), (52.4, 'hizli', 0.7, 0), (53.4, 'tak', 0.9, 0.2), (53.55, 'parilti', 0.6, -0.4), (53.65, 'tik', 0.6, -0.2), (53.75, 'parilti', 0.6, 0.0), (53.849999999999994, 'tik', 0.6, 0.20000000000000007), (53.949999999999996, 'parilti', 0.6, 0.4), (53.9, 's_hihi', 1, -0.3), (55.6, 'hizli', 0.8, 0.2), (56.15, 'tak', 0.9, 0), (56.8, 'dolum', 0.5, 0.2), (58.6, 'iyi', 0.9, 0.2), (59.1, 'tik', 0.9, -0.4), (59.4, 'tik', 0.8, -0.4), (59.8, 'tik', 0.7, -0.4), (62, 'hizli', 0.8, 0.2), (62.9, 'vurus', 0.8, -0.3), (63.1, 's_hihi', 1, -0.3), (64.5, 'hizli_uzun', 0.8, 0.3), (65.9, 'bip', 0.5, 0.3), (66.9, 'bip', 0.55, 0.3), (67.1, 'metal', 0.9, -0.3), (68.4, 'iyi', 0.9, 0.3), (69.8, 'kotu', 0.9, 0), (69.95, 'hata', 0.6, -0.4), (70.15, 'hata', 0.6, -0.2), (70.35000000000001, 'hata', 0.6, 0.0), (70.55, 'hata', 0.6, 0.20000000000000007), (70.75, 'hata', 0.6, 0.4), (70.9, 's_uf', 1, 0), (71.9, 'guc', 0.7, 0), (72.0, 'tak', 0.7, -0.4), (72.13, 'tak', 0.7, -0.2), (72.26, 'tak', 0.7, 0.0), (72.39, 'tak', 0.7, 0.20000000000000007), (72.52, 'tak', 0.7, 0.4), (72.7, 'kazandi', 0.9, 0), (74.2, 'hizli_uzun', 0.9, 0), (76.4, 's_hmm', 1, 0), (77.4, 'dolum_uzun', 0.6, 0), (78.35, 'patlama', 0.8, 0), (78.4, 'kazandi', 1.1, 0), (78.6, 's_hihi', 1.1, 0), (79.9, 'parilti', 0.9, 0)]
MUZIK='neseli'   # neseli, gizemli, gergin, epik, sakin, yok
MGUC=.13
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
