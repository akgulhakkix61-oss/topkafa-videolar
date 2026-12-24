#include "lib.h"
#include "topkafa.h"
#include "mekan.h"
#include "esya.h"
#include "hareket.h"
#include "resim.h"
#include "klip.h"
#include "ekler.h"
#include "altyazi.h"
static void ell0(C*c,double x,double y,double a,double b){ell(c,x,y,fmax(a,.01),fmax(b,.01));}
#define ell(c,x,y,a,b) ell0(c,x,y,a,b)
#define SURE 65.0
#define TEN 0xf3c9a5
/* ---------- YENİ EŞYALAR ---------- */
/* ince belli çay bardağı, orta (x,y), boyu 110*s, duman 0/1 */
static void e_caybardagi(C*c,double x,double y,double s,double aci,double t,int duman){cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci);cairo_scale(c,s,s);
 ell(c,0,56,46,11);dol(c,0xffffff,1);ell(c,0,54,34,7);dol(c,0xe2453f,.8);
 for(int k=0;k<2;k++){double q=k?-34:-54,w=k?.86:1;cairo_move_to(c,-30*w,q);cairo_curve_to(c,-30*w,-12,-14*w,-8,-17*w,8);cairo_curve_to(c,-20*w,26,-27*w,30,-22*w,50);cairo_line_to(c,22*w,50);cairo_curve_to(c,27*w,30,20*w,26,17*w,8);cairo_curve_to(c,14*w,-8,30*w,-12,30*w,q);cairo_close_path(c);dol(c,k?0xc2410f:0xeaf6ff,k?1:.85);}
 ell(c,0,-34,25,6);dol(c,0xe8691f,1);cairo_move_to(c,-20,-40);cairo_curve_to(c,-20,-14,-8,-8,-10,6);ciz_(c,0xffffff,.7,5);
 if(duman)for(int i=-1;i<2;i+=2){cairo_move_to(c,i*10,-66);cairo_curve_to(c,i*10+14*sin(t*3+i),-86,i*10-14*sin(t*3+i),-100,i*10+8*sin(t*2),-122);ciz_(c,0xffffff,.65,7);}
 cairo_restore(c);}
/* yuvarlak çay tepsisi (bardaksız), orta (x,y), eni 300*s */
static void e_tepsi(C*c,double x,double y,double s,double aci){cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci);cairo_scale(c,s,s);ell(c,0,8,150,26);dol(c,0x8d93a6,1);ell(c,0,0,150,24);dol(c,0xd9dde8,1);ell(c,0,1,122,17);dol(c,0xb9bfce,1);cairo_restore(c);}
/* martı, kanat açıklığı 260*s; k -1..1 kanat; s eksi ise sola */
static void e_marti(C*c,double x,double y,double s,double k){cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,s,fabs(s));
 cairo_move_to(c,-10,-6);cairo_curve_to(c,-50,-60-50*k,-90,-60-40*k,-140,-20-90*k);cairo_curve_to(c,-90,-20-20*k,-60,10,-10,16);cairo_close_path(c);dol(c,0xb9c6d6,1);
 ell(c,0,4,62,24);dol(c,0xffffff,1);circ(c,58,-12,20);dol(c,0xffffff,1);double g[]={74,-16,104,-6,74,0};poly(c,3,g);dol(c,0xffa62b,1);circ(c,63,-17,4);dol(c,0x1b2230,1);double q[]={-52,0,-96,-8,-92,18};poly(c,3,q);dol(c,0xffffff,1);
 cairo_move_to(c,24,-6);cairo_curve_to(c,10,-70-50*k,40,-90-40*k,100,-60-90*k);cairo_curve_to(c,60,-30-20*k,40,10,-16,14);cairo_close_path(c);dol(c,0xe9f0f8,1);cairo_move_to(c,100,-60-90*k);cairo_line_to(c,74,-58-66*k);ciz_(c,0x4a566b,1,9);cairo_restore(c);}
/* sade yolcu. sac: 0 kısa 1 uzun 2 kel+bıyık 3 örtü 4 bere; yuz 0 gülen 1 şaşkın 2 düz; kol 0 iner 1 sağ yukarı 2 ikisi önde 3 ikisi havada. boyu 450*s, s eksi ise ayna */
static void e_yolcu(C*c,double x,double y,double s,double t,int ceket,int sac,int renk,int yuz,int kol){cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,s,fabs(s));golge(c,0,0,90);double n=2*sin(t*2.4+x);
 for(int i=-1;i<2;i+=2){rr(c,i*28-16,-100,32,92,6);dol(c,0x39425c,1);ell(c,i*32,-10,30,13);dol(c,0x1b2230,1);}
 if(sac==1){cairo_move_to(c,-70,-360);cairo_curve_to(c,-100,-250,-92,-210,-70,-205);cairo_line_to(c,70,-205);cairo_curve_to(c,92,-210,100,-250,70,-360);cairo_close_path(c);dol(c,renk,1);}
 cairo_translate(c,0,n);cairo_move_to(c,-50,-272);cairo_curve_to(c,-80,-260,-78,-150,-76,-84);cairo_line_to(c,76,-84);cairo_curve_to(c,78,-150,80,-260,50,-272);cairo_close_path(c);dol(c,ceket,1);cairo_move_to(c,0,-262);cairo_line_to(c,0,-86);ciz_(c,0,.2,4);
 for(int i=-1;i<2;i+=2){double hx,hy;if(kol==3){hx=i*100;hy=-380;}else if(kol==2){hx=i>0?120:70;hy=-215;}else if(kol==1&&i>0){hx=108;hy=-345;}else{hx=i*88;hy=-128;}cairo_move_to(c,i*56,-245);cairo_curve_to(c,i*(kol==2?66:98),-225,(hx+i*90)/2,(hy-190)/2-20,hx,hy);ciz_(c,ceket,1,34);cairo_move_to(c,i*56,-245);cairo_curve_to(c,i*(kol==2?66:98),-225,(hx+i*90)/2,(hy-190)/2-20,hx,hy);ciz_(c,0,.1,34);circ(c,hx,hy,18);dol(c,TEN,1);}
 circ(c,0,-338,70);dol(c,TEN,1);
 if(sac==3){cairo_new_path(c);cairo_arc(c,0,-338,80,PI*.92,PI*2.08);cairo_curve_to(c,84,-270,60,-250,0,-248);cairo_curve_to(c,-60,-250,-84,-270,-76,-318);cairo_close_path(c);ell(c,6,-330,50,56);cairo_set_fill_rule(c,CAIRO_FILL_RULE_EVEN_ODD);dol(c,renk,1);cairo_set_fill_rule(c,CAIRO_FILL_RULE_WINDING);}
 else if(sac==4){cairo_new_path(c);cairo_arc(c,0,-346,76,PI,2*PI);cairo_close_path(c);dol(c,renk,1);rr(c,-82,-362,164,28,14);dol(c,renk,1);rr(c,-82,-362,164,28,14);dol(c,0,.18);circ(c,0,-428,18);dol(c,0xffffff,1);}
 else if(sac==2){for(int i=-1;i<2;i+=2){cairo_move_to(c,8,-318);cairo_curve_to(c,8+i*10,-330,8+i*30,-326,8+i*36,-308);ciz_(c,renk,1,11);}for(int i=-1;i<2;i+=2){ell(c,i*66,-338,12,24);dol(c,renk,1);}}
 else{cairo_new_path(c);cairo_arc(c,0,-342,75,PI*.95,PI*2.02);cairo_curve_to(c,40,-392,-10,-392,-74,-330);cairo_close_path(c);dol(c,renk,1);}
 double b=fmod(t+rnd((int)fabs(x)),3)<.12?.15:1,e=yuz==1?1.35:1;for(int i=-1;i<2;i+=2){ell(c,8+i*24,-344,7*e,10*e*b);dol(c,0x1b2230,1);ell(c,8+i*40,-318,11,7);dol(c,0xe88b74,.55);}
 if(yuz==1){ell(c,8,-300,11,15);dol(c,0x7a2a2a,1);}else if(sac!=2){cairo_move_to(c,-8,-306);cairo_curve_to(c,0,yuz?-306:-294,16,yuz?-306:-294,24,-306);ciz_(c,0x1b2230,1,6);}
 cairo_restore(c);}
