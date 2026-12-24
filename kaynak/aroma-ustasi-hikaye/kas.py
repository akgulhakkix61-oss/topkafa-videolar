# python3 kas.py giris.mp4 cikis.mp4 : modelin çizdiği ince kaşları siler
import cv2,sys,numpy as np,subprocess as sp
a,b=sys.argv[1:3];TOL=1 if len(sys.argv)>3 else .05;c=cv2.VideoCapture(a);W,H=int(c.get(3)),int(c.get(4));f=c.get(5)
p=sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r',str(f),'-i','-','-c:v','libx264','-crf','12','-pix_fmt','yuv420p',b],stdin=sp.PIPE)
K=lambda n:cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(n,n))
n=0;son=None;G=[]
while 1:
    ok,im=c.read()
    if not ok:break
    h=cv2.cvtColor(im,cv2.COLOR_BGR2HSV);g=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY)
    m=((h[...,2]>205)&(h[...,1]<60)).astype(np.uint8);m=cv2.morphologyEx(m,cv2.MORPH_CLOSE,K(9));m=cv2.morphologyEx(m,cv2.MORPH_OPEN,K(41))
    q,l,s,_=cv2.connectedComponentsWithStats(m)
    if q>1:
        i=1+int(np.argmax(s[1:,4]));x,y,w,hh,_=s[i];kafa=cv2.convexHull(cv2.findContours((l==i).astype(np.uint8),0,2)[0][0])
        M=np.zeros_like(g);cv2.fillConvexPoly(M,kafa,1);M=cv2.erode(M,K(15))
        d=((g<90)&(M>0)).astype(np.uint8);q2,l2,s2,_=cv2.connectedComponentsWithStats(d)
        goz=[t for t in s2[1:] if t[4]>120 and t[2]<w*.25 and t[1]>y+hh*.25 and t[3]>t[2]*.75]
        goz=[t for t in goz if t[1]<y+hh*.7]
        if len(goz)>=2:
            v=min((t[1]-y)/w for t in goz)
            if not G or v<G[-1]+TOL:G=(G+[v])[-(14 if TOL<1 else 1):]   # göz kırparken eski yer kullanılır
        if G:
            ust=int(y+min(G)*w)-7;M[max(0,ust):]=0
            k=((cv2.morphologyEx(g,cv2.MORPH_CLOSE,K(17)).astype(int)-g>7)&(M>0)).astype(np.uint8)
            if k.any():n+=1;im=cv2.inpaint(im,cv2.dilate(k,K(5)),5,cv2.INPAINT_TELEA)
    p.stdin.write(im.tobytes())
p.stdin.close();p.wait();print(b,n,'karede silindi')
