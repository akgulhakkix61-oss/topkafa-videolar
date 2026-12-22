/* Bunu sen yaptın Hakkı: Topkafa paneli anlatıyor. ekran.bin / ekran.h hazirla.py ile üretilir (örnek sayılı panel ekranları) */
#include "lib.h"
#include "topkafa.h"
#include "mekan.h"
#include "esya.h"
#include "hareket.h"
#include "resim.h"
#include "ekler.h"
#include "ekran.h"
#include <sys/mman.h>
#include <fcntl.h>
#define NW EW*4
#define FB ((size_t)NW*EH)
static unsigned char*EK;
static cairo_surface_t*kare(const char*a,double u){static cairo_surface_t*S[8];static int I[8],q;int i=0;while(strcmp(SQ[i].a,a))i++;int b=SQ[i].b,n=SQ[i].n,k=0;while(k<n-1&&ST[b+k+1]<=u)k++;k+=b;for(int j=0;j<8;j++)if(S[j]&&I[j]==k)return S[j];q=(q+1)%8;if(S[q])cairo_surface_destroy(S[q]);I[q]=k;return S[q]=cairo_image_surface_create_for_data(EK+FB*k,CAIRO_FORMAT_RGB24,EW,EH,NW);}
/* telefon: ekran ortası (x,y), ekran genişliği w, açı, kayıt adı, kayıt saati */
static void tel(C*c,double x,double y,double w,double aci,const char*a,double u,double par){double s=w/EW,h=EH*s,e=w*.035;cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci);
 for(int i=5;i>0;i--){rr(c,-w/2-e-i*7,-h/2-e+18-i*4,w+2*e+i*14,h+2*e+i*12,w*.13+i*7);dol(c,0x060818,.07);}
 rr(c,-w/2-e,-h/2-e,w+2*e,h+2*e,w*.125);fillh(c,-w/2,w/2,0x2b3354,0x10142a,0x232a48);rr(c,-w/2-e+3,-h/2-e+3,w+2*e-6,h+2*e-6,w*.12);ciz_(c,0x7d89b8,.55,3);
 cairo_save(c);rr(c,-w/2,-h/2,w,h,w*.09);cairo_clip(c);cairo_translate(c,-w/2,-h/2);cairo_scale(c,s,s);cairo_set_source_surface(c,kare(a,u),0,0);cairo_pattern_set_filter(cairo_get_source(c),CAIRO_FILTER_GOOD);cairo_paint(c);
 if(par>0&&par<1){double q=mix(-500,EW+500,par);P*p=cairo_pattern_create_linear(q-160,0,q+160,90);st(p,0,0xffffff,0);st(p,.5,0xffffff,.16);st(p,1,0xffffff,0);cairo_set_source(c,p);cairo_paint(c);cairo_pattern_destroy(p);}
 cairo_restore(c);cairo_restore(c);}
