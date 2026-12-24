/* HIZLI MERAK: her vuruşta tek renk zemin + tek büyük görsel. "vur" zemini ve giriş hareketini verir, çıkartma beyaz kenar ekler. */
static double hz_u;                                   /* vuruşun başından beri geçen saniye */
static void hz_zemin(C*c,int a,int b,double t){cairo_rectangle(c,-300,-300,W+600,H+600);fillv(c,0,H,a,b);
 cairo_save(c);cairo_translate(c,540,860);cairo_rotate(c,t*.05);for(int i=0;i<14;i++){double q=i*2*PI/14;cairo_move_to(c,0,0);cairo_line_to(c,2200*cos(q),2200*sin(q));cairo_line_to(c,2200*cos(q+PI/14),2200*sin(q+PI/14));cairo_close_path(c);}dol(c,0xffffff,.055);cairo_restore(c);}
static void cik_ac(C*c){cairo_push_group(c);}
static void cik_kapat(C*c,double k){P*p=cairo_pop_group(c);for(int i=0;i<16;i++){double q=i*2*PI/16;cairo_save(c);cairo_translate(c,k*cos(q),k*sin(q));col(c,0xffffff,1);cairo_mask(c,p);cairo_restore(c);}cairo_set_source(c,p);cairo_paint(c);cairo_pattern_destroy(p);}
/* giriş: tip 0 büyüyerek, 1 soldan, 2 sağdan, 3 yukarıdan düşer, 4 aşağıdan */
static void gir(C*c,double x,double y,double u,int tip){double g=back(cl(u/.2)),i=1-g;cairo_save(c);cairo_translate(c,x+(tip==1?-900*i:tip==2?900*i:0),y+(tip==3?-1100*i:tip==4?1100*i:0));double s=(tip==0?fmax(.01,g):1)*(1+.05*fmin(u,3));cairo_scale(c,s,s);cairo_rotate(c,tip==1?-.25*i:tip==2?.25*i:0);}
static void cik_yaz(C*c,const char*s,double x,double y,double b,int h,int k){cairo_text_extents_t e;cairo_save(c);cairo_select_font_face(c,"Poppins",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_BOLD);cairo_set_font_size(c,b);cairo_text_extents(c,s,&e);cairo_move_to(c,x-e.width/2-e.x_bearing,y-e.height/2-e.y_bearing);cairo_text_path(c,s);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);col(c,k,1);cairo_set_line_width(c,b*.16);cairo_stroke_preserve(c);dol(c,h,1);cairo_restore(c);}
