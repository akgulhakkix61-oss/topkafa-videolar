/* hikâye modu yazıları: saydam resim üretir.
   ./yaz alt <cikti.png> <metin>   altyazı bandı 1080x420 (videoda y 1190)
   ./yaz rozet <cikti.png> <metin> bölüm etiketi 1080x120 (videoda y 210)
   ./yaz soru <klasor> <kare sayısı> <üst> <s1> <s2>   soru kartı kareleri 1080x1000 (videoda y 0)
   ./yaz kapak <cikti.png> <1080x1920 png> <başlık> [bölüm] */
#include "../lib.h"
#include "../topkafa.h"
#include "../altyazi.h"
static cairo_surface_t*yz(int h){return cairo_image_surface_create(CAIRO_FORMAT_ARGB32,1080,h);}
static void bant(const char*yol,int y,int h,const char*m,int tip){cairo_surface_t*b=yz(1920);C*c=cairo_create(b);if(tip)rozet(c,m);else altyazi(c,m,0,9,4);cairo_surface_t*s=yz(h);C*d=cairo_create(s);cairo_set_source_surface(d,b,0,-y);cairo_paint(d);cairo_surface_write_to_png(s,yol);}
int main(int n,char**a){if(!strcmp(a[1],"alt"))bant(a[2],1190,420,a[3],0);else if(!strcmp(a[1],"rozet"))bant(a[2],210,120,a[3],1);
 else if(!strcmp(a[1],"soru")){for(int i=0;i<atoi(a[3]);i++){cairo_surface_t*s=yz(1000);C*c=cairo_create(s);P*p=cairo_pattern_create_linear(0,0,0,1000);st(p,0,0x0c0a10,.72*cl(i/8.));st(p,.75,0x0c0a10,.5*cl(i/8.));st(p,1,0x0c0a10,0);cairo_set_source(c,p);cairo_paint(c);d_soru(c,a[4],a[5],a[6],i/FPS);char f[300];sprintf(f,"%s/%04d.png",a[2],i);cairo_surface_write_to_png(s,f);cairo_destroy(c);cairo_surface_destroy(s);}}
 else{cairo_surface_t*s=cairo_image_surface_create_from_png(a[3]);C*c=cairo_create(s);P*p=cairo_pattern_create_linear(0,0,0,760);st(p,0,0x0c0a10,.62);st(p,1,0x0c0a10,0);cairo_set_source(c,p);cairo_rectangle(c,0,0,1080,760);cairo_fill(c);baslik(c,a[4],400,150,0xffd23f,1,1);if(n>5)rozet(c,a[5]);cairo_surface_write_to_png(s,a[2]);}
 return 0;}