/* içinde bebek olan araba, tekerlek dibi (x,y), boyu 430*s. ag 0 mutlu 1 şaşkın 2 gülücük */
static void e_bebekarabasi(C*c,double x,double y,double s,double t,int ag){cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,s,s);golge(c,0,0,190);
 cairo_move_to(c,-120,-60);cairo_line_to(c,90,-170);cairo_move_to(c,120,-60);cairo_line_to(c,-90,-170);ciz_(c,0x8b93a8,1,14);cairo_move_to(c,150,-230);cairo_curve_to(c,190,-280,215,-320,250,-326);ciz_(c,0x8b93a8,1,16);rr(c,226,-346,60,30,15);dol(c,0x2b3350,1);
 /* tente */cairo_new_path(c);cairo_move_to(c,20,-230);cairo_arc(c,20,-230,176,PI*1.42,2*PI);cairo_close_path(c);dol(c,0xe8574f,1);for(int i=1;i<3;i++){double q=PI*(1.42+i*.19);cairo_move_to(c,20,-230);cairo_line_to(c,20+176*cos(q),-230+176*sin(q));ciz_(c,0xb93a34,1,6);}
 /* bebek */double z=5*sin(t*4);circ(c,-46,-286+z*.4,70);dol(c,TEN,1);cairo_new_path(c);cairo_arc(c,-46,-294+z*.4,74,PI*.98,PI*2.02);cairo_close_path(c);dol(c,0xffd76a,1);circ(c,-46,-372+z*.4,17);dol(c,0xffffff,1);
 for(int i=-1;i<2;i+=2){ell(c,-48+i*25,-280+z*.4,ag==1?11:8,ag==1?15:11);dol(c,0x1b2230,1);circ(c,-45+i*25,-285+z*.4,3.5);dol(c,0xffffff,1);ell(c,-48+i*43,-262+z*.4,13,8);dol(c,0xef8f86,.7);}
 if(ag==1){ell(c,-48,-246+z*.4,9,11);dol(c,0x7a2a2a,1);}else{cairo_new_path(c);cairo_arc(c,-48,-258+z*.4,ag==2?19:14,.05,PI-.05);cairo_close_path(c);dol(c,0x7a2a2a,1);}
 /* tekne */cairo_move_to(c,-180,-238);cairo_line_to(c,196,-238);cairo_curve_to(c,190,-130,110,-108,0,-108);cairo_curve_to(c,-110,-108,-176,-130,-180,-238);cairo_close_path(c);dol(c,0xff6f61,1);rr(c,-188,-252,392,28,14);dol(c,0xffe1c9,1);for(int i=0;i<5;i++){circ(c,-110+i*56,-178+(i%2)*22,10);dol(c,0xffffff,.8);}
 for(int i=-1;i<2;i+=2){circ(c,-112+i*22,-238,17);dol(c,TEN,1);}
 for(int i=-1;i<2;i+=2){circ(c,i*112,-44,44);dol(c,0x2b3350,1);circ(c,i*112,-44,27);dol(c,0xe7ebf5,1);circ(c,i*112,-44,8);dol(c,0x2b3350,1);}cairo_restore(c);}
