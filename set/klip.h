/* Animasyon kütüphanesinden çıkan klipleri filmin içine koyar. Klip: klip/<ad>.mp4 (kare hızı 30). u: klibin saniyesi, klip bitince son kare durur.
   m_klip tam ekran arka plan (4:5 klip kenarlardan kırpılır), e_klip kart/ekran/tablo içinde. Üstüne Topkafa, f_... ve altyazı çizilebilir. */
#include <sys/stat.h>
typedef struct{char ad[48];int g,y,n,son;FILE*p;unsigned char*b;cairo_surface_t*s;}Klip;
static Klip*klip_al(const char*ad){static Klip K[12];static int n=0;for(int i=0;i<n;i++)if(!strcmp(K[i].ad,ad))return K+i;
 if(n>=12){fprintf(stderr,"en çok 12 klip\n");exit(1);}Klip*k=K+n++;snprintf(k->ad,48,"%s",ad);
 for(const char*q=ad;*q;q++)if(!((*q>='a'&&*q<='z')||(*q>='0'&&*q<='9')||*q=='-')){fprintf(stderr,"klip adı yalnız a-z 0-9 -: %s\n",ad);exit(1);}
 char c[260];snprintf(c,260,"ffprobe -v error -count_packets -select_streams v:0 -show_entries stream=width,height,nb_read_packets -of csv=p=0 klip/%s.mp4",ad);
 FILE*f=popen(c,"r");if(!f||fscanf(f,"%d,%d,%d",&k->g,&k->y,&k->n)!=3){fprintf(stderr,"klip yok: klip/%s.mp4\n",ad);exit(1);}pclose(f);
 k->s=cairo_image_surface_create(CAIRO_FORMAT_RGB24,k->g,k->y);k->b=malloc((size_t)k->g*k->y*4);k->son=-1;return k;}
static cairo_surface_t*klip_kare(const char*ad,double u){Klip*k=klip_al(ad);int i=(int)floor(u*30+.5);if(i<0)i=0;if(i>=k->n)i=k->n-1;if(i==k->son)return k->s;
 if(!k->p||i<k->son||i>k->son+45){if(k->p)pclose(k->p);char c[260];snprintf(c,260,"ffmpeg -v error -ss %.4f -i klip/%s.mp4 -f rawvideo -pix_fmt bgra - 2>/dev/null",i?(i-.5)/30.:0.,ad);k->p=popen(c,"r");k->son=i-1;}
 size_t B=(size_t)k->g*k->y*4;while(k->son<i){if(fread(k->b,1,B,k->p)!=B)break;k->son++;}k->son=i;
 cairo_surface_flush(k->s);int st=cairo_image_surface_get_stride(k->s);unsigned char*d=cairo_image_surface_get_data(k->s);for(int y=0;y<k->y;y++)memcpy(d+(size_t)y*st,k->b+(size_t)y*k->g*4,k->g*4);cairo_surface_mark_dirty(k->s);return k->s;}
/* tam ekran; kam_ac içinde çağrılırsa kamera klibi de oynatır */
static void m_klip(C*c,const char*ad,double u){cairo_surface_t*s=klip_kare(ad,u);double g=cairo_image_surface_get_width(s),y=cairo_image_surface_get_height(s),o=fmax(W/g,H/y);cairo_save(c);cairo_rectangle(c,0,0,W,H);cairo_clip(c);cairo_translate(c,W/2.-g*o/2,H/2.-y*o/2);cairo_scale(c,o,o);cairo_set_source_surface(c,s,0,0);cairo_pattern_set_extend(cairo_get_source(c),CAIRO_EXTEND_PAD);cairo_paint(c);cairo_restore(c);}
/* merkez x,y; genişlik g; yukseklik h (0: klibin kendi oranı); r köşe; aci derece. Beyaz kenarlı kart, gölgeli */
static void e_klip(C*c,const char*ad,double u,double x,double y,double g,double h,double r,double aci){cairo_surface_t*s=klip_kare(ad,u);double kg=cairo_image_surface_get_width(s),ky=cairo_image_surface_get_height(s);if(h<=0)h=g*ky/kg;double o=fmax(g/kg,h/ky);
 cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,aci*PI/180);rr(c,-g/2-4,-h/2+14,g+20,h+14,r+10);col(c,0x070b22,.35);cairo_fill(c);rr(c,-g/2-12,-h/2-12,g+24,h+24,r+12);col(c,0xffffff,1);cairo_fill(c);
 rr(c,-g/2,-h/2,g,h,r);cairo_clip(c);cairo_scale(c,o,o);cairo_set_source_surface(c,s,-kg/2,-ky/2);cairo_paint(c);cairo_restore(c);}
