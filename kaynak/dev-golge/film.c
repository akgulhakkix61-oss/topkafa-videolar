/* Peşimdeki dev gölge */
#include "lib.h"
#include "topkafa.h"
#include "mekan.h"
#include "esya.h"
#include "hareket.h"
#include "resim.h"
#include "ekler.h"
#define SURE 10.0
/* uyku başlıklı Topkafa */
static void tkb(C*c,double x,double y,double s,double t,Tk k){topkafa(c,x,y,s,t,k);double n=2.2*sin(t*2*PI/2.5);cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,s,s);cairo_translate(c,0,-k.zipla);cairo_scale(c,1+.08*k.basik,1-.1*k.basik);cairo_translate(c,0,n*.5-250);cairo_rotate(c,k.egil);cairo_translate(c,0,-117+n*.6);
 double w=16*sin(t*7),yon=k.bakx>=0?-1:1;cairo_scale(c,yon,1);
 cairo_move_to(c,-112,-66);cairo_curve_to(c,-96,-150,-20,-214,60,-190);cairo_curve_to(c,120,-172,160+w,-130,176+w,-74);cairo_curve_to(c,146+w,-104,128,-112,112,-66);cairo_curve_to(c,60,-92,-60,-92,-112,-66);cairo_close_path(c);cairo_path_t*p=cairo_copy_path(c);dol(c,0x3f8efc,1);
 cairo_save(c);cairo_append_path(c,p);cairo_clip(c);for(int i=0;i<4;i++){cairo_move_to(c,-70+i*66,-230);cairo_curve_to(c,-60+i*66,-160,-50+i*62,-120,-74+i*64,-40);ciz_(c,0xbfe0ff,1,18);}cairo_restore(c);cairo_path_destroy(p);
 cairo_move_to(c,-110,-68);cairo_curve_to(c,-60,-96,60,-96,110,-68);ciz_(c,0xffffff,1,30);circ(c,178+w,-66,27);dol(c,0xffd93d,1);circ(c,172+w,-72,18);dol(c,0xffe98a,1);cairo_restore(c);}
/* fener ışığı içinde dev civciv gölgesi */
static void dev(C*c,double x,double y,double s,double t,double isik,double a){glow(c,x,y-150*s,430*s,0xff9a3a,isik);glow(c,x,y-150*s,260*s,0xffd07a,isik*.7);f_golgele_ac(c);cairo_save(c);cairo_translate(c,x+6*sin(t*5),y);cairo_transform(c,&(cairo_matrix_t){1,0,.05*sin(t*2.2),1.12,0,0});e_civciv(c,0,0,s,t,.55+.45*sin(t*11),.86+.14*sin(t*6),0);cairo_restore(c);f_golgele_kapat(c,0x0d0626,a);}
static void ayaktoz(C*c,double x,double y,double t){for(int i=0;i<3;i++){double f=fmod(t*2.6+i/3.,1);circ(c,x-90-150*f,y-14-46*f,10+30*f);dol(c,0xe9d9ff,.32*(1-f));}}
/* 1 kasaba sokağı */
static void s1(C*c,double u,double t){kam_ac(c,560,1220,1.08+.1*sm(0,1.8,u),u>1.05?14*exp(-5*(u-1.05)):0,t);m_resim(c,"koy-gece");f_titrek(c,955,585,170,t,0xffb347,1);f_titrek(c,475,1105,150,t,0xffb347,1.4);f_titrek(c,220,1220,190,t,0xfff08a,2);
 dev(c,560,1500,mix(1.75,3.3,sm(-.5,1.1,u)),t,.42,.8);
 double x=mix(330,560,cl(u/1.0));Tk k=h_gec(h_yuru(t),h_sasir(u-1.02),sm(.98,1.08,u));if(u<1){k.agiz=2;k.saskin=.25;k.bakx=u<.35?.8:-.9*sm(.35,.5,u);}else k.bakx=-.7;tkb(c,x,1700,1.45,t,k);f_ucusan(c,t,0,9);f_ortam(c,0x2a1a7a,.12);kam_kapat(c);}
/* 2 orman */
static void s2(C*c,double u,double t){kam_ac(c,560,1200,1.14,5,t);cairo_save(c);cairo_translate(c,-30*u,0);cairo_translate(c,540,960);cairo_scale(c,1.1,1.1);cairo_translate(c,-540,-960);m_resim(c,"orman-gece");cairo_restore(c);
 dev(c,430+50*u,1560,mix(3.4,4.3,sm(0,1.7,u)),t,.4,.82);f_ucusan(c,t,5,12);double x=mix(260,840,cl(u/1.7));ayaktoz(c,x,1700,t);Tk k=h_kos(t);if(u>.55&&u<1.05)k.bakx=-1;tkb(c,x,1700,1.4,t,k);f_hiz(c,t,.28);f_ortam(c,0x2a1a7a,.12);kam_kapat(c);}