/* dokunuş: X,Y panel ekranında (390x800), tel ile aynı konum */
static void dokun(C*c,double x,double y,double w,double aci,double X,double Y,double u){if(u<-.35||u>.6)return;double s=w/390,px=(X-195)*s,py=(Y-400)*s;cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci);if(u>0){circ(c,px,py,w*(.05+.2*u));ciz_(c,0xffd93d,1-u/.6,9);}double k=u<0?sm(-.35,-.05,u):1-sm(.3,.6,u),b=u<0?1+.5*(1-k):1+.25*u;circ(c,px,py,w*.055*b);dol(c,0xffffff,.85*k);circ(c,px,py,w*.055*b);ciz_(c,0x16224a,.6*k,4);cairo_restore(c);}
static void yer(C*c,double x,double y,double s){shadow(c,x,y+4,150*s,24*s);}
static double gir(double u,double g){return back(cl((u-g)/.5));}
static void rozet(C*c,double x,double y,double r,int h,const char*s,double boy,double k,double aci){if(k<=0)return;cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci);cairo_scale(c,k,k);cairo_text_extents_t e;cairo_select_font_face(c,"Poppins",0,1);cairo_set_font_size(c,boy);cairo_text_extents(c,s,&e);double w=e.width+r*1.4;rr(c,-w/2,-r+8,w,2*r,r);dol(c,0x060818,.3);rr(c,-w/2,-r,w,2*r,r);dol(c,h,1);cairo_move_to(c,-e.width/2-e.x_bearing,boy*.35);cairo_text_path(c,s);dol(c,0xffffff,1);cairo_restore(c);}
#define TX 600
#define TY 1125
#define TW 560
/* 0: açılış */
static void s0(C*c,double u,double t){kam_ac(c,540,1100,1.0+.16*(1-sm(0,.5,u))+.04*sm(.5,4,u),u<.35?14*(1-u/.35):0,t);m_isin(c,t,2);
 double g=gir(u,2.45);if(u>2.45)tel(c,mix(1500,770,cl(g)),1090,470,.09,"liste",.2+.0*u,(u-3)/.8);
 double x=mix(540,330,sm(2.3,2.8,u));Tk k=u<2.3?h_goster(u,1):h_goster(u-2.6,1);if(u<2.3){k.rx=70+8*sin(u*14)*(1-sm(.5,.9,u));k.ry=-262;k.bakx=0;k.agiz=((int)(u*9)%2)?3:0;k.zipla=46*fabs(sin(cl(u/.35)*PI));}yer(c,x,1690,1.9);topkafa(c,x,1690,1.95,t,k);
 if(u<2.3){double q=1+.12*sin(u*12);cairo_save(c);cairo_translate(c,540+70*1.95,1690-262*1.95);for(int i=0;i<3;i++){circ(c,0,0,(58+i*34)*q);ciz_(c,0xffffff,(.6-.18*i)*sm(.2,.4,u),6);}cairo_restore(c);}f_isilti(c,770,1000,430,t,u>2.6?9:0,0xfff0a0);kam_kapat(c);}
/* 1: boş başlangıç */
static void s1(C*c,double u,double t){kam_ac(c,540,1300,1+.05*sm(0,4,u),0,t);cairo_rectangle(c,0,0,W,H);fillv(c,0,H,0xe9ecf6,0xc3cbe2);ell(c,540,1700,620,80);dol(c,0x9aa5c6,.5);
 double a=.5+.5*sin(t*4);cairo_save(c);double d[]={34,24};cairo_set_dash(c,d,2,-t*40);rr(c,560,760,380,800,56);ciz_(c,0x8390b8,.55+.2*a,7);cairo_restore(c);
 cairo_select_font_face(c,"Poppins",0,1);cairo_set_font_size(c,190);cairo_move_to(c,690,1230);col(c,0x8390b8,.7);cairo_show_text(c,"?");
 Tk k=u<2.55?h_dusun(t):h_sasir(u-2.55);if(u<2.55){k.bakx=.8*sin(u*2.2);}if(u>3){k=h_zipla(u-3,90);}yer(c,330,1690,1.6);topkafa(c,330,1690,1.65,t,k);
 double g=gir(u,2.55);if(g>0){double y=690-8*sin(t*3)-(u>3?k.zipla*1.65:0);cairo_save(c);cairo_translate(c,330,y);cairo_scale(c,g,g);glow(c,0,0,300,0xffc83d,.55);circ(c,0,0,82);dol(c,0xffd93d,1);circ(c,-26,-28,20);dol(c,0xffffff,.75);rr(c,-36,70,72,50,12);dol(c,0x5a648c,1);cairo_move_to(c,-24,20);cairo_line_to(c,-8,-14);cairo_line_to(c,8,20);cairo_line_to(c,24,-14);ciz_(c,0xc27a00,1,7);cairo_restore(c);}kam_kapat(c);}