/* vapur açık güvertesi: gün batımına yakın deniz, şehir silueti, korkuluk. kay: sağa kayma (paralaks), al: deniz dalgası yüksekliği. Güverte y 1190'da başlar */
static void m_vapur(C*c,double t,double kay,double al){cairo_rectangle(c,-200,-200,W+400,1200);fillv(c,-100,860,0x3f8fd8,0xffe0ad);glow(c,300-kay*.05,640,420,0xffc566,.5);circ(c,300-kay*.05,640,70);dol(c,0xfff3c9,1);
 for(int i=0;i<4;i++)bulut(c,fmod(rnd(i+3)*1700+t*9-kay*.06+4000,1700)-300,300+i*105,.7+.3*rnd(i),0xffffff,.8);
 cairo_save(c);cairo_translate(c,-fmod(kay*.14+20000,1400),0);for(int r=0;r<3;r++){double X=r*1400;cairo_move_to(c,X-10,850);for(int i=0;i<=20;i++)cairo_line_to(c,X+i*70,770-26*sin(i*PI/10)-16*sin(i*PI/2.5));cairo_line_to(c,X+1410,850);cairo_close_path(c);dol(c,0x8a86b8,1);
  for(int i=0;i<17;i++){double w=44+30*rnd(i),h=40+70*rnd(i+20);cairo_rectangle(c,X+i*82,850-h,w,h);dol(c,i%2?0x6f6aa3:0x7a75ad,1);for(int j=0;j<3;j++){cairo_rectangle(c,X+i*82+9+(j%2)*18,850-h+12+j*14,8,8);dol(c,0xffdf9a,.8);}}
  /* kule */cairo_rectangle(c,X+640,650,46,200);dol(c,0x5d5890,1);double p[]={X+628,656,X+663,575,X+698,656};poly(c,3,p);dol(c,0x4c4780,1);}cairo_restore(c);
 cairo_rectangle(c,-200,845,W+400,400);fillv(c,845,1200,0x2f8fc4,0x15598f);
 for(int r=0;r<5;r++){double y=880+r*62;cairo_move_to(c,-60,y+90);for(int x=-60;x<=W+60;x+=30)cairo_line_to(c,x,y+(9+r*3+al*(16+10*r))*sin((x+kay*(.2+.1*r))*.011*(1.3-r*.1)+t*(1.4+.2*r)+r*1.7));cairo_line_to(c,W+60,y+90);cairo_close_path(c);dol(c,r%2?0x2478b0:0x1f6ca3,.75);}
 for(int i=0;i<16;i++){double x=fmod(rnd(i)*1300-kay*.3+13000,1300)-100,y=880+rnd(i+9)*270;cairo_move_to(c,x,y);cairo_line_to(c,x+40+40*rnd(i+4),y);ciz_(c,0xffffff,.35+.25*sin(t*2+i),5);}
 /* güverte */cairo_rectangle(c,-200,1190,W+400,H);fillv(c,1190,H,0xc98d55,0x8a5a34);for(int i=0;i<7;i++){double y=1190+pow(i/6.,1.5)*760;cairo_move_to(c,-200,y);cairo_line_to(c,W+200,y);ciz_(c,0x5e3b20,.35,5);for(int j=0;j<6;j++){double x=fmod(j*330+(i%2)*165-kay+33000,1980)-300;cairo_move_to(c,x,y);cairo_line_to(c,x-10,y+90);ciz_(c,0x5e3b20,.3,4);}}
 /* korkuluk */for(int i=0;i<10;i++){double x=fmod(i*180-kay+36000,1800)-300;rr(c,x-9,960,18,236,6);dol(c,0xf4f6fb,1);}for(int i=0;i<3;i++){rr(c,-200,950+i*76,W+400,i?12:26,6);dol(c,i?0xdfe5f0:0xffffff,1);}rr(c,-200,1180,W+400,24,6);dol(c,0xe9edf5,1);
 /* can simidi */double cx=fmod(560-kay+36000,1800)-300;circ(c,cx,1080,62);ciz_(c,0xffffff,1,34);for(int i=0;i<4;i++){cairo_new_path(c);cairo_arc(c,cx,1080,62,i*PI/2+.4,i*PI/2+1.1);cairo_set_line_cap(c,CAIRO_LINE_CAP_BUTT);col(c,0xe8453c,1);cairo_set_line_width(c,34);cairo_stroke(c);}
 }
/* üst tente ve direkler: kişilerden önce ya da sonra çizilebilir */
static void m_vapurust(C*c,double t,double kay){for(int i=0;i<3;i++){double x=fmod(i*900+450-kay*1.0+36000,2700)-500;rr(c,x-20,100,40,1100,8);dol(c,0xf4f6fb,1);rr(c,x+6,100,14,1100,6);dol(c,0xb9c3d6,1);}cairo_rectangle(c,-200,-200,W+400,360);fillv(c,-100,160,0xdfe5f0,0xffffff);cairo_rectangle(c,-200,150,W+400,26);dol(c,0x2b5fa8,1);
 for(int i=0;i<8;i++){double x=fmod(i*220-kay+36000,1760)-300;circ(c,x,210+4*sin(t*2+i),20);dol(c,0xffe9a8,1);glow(c,x,210,70,0xffd27a,.35);}}
/* ---------- HİKÂYE DÜNYASI ---------- */
/* p: tepsinin düşüşü 0 çaycının elinde .. 1 arabanın üstünde. Dünya konumları: çaycı 130, araba 820, Topkafa -420, anne -1120, telefon -1330 */
#define DON .62
static const double BX[5]={-92,-46,0,46,92};
static void tepsili(C*c,double x,double y,double aci,double p,double t){/* p: dağılma */
 e_tepsi(c,x,y,1,aci);for(int i=0;i<5;i++){double r=BX[i],a=aci+p*(1.1+.7*rnd(i))*(i%2?1:.7),X=x+r*cos(aci)+p*(60+75*i),Y=y+r*sin(aci)-56-p*(150-20*i)+p*p*(120+30*rnd(i+3));e_caybardagi(c,X,Y,.92,a,t,p<.1);
  if(p>.15)for(int j=0;j<4;j++){double q=.35+.3*j;ell(c,X+(40+34*j)*p+10,Y-50*p-14*j*p+70*p*q*q,(17-3*j)*p+3,(13-2*j)*p+3);dol(c,j%2?0xe8691f:0xc2410f,1);}}}
static void kalabalik(C*c,double t,int sas){static const struct{double x,s;int k,sc,r;}Y[]={{-1700,1.,0x3f7f6a,0,0x3a2a22},{-1510,.95,0xc9762f,4,0x2f6fb5},{-840,1.02,0x2f6fb5,2,0x5b5148},{-650,.93,0xd69a2d,3,0x3f8f7a},{-190,1.,0x7a4a9c,0,0x7a3b1d},{-30,.92,0x3f8f6a,3,0xd1577a},{330,.98,0xb5503f,4,0x34507f},{500,1.03,0x47618f,0,0x1f1a18},{1080,1.,0x8a6a3f,2,0x4a423c},{1260,.95,0x3a7f8f,1,0x2a1c16}};
 for(int i=0;i<10;i++)e_yolcu(c,Y[i].x,1238,(i%2?-1:1)*Y[i].s*.94,t,Y[i].k,Y[i].sc,Y[i].r,sas?1:(i%3==0?2:0),sas?(i%3==1?3:0):0);}
/* kay: ekran = dünya - kay */
static void dunya(C*c,double t,double kay,double p,int sas,double al,int tel,int anne){m_vapur(c,t,kay,al);
 cairo_save(c);cairo_translate(c,-kay,0);for(int i=0;i<9;i++){if(i==5||i==6)continue;double X=-1700+i*370+(i%2)*60;e_marti(c,X+t*26*(i%2?1:-1),430+150*rnd(i+2)+18*sin(t+i),(i%2?1:-1)*(.8+.4*rnd(i)),sin(t*7+i*2));}cairo_restore(c);
 m_vapurust(c,t,kay);cairo_save(c);cairo_translate(c,-kay,0);
 if(tel)e_telefon(c,-1330,1000+(tel>1?0:0),.42,0x5aa9ff,.5);
 kalabalik(c,t,sas);if(anne)e_yolcu(c,-1080,1262,-1.12,t,0x8b3fa8,1,0x5a2d1a,0,0);
 cairo_restore(c);}
