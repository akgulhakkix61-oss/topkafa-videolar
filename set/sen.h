/* SEN TARZI altyazı: söylenen kelime, sesle aynı anda sarı yanar. #include "altyazi.h" ve dizgi.py çıktısı "zaman.h" sonrası.
   soz(c,t): her karede sahneden sonra çağrılır. Satır başlangıçları LS[i], bitişleri LE[i], toplam süre SURE. */
static void soz(C*c,double t){for(int p=0;p<(int)(sizeof PAR/sizeof*PAR);p++){Par q=PAR[p];if(t<q.a||t>=q.b)continue;double g=cl((t-q.a)/.12),a=g*cl((q.b-t)/.1),boy=82;cairo_save(c);cairo_identity_matrix(c);ay_font(c,boy);double bo=boy*.27,en[14],top=-bo;for(int i=0;i<q.n;i++){en[i]=ay_en(c,q.w[i].m);top+=en[i]+bo;}
 int A=q.n,B=q.n,sat=1;double iy=top;
 #define SN_L(x,y) ({double e_=-bo;for(int z_=(x);z_<(y);z_++)e_+=en[z_]+bo;e_;})
 if(top>860&&q.n>1){iy=1e9;for(int i=1;i<q.n;i++){double m=fmax(SN_L(0,i),SN_L(i,q.n));if(m<iy){iy=m;A=i;}}sat=2;if(iy>880&&q.n>2){iy=1e9;for(int i=1;i<q.n-1;i++)for(int j=i+1;j<q.n;j++){double m=fmax(SN_L(0,i),fmax(SN_L(i,j),SN_L(j,q.n)));if(m<iy){iy=m;A=i;B=j;}}sat=3;}}
 int KS[4]={0,A,B,q.n};if(sat==2)KS[2]=q.n;double kc=iy>880?880/iy:1;cairo_translate(c,540,AY_Y);cairo_scale(c,kc*(.94+.06*g),kc*(.94+.06*g));cairo_push_group(c);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 for(int f=0;f<2;f++)for(int r=0;r<sat;r++){int i0=KS[r],i1=KS[r+1];double x=-SN_L(i0,i1)/2,y=(r-(sat-1)/2.)*boy*1.18+boy*.33;for(int i=i0;i<i1;i++){int on=t>=q.w[i].a-.03&&(i+1>=q.n||t<q.w[i+1].a-.03);cairo_new_path(c);cairo_move_to(c,x,y);cairo_text_path(c,q.w[i].m);if(!f){col(c,0x120c14,1);cairo_set_line_width(c,boy*.23);cairo_stroke(c);}else{col(c,on?0xffc93c:0xfff8ea,1);cairo_fill(c);}x+=en[i]+bo;}}
 cairo_pop_group_to_source(c);cairo_paint_with_alpha(c,a);cairo_restore(c);}}