/* ortak: sağda telefon, solda anlatan Topkafa */
static void anlat(C*c,double u,double t,Tk k,double g){double x=mix(-260,222,back(cl((u-g)/.45)));cairo_save(c);cairo_identity_matrix(c);yer(c,x,1720,1.15);topkafa(c,x,1720,1.2,t,k);cairo_restore(c);}
static Tk kn(double t,double u){Tk k=h_konus(t);k.bakx=.7;if(fmod(u,2.6)>1.7){k=h_goster(fmod(u,2.6)-1.7,1);}return k;}
#define TEL(ad,za,a) double _y=TY+1100*(1-back(cl(u/.45)))+6*sin(t*1.7),_a=(a)+.012*sin(t*1.1);tel(c,TX,_y,TW,_a,ad,za,(u-.5)/.9)
#define DOK(X,Y,z) dokun(c,TX,_y,TW,_a,X,Y,z)
static void s2(C*c,double u,double t){double z=1+.1*sm(2.4,3.2,u);kam_ac(c,TX,900,z,0,t);m_isin(c,t,5);if(u<3.6){TEL("kilit",cl((u-.3)/2.6)*2.6,.02);DOK(195,628,u-3.1);}else{double _y=TY,_a=.02;tel(c,TX,_y,TW,_a,"link",0,(u-3.6)/.7);f_isilti(c,TX,900,420,t,8,0xfff0a0);}f_flas(c,u-3.6);anlat(c,u,t,u>3.5?h_zipla(u-3.6,70):kn(t,u),.25);kam_kapat(c);}
static void s3(C*c,double u,double t){kam_ac(c,TX,mix(760,1050,sm(1.8,2.6,u)),1.14-.1*sm(4.6,5.2,u),0,t);m_isin(c,t,1);TEL("link",u<1.9?u*.95:mix(1.75,6.5,cl((u-1.9)/4)),-.02);DOK(330,186,u-1.75);
 if(u>2.6&&u<5.2){double q=TY-70+190*sin(u*2.6);cairo_save(c);cairo_translate(c,TX+80+150*cos(u*2.1),q);glow(c,0,0,170,0xffffff,.3);circ(c,0,0,92);dol(c,0xbfe3ff,.3);circ(c,0,0,92);ciz_(c,0xffffff,1,18);cairo_move_to(c,66,66);cairo_line_to(c,150,150);ciz_(c,0x16224a,1,34);cairo_restore(c);}
 Tk k=kn(t,u);if(u>2.6&&u<5)k=h_dusun(t);if(u>5.2)k=h_sasir(u-5.2);anlat(c,u,t,k,0);kam_kapat(c);}
static void s4(C*c,double u,double t){kam_ac(c,TX,1000,1.0+.05*sm(1,6,u),0,t);m_isin(c,t,2);TEL("uretim",mix(.1,6.4,cl((u-.6)/6)),.015);static const char*N[]={"Fikir","Çizim","Ses","Kapak"};static const int R[]={0x5aa9ff,0xd8325a,0x8a4ae8,0x0fa56b};for(int i=0;i<4;i++){double g=u-2.2-i*.42;if(g>0&&u<5.2)rozet(c,250+(i%2)*20,560+i*118,46,R[i],N[i],50,back(cl(g/.3))*(1-sm(4.9,5.2,u)),-.06+.04*sin(t*2+i));}
 Tk k=kn(t,u);if(u>6)k=h_dans(t);anlat(c,u,t,k,0);kam_kapat(c);}