static void onplan(C*c,double t,double kay,double p,int sas,int ag){cairo_save(c);cairo_translate(c,-kay,0);e_yolcu(c,120,1290,1.12,t,0xf4f6fb,2,0x3a2a22,sas?1:0,p>.02?3:1);rr(c,64,1120,112,66,8);dol(c,0xb93a34,1);
 e_bebekarabasi(c,830,1296,1.0,t,ag);double x=mix(262,520,p),y=mix(880,640,sin(p*2.2))+p*p*170;tepsili(c,x,y,p*.75+(p<.02?.05*sin(t*5):0),p,t);cairo_restore(c);}
/* zaman durdu: renkler solar, mavi ışık */
static void f_dondu(C*c,double k,double t){if(k<=0)return;cairo_save(c);cairo_rectangle(c,-300,-300,W+600,H+600);cairo_set_operator(c,CAIRO_OPERATOR_HSL_SATURATION);cairo_set_source_rgba(c,.5,.5,.5,.72*k);cairo_fill_preserve(c);cairo_set_operator(c,CAIRO_OPERATOR_OVERLAY);col(c,0x6fb4ff,.5*k);cairo_fill(c);cairo_restore(c);for(int i=0;i<34;i++){double x=rnd(i)*W,y=200+rnd(i+31)*1500,r=4+6*rnd(i+60);cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,PI/4);cairo_rectangle(c,-r/2,-r/2,r,r);dol(c,0xffffff,k*(.35+.25*sin(t*1.5+i)));cairo_restore(c);}}
/* göğüs saati: (x,y) orta, r yarıçap, n sayı, f 0..1 saniyenin geçen kısmı */
static void saat(C*c,double x,double y,double r,int n,double f){glow(c,x,y,r*2.3,0xffb347,.6);circ(c,x,y,r);dol(c,0x1b1330,1);circ(c,x,y,r);ciz_(c,0xffd23f,1,r*.1);cairo_new_path(c);cairo_arc(c,x,y,r*.82,-PI/2,-PI/2+2*PI*(1-f));ciz_(c,0xff5a4a,1,r*.12);char b[8];sprintf(b,"%d",n);double k=1+.35*exp(-9*f);txt(c,b,x,y,r*1.05,0xffffff,k,1);}
/* tablet ekranlı telefon: mesaj dalgası */
static void sesmesaj(C*c,double x,double y,double s,double aci,double t){s=fmax(s,.01);e_telefon(c,x,y,s,0x2b57b8,aci);cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci);cairo_scale(c,s,s);yaz(c,"Annem",0,-420,46,0xffffff,1);circ(c,0,-318,44);dol(c,0xffffff,1);double p[]={-13,-340,-13,-296,25,-318};poly(c,3,p);dol(c,0xd63a5a,1);for(int i=0;i<13;i++){double h=14+34*fabs(sin(i*1.3+t*5));rr(c,-93+i*15,-200-h/2,9,h,4);dol(c,0xffe9a8,1);}yaz(c,"0:38",0,-120,34,0xffffff,.9);cairo_restore(c);}
#define TD 7.3
static double dalga(double u){return u<0?0:exp(-1.1*u)*sin(u*4.6)*.09;}
/* ---------- SAHNELER ---------- */
/* 0-2.6 kalabalık, çaycı tepsiyle sallanarak geçer */
static void s1(C*c,double u,double t){if(u<1.35){double z=1.02+.05*u;kam_ac(c,540,900,z,0,t);dunya(c,t,-960,0,0,0,0,0);Tk k=h_gec(h_bekle(t),h_sasir(u-.5),sm(.45,.6,u)*.7);k.zipla=0;k.baky=-1;k.bakx=mix(-.9,.9,u/1.35);k.egil=.05*sin(t*3);double X=mix(120,860,u/1.35);cairo_move_to(c,X-330,1330);cairo_curve_to(c,X-260,1100,X-120,900,X-10,640);ciz_(c,0xf4f6fb,1,80);circ(c,X,560,44);dol(c,TEN,1);tepsili(c,X,520,.08*sin(t*7),0,t);topkafa(c,540,1500,1.65,t,k);e_yolcu(c,120,1470,1.45,t,0xb5503f,4,0x34507f,2,0);e_yolcu(c,985,1470,-1.45,t,0x3f8f6a,3,0xd1577a,0,0);kam_kapat(c);return;}double kay=mix(-40,60,sm(0,2.6,u));kam_ac(c,430,960,1.16-.1*sm(0,1.2,u),0,t);dunya(c,t,kay,0,0,0,0,0);onplan(c,t,kay,0,0,u>1?2:0);kam_kapat(c);}
/* 2.6-5.1 dalga vurur: Topkafa cebinden telefon fırlar */
static void s2(C*c,double u,double t){double kay=-960;cairo_save(c);cairo_translate(c,540,1200);cairo_rotate(c,dalga(u-.25));cairo_scale(c,1.14,1.14);cairo_translate(c,-540,-1200);dunya(c,t,kay,0,u>.4,1.6*exp(-.7*fabs(u-.6)),0,0);Tk k=h_gec(h_bekle(t),h_sasir(u-.35),sm(.3,.45,u));k.gozluk=0;double x=540+70*sin(u*3)*exp(-u*.4)*(u>.3);topkafa(c,x,1300,1.16,t,k);
 if(u>.5){double v=u-.5;cairo_save(c);double X=x+70-330*v,Y=1110-620*v+420*v*v;e_telefon(c,X,Y,.24,0x5aa9ff,-9*v);cairo_restore(c);}
 double w=u-.2;if(w>0)for(int i=0;i<60;i++){double q=-PI/2+(rnd(i)-.35)*1.5,v=900+900*rnd(i+70);double X=-40+240*rnd(i+5)+cos(q)*v*w*.8,Y=1150+sin(q)*v*w+950*w*w;circ(c,X,Y,8+16*rnd(i+9));dol(c,i%3?0xdff3ff:0x7cc4ec,.9*(1-sm(1.4,2.2,w)));}
 double d=sm(.05,.4,u)*(1-sm(.6,1.4,u));if(d>0){cairo_move_to(c,-100,1210);for(int i=0;i<=8;i++)cairo_line_to(c,-100+i*70,1210-d*(620-i*78)+24*sin(i*2+t*6));cairo_line_to(c,520,1210);cairo_close_path(c);dol(c,0x4fb0e0,.92);for(int i=0;i<8;i++){circ(c,-100+i*70,1210-d*(620-i*78),46);dol(c,0xffffff,.95);}}cairo_restore(c);}