/* 3 uçurum */
static void s3(C*c,double u,double t){kam_ac(c,560,1200,1.06+.1*sm(.5,1.6,u),0,t);cairo_save(c);cairo_translate(c,-135,-480);cairo_scale(c,1.25,1.25);m_resim(c,"ucurum-gece");cairo_restore(c);f_ucusan(c,t,1,26);
 {/* yolun bittiği yer */P*p=cairo_pattern_create_linear(0,1600,0,1920);st(p,0,0x55649f,1);st(p,.5,0x2b3a78,1);st(p,1,0x141a48,1);cairo_move_to(c,812,1560);cairo_line_to(c,790,1690);cairo_line_to(c,826,1745);cairo_line_to(c,780,1810);cairo_line_to(c,806,1930);cairo_line_to(c,1100,1930);cairo_line_to(c,1100,1560);cairo_close_path(c);cairo_save(c);cairo_clip(c);cairo_rectangle(c,700,1600,400,340);cairo_set_source(c,p);cairo_fill(c);for(int i=0;i<5;i++){ell(c,860+i*70+14*sin(t+i),1690+22*sin(i*2.),90,34);dol(c,0x8a97cf,.3);}cairo_restore(c);cairo_pattern_destroy(p);
  cairo_move_to(c,798,1640);cairo_line_to(c,790,1690);cairo_line_to(c,826,1745);cairo_line_to(c,780,1810);cairo_line_to(c,806,1930);ciz_(c,0x3a1f3f,1,16);cairo_move_to(c,788,1640);cairo_line_to(c,780,1690);cairo_line_to(c,814,1745);cairo_line_to(c,768,1810);cairo_line_to(c,794,1930);ciz_(c,0xc98a6a,.9,8);}
 dev(c,360,1600,mix(3.5,4.4,sm(0,1.5,u)),t,.42,.78);double x=mix(60,665,1-pow(1-cl(u/.65),2));Tk k=h_kos(t);if(u>.55){k=h_sasir(u-.55);k.lx=-160;k.rx=160;k.ly=-260+70*sin(t*22);k.ry=-260-70*sin(t*22);k.egil=.16*sin(t*8);k.bakx=u<1.05?.8:-.8;k.agiz=1;}else ayaktoz(c,x,1770,t);
 for(int i=0;i<6;i++){double q=u-.5-.05*i;if(q>0){circ(c,x+130+i*20+120*q,1755-(150+50*rnd(i))*q*2+900*q*q,10+7*rnd(i+4));dol(c,0x8a5a5a,cl(3*(1-q)));}}
 cairo_save(c);cairo_translate(c,x,1775);cairo_rotate(c,u>.55?.09*sin(t*8):.08);tkb(c,0,0,1.4,t,k);cairo_restore(c);f_ortam(c,0x2a1a7a,.12);kam_kapat(c);}
/* 4-6 çıkmaz duvar: tek yer, kamera dolaşır. Topkafa solda, civciv fenerin önünde sağda */
static void duvar(C*c,double x,double y,double z,double sars,double t,double u){kam_ac(c,x,y,z,sars,t);m_resim(c,"cikmaz-duvar");f_titrek(c,222,370,230,t,0xffa23a,1.6);
 double g=sm(3.05,3.5,u);
 cairo_save(c);cairo_move_to(c,0,0);cairo_line_to(c,1080,0);cairo_line_to(c,1080,1490);cairo_line_to(c,0,1490);cairo_close_path(c);cairo_clip(c);
 if(g<1)dev(c,mix(500,600,sm(1.35,1.75,u)),1500,3.3,t,.42*(1-g),.84*(1-g));
 if(g>0){glow(c,650,1050,760,0xff9a3a,.42*g);double b=mix(.5,1,back(g));Tk k=TK0;k.lx=-150;k.rx=150;k.ly=-330+30*sin(t*9);k.ry=-330-30*sin(t*9);k.bakx=1;k.egil=.05*sin(t*5);if(u>4.35)k=h_sasir(u-4.35);f_golgele_ac(c);tkb(c,650,1575,1.95*b,t,k);f_golgele_kapat(c,0x0d0626,.84*g);}
 cairo_restore(c);}