/* 5: sekiz video */
static void s5(C*c,double u,double t){static const char*V[]={"v_ronaldo","v_domuz","v_basma","v_golge","v_cizgi","v_parmak"};
 if(u<2.4){kam_ac(c,540,1000,1,u<.3?10:0,t);m_isin(c,t,0);for(int i=0;i<6;i++){double g=back(cl((u-.08*i)/.4)),x=200+(i%3)*340,y=790+(i/3)*560;if(g>0)tel(c,mix(540,x,g),mix(1200,y,g),232*cl(g),.05*sin(i*2.1+t),V[i],u+.3*i,0);}
  double g=back(cl((u-.75)/.4));if(g>0){cairo_save(c);cairo_translate(c,540,1070);cairo_scale(c,g,g);cairo_rotate(c,-.08);circ(c,8,14,210);dol(c,0x060818,.35);circ(c,0,0,210);dol(c,0xffd93d,1);circ(c,0,0,186);ciz_(c,0xffffff,.9,9);cairo_select_font_face(c,"Poppins",0,1);cairo_text_extents_t e;cairo_set_font_size(c,300);cairo_text_extents(c,"8",&e);cairo_move_to(c,-e.width/2-e.x_bearing,105);cairo_text_path(c,"8");dol(c,0x16224a,1);cairo_restore(c);}f_konfeti(c,540,1100,u-.8,70);kam_kapat(c);return;}
 int i=u<5.2?0:u<7.4?1:2;static const double B[]={2.4,5.2,7.4};static const char*A[]={"v_domuz","v_golge","v_parmak"};static const int Z[]={4,5,0};double v=u-B[i];kam_ac(c,TX,1050,1.02+.08*sm(0,2.6,v),v<.2?8:0,t);m_isin(c,t,Z[i]);double g=back(cl(v/.35));tel(c,mix(TX+(i%2?-900:900),TX,g),TY,TW+20,mix(i%2?-.3:.3,i%2?-.03:.03,g),A[i],v,0);
 if(i==0){double q=back(cl((v-.5)/.4));if(q>0)e_domuz(c,890,1700,1.05*q,t,.5+.5*sin(t*8),0);}
 Tk k=i==0?h_goster(v,1):i==1?h_korku(t):h_sasir(v-.2);anlat(c,9,t,k,0);if(i==1)f_ucusan(c,t,0,8);kam_kapat(c);}
/* 6: resimler */
static void s6(C*c,double u,double t){static const char*A[]={"koy-gece","koy-gece","orman-gece","ucurum-gece"};static const double B[]={0,2.7,3.55,4.4};int i=u<2.7?0:u<3.55?1:u<4.4?2:3;double v=u-B[i];kam_ac(c,540,1100,1.05+.05*v,0,t);
 if(i==0){double q=sm(.7,1.7,u);cairo_rectangle(c,0,0,W,H);fillv(c,0,H,0xb9c2de,0x8f9ac0);ell(c,540,1690,760,170);dol(c,0x5f6a92,.6);cairo_save(c);cairo_rectangle(c,-100,-100,(W+200)*q,H+200);cairo_clip(c);m_resim(c,A[0]);cairo_restore(c);if(q>0&&q<1){double x=-100+(W+200)*q;glow(c,x,1000,360,0xfff0a0,.8);for(int j=0;j<9;j++)glow(c,x+30*sin(j*5+t*9),200+j*190,70,0xffd93d,.9);rr(c,x-7,0,14,H,7);dol(c,0xffffff,.9);}}else m_resim(c,A[i]);
 if(i!=3)f_titrek(c,220,1220,220,t,0xffb347,1);f_ucusan(c,t,i==3?1:0,14);Tk k=i==0?(u<.8?h_goster(u,1):h_sasir(u-1)):h_yuru(t);if(i==0&&u>1.8)k=h_salla(t);double x=i==0?540:mix(330,720,v/1);yer(c,x,1700,1.5);topkafa(c,x,1700,1.6,t,k);f_ortam(c,0x2a1a7a,.16);f_flas(c,i?v:9);kam_kapat(c);}
