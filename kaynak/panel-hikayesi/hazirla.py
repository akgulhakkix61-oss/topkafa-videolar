import json,glob,os,subprocess
import numpy as np
from PIL import Image
P='/home/claude/studio/taslak/ps/';R='/home/claude/topkafa-videolar/'
W,H=584,1198
L={}
for f in ('log.json','log2.json','log3.json'):L.update(json.load(open(P+f)))
out=open('ekran.bin','wb');n=0;S=[];TT=[]
def ek(im):
    global n
    a=np.asarray(im.convert('RGB').resize((W,H),Image.LANCZOS) if im.size!=(W,H) else im.convert('RGB'));b=np.zeros((H,W,4),np.uint8);b[...,0]=a[...,2];b[...,1]=a[...,1];b[...,2]=a[...,0];b[...,3]=255;out.write(b.tobytes());n+=1
def clip(v,bas,sn,fps=15):
    os.makedirs('kl',exist_ok=True);[os.remove(x) for x in glob.glob('kl/*')]
    subprocess.run(['ffmpeg','-v','error','-y','-ss',str(bas),'-t',str(sn),'-i',R+v+'.mp4','-vf',f'fps={fps},scale=-2:1198,crop=584:1198','kl/%03d.png'],check=True);return [Image.open(x).copy() for x in sorted(glob.glob('kl/*'))]
dom=clip('topkafa-domuz-savasi',.5,3.4)
for ad in ('kilit','link','uretim','liste','yildiz','paylas','asistan','topkafa','yenile'):
    s=n
    for k in range(len(L[ad])):
        im=Image.open(P+f'{ad}/{k:03d}.jpg').convert('RGB')
        if ad=='yildiz':
            a=np.asarray(im).astype(int);m=(abs(a-51).max(2)<4);ys=np.where(m.sum(1)>200)[0];xs=np.where(m.sum(0)>150)[0]
            if len(ys)>50 and len(xs)>50:
                x0,x1,y0=xs[0],xs[-1],ys[0];w=x1-x0+1;h=int(w*16/9);q=dom[min(len(dom)-1,int(k*1.2))];q=q.resize((w,int(w*1198/584)));q=q.crop((0,(q.height-h)//2,w,(q.height-h)//2+h));im.paste(q,(x0,y0))
        ek(im);TT.append(L[ad][k])
    S.append((ad,s,n-s))
for ad,f in (('ses','ses.png'),('yildizlar','yildizlar.png'),('menu','menu.png')):S.append((ad,n,1));ek(Image.open(P+f));TT.append(0)
for ad,v,b in (('v_domuz','topkafa-domuz-savasi',.3),('v_golge','topkafa-dev-golge',2.3),('v_parmak','topkafa-yapay-zeka-foto',10.6),('v_ronaldo','topkafa-ronaldo-1000-gol',1),('v_cizgi','topkafa-cizgi-filme-girdi',3),('v_basma','sakin-basma',2)):
    f=clip(v,b,3);S.append((ad,n,len(f)))
    for k,im in enumerate(f):ek(im);TT.append(k/15)
open('ekran.h','w').write('#define EW %d\n#define EH %d\nstatic struct{const char*a;int b,n;}SQ[]={%s};\nstatic const float ST[]={%s};\n'%(W,H,','.join('{"%s",%d,%d}'%x for x in S),','.join('%.3ff'%x for x in TT)))
print(n,S)