/* 5.1-8.75 tepsi bebeğe devrilir */
static void s3(C*c,double u,double t){double p=DON*(1-pow(1-cl((u-.35)/2.9),2));double z=1.04+.28*sm(1.2,3.4,u);kam_ac(c,680,900,z,u>.3?5*exp(-u):0,t);dunya(c,t*(1-.6*cl(u/3)),60,p,1,.7,0,0);onplan(c,t,60,p,1,u>1.1?1:0);kam_kapat(c);}
/* 8.75-11.7 yüz: gözünü kapatır (kapak), açar */
static void s4(C*c,double u,double t){double z=1+.12*sm(0,1.2,u);kam_ac(c,540,900,z,4*(u<1.5),t);double don=u>1.7;dunya(c,don?TD:t,-960,DON,1,.5,0,0);if(don)f_dondu(c,1,t);Tk k=u<1.75?h_korku(t):h_gec(h_korku(t),h_sasir(u-1.9),sm(1.85,2,u));topkafa(c,540,1830,2.25,2.0,k);
 /* elleriyle göz kapama */double e=sm(.25,.6,u)*(1-sm(1.55,1.85,u));for(int i=-1;i<2;i+=2){double X=540+i*mix(210,100,e),Y=mix(1400,955,e);if(e>.01){cairo_move_to(c,540+i*165,1345);cairo_curve_to(c,540+i*340,1330,540+i*330,1080,X+i*20,Y+30);ciz_(c,TK_CEKET,1,96);circ(c,X,Y,66);dol(c,TK_KREM,1);circ(c,X,Y,66);ciz_(c,TK_GOLGE,1,6);}}
 kam_kapat(c);double q=sm(.7,.95,u)*(1-sm(1.5,1.8,u));if(q>0){for(int i=0;i<2;i++){cairo_rectangle(c,0,i?H-H*.5*q:0,W,H*.5*q+2);dol(c,0x0a0a18,1);}}if(u>1.62)f_flas(c,u-1.62);}
/* 11.7-13.85 donmuş dünya geniş */
static void s5(C*c,double u,double t){kam_ac(c,560,820,1.22-.2*sm(0,1.8,u),0,t);dunya(c,TD,60,DON,1,.7,0,0);onplan(c,TD,60,DON,1,1);kam_kapat(c);f_dondu(c,1,t);f_flas(c,u);}
/* 13.85-15.8 martılar, 15.8-17.75 çaylar */
static void s6(C*c,double u,double t){m_vapur(c,TD,-900,0);cairo_save(c);cairo_translate(c,540,1300);cairo_scale(c,1.2,1.2);cairo_translate(c,-540,-1500+30*u);cairo_restore(c);cairo_rectangle(c,0,0,W,H);fillv(c,0,1500,0x3f8fd8,0xffe0ad);for(int i=0;i<4;i++)bulut(c,150+i*270,520+190*(i%2)-10*u,1.2,0xffffff,.85);double z=1+.05*u;cairo_save(c);cairo_translate(c,540,800);cairo_scale(c,z,z);cairo_translate(c,-540,-800);e_marti(c,250,960,-1.7,-.5);e_marti(c,800,480,1.5,.9);e_marti(c,200,430,1.1,.2);cairo_restore(c);f_dondu(c,1,t);
 Tk k=h_bekle(t);k.saskin=.6;k.agiz=1;k.baky=-1;k.bakx=mix(-.9,.7,sm(.4,1.4,u));topkafa(c,690,1650,1.5,t,k);}
static void s6b(C*c,double u,double t){double z=1.08+.12*u;cairo_rectangle(c,0,0,W,H);cairo_save(c);kam_ac(c,560,860,1.7,0,t);dunya(c,TD,60,DON,1,.7,0,0);kam_kapat(c);cairo_restore(c);cairo_save(c);cairo_translate(c,540,820);cairo_scale(c,z,z);cairo_translate(c,-540,-820);
 static const double P[4][4]={{250,560,-.7,1.9},{590,470,.5,2.1},{850,720,1.3,1.8},{690,1040,-1.2,2.0}};for(int i=0;i<4;i++){e_caybardagi(c,P[i][0],P[i][1],P[i][3],P[i][2],TD,0);for(int j=0;j<7;j++){double q=P[i][2]-PI/2+(rnd(i*9+j)-.5)*.9,r=150+j*36;ell(c,P[i][0]+r*cos(q),P[i][1]+r*sin(q)+j*j*2,26-3*j,22-2.6*j);dol(c,j%2?0xe8691f:0xc2410f,1);circ(c,P[i][0]+r*cos(q)-6,P[i][1]+r*sin(q)+j*j*2-6,5);dol(c,0xffffff,.8);}}cairo_restore(c);f_dondu(c,.6,t);
 Tk k=h_sasir(1);k.bakx=.6;k.baky=-.6;k.agiz=1;k.lx=-112;k.ly=-140;k.rx=125;k.ry=-300-8*sin(t*3);topkafa(c,250,1640,1.3,t,k);}
/* 17.75-20.15 dünya klibi */
static void s7(C*c,double u,double t){m_klip(c,"dunya",u);shadow(c,215,1650,150,26);Tk k=h_gec(h_dusun(t),h_sasir(u-1.2),sm(1.1,1.25,u));k.baky=-.8;k.bakx=.8;topkafa(c,215,1640,1.12,t,k);}
/* 20.15-23.3 donmuş kalabalığın arasında yürür */
static void s8(C*c,double u,double t){double kay=mix(-1250,-560,sm(0,3.3,u));kam_ac(c,540,900,1.12,0,t);dunya(c,TD,kay,DON,1,.5,0,0);kam_kapat(c);f_dondu(c,1,t);Tk k=u<1.7?h_yuru(t):h_gec(h_yuru(t),h_goster(u-1.8,1),sm(1.7,1.9,u));if(u>.5&&u<1.5)k.bakx=sin(u*7);k.agiz=u<1.7?2:1;k.saskin=.35;kam_ac(c,540,900,1.12,0,t);topkafa(c,540,1310,1.2,t,k);kam_kapat(c);}
/* 23.3-25.85 koşar */
static void s9(C*c,double u,double t){double kay=mix(-640,-120,cl(u/2.5));kam_ac(c,540,900,1.05,4,t);dunya(c,TD,kay,DON,1,.7,0,0);onplan(c,TD,kay,DON,1,1);f_dondu(c,1,t);f_hiz(c,t,.6);topkafa(c,330,1310,1.2,t,h_kos(t));kam_kapat(c);}
/* 25.85-29.1 telefon denize düşmek üzere */