/* 7: ses */
static void s7(C*c,double u,double t){kam_ac(c,TX,1000,1.05+.05*sm(0,4,u),0,t);m_isin(c,t,3);TEL("ses",0,-.02);DOK(195,520,u-1.1);if(u>1.9){for(int i=0;i<13;i++){double h=40+150*fabs(sin(t*7+i*1.3))*fabs(sin(t*3.1+i*.7));rr(c,TX-238+i*37,TY-260-h/2,22,h,11);dol(c,i%2?0xffd93d:0xffffff,.95*sm(1.9,2.2,u));}for(int i=0;i<4;i++){double f=fmod(t*.5+i*.25,1);cairo_save(c);cairo_translate(c,320+i*60+40*sin(t*2+i),1060-520*f);cairo_scale(c,1.3,1.3);circ(c,0,0,16);dol(c,0xffffff,1-f);rr(c,11,-62,7,62,3);dol(c,0xffffff,1-f);cairo_restore(c);}}
 Tk k=u<1.9?kn(t,u):h_konus(t*1.2);anlat(c,u,t,k,0);
 {double x=mix(-260,222,back(cl(u/.45)));double g=gir(u,1.5);if(g>0){cairo_save(c);cairo_identity_matrix(c);cairo_translate(c,x+128*1.2+16*1.2*sin(t*5*(u<1.9?1:1.2)),1720+(-222+26*sin(t*6.3*(u<1.9?1:1.2)))*1.2);cairo_rotate(c,-.45);cairo_scale(c,g,g);rr(c,-13,-20,26,95,10);dol(c,0x232a48,1);circ(c,0,-40,33);dol(c,0x9aa5c6,1);circ(c,0,-40,33);ciz_(c,0x232a48,1,5);cairo_restore(c);}}kam_kapat(c);}
/* 8: paylaş */
static void s8(C*c,double u,double t){kam_ac(c,TX,1000,1.0+.03*sm(.4,1.4,u),0,t);m_isin(c,t,0);TEL("paylas",cl((u-.2)/3.4)*4.2,.02);static const char*N[]={"Instagram","TikTok","YouTube"};static const int R[]={0xd8325a,0x16224a,0xe23b2e};for(int i=0;i<3;i++){double g=u-(.95+i*.8);DOK(195,mix(385,430,i/2.),g);if(g>.15&&u>1){double q=cl((g-.15)/.5),y=mix(TY,600+i*140,back(q)),x=mix(TX,i%2?270:235,q);rozet(c,x,y,54,R[i],N[i],54,back(q),-.05+.03*sin(t*2+i*2));}}
 anlat(c,u,t,u>3.1?h_dans(t):kn(t,u),0);f_konfeti(c,TX,900,u-3.1,50);kam_kapat(c);}
/* 9: yıldız */
static void s9(C*c,double u,double t){kam_ac(c,TX,1000,1.0+.04*sm(.3,1,u),0,t);m_isin(c,t,5);TEL("yildiz",u<.9?.3:u,-.015);DOK(288,690,u-1);for(int i=0;i<5;i++){double g=u-1.15-i*.09;if(g>0){double q=cl(g/.6),x=mix(TX-120+i*70,300+i*125,q),y=mix(1480,650-60*sin(i*PI/4),q)-120*sin(q*PI);cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,.15*sin(t*3+i)+(1-q)*6);double s=(30+44*q);cairo_new_path(c);for(int j=0;j<10;j++){double r=j%2?s*.45:s,a=-PI/2+j*PI/5;cairo_line_to(c,r*cos(a),r*sin(a));}cairo_close_path(c);glow(c,0,0,s*2,0xffc83d,.5);for(int j=0;j<10;j++){double r=j%2?s*.45:s,a=-PI/2+j*PI/5;j?cairo_line_to(c,r*cos(a),r*sin(a)):cairo_move_to(c,r*cos(a),r*sin(a));}cairo_close_path(c);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);col(c,0xffd93d,1);cairo_fill_preserve(c);cairo_set_line_width(c,6);col(c,0xffffff,.9);cairo_stroke(c);cairo_restore(c);}}
 anlat(c,u,t,u>1.2?h_zipla(fmod(u-1.2,.9),80):kn(t,u),0);kam_kapat(c);}
