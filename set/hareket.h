/* HAZIR HAREKETLER. Tk döndürür, sonra istediğin alanı değiştir. t saniye. Geçiş: h_gec(a,b,k). */
static Tk h_gec(Tk a,Tk b,double k){Tk r=k<.5?a:b;
#define G(f) r.f=mix(a.f,b.f,k)
 G(bakx);G(baky);G(saskin);G(egil);G(zipla);G(lx);G(ly);G(rx);G(ry);G(basik);
#undef G
 return r;}
static Tk h_bekle(double t){Tk k=TK0;k.bakx=.5*sin(t*.9);k.egil=.03*sin(t*1.7);k.lx+=5*sin(t*2);k.rx+=5*sin(t*2+1);return k;}
static Tk h_konus(double t){Tk k=h_bekle(t);k.agiz=((int)(t*9)*7%5)<3?3:0;k.rx=128+16*sin(t*5);k.ry=-222+26*sin(t*6.3);k.egil=.05*sin(t*4);return k;}
static Tk h_yuru(double t){Tk k=TK0;double q=t*9;k.zipla=16*fabs(sin(q));k.egil=.06*sin(q);k.lx=-92-26*sin(q);k.ly=-150+18*cos(q);k.rx=92-26*sin(q);k.ry=-150-18*cos(q);k.bakx=.8;return k;}
static Tk h_kos(double t){Tk k=TK0;double q=t*16;k.zipla=34*fabs(sin(q));k.egil=.12+.05*sin(q);k.lx=-60-70*sin(q);k.ly=-190+30*cos(q);k.rx=60-70*sin(q);k.ry=-190-30*cos(q);k.bakx=1;k.agiz=1;k.saskin=.4;return k;}
/* u: zıplamanın başından beri geçen süre, boy: yükseklik */
static Tk h_zipla(double u,double boy){Tk k=TK0;double p=cl(u/.62);k.zipla=u>0&&u<.62?boy*4*p*(1-p):0;k.basik=u>0?(u<.1?u*8:u<.62?-.5:.9*exp(-9*(u-.62))*cos((u-.62)*22)):0;k.agiz=3;double e=sin(p*PI);k.lx=mix(-112,-150,e);k.ly=mix(-140,-330,e);k.rx=mix(112,150,e);k.ry=mix(-140,-330,e);return k;}
static Tk h_sasir(double u){Tk k=TK0;double g=back(cl(u/.22));k.saskin=cl(g);k.agiz=u>.04?1:0;k.zipla=u<.35?70*sin(cl(u/.35)*PI):0;k.lx=mix(-112,-155,g);k.ly=mix(-140,-300,g);k.rx=mix(112,155,g);k.ry=mix(-140,-300,g);return k;}
static Tk h_korku(double t){Tk k=TK0;double z=3.5*sin(t*55);k.saskin=.75;k.agiz=2;k.lx=-34+z;k.ly=-196;k.rx=34+z;k.ry=-196;k.egil=.02*sin(t*47);k.bakx=.8*sin(t*3);k.basik=.35;return k;}
static Tk h_dans(double t){Tk k=TK0;double q=t*7;k.zipla=26*fabs(sin(q));k.egil=.14*sin(q);k.basik=.35*sin(2*q);k.lx=-140;k.ly=-230-90*sin(q);k.rx=140;k.ry=-230+90*sin(q);k.agiz=3;return k;}
static Tk h_goster(double u,int yon){Tk k=TK0;double g=back(cl(u/.3));k.bakx=yon*.9*cl(g);k.agiz=3;if(yon>0){k.rx=mix(112,205,g);k.ry=mix(-140,-235,g);}else{k.lx=mix(-112,-205,g);k.ly=mix(-140,-235,g);}return k;}
static Tk h_dusun(double t){Tk k=TK0;k.rx=30;k.ry=-212+4*sin(t*5);k.bakx=.55;k.baky=-.8;k.agiz=2;k.egil=.09+.02*sin(t*2);return k;}
static Tk h_salla(double t){Tk k=TK0;k.rx=158+26*sin(t*11);k.ry=-318;k.agiz=3;k.egil=.05*sin(t*5.5);return k;}
static Tk h_uzgun(double t){Tk k=TK0;k.agiz=4;k.baky=.8;k.egil=.05+.02*sin(t*1.4);k.basik=.3;k.lx=-96;k.ly=-112;k.rx=96;k.ry=-112;return k;}
static Tk h_yorul(double t){Tk k=h_uzgun(t);k.agiz=1;k.basik=.5+.25*sin(t*6);k.baky=.3;return k;}
/* düşen, dönen, uçan Topkafa: aci radyan, gövde ortasından döner */
static void topkafa_don(C*c,double x,double y,double s,double t,Tk k,double aci){cairo_save(c);cairo_translate(c,x,y-250*s);cairo_rotate(c,aci);cairo_translate(c,0,250*s);topkafa(c,0,0,s,t,k);cairo_restore(c);}
/* KAMERA: kam_ac ... çizim ... kam_kapat. (x,y) odak, z yakınlık (1 normal, 1'den küçük verme), sars piksel */
static void kam_ac(C*c,double x,double y,double z,double sars,double t){z*=1+sars/500.;double g=cl((z-1)*3),mx=540/z,my=960/z,fx=mix(540,x,g),fy=mix(960,y,g);double px=sars*sin(t*71)/z,py=sars*cos(t*83)/z;fx=fmin(W-mx,fmax(mx,fx-px));fy=fmin(H-my,fmax(my,fy-py));cairo_save(c);cairo_translate(c,540,960);cairo_scale(c,z,z);cairo_translate(c,-fx,-fy);}
static void kam_kapat(C*c){cairo_restore(c);}
/* sahne geçişi: u kesmeden önce/sonra saniye (-.25..+.25), renkli daire kapanıp açılır */
static void gecis(C*c,double u,int h){if(u<-.25||u>.25)return;double r=1150*(u<0?-u/.25:u/.25);cairo_rectangle(c,0,0,W,H);cairo_new_sub_path(c);cairo_arc_negative(c,540,1000,r+.1,2*PI,0);dol(c,h,1);}