static void s10(C*c,double u,double t){double z=1.02+.3*sm(.5,2.8,u);cairo_save(c);kam_ac(c,420,860,z,u<.6?8*(1-u/.6):0,t);m_vapur(c,TD,-1500,.4);m_vapurust(c,TD,-1500);e_yolcu(c,900,1268,-1.18,TD,0x8b3fa8,1,0x5a2d1a,2,0);kam_kapat(c);f_dondu(c,1,t);kam_ac(c,420,860,z,0,t);glow(c,400,760,330,0xffd27a,.55);e_telefon(c,430,900,.62,0x5aa9ff,.45);cairo_save(c);cairo_translate(c,430,900);cairo_rotate(c,.45);cairo_scale(c,.62,.62);yaz(c,"Annem",0,-330,52,0xffffff,1);circ(c,0,-220,38);dol(c,0xffffff,1);double p[]={-11,-240,-11,-200,22,-220};poly(c,3,p);dol(c,0xd63a5a,1);cairo_restore(c);
 for(int i=0;i<3;i++){cairo_move_to(c,470+i*50,520-i*10);cairo_line_to(c,500+i*50,430-i*10);ciz_(c,0xffffff,.8,9);}
 kam_kapat(c);cairo_restore(c);if(u<1.15){/* önce Topkafa görür */double kay=-420;kam_ac(c,540,700,1.35,9*exp(-3*u),t);dunya(c,TD,kay,DON,1,.7,0,0);f_dondu(c,1,t);Tk k=h_gec(h_kos(t),h_sasir(u-.15),sm(.1,.2,u));k.bakx=u>.2?-1:1;topkafa(c,540,1420,1.7,t,k);d_sok(c,540,1420-367*1.7,129*1.7,u-.25);kam_kapat(c);}}
/* 29.1-31.0 telefon klibi, 31-33.3 parça klibi */
static void s11(C*c,double u,double t){m_klip(c,"telefon",u);shadow(c,205,1650,150,26);Tk k=h_uzgun(t);k.baky=-.5;k.bakx=.8;if(u>1){k.rx=150;k.ry=-290;}topkafa(c,205,1640,1.12,t,k);}
static void s11b(C*c,double u,double t){m_klip(c,"parca",u);shadow(c,205,1650,150,26);Tk k=h_korku(t);k.baky=-.7;k.bakx=.8;k.agiz=4;topkafa(c,205,1640,1.12,t,k);}
/* 33.3-37.65 göğüste saat */
static void s12(C*c,double u,double t){double z=1+.1*sm(0,.5,u)+.12*sm(2.6,4.3,u);kam_ac(c,540,950,z,u>2.7?5:0,t);dunya(c,TD,-420,DON,1,.7,0,0);kam_kapat(c);f_dondu(c,1,t);kam_ac(c,540,950,z,u>2.7?5:0,t);double s=2.05,y=1470;Tk k=u<.5?h_uzgun(t):h_sasir(u-.5);k.baky=u>.5?1:.3;k.zipla=0;k.lx=-150;k.ly=-215;k.rx=150;k.ry=-215;topkafa(c,540,y,s,2.0,k);
 double g=back(cl((u-.55)/.35));if(u>.55){int n=u<2.75?5:u<3.45?4:3;double f=u<2.75?cl((u-.55)/2.2):u<3.45?(u-2.75)/.7:(u-3.45)/.9;saat(c,540,y-160*s,fmax(1,105*g),n,cl(f));}kam_kapat(c);}
/* 37.65-40.55 hologram */
static void s13(C*c,double u,double t){m_klip(c,"hologram",u);shadow(c,215,1650,150,26);Tk k=h_dusun(t);k.agiz=1;k.saskin=.5;k.baky=-.6;k.bakx=sin(u*3.2);topkafa(c,215,1640,1.12,t,k);saat(c,215,1640-150*1.12,44,3-(u>1.6),fmod(u,1.6)/1.6);}
/* 40.55-41.75 karar: solda telefon, sağda bebek */
static void s14(C*c,double u,double t){kam_ac(c,540,900,1.05+.05*u,3,t);dunya(c,TD,-420,DON,1,.7,0,0);kam_kapat(c);f_dondu(c,1,t);double a=u<.55?1:.35,b=u<.55?.35:1;
 for(int i=0;i<2;i++){double k=i?b:a,x=i?810:270;cairo_save(c);cairo_translate(c,x,560);cairo_scale(c,.9+.14*k,.9+.14*k);circ(c,0,0,205);dol(c,i?0xffe1c9:0x2478b0,1);circ(c,0,0,205);ciz_(c,0xffd23f,k,14);if(i)e_bebekarabasi(c,-14,165,.72,t,1);else e_telefon(c,-40,130,.55,0x5aa9ff,.3);cairo_restore(c);}
 Tk k=h_korku(t);k.bakx=u<.55?-1:1;k.agiz=2;topkafa(c,540,1640,1.75,t,k);saat(c,540,1640-160*1.75,80,1,cl(u/1.2));d_karar(c,540,900,860,.8);}
/* 41.75-45.4 tepsiyi iter, zaman akar */
static void s15(C*c,double u,double t){double T=2.05,v=u-T;double kay=60;int don=v<0;double tt=don?TD:TD+v;double sars=don?0:12*exp(-3*v);kam_ac(c,520,900,1.08+.1*sm(.6,1.9,u)-.1*sm(0,.5,v),sars,t);dunya(c,tt,kay,DON,1,.7,0,0);
 cairo_save(c);cairo_translate(c,-kay,0);e_yolcu(c,120,1290,1.12,tt,0xf4f6fb,2,0x3a2a22,1,3);rr(c,64,1120,112,66,8);dol(c,0xb93a34,1);e_bebekarabasi(c,900,1296,1.0,tt,1);cairo_restore(c);if(don)f_dondu(c,1,t);
 double g=sm(1.0,1.9,u);/* itme */double x=mix(590,430,g),y=760+20*g,ac=mix(.46,-.5,g);if(!don){x-=520*v;y+=-260*v+900*v*v;ac-=3.2*v;}
 double tx=mix(-140,690,sm(0,.95,u));Tk k;if(u<.95)k=h_kos(t);else{k=TK0;k.bakx=-1;k.agiz=u<T?2:3;k.egil=-.12*g;k.lx=mix(-160,-215,g);k.ly=-330;k.rx=mix(-20,-150,g);k.ry=-300;k.basik=.2*sin(u*30)*(u<1.9);}if(y<1500||don){}
 topkafa(c,tx,1310,1.2,t,k);
 e_tepsi(c,x,y,1,ac);for(int i=0;i<5;i++){double q=DON,X=x+BX[i]*.9+(1-g)*(40+46*i)*q*1.2-g*(i*38+20),Y=y-70-q*(120-18*i);double a=mix(1,-1,g)*(.5+.35*i);if(!don){X-=(120+90*i)*v;Y+=-120*v+500*v*v;a-=4*v;}e_caybardagi(c,X,Y,.92,a,t,0);for(int j=0;j<3;j++){ell(c,X+mix(1,-1,g)*(40+26*j),Y-30+j*j*7,15-3*j,12-2*j);dol(c,j%2?0xe8691f:0xc2410f,1);}}
 if(u<1.9)saat(c,tx,1310-160*1.2,50,1,cl(u/1.9));if(v>0){f_patlama(c,540,800,v,700,0xffd93d);}kam_kapat(c);if(v>0)f_flas(c,v+.08);}