/* 10: asistan */
static void s10(C*c,double u,double t){kam_ac(c,TX,mix(760,960,sm(2.6,3.4,u)),1.06-.04*sm(2.6,3.4,u),0,t);m_isin(c,t,1);TEL("asistan",u<3?u*1.1:mix(3.3,6.9,cl((u-3)/3.2)),.015);DOK(75,140,u-.55);double g=gir(u,3.5);if(g>0){cairo_save(c);cairo_translate(c,240,790);cairo_scale(c,g,g);circ(c,0,0,168);dol(c,0x060818,.25);e_saat(c,0,-6,140,18,mix(0,60,1-exp(-2*(u-3.5))));cairo_restore(c);}anlat(c,u,t,kn(t,u),0);kam_kapat(c);}
/* 11: Top Kafa bölümü */
static void s11(C*c,double u,double t){double z=u<2.5?1.08:1.05+.12*sm(2.5,3.2,u);kam_ac(c,TX,u<2.5?700:750,z,0,t);m_isin(c,t,2);if(u<2.5){TEL("topkafa",u*1.1,-.015);}else{double v=u-2.5,p=v<.4?back(cl(v/.4)):1;tel(c,TX+(1-p)*900,TY,TW,.015,"yenile",mix(0,6.9,cl(v/5)),(v-4)/.8);}
 double g=gir(u,.9);if(u<2.6)rozet(c,300,620,52,0xd8325a,"Benim adım!",52,g,-.09);
 if(u>5.1){double q=back(cl((u-5.1)/.35))*(1-sm(7.2,7.5,u));if(q>0){cairo_save(c);cairo_translate(c,285,700);cairo_scale(c,q*.85,q*.85);cairo_rotate(c,.06*sin(t*5));rr(c,-120,-20,240,190,34);dol(c,0xffc83d,1);rr(c,-120,-20,240,190,34);ciz_(c,0xffffff,.8,7);cairo_new_sub_path(c);cairo_arc(c,0,-20,72,PI,2*PI);ciz_(c,0xe8ecf8,1,30);circ(c,0,62,24);dol(c,0x16224a,1);rr(c,-9,66,18,56,8);dol(c,0x16224a,1);cairo_restore(c);}}
 Tk k=u<2.5?(u>.8?h_dans(t):kn(t,u)):u<5?h_dusun(t):h_goster(u-5.1,1);if(u>7)k=h_zipla(u-7,70);anlat(c,u,t,k,0);kam_kapat(c);}
/* 12: hatalar */
static void s12(C*c,double u,double t){int iyi=u>2.1;double v=u-2.1;kam_ac(c,540,1150,1.04+.04*sm(0,4,u),u<.4?12:0,t);if(!iyi){cairo_rectangle(c,0,0,W,H);fillv(c,0,H,0x2a1430,0x7a2438);isinlar(c,540,980,0xff6b6b,.06,t);ell(c,540,1700,760,150);dol(c,0x0a0410,.35);}else m_isin(c,t,3);
 static const double X[]={215,540,870,205,900};static const double Y[]={690,600,690,900,900};static const char*N[]={"Ses kısık","Link açılmadı","Yazı kaydı","Kart yok","İzin yok"};for(int i=0;i<5;i++){double g=back(cl((u-.12-i*.2)/.3));if(g<=0)continue;double f=iyi?cl((v-.1-i*.13)/.25):0;double a=.05*sin(t*(iyi?2:9)+i*2);rozet(c,X[i],Y[i]+8*sin(t*2+i),50,f>.5?0x0fa56b:0xd8325a,N[i],42,g*(1+.25*sin(f*PI)),a);cairo_save(c);cairo_translate(c,X[i],Y[i]-86+8*sin(t*2+i));cairo_scale(c,g,g);circ(c,0,0,38);dol(c,0xffffff,1);if(f>.5){cairo_move_to(c,-17,2);cairo_line_to(c,-4,15);cairo_line_to(c,19,-13);ciz_(c,0x0fa56b,1,11);}else{cairo_move_to(c,-14,-14);cairo_line_to(c,14,14);cairo_move_to(c,14,-14);cairo_line_to(c,-14,14);ciz_(c,0xd8325a,1,11);}cairo_restore(c);}
 Tk k=!iyi?h_uzgun(t):h_zipla(fmod(v,1),110);yer(c,540,1700,1.6);topkafa(c,540,1700,1.65,t,k);if(!iyi)for(int i=0;i<2;i++){double q=fmod(t*.9+i*.5,1);ell(c,540+(i?120:-120),1130+120*q,9,14);dol(c,0x9fd4ff,1-q);}f_isilti(c,540,1200,420,t,iyi?10:0,0xffffff);kam_kapat(c);}
