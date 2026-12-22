/* TOPKAFA: kullanıcının kendi videolarındaki düz çizim tarzı. #include "lib.h" sonrası kullanılır.
   topkafa(c, x, y, s, t, k): x orta, y ayakların bastığı yer, s ölçek (1 = 495 px boy), t saniye.
   Tk k = TK0; sonra istenen alanlar değiştirilir. Kol hedefleri gövdeye göre, s=1 ölçüsünde (sağ +x, aşağı +y, 0,0 = ayak ortası). */
#define TK_KREM 0xfffef8
#define TK_GOLGE 0xe3dccf
#define TK_CEKET 0x172548
#define TK_YAKA 0x2c3a6e
#define TK_KOYU 0x1b2230
#define TK_YANAK 0xf5bfb3
typedef struct{double bakx,baky;   /* -1..1 bakış yönü */
 int agiz;                          /* 0 gülümseme, 1 şaşkın O, 2 düz, 3 açık gülüş, 4 üzgün */
 double saskin;                     /* 0..1 gözler büyür */
 double egil,zipla;                 /* baş eğimi (radyan), yukarı zıplama (px) */
 double lx,ly,rx,ry;                /* sol ve sağ el yeri */
 int gozluk;                        /* 1 güneş gözlüğü */
 double basik;                      /* -1..1 ezilme/esneme */
}Tk;
static const Tk TK0={0,0,0,0,0,0,-112,-140,112,-140,0,0};
static void tk_kol(C*c,double sx,double sy,double hx,double hy,int yon){double dx=hx-sx,dy=hy-sy,d=sqrt(dx*dx+dy*dy)+1e-6,bk=fmax(0,120-d)*.55+14;double mx=(sx+hx)/2-dy/d*bk*yon,my=(sy+hy)/2+dx/d*bk*yon;if(my<sy&&hy>sy)my=(sy+hy)/2;
 cairo_new_path(c);cairo_move_to(c,sx,sy);cairo_curve_to(c,mx,my,mx,my,hx,hy);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);cairo_set_line_width(c,46);col(c,TK_CEKET,1);cairo_stroke(c);circ(c,hx,hy,25);col(c,TK_KREM,1);cairo_fill(c);}