/* 45.4-48.5 çaylar boş güverteye */
static void s16(C*c,double u,double t){kam_ac(c,540,960,1.02+.06*u,u>.45?14*exp(-4*(u-.45)):0,t);dunya(c,t,-300,0,1,.4,0,0);double q=sm(.35,1.1,u);
 ell(c,400,1240,330*q,44*q);dol(c,0xb4470f,.85);ell(c,330,1232,120*q,14*q);dol(c,0xffb27a,.6);
 for(int i=0;i<5;i++){double l=.45,f=cl(u/l),X=mix(760,130+i*135,f)-(u>l?20*(1-exp(-3*(u-l)))*(i-2):0),Y=mix(420-60*i,1200+16*(i%2),f*f),a=u<l?-6*u:-1.57+(i%2)*3.14+.2*exp(-3*(u-l))*sin(u*20);if(u>l)Y-=70*fabs(sin((u-l)*7))*exp(-3*(u-l));e_caybardagi(c,X,Y,.95,a,t,0);}
 {double f=cl(u/.6),X=mix(800,640,f),Y=mix(380,1225,f*f);if(u>.6)Y-=120*fabs(sin((u-.6)*6))*exp(-2.2*(u-.6));e_tepsi(c,X,Y,1,u<.6?-5*u:.3*sin(u*18)*exp(-2*(u-.6)));}
 for(int i=0;i<34;i++){double w=u-.45,v=300+500*rnd(i),g=-PI/2+(rnd(i+7)-.5)*2.6;if(w>0&&w<1.1){circ(c,400+260*(rnd(i+3)-.5)+cos(g)*v*w,1220+sin(g)*v*w+900*w*w,6+9*rnd(i+4));dol(c,i%2?0xe8691f:0xc2410f,1-w/1.1);}}
 for(int i=0;i<3;i++)f_titrek(c,260+i*140,1130-40*i,120,t,0xffffff,1);
 Tk k=u<1.1?h_sasir(u):h_gec(h_sasir(1),h_yorul(t),sm(1.1,1.4,u));k.bakx=-.8;topkafa(c,850,1312,1.18,t,k);kam_kapat(c);}
/* 48.5-51.8 denize bakar, telefon yok */
static void s17(C*c,double u,double t){double z=1.02+.1*sm(1,3.2,u);kam_ac(c,450,860,z,0,t);m_vapur(c,t,-1500,.4);m_vapurust(c,t,-1500);if(u>.7)for(int i=0;i<3;i++){double f=fmod((u-.7)*.5+i/3.,1);ell(c,330,900,190*f,34*f);ciz_(c,0xffffff,.8*(1-f),7);}
 double x=mix(1120,760,sm(0,.7,u));Tk k=u<.7?h_kos(t):h_gec(h_sasir(u-.7),h_uzgun(t),sm(1.5,1.8,u));k.bakx=-1;if(u>.7&&u<1.6){k.lx=-190;k.ly=-215;}if(u>1.6)k.baky=.5;topkafa(c,x,1420,1.65,t,k);if(u>1.7){d_balon(c,300,470,330,330,640,760,u-1.7);if(u>1.9){e_telefon(c,290,590,.45,0x5aa9ff,.1);cairo_move_to(c,190,360);cairo_line_to(c,410,580);ciz_(c,0xe2322b,sm(1.95,2.1,u),22);}}kam_kapat(c);f_ortam(c,0x2a1a7a,.1*sm(1.5,2.5,u));}
/* 51.8-54.1 omzuna dokunan el */
static void s18(C*c,double u,double t){kam_ac(c,540,900,1+.1*sm(.4,1.2,u),0,t);m_vapur(c,t,-1500,.3);m_vapurust(c,t,-1500);Tk k=u<.75?h_uzgun(t):h_sasir(u-.8);k.bakx=u<.8?-.6:1;k.zipla*=.4;k.rx=112;k.ry=-140;if(u>.8){k.lx=-130;k.ly=-200;}topkafa(c,470,1650,1.9,t,k);double g=back(cl((u-.35)/.4)),X=mix(1250,628,g),Y=1212+(u<.8?0:6*sin(t*9));if(u>.35){cairo_move_to(c,1300,1330);cairo_curve_to(c,1000,1180,900,1130,X+50,Y-8);ciz_(c,0x8b3fa8,1,104);circ(c,X+20,Y,56);dol(c,TEN,1);for(int i=0;i<4;i++){cairo_move_to(c,X+6,Y-34+i*23);cairo_line_to(c,X-46,Y-28+i*22);ciz_(c,TEN,1,24);}for(int i=0;i<3;i++){cairo_move_to(c,X-40,Y-17+i*22);cairo_line_to(c,X-6,Y-21+i*22);ciz_(c,0xd9a27c,1,4);}}kam_kapat(c);}
/* 54.1-56.3 anne, elinde telefon */
static void ikili(C*c,double u,double t,int ses){m_vapur(c,t,-700,.2);m_vapurust(c,t,-700);e_bebekarabasi(c,905,1296,.86,t,2);e_yolcu(c,640,1310,-1.85,t,0x8b3fa8,1,0x5a2d1a,0,2);sesmesaj(c,440,1000,.46*back(cl(u/.3)),-.12,t);if(ses){d_ses(c,360,890,-1,t);}
 Tk k=ses?h_dans(t*.7):h_sasir(u-.2);if(ses){k.lx=-120;k.ly=-150;k.zipla*=.4;}k.bakx=1;k.agiz=u>1&&!ses?3:k.agiz;k.rx=150;k.ry=-250;topkafa(c,215,1310,1.25,t,k);}
static void s19(C*c,double u,double t){kam_ac(c,480,860,1.18-.12*sm(0,.8,u),0,t);ikili(c,u,t,0);d_pirilti(c,500,720,u-.3);kam_kapat(c);}
/* 56.3-59.4 havada yakaladığı an (geri dönüş), sonra kalpler */
static void s20(C*c,double u,double t){if(u<1.55){double g=back(cl((u-.35)/.3));kam_ac(c,440,800,1.1+.15*sm(.3,.7,u),u>.5?12*exp(-5*(u-.5)):0,t);m_vapur(c,t,-1500,.5);m_vapurust(c,t,-1500);double X=mix(330,425,cl(u/.5)),Y=mix(400,890,cl(u/.5));cairo_save(c);cairo_translate(c,800,1290);cairo_rotate(c,-.28*g);e_yolcu(c,0,0,-1.75,t,0x8b3fa8,1,0x5a2d1a,u>.6?0:1,2);cairo_restore(c);e_telefon(c,X,Y+100,.5,0x5aa9ff,mix(2.2,.12,cl(u/.5)));if(u>.45){circ(c,484,968,24);dol(c,TEN,1);}f_patlama(c,X,Y,u-.5,330,0xffd93d);kam_kapat(c);cairo_rectangle(c,0,0,W,H);ciz_(c,0xfff4e4,1,46);}
 else{double v=u-1.55;kam_ac(c,430,880,1.1+.05*v,0,t);ikili(c,1,t,1);d_kalp(c,240,700,v+.4);d_kalp(c,640,560,v);kam_kapat(c);}}
