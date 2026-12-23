/* ÇALIŞAN İSKELET. film.c olarak kopyala, sahneleri kendi hikâyenle değiştir. Bu örnek hikâyeyi KULLANMA.
   Derleme ve çizim için kare.sh ve bitir.sh yeter. */
#include "lib.h"
#include "topkafa.h"
#include "mekan.h"
#include "esya.h"
#include "hareket.h"
#include "resim.h"
#include "klip.h"
#include "ekler.h"
#include "altyazi.h"
#define SURE 10.0
/* her sahne kendi saatini u olarak alır (sahne başı 0) */
static void s1(C*c,double u,double t){kam_ac(c,620,1350,1+.12*sm(0,2.4,u),0,t);m_oda(c,t,0);e_kutu(c,790,1690,1,.0,0xff8a2b,0xfff3c4);cairo_save(c);if(u>1.2){cairo_translate(c,10*sin(u*60)*(1-sm(1.9,2.1,u)),0);}cairo_restore(c);
 Tk k=h_gec(h_dusun(t),h_sasir(u-1.3),sm(1.3,1.45,u));k.bakx=.9;topkafa(c,380,1690,1.6,t,k);f_isilti(c,790,1500,170,t,7,0xfff0a0);kam_kapat(c);}
static void s2(C*c,double u,double t){double z=u>.9?26*exp(-5*(u-.9)):0;kam_ac(c,540,1350,1.1,z,t);m_oda(c,t,0);double a=back(cl((u-.8)/.35));e_kutu(c,790,1690,1,cl(a),0xff8a2b,0xfff3c4);Tk k=u<.8?h_goster(u,1):h_sasir(u-.85);topkafa(c,380-60*sm(.8,1.2,u),1690,1.6,t,k);if(u>.9)e_gecit(c,790,1290,210*back(cl((u-.9)/.5)),t,0x4a1a9c,0xff7ad0);f_patlama(c,790,1380,u-.9,420,0xffd93d);kam_kapat(c);}
static void s3(C*c,double u,double t){kam_ac(c,540,1300,1,0,t);m_uzay(c,t,1);Tk k=h_korku(t);k.agiz=1;double d=cl(u/.9);if(d<1)topkafa_don(c,540,mix(300,1690,d*d),1.6,t,k,7*(1-d));else{Tk y=h_gec(h_yorul(t),h_sasir(u-1.6),sm(1.6,1.7,u));y.basik+=.9*exp(-7*(u-.9))*cos((u-.9)*20);topkafa(c,540,1690,1.6,t,y);}f_duman(c,540,1690,u-.9,260,0xffb08a);kam_kapat(c);}
static void s4(C*c,double u,double t){kam_ac(c,540,1300,1+.06*sin(u),0,t);m_uzay(c,t,1);e_robot(c,770,1690,1,t,1,.5+.5*sin(t*6),0x5aa9ff);topkafa(c,340,1690,1.6,t,h_dans(t));f_konfeti(c,540,1500,u-.1,90);kam_kapat(c);}
static struct{double bas;void(*ciz)(C*,double,double);int gec;}KUR[]={{0,s1,0},{2.4,s2,0},{4.6,s3,0x4a1a9c},{7.4,s4,0}};/* gec: 0 düz kesme, renk: daire geçişi */
#define NS (int)(sizeof KUR/sizeof*KUR)
static void sahne(C*c,double t){int i=NS-1;while(i>0&&t<KUR[i].bas)i--;cairo_save(c);KUR[i].ciz(c,t-KUR[i].bas,t);cairo_restore(c);for(int j=1;j<NS;j++)if(KUR[j].gec)gecis(c,t-KUR[j].bas,KUR[j].gec);}
/* yazılar: baş, son, metin. * * arasındaki kilit söz sarı olur. Dizi videosunda yazi() başına rozet(c,"2. BÖLÜM"); ekle */
static struct{double a,b;const char*s;}YAZ[]={{.05,2.2,"Kutunun üstünde *not* vardı."},{2.5,4.3,"“*Sakın* açma!”"},{5.5,7.2,"Topkafa artık *evde değildi.*"},{7.7,9.9,"“Burası *daha güzel!*”"}};
static void yazi(C*c,double t){for(int i=0;i<(int)(sizeof YAZ/sizeof*YAZ);i++)altyazi(c,YAZ[i].s,YAZ[i].a,YAZ[i].b,t);}
/* kapaklar: an, yazı, renk */
static struct{double t;const char*s;int h;}KAP[]={{3.7,"SAKIN AÇMA!",0xffd93d},{8.6,"Bak nereye düştüm",0xffffff}};
int main(int n,char**a){cairo_surface_t*s=cairo_image_surface_create(CAIRO_FORMAT_RGB24,W,H);C*c=cairo_create(s);char f[64];
 if(!strcmp(a[1],"still")){for(int i=2;i<n;i++){sahne(c,atof(a[i]));yazi(c,atof(a[i]));sprintf(f,"k%05.2f.png",atof(a[i]));cairo_surface_write_to_png(s,f);}return 0;}
 if(!strcmp(a[1],"cover")){for(int i=0;i<2;i++){sahne(c,KAP[i].t);baslik(c,KAP[i].s,340,150,KAP[i].h,1,1);sprintf(f,"kapak%d.png",i+1);cairo_surface_write_to_png(s,f);}return 0;}
 for(int i=atoi(a[1]);i<atoi(a[2]);i++){sahne(c,i/FPS);yazi(c,i/FPS);cairo_surface_flush(s);fwrite(cairo_image_surface_get_data(s),1,(size_t)W*H*4,stdout);}return 0;}