static void s4(C*c,double u,double t){double p=sm(1.35,1.75,u),q=sm(2.75,3.1,u);
 double cx=mix(mix(330,770,p),560,q),cy=mix(mix(1200,1590,p),1230,q),z=mix(mix(1.68+.05*u,2.3,p),1.1+.05*(u-3),q);
 duvar(c,cx,cy,z,u>3.05?9*exp(-5*(u-3.05)):0,t,u);
 double kc=sm(3.45,3.55,u),kos=u-3.75;e_fener(c,930,1710,.85,t);
 /* civciv */ double x=770,y=1712,sk=0,gg=.15+.15*sin(t*4),kn=.15;double ot=u-1.85;if(ot>0&&ot<.95){gg=fabs(sin(ot*10));kn=.5+.4*sin(ot*20);}if(kc>0){sk=kc;gg=1;kn=1;y-=70*sin(cl((u-3.45)/.28)*PI);}double yon=-1;if(kos>0){yon=1;x+=1500*kos*kos+260*kos;y-=30*fabs(sin(t*22));ayaktoz(c,x,1712,t);}
 e_civciv(c,x,y,yon*.62,t,gg,kn,sk);
 if(ot>0&&u<2.85)e_balon(c,690,1385,"CİK!","",58,1,cl(ot/.18));
 /* Topkafa */ Tk k=h_korku(t);double tx=330;if(u<1.3){k.agiz=2;k.bakx=.3+.6*sin(t*2.6);k.saskin=.9;}else if(u<3.0){k=h_gec(h_korku(t),h_sasir(u-1.75),sm(1.7,1.8,u));k.bakx=.9;k.baky=.5;}
 else if(u<3.75){k=h_salla(t);k.bakx=.9;k.baky=.3;}else if(u<4.35){k=h_bekle(t);k.agiz=2;k.bakx=.9;k.baky=0;k.saskin=.3;}else{k=h_sasir(u-4.35);k.bakx=.5;k.baky=-.9;}
 tkb(c,tx,1690,1.35,t,k);f_ucusan(c,t,1,22);f_ortam(c,0x2a1a7a,.1);kam_kapat(c);}
static struct{double bas;void(*ciz)(C*,double,double);int gec;}KUR[]={{0,s1,0},{1.8,s2,0},{3.4,s3,0},{5.0,s4,0}};
#define NS (int)(sizeof KUR/sizeof*KUR)
static void sahne(C*c,double t){int i=NS-1;while(i>0&&t<KUR[i].bas)i--;cairo_save(c);KUR[i].ciz(c,t-KUR[i].bas,t);cairo_restore(c);for(int j=1;j<NS;j++)if(KUR[j].gec)gecis(c,t-KUR[j].bas,KUR[j].gec);}
static struct{double a,b;const char*s;int h;}YAZ[]={{.0,1.7,"Arkamda biri var!",0xffffff},{1.95,3.3,"KAÇ! KAÇ!",0xffd93d},{3.8,4.95,"Yol bitti!",0xffffff},{5.1,6.5,"Köşeye sıkıştım!",0xffffff},{6.8,7.85,"Civciv mi?!",0xffd93d},{8.2,9.95,"Canavar benmişim!",0xffd93d}};
static void yazi(C*c,double t){for(int i=0;i<(int)(sizeof YAZ/sizeof*YAZ);i++)if(t>=YAZ[i].a&&t<YAZ[i].b)baslik(c,YAZ[i].s,340,120,YAZ[i].h,YAZ[i].a?cl((t-YAZ[i].a)/.25):1,1-sm(YAZ[i].b-.15,YAZ[i].b,t));}
static struct{double t;const char*s;int h;}KAP[]={{4.6,"Peşimde ne var?",0xffd93d},{6.2,"ARKANA BAKMA!",0xffffff}};
int main(int n,char**a){cairo_surface_t*s=cairo_image_surface_create(CAIRO_FORMAT_RGB24,W,H);C*c=cairo_create(s);char f[64];
 if(!strcmp(a[1],"still")){for(int i=2;i<n;i++){sahne(c,atof(a[i]));yazi(c,atof(a[i]));sprintf(f,"k%05.2f.png",atof(a[i]));cairo_surface_write_to_png(s,f);}return 0;}
 if(!strcmp(a[1],"cover")){for(int i=0;i<2;i++){sahne(c,KAP[i].t);baslik(c,KAP[i].s,340,150,KAP[i].h,1,1);sprintf(f,"kapak%d.png",i+1);cairo_surface_write_to_png(s,f);}return 0;}
 for(int i=atoi(a[1]);i<atoi(a[2]);i++){sahne(c,i/FPS);yazi(c,i/FPS);cairo_surface_flush(s);fwrite(cairo_image_surface_get_data(s),1,(size_t)W*H*4,stdout);}return 0;}