/* 59.4-65 soru, sonunda çaycı yine tepsiyle gelir */
static void s21(C*c,double u,double t){kam_ac(c,540,960,1.03,0,t);m_vapur(c,t,-1300,.2+1.2*sm(3.6,4.6,u));m_vapurust(c,t,-1300);kam_kapat(c);cairo_rectangle(c,0,0,W,H);dol(c,0x0a0a28,.42*(1-sm(4.6,5,u)));
 if(u<4.6)d_soru(c,"SEN OLSAN ÖNCE","HANGİSİNE","KOŞARDIN?",u);else{}
 double w=sm(4.5,4.8,u);e_telefon(c,190,1290,.62,0x5aa9ff,.1*sin(t*3)-.08);e_bebekarabasi(c,900,1290,.78,t,u>4.7?1:0);
 Tk k=h_dusun(t);k.bakx=sin(u*2.4);k.baky=.1;if(u>4.6){k=h_sasir(u-4.65);k.bakx=.6;k.baky=-.8;}topkafa(c,500,1660,1.5,t,k);
 if(w>0){double p=.45*sm(4.9,5.6,u);double x=mix(-250,300,w);tepsili(c,x+60*p,640-60*p,p*.7+.06*sin(t*9),p,t);cairo_move_to(c,x-420,900);cairo_curve_to(c,x-200,880,x-80,800,x-10,672);ciz_(c,0xf4f6fb,1,84);circ(c,x,668,42);dol(c,TEN,1);}}
static struct{double bas;void(*ciz)(C*,double,double);int gec;}KUR[]={{0,s1,0},{2.6,s2,0},{5.1,s3,0},{8.75,s4,0},{11.7,s5,0},{13.85,s6,0},{15.8,s6b,0},{17.75,s7,0x0a1240},{20.15,s8,0},{23.3,s9,0},{25.85,s10,0},{29.1,s11,0},{31.0,s11b,0},{33.3,s12,0},{37.65,s13,0},{40.55,s14,0},{41.75,s15,0},{45.4,s16,0},{48.5,s17,0},{51.8,s18,0},{54.1,s19,0},{56.3,s20,0},{59.4,s21,0x8b3fa8}};
#define NS (int)(sizeof KUR/sizeof*KUR)
static void sahne(C*c,double t){int i=NS-1;while(i>0&&t<KUR[i].bas)i--;cairo_save(c);KUR[i].ciz(c,t-KUR[i].bas,t);cairo_restore(c);for(int j=1;j<NS;j++)if(KUR[j].gec)gecis(c,t-KUR[j].bas,KUR[j].gec);}
static struct{double a,b;const char*s;}YAZ[]={{.1,2.4,"Vapur *tıklım tıklımdı.*"},{2.8,4.9,"*Dalga* vapuru salladı!"},{5.2,8.6,"*Kaynar çaylar* bebeğe doğru devrildi!"},{8.9,11.5,"Topkafa gözünü *kapatıp açtı.*"},{11.9,13.7,"Her şey *donmuştu.*"},{14.0,17.6,"Martılar da çaylar da *havada asılıydı.*"},{18.0,20.0,"Bütün *dünya* durmuştu."},{20.4,23.1,"Yalnız *Topkafa* yürüyebiliyordu."},{23.5,25.7,"“Tepsiye *yetişmeliyim!*”"},{26.1,28.9,"Ama telefonu *denize düşüyordu.*"},{29.3,33.1,"İçinde annesinin *son sesli mesajı* vardı."},{33.6,35.8,"Göğsünde bir *saat* belirdi."},{36.05,37.5,"*Beş, dört...*"},{37.9,40.4,"Yalnız *birine* yetişebilirdi."},{41.8,43.6,"Topkafa *tepsiyi* itti."},{43.9,45.3,"Ve *zaman aktı!*"},{45.6,48.3,"Çaylar *boş güverteye* döküldü."},{48.8,51.4,"Denize baktı, *telefon yoktu.*"},{52.1,54.0,"Omzuna *biri* dokundu."},{54.3,56.1,"Bebeğin *annesiydi.*"},{56.5,59.2,"“Telefonu *havada* yakaladım!”"},{59.8,63.2,"Sen olsan önce *hangisine koşardın?*"}};
static void yazi(C*c,double t){for(int i=0;i<(int)(sizeof YAZ/sizeof*YAZ);i++)altyazi(c,YAZ[i].s,YAZ[i].a,YAZ[i].b,t);}
static struct{double t;const char*s;int h;}KAP[]={{35.0,"BEŞ SANİYEN VAR!",0xffd93d},{43.25,"Her şey dondu!",0xffffff}};
int main(int n,char**a){cairo_surface_t*s=cairo_image_surface_create(CAIRO_FORMAT_RGB24,W,H);C*c=cairo_create(s);char f[64];
 if(!strcmp(a[1],"still")){for(int i=2;i<n;i++){sahne(c,atof(a[i]));yazi(c,atof(a[i]));sprintf(f,"k%05.2f.png",atof(a[i]));cairo_surface_write_to_png(s,f);}return 0;}
 if(!strcmp(a[1],"cover")){for(int i=0;i<2;i++){sahne(c,KAP[i].t);baslik(c,KAP[i].s,340,150,KAP[i].h,1,1);sprintf(f,"kapak%d.png",i+1);cairo_surface_write_to_png(s,f);}return 0;}
 if(!strcmp(a[1],"denet")){for(int i=atoi(a[2]);i<atoi(a[3]);i++){sahne(c,i/FPS);yazi(c,i/FPS);if(cairo_status(c)){fprintf(stderr,"HATA kare %d %s\n",i,cairo_status_to_string(cairo_status(c)));cairo_destroy(c);c=cairo_create(s);}}return 0;}
 for(int i=atoi(a[1]);i<atoi(a[2]);i++){sahne(c,i/FPS);yazi(c,i/FPS);if(cairo_status(c)){fprintf(stderr,"HATA %d\n",i);return 1;}cairo_surface_flush(s);fwrite(cairo_image_surface_get_data(s),1,(size_t)W*H*4,stdout);}return 0;}
