# kullanım: python3 seslendir.py ses.mp3 yazi.json mix-sesli.wav cikti.wav      (genelde sesli.sh çağırır)
# yazi.json: [[bas, son, "altyazı"], ...]. Tek parça konuşmayı altyazılara böler, her cümleyi kendi altyazısının saniyesine
# koyar, efektleri konuşmanın çok altına indirir (kullanıcı kuralı: arka ses az ve belli belirsiz, konuşmayı batırmaz).
import json,sys,subprocess,numpy as np,scipy.io.wavfile as w
SR=48000;ses,yz,ef,cik=sys.argv[1:5];Y=json.load(open(yz));n=len(Y)
def oku(a,*f):return np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',a,*f,'-f','f32le','-ac','1','-ar',str(SR),'-'],capture_output=True,check=True).stdout,np.float32).astype(float)
v=oku(ses);h=SR//100;e=np.sqrt(np.array([np.mean(v[i:i+h]**2) for i in range(0,len(v)-h,h)]));dolu=e>10**(-40/20)
ix=np.flatnonzero(dolu);A=int(ix[0]);B=int(ix[-1])+1
harf=np.array([sum(c.isalnum() for c in y[2])+3 for y in Y],float);top=dolu[A:B].sum();bek=harf/harf.sum()*top;say=np.concatenate([[0],np.cumsum(dolu)])
ara=[];i=A
while i<B:
    if not dolu[i]:
        j=i
        while j<B and not dolu[j]:j+=1
        if j-i>=4:ara.append((i,j))
        i=j
    else:i+=1
if len(ara)<n-1:   # duraklama yetmezse beklenen yerin yakınındaki en sessiz an da kesim noktası olur
    for p in np.cumsum(bek)[:-1]:
        q=int(np.searchsorted(say,p+say[A]));lo,hi=max(A+5,q-40),min(B-5,q+40);k=lo+int(np.argmin(e[lo:hi]))
        if not any(a-8<=k<=b+8 for a,b in ara):ara.append((k,k+1))
    ara.sort();print('uyarı: duraklama az, bazı kesimler tahmini')
if len(ara)<n-1:sys.exit(f'HATA: {n} altyazı var, konuşmada {len(ara)+1} parça bulundu')
# en uygun n-1 kesim: harf sayısına uyan süre + uzun duraklama
D=[(A,A)]+ara+[(B,B)];m=len(D);INF=1e18;C=np.full((n+1,m),INF);G=np.zeros((n+1,m),int);C[0,0]=0
for k in range(1,n+1):
    for j in range(k,m):
        if (k==n)!=(j==m-1):continue
        for i in range(k-1,j):
            if C[k-1,i]>=INF:continue
            d=say[D[j][0]]-say[D[i][1]];c=C[k-1,i]+(d-bek[k-1])**2/(bek[k-1]+8)-(0 if k==n else 1.2*min(60,D[j][1]-D[j][0]))
            if c<C[k,j]:C[k,j]=c;G[k,j]=i
K=[m-1]
for k in range(n,0,-1):K.append(G[k,K[-1]])
K=K[::-1];S=[D[K[k]][1] for k in range(n)];E=[D[K[k+1]][0] for k in range(n)]
if ef=='olc':json.dump([round((E[k]-S[k])*h/SR+.09,3) for k in range(n)],open(cik,'w'));sys.exit()   # yalnız cümle sürelerini yazar (hikâye modu)
sr,M=w.read(ef);M=M.astype(float)/32768;N=len(M);O=np.zeros(N);once=0;sorun=0
for k in range(n):
    p=v[max(0,S[k]*h-int(.03*SR)):E[k]*h+int(.09*SR)].copy();sonraki=Y[k+1][0] if k+1<n else N/SR
    t=max(Y[k][0]+.04,once+.04);yer=sonraki-t-.03;hiz=min(1.18,len(p)/SR/max(.3,yer)) if k+1<n or yer<len(p)/SR else 1
    if hiz>1.01:
        w.write('_p.wav',SR,p.astype(np.float32));p=oku('_p.wav','-af',f'atempo={hiz:.3f}').copy()
    f=int(.012*SR);p[:f]*=np.linspace(0,1,f);p[-f*3:]*=np.linspace(1,0,f*3)
    r=20*np.log10(np.sqrt(np.mean(p**2))+1e-9);p*=10**((-20-r)*.65/20)   # fısıltı fısıltı kalır ama duyulur
    a=int(t*SR);p=p[:max(0,N-a)];O[a:a+len(p)]+=p;once=t+len(p)/SR;gec=t-Y[k][0]>.45;sorun+=gec
    print(f'{t:6.2f}-{once:6.2f}  hız {max(1,hiz):.2f}  {"GEÇ KALDI " if gec else ""}{Y[k][2]}')
en=np.convolve(np.abs(O),np.ones(int(.12*SR))/int(.12*SR),'same')>.004
g=np.convolve(np.where(en,.05,.14),np.ones(int(.18*SR))/int(.18*SR),'same');M*=.6/max(1e-9,np.abs(M).max())*g[:,None]
q=np.hanning(15);M=np.stack([np.convolve(M[:,i],q/q.sum(),'same') for i in(0,1)],1)   # keskin tizler yumuşar
db=lambda x:20*np.log10(np.sqrt(np.mean(x**2))+1e-9)
print(f'konuşma {db(O[en]):.1f} dB, altındaki efekt {db(M[en]):.1f} dB (en az 20 dB fark olmalı)')
if sorun:print('UYARI:',sorun,'cümle altyazısından geç başladı')
o=M+O[:,None];o*=min(1,.9/np.abs(o).max());w.write(cik,SR,(o*32767).astype(np.int16))