/* 13: final */
static void s13(C*c,double u,double t){double o=u-4.15;kam_ac(c,540,1100,o>0?1.0+.05*sm(0,3,o):1.02,o>0&&o<.4?16*(1-o/.4):0,t);m_isin(c,t,o>0?2:5);static const char*V[]={"link","asistan","yenile","liste","paylas","yildiz"};static const double Z[]={6.4,6.9,6.9,1,4.1,1.5};
 for(int i=0;i<6;i++){double g=back(cl((u-.1*i)/.45)),x=170+(i%3)*370,y=800+(i/3)*560;if(i%3==1)y-=30;if(g>0)tel(c,x,mix(2300,y+10*sin(t*1.6+i),g),236,(i%3-1)*.07+.02*sin(t+i),V[i],Z[i],0);}
 cairo_rectangle(c,-100,1250,W+200,800);P*p=cairo_pattern_create_linear(0,1250,0,1750);int r=o>0?0xffc83d:0x6a3fd0;st(p,0,r,0);st(p,1,r,.95);cairo_set_source(c,p);cairo_fill(c);cairo_pattern_destroy(p);
 Tk k=u<2.1?h_konus(t):u<4.15?h_dusun(t):h_goster(9,1);if(o>0){k=o<1.2?h_goster(9,1):h_dans(t);if(o<1.2){k.rx=70+8*sin(o*14);k.ry=-262;k.bakx=0;k.agiz=3;k.zipla=46*fabs(sin(cl(o/.35)*PI));}}double s=mix(1.5,1.95,o>0?back(cl(o/.3)):0);yer(c,540,1700,s);topkafa(c,540,1700,s,t,k);if(o>0){f_konfeti(c,300,1300,o,90);f_konfeti(c,800,1300,o-.25,90);f_konfeti(c,540,1000,o-1.5,80);}kam_kapat(c);}