static void topkafa(C*c,double x,double y,double s,double t,Tk k){double nefes=2.2*sin(t*2*PI/2.5);
 cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,s,s);
 ell(c,0,2,120*(1-fmin(.5,k.zipla/400)),15);col(c,0x0a1020,.28);cairo_fill(c);
 cairo_translate(c,0,-k.zipla);cairo_scale(c,1+.08*k.basik,1-.1*k.basik);
 /* bacak, ayakkabı */ for(int i=-1;i<2;i+=2){rr(c,i*33-19,-100,38,86,6);col(c,0x3a3f5c,1);cairo_fill(c);ell(c,i*42,-16,34,16);col(c,TK_KOYU,1);cairo_fill(c);}
 cairo_translate(c,0,nefes*.5);
 /* ceket */ cairo_move_to(c,-74,-250);cairo_curve_to(c,-86,-240,-86,-225,-85,-200);cairo_line_to(c,-83,-106);cairo_curve_to(c,-83,-94,-76,-88,-66,-88);cairo_line_to(c,66,-88);cairo_curve_to(c,76,-88,83,-94,83,-106);cairo_line_to(c,85,-200);cairo_curve_to(c,86,-225,86,-240,74,-250);cairo_close_path(c);col(c,TK_CEKET,1);cairo_fill(c);
 cairo_move_to(c,-30,-250);cairo_line_to(c,0,-176);cairo_line_to(c,30,-250);cairo_close_path(c);col(c,TK_KREM,1);cairo_fill(c);
 for(int i=-1;i<2;i+=2){cairo_move_to(c,i*56,-252);cairo_line_to(c,i*47,-212);cairo_line_to(c,0,-172);cairo_line_to(c,i*28,-252);cairo_close_path(c);col(c,TK_YAKA,1);cairo_fill(c);}
 cairo_move_to(c,0,-172);cairo_line_to(c,0,-88);col(c,0x0d1730,1);cairo_set_line_width(c,3);cairo_stroke(c);for(int i=0;i<2;i++){circ(c,12,-146+29*i,5.5);col(c,0xf0b04a,1);cairo_fill(c);}
 tk_kol(c,-68,-222,k.lx,k.ly,1);tk_kol(c,68,-222,k.rx,k.ry,-1);
 /* baş */ cairo_save(c);cairo_translate(c,0,-250);cairo_rotate(c,k.egil);cairo_translate(c,0,-117+nefes*.6);double R=129;circ(c,0,0,R);col(c,TK_GOLGE,1);cairo_fill(c);cairo_save(c);circ(c,0,0,R);cairo_clip(c);circ(c,-9,-9,R);col(c,TK_KREM,1);cairo_fill(c);
 double fx=k.bakx*34,fy=k.baky*26,m=fmod(t+.4,2.9),bl=(m<.14&&k.saskin<.4)?fmax(.08,fabs(m-.07)/.07):1,es=1+.42*k.saskin;
 for(int i=-1;i<2;i+=2){ell(c,fx*1.05+i*78,fy+26,19*(1-.25*fabs(k.bakx)*(i*k.bakx>0)),10.5);col(c,TK_YANAK,1);cairo_fill(c);}
 if(!k.gozluk)for(int i=-1;i<2;i+=2){double ex=fx+i*46,ey=fy-18;ell(c,ex,ey,14*es,21*es*bl);col(c,TK_KOYU,1);cairo_fill(c);ell(c,ex+5*es,ey-8*es,4.6*es,5.6*es*bl);col(c,0xffffff,1);cairo_fill(c);}
 else{for(int i=-1;i<2;i+=2){rr(c,fx+i*50-39,fy-44,78,50,17);col(c,TK_KOYU,1);cairo_fill(c);cairo_move_to(c,fx+i*50-16,fy-10);cairo_line_to(c,fx+i*50+3,fy-34);col(c,0x6f7aa8,1);cairo_set_line_width(c,6);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_stroke(c);}cairo_rectangle(c,fx-14,fy-38,28,9);col(c,TK_KOYU,1);cairo_fill(c);}
 col(c,TK_KOYU,1);cairo_set_line_width(c,7.5);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);double ax=fx,ay=fy+34;
 if(k.agiz==0){cairo_move_to(c,ax-34,ay);cairo_curve_to(c,ax-20,ay+26,ax+20,ay+26,ax+34,ay);cairo_stroke(c);}
 else if(k.agiz==1){ell(c,ax,ay+18,15+5*k.saskin,19+10*k.saskin);cairo_fill(c);ell(c,ax,ay+30+6*k.saskin,9,7);col(c,0xe2606a,1);cairo_fill(c);}
 else if(k.agiz==2){cairo_move_to(c,ax-24,ay+10);cairo_line_to(c,ax+24,ay+10);cairo_stroke(c);}
 else if(k.agiz==3){cairo_move_to(c,ax-36,ay-2);cairo_curve_to(c,ax-30,ay+46,ax+30,ay+46,ax+36,ay-2);cairo_close_path(c);cairo_fill_preserve(c);cairo_stroke(c);ell(c,ax,ay+27,15,8);col(c,0xe2606a,1);cairo_fill(c);}
 else{cairo_move_to(c,ax-28,ay+22);cairo_curve_to(c,ax-16,ay+2,ax+16,ay+2,ax+28,ay+22);cairo_stroke(c);}
 cairo_restore(c);cairo_restore(c);cairo_restore(c);}
/* Başlık: Poppins kalın, hafif eğik, gölgeli; sığmazsa kendisi küçülür. k: 0..1 giriş, a: görünürlük */
static void baslik(C*c,const char*s,double y,double boy,int renk,double k,double a){if(k<=0||a<=0)return;cairo_text_extents_t e;cairo_save(c);cairo_select_font_face(c,"Poppins",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_BOLD);cairo_set_font_size(c,boy);cairo_text_extents(c,s,&e);if(e.width>920){boy*=920/e.width;cairo_set_font_size(c,boy);cairo_text_extents(c,s,&e);}double q=.6+.4*back(k);cairo_translate(c,W/2.,y);cairo_rotate(c,-.022);cairo_scale(c,q,q);for(int i=0;i<2;i++){cairo_move_to(c,-e.width/2-e.x_bearing+(i?0:3),boy*.35+(i?0:7));cairo_text_path(c,s);if(!i){col(c,0x0a1020,.45*a);cairo_set_line_width(c,boy*.09);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);cairo_stroke_preserve(c);cairo_fill(c);}else{col(c,renk,a);cairo_fill(c);}}cairo_restore(c);}
static void isinlar(C*c,double x,double y,int renk,double a,double t){for(int i=0;i<16;i++){double q=i*PI/8+t*.08;cairo_move_to(c,x,y);cairo_line_to(c,x+2600*cos(q),y+2600*sin(q));cairo_line_to(c,x+2600*cos(q+PI/16),y+2600*sin(q+PI/16));cairo_close_path(c);col(c,renk,a);cairo_fill(c);}}
