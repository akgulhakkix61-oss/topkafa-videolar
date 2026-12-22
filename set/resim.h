/* Leonardo'nun çizdiği arka plan resimleri. Önce: bash resim.sh <ad> [url]  -> resim/<ad>.png hazır olur. Sonra m_resim(c,"ad"). */
static cairo_surface_t*resim_al(const char*ad){static struct{char a[48];cairo_surface_t*s;}K[24];static int n=0;for(int i=0;i<n;i++)if(!strcmp(K[i].a,ad))return K[i].s;
 char y[96];snprintf(y,96,"resim/%s.png",ad);cairo_surface_t*s=cairo_image_surface_create_from_png(y);if(cairo_surface_status(s)){fprintf(stderr,"resim yok: %s\n",y);exit(1);}
 if(n<24){snprintf(K[n].a,48,"%s",ad);K[n++].s=s;}return s;}
/* tam ekran arka plan; kam_ac içinde çağrılır */
static void m_resim(C*c,const char*ad){cairo_surface_t*s=resim_al(ad);cairo_save(c);cairo_scale(c,(double)W/cairo_image_surface_get_width(s),(double)H/cairo_image_surface_get_height(s));cairo_set_source_surface(c,s,0,0);cairo_pattern_set_filter(cairo_get_source(c),CAIRO_FILTER_BILINEAR);cairo_paint(c);cairo_restore(c);}
/* titreyen ışık: pencere, fener, ateş, ay. h renk (örnek 0xffb347), hiz 1 sakin 3 ateş */
static void f_titrek(C*c,double x,double y,double r,double t,int h,double hiz){glow(c,x,y,r,h,.24+.1*sin(t*3*hiz+x)+.05*sin(t*7.3*hiz+y));}
/* havada uçuşan şeyler, tüm ekran. tip 0 ateş böceği, 1 toz, 2 kar, 3 yağmur, 4 köz, 5 yaprak */
static void f_ucusan(C*c,double t,int tip,int n){for(int i=0;i<n;i++){double a=rnd(i),b=rnd(i+91),d=.5+rnd(i+37);
 if(tip==0){glow(c,a*W+55*sin(t*.8+i),900+b*800+45*sin(t*1.1+i*3),24*d,0xfff3a0,.45+.45*sin(t*3+i*1.7));continue;}
 double v=tip==1?-18:tip==2?170:tip==3?1900:tip==4?-190:120,x=a*W+(tip==3?-t*v*.12*d:(tip==1?25:60)*sin(t*(.6+a)+i)),y=b*H+t*v*d;x=fmod(fmod(x,W+80)+W+80,W+80)-40;y=fmod(fmod(y,H+80)+H+80,H+80)-40;
 if(tip==1){circ(c,x,y,3.4*d);col(c,0xfff2cf,.35);cairo_fill(c);}
 else if(tip==2){circ(c,x,y,7*d);col(c,0xffffff,.85);cairo_fill(c);}
 else if(tip==3){cairo_move_to(c,x,y);cairo_line_to(c,x-5,y+46*d);cairo_set_line_width(c,3);col(c,0xbfd8ff,.42);cairo_stroke(c);}
 else if(tip==4)glow(c,x,y,15*d,0xff8a3a,.9);
 else{cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,t*2*d+i);ell(c,0,0,16*d,7*d);col(c,i%2?0xe98a2f:0xc9552b,.95);cairo_fill(c);cairo_restore(c);}}}
/* ortam ışığı: Topkafa ve eşyalar çizildikten SONRA, resmin havasına uydurur. gece 0x2a1a7a .16, gün batımı 0xff7a2a .10 */
static void f_ortam(C*c,int h,double a){cairo_save(c);cairo_rectangle(c,-200,-200,W+400,H+400);cairo_set_operator(c,CAIRO_OPERATOR_SOFT_LIGHT);col(c,h,cl(a*2.5));cairo_fill(c);cairo_restore(c);
 P*p=cairo_pattern_create_radial(540,1000,620,540,1000,1250);st(p,0,0x05030f,0);st(p,1,0x05030f,.5);cairo_rectangle(c,0,0,W,H);cairo_set_source(c,p);cairo_fill(c);cairo_pattern_destroy(p);}