static struct{double bas;void(*ciz)(C*,double,double);int gec;}KUR[]={{0,s0,0},{4.4,s1,0xc3cbe2},{9,s2,0x20245c},{14,s3,0},{20.5,s4,0xff8a2b},{28.2,s5,0},{38,s6,0x16224a},{43.4,s7,0x0fa56b},{47.8,s8,0},{52.4,s9,0},{55.6,s10,0},{62,s11,0xd8325a},{69.8,s12,0},{74.2,s13,0x6a3fd0}};
#define NS (int)(sizeof KUR/sizeof*KUR)
static void sahne(C*c,double t){int i=NS-1;while(i>0&&t<KUR[i].bas)i--;cairo_save(c);KUR[i].ciz(c,t-KUR[i].bas,t);cairo_restore(c);for(int j=1;j<NS;j++)if(KUR[j].gec)gecis(c,t-KUR[j].bas,KUR[j].gec);}
static struct{double a,b;const char*s;int h;}YAZ[]={
{.05,2.35,"Bunu sen yaptın|Hakkı!",0xffd93d},{2.6,4.25,"Evet, bu paneli!",0xffffff},
{4.65,6.8,"Başta ortada|hiçbir şey yoktu.",0xffffff},{6.95,8.8,"Bir tek fikrin vardı.",0xffd93d},
{9.2,11.7,"Önce sana özel|bir panel kurduk.",0xffffff},{11.8,13.9,"Kapısına da|kilit taktık.",0xffd93d},
{14.1,16.7,"Beğendiğin videonun|linkini attın.",0xffffff},{16.8,20.3,"Neden izlendiğini|tek tek inceledik.",0xffd93d},
{20.7,22.6,"Sonra Oluştur'a bastın.",0xffffff},{22.7,25.3,"Fikir, çizim,|ses, kapak...",0xffd93d},{25.4,28.0,"Hepsini aşama|aşama izledin.",0xffffff},
{28.35,30.5,"Tam sekiz video yaptık!",0xffd93d},{30.65,33.3,"Bir domuz yüzünden|savaş izledim.",0xffffff},{33.45,35.5,"Dev bir gölgeden|kaçtım.",0xffffff},{35.65,37.8,"Bir de altı|parmağım çıktı!",0xffd93d},
{38.2,40.6,"Arkamdaki resimler|güzelleşti.",0xffffff},{40.75,43.2,"Köy, orman, uçurum...",0xffd93d},
{43.6,45.2,"Sesini ekledin.",0xffffff},{45.3,47.6,"Altyazılar|konuşmaya başladı.",0xffd93d},
{47.95,50.8,"Üç uygulamaya|tek yerden paylaştın.",0xffffff},
{52.55,55.4,"Yıldız verdin,|zevkini öğrendim.",0xffd93d},
{55.75,58.5,"Asistan en iyi|saati hesaplıyor.",0xffffff},{58.6,61.8,"Ne zaman paylaşacağını|söylüyor.",0xffd93d},
{62.2,64.4,"Bir bölüme|adımı bile verdin!",0xffffff},{64.5,67.0,"Orada benzer kanalları|inceliyoruz.",0xffd93d},{67.1,69.7,"Analiz bitmeden|video başlamıyor.",0xffffff},
{69.95,71.8,"Arada hatalar da oldu.",0xffffff},{71.95,74.0,"Hepsini düzelttik!",0xffd93d},
{74.45,76.3,"Ben sadece anlattım.",0xffffff},{76.4,78.2,"Bu paneli kim yaptı?",0xffffff},{78.35,81.0,"SEN YAPTIN|HAKKI!",0xffd93d}};
static void yaz2(C*c,const char*s,double y,double boy,int h,double k,double a){char b[160];strcpy(b,s);char*q=strchr(b,'|');if(!q){baslik(c,b,y+48,boy,h,k,a);return;}*q=0;baslik(c,b,y,boy,h,k,a);baslik(c,q+1,y+boy*1.16,boy,h,cl(k*1.0),a);}
static void yazi(C*c,double t){for(int i=0;i<(int)(sizeof YAZ/sizeof*YAZ);i++)if(t>=YAZ[i].a&&t<YAZ[i].b){P*p=cairo_pattern_create_linear(0,0,0,470);st(p,0,0x060818,.66);st(p,.75,0x060818,.5);st(p,1,0x060818,0);cairo_rectangle(c,0,0,W,470);cairo_set_source(c,p);cairo_fill(c);cairo_pattern_destroy(p);double son=i==(int)(sizeof YAZ/sizeof*YAZ)-1;yaz2(c,YAZ[i].s,235,son?128:92,YAZ[i].h,cl((t-YAZ[i].a)/.25),1-(son?0:sm(YAZ[i].b-.15,YAZ[i].b,t)));}}
static struct{double t;const char*s;int h;}KAP[]={{79.3,"BUNU SEN|YAPTIN!",0xffd93d},{1.2,"Panelin|hikâyesi",0xffffff}};
int main(int n,char**a){int fd=open("ekran.bin",O_RDONLY);size_t bo=0;for(unsigned i=0;i<sizeof SQ/sizeof*SQ;i++)bo+=SQ[i].n*FB;EK=mmap(0,bo,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
 cairo_surface_t*s=cairo_image_surface_create(CAIRO_FORMAT_RGB24,W,H);C*c=cairo_create(s);char f[64];
 if(!strcmp(a[1],"still")){for(int i=2;i<n;i++){sahne(c,atof(a[i]));yazi(c,atof(a[i]));sprintf(f,"k%05.2f.png",atof(a[i]));cairo_surface_write_to_png(s,f);}return 0;}
 if(!strcmp(a[1],"cover")){for(int i=0;i<2;i++){sahne(c,KAP[i].t);yaz2(c,KAP[i].s,250,140,KAP[i].h,1,1);sprintf(f,"kapak%d.png",i+1);cairo_surface_write_to_png(s,f);}return 0;}
 for(int i=atoi(a[1]);i<atoi(a[2]);i++){sahne(c,i/FPS);yazi(c,i/FPS);cairo_surface_flush(s);fwrite(cairo_image_surface_get_data(s),1,(size_t)W*H*4,stdout);}return 0;}
