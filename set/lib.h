#include <cairo/cairo.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 1080
#define H 1920
#define FPS 30.0
#define PI 3.14159265358979
typedef cairo_t C; typedef cairo_pattern_t P;
static double cl(double x){return x<0?0:x>1?1:x;}
static double sm(double a,double b,double x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static double mix(double a,double b,double t){return a+(b-a)*t;}
static double back(double x){x=cl(x);double c=1.9;return 1+(c+1)*pow(x-1,3)+c*pow(x-1,2);}
static double rnd(int n){double s=sin(n*127.1+311.7)*43758.5453;return s-floor(s);}
static void hx(int h,double*r){r[0]=(h>>16&255)/255.;r[1]=(h>>8&255)/255.;r[2]=(h&255)/255.;}
static void col(C*c,int h,double a){double r[3];hx(h,r);cairo_set_source_rgba(c,r[0],r[1],r[2],a);}
static void st(P*p,double o,int h,double a){double r[3];hx(h,r);cairo_pattern_add_color_stop_rgba(p,o,r[0],r[1],r[2],a);}
static void rr(C*c,double x,double y,double w,double h,double r){cairo_new_sub_path(c);cairo_arc(c,x+w-r,y+r,r,-PI/2,0);cairo_arc(c,x+w-r,y+h-r,r,0,PI/2);cairo_arc(c,x+r,y+h-r,r,PI/2,PI);cairo_arc(c,x+r,y+r,r,PI,1.5*PI);cairo_close_path(c);}
static void fillv(C*c,double y0,double y1,int a,int b){P*p=cairo_pattern_create_linear(0,y0,0,y1);st(p,0,a,1);st(p,1,b,1);cairo_set_source(c,p);cairo_fill(c);cairo_pattern_destroy(p);}
static void fillh(C*c,double x0,double x1,int a,int b,int d){P*p=cairo_pattern_create_linear(x0,0,x1,0);st(p,0,a,1);st(p,.45,b,1);st(p,1,d,1);cairo_set_source(c,p);cairo_fill(c);cairo_pattern_destroy(p);}
static void circ(C*c,double x,double y,double r){cairo_new_sub_path(c);cairo_arc(c,x,y,r,0,2*PI);}
static void ell(C*c,double x,double y,double a,double b){cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,a,b);cairo_new_sub_path(c);cairo_arc(c,0,0,1,0,2*PI);cairo_restore(c);}
static void glow(C*c,double x,double y,double r,int h,double a){P*p=cairo_pattern_create_radial(x,y,0,x,y,r);st(p,0,h,a);st(p,.35,h,a*.42);st(p,1,h,0);cairo_save(c);cairo_set_operator(c,CAIRO_OPERATOR_ADD);cairo_set_source(c,p);cairo_rectangle(c,x-r,y-r,2*r,2*r);cairo_fill(c);cairo_restore(c);cairo_pattern_destroy(p);}
static void shadow(C*c,double x,double y,double a,double b){P*p=cairo_pattern_create_radial(0,0,0,0,0,1);st(p,0,0x0a1230,.6);st(p,1,0x0a1230,0);cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,a,b);cairo_set_source(c,p);cairo_arc(c,0,0,1,0,2*PI);cairo_fill(c);cairo_restore(c);cairo_pattern_destroy(p);}
static void font(C*c,const char*f,double s){cairo_select_font_face(c,f,CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL);cairo_set_font_size(c,s);}
/* ortalı metin */
static void txt(C*c,const char*s,double x,double y,double size,int h,double k,double a){ if(k<=0||a<=0)return;cairo_text_extents_t e;cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,k,k);font(c,"Anton",size);cairo_text_extents(c,s,&e);cairo_move_to(c,-e.width/2-e.x_bearing,size*.4);cairo_text_path(c,s);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);col(c,0x070b22,a);cairo_set_line_width(c,size*.16);cairo_stroke_preserve(c);col(c,h,a);cairo_fill(c);cairo_restore(c);}
/* kelime kelime gelen satır */
static void words(C*c,const char*s,double x,double y,double size,int h,int hot,int hotIdx,double t){char b[200];strcpy(b,s);char*w[12];int n=0;for(char*q=strtok(b," ");q;q=strtok(0," "))w[n++]=q;font(c,"Anton",size);double tot=0,wd[12],sp=size*.24;cairo_text_extents_t e;for(int i=0;i<n;i++){cairo_text_extents(c,w[i],&e);wd[i]=e.x_advance;tot+=wd[i]+(i?sp:0);}double cx=x-tot/2;for(int i=0;i<n;i++){double k=cl((t-i*.11)/.2);if(k>0)txt(c,w[i],cx+wd[i]/2,y,size,i==hotIdx?hot:h,.55+.45*back(k),cl(k*3));cx+=wd[i]+sp;}}

