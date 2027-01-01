#include "engine.h"
#include <time.h>
Grid grid={28.75f,36.75f,0,.5f,10,2,3,5,2};
const u8 PU[4]={P1,P2,P3,P4}, NV[4]={B1,B1,B2,B3}, ST[6]={S2,S3,S4,S5,S6,S7}, RD[4]={R1,R2,R3,R4}, CU[4]={C1,C2,C3,Y3}, YL[4]={Y1,Y2,Y3,Y4}, GN[4]={G1,G2,G3,G4}, BL[4]={B1,B2,B3,B4}, DK[4]={K,S1,S2,S3};
const u8 liq[5][3]={{B2,B3,B4},{G2,G3,G4},{P2,P3,P4},{Y2,Y3,Y4},{R2,R3,R4}};
int rp(const u8*r,int n,float v){ int i=(int)(v*n); return r[i<0?0:i>=n?n-1:i]; }
float prof(float f){ static const float p[9]={.18f,.5f,.95f,.8f,.6f,.45f,.3f,.16f,.3f}; int i=(int)(f*9); return p[i<0?0:i>8?8:i]; }
void vcyl(int x0,int y0,int x1,int y1,const u8*r,int n){ for(int x=x0;x<=x1;x++)vl(x,y0,y1,N(rp(r,n,prof((x-x0+.5f)/(x1-x0+1))))); vl(x0-1,y0,y1,N(K));vl(x1+1,y0,y1,N(K));hl(x0,x1,y0-1,N(K));hl(x0,x1,y1+1,N(K)); }
void hcyl(int x0,int y0,int x1,int y1,const u8*r,int n){ for(int y=y0;y<=y1;y++)hl(x0,x1,y,N(rp(r,n,prof((y-y0+.5f)/(y1-y0+1))))); hl(x0,x1,y0-1,N(K));hl(x0,x1,y1+1,N(K));vl(x0-1,y0,y1,N(K));vl(x1+1,y0,y1,N(K)); }
void trap(int y0,int y1,int a0,int a1,int b0,int b1,const u8*r,int n){ for(int y=y0;y<=y1;y++){ float t=(float)(y-y0)/(y1-y0); int a=(int)(a0+(b0-a0)*t+.5f),b=(int)(a1+(b1-a1)*t+.5f); for(int x=a;x<=b;x++)px(x,y,N(rp(r,n,prof((x-a+.5f)/(b-a+1))))); px(a-1,y,N(K));px(b+1,y,N(K)); } }
void cable(int x0,int y0,int x1,int y1,int sag,int c,int hi){ int n=abs(x1-x0)+abs(y1-y0)+sag; for(int i=0;i<=n;i++){ float t=(float)i/n; int x=(int)(x0+(x1-x0)*t+.5f),y=(int)(y0+(y1-y0)*t+sag*4*t*(1-t)+.5f); px(x,y,c);px(x,y+1,c);if(hi>=0)px(x,y,hi);} }
void hazard(int x0,int y0,int x1,int y1){ for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)px(x,y,N(((x+y)>>2&1)?Y3:S1)); }
void shadow(int cx,int cy,int rx,int ry){ for(int y=-ry;y<=ry;y++)for(int x=-rx;x<=rx;x++){ float d=(float)x*x/(rx*rx)+(float)y*y/(ry*ry); if(d<.55f||(d<1&&((x+y)&1)))px(cx+x,cy+y,N(S1)); } }
int shelf(int i){ return (int)floorf(grid.oy+i*grid.ch-2.25f+.5f)-1; } // last pixel row of the board above icon row i: ~8 px clear above icons, ~6 below labels
// open cabinet whose shelves follow the desktop icon grid
static void cabinet(int x0,int y0,int x1,int y1,int col0,int cols,int row0,int rows,const u8*r,int door,int kind){
 rect(x0,y0,x1,y1,N(S3)); int f0=(int)(grid.ox+col0*grid.cw), f1=(int)(grid.ox+(col0+cols)*grid.cw+.49f); (void)kind;
 for(int i=0;i<rows;i++){ int t=shelf(row0+i)+1, b=shelf(row0+i+1)-1; if(t<y0+3)t=y0+3; rect(f0,t,f1,b-1,N(S3)); if(i)hl(f0,f1,t,N(S2)); hl(f0,f1,b,N(r[3])); hl(f0,f1,b+1,N(r[1])); } // plain flat back so icons and labels stay readable
 for(int c=1;c<cols;c++){ int x=(int)ceilf(grid.ox+(col0+c)*grid.cw)-1; vl(x,y0+3,y1-3,N(r[2])); vl(x+1,y0+3,y1-3,N(r[0])); }
 // carcass
 if(x0>=0){ rect(x0,y0,f0-1,y1,N(r[2])); vl(x0,y0,y1,N(K)); vl(x0+1,y0,y1,N(r[3])); }
 rect(f1,y0,x1,y1,N(r[2])); vl(f1,y0,y1,N(K)); vl(f1+1,y0,y1,N(r[3])); vl(x1,y0,y1,N(K)); if(y0>=0){ rect(x0,y0,x1,y0+2,N(r[2])); hl(x0,x1,y0,N(K)); hl(x0+1,x1-1,y0+1,N(r[3])); }
 int yb=shelf(row0+rows)+1; if(yb<y1){ rect(x0,yb,x1,y1,N(r[1])); hl(x0,x1,yb,N(r[2])); hl(x0,x1,y1,N(K)); hl(x0+3,x1-3,(yb+y1)/2,N(r[0])); }
 // door, swung out towards the viewer
 for(int i=0;i<=door;i++){ int x=x1+1+i, a=y0-i/4, z=y1+i/3; vl(x,a,z,N(i==0?K:i==door?K:i==1?r[1]:i==door-1?r[3]:r[2])); if(y0>=0){px(x,a,N(K));px(x,a+1,N(r[3]));} px(x,z,N(K)); px(x,z-1,N(r[1])); 
  if(i>3&&i<door-3){ int m=(a+z)/2; for(int v=0;v<4;v++){ px(x,a+12+v*4,N(r[0])); px(x,a+13+v*4,N(r[3])); px(x,z-14-v*4,N(r[0])); px(x,z-13-v*4,N(r[3])); } if(i==4||i==door-4)for(int y=a+32;y<z-32;y++)px(x,y,N(r[1])); else { px(x,a+32,N(r[1])); px(x,z-32,N(r[3])); } (void)m; } }
 for(int i=0;i<3;i++){ int y=(y0<0?0:y0)+16+i*((y1-(y0<0?0:y0))-40)/2; rect(x1-1,y,x1+2,y+6,N(S4)); vl(x1-1,y,y+6,N(S6)); hl(x1-1,x1+2,y+7,N(K)); } }
int dith(int x,int y,float v){ return (int)floorf(v+(bayer4[y&3][x&3]+.5f)/16.f-.5f); }
void relight(int (*f)(int,int,float)){ for(int y=0;y<H;y++)for(int x=0;x<W;x++){ int c=cv[y*W+x]; if(c<80||c>=120)continue; int l=f(x,y,(bayer4[y&3][x&3]+.5f)/16.f); if(l>=0)cv[y*W+x]=(u8)(l*40+c-80); } }
float T, amb=1, flash, shake, busy, catm, btn; int lights=1, hov, hold, mx=-1, my=-1, cur; u32 frame; Part pt[160]; int np;
static const Scene*const all[NSCENE]={&s_lab,&s_tele,&s_super,&s_nuke}; static const Scene*S=&s_lab; static int qk=-1,qa=-1,qf=-1;
void emit(int k,float x,float y,float vx,float vy,float life,int c){ if(np<LEN(pt)){ Part*p=&pt[np++]; p->k=(u8)k;p->x=x;p->y=y;p->vx=vx;p->vy=vy;p->t=0;p->life=life;p->c=(u8)c; } }
void confetti(float x,float y){ for(int i=0;i<34;i++)emit(P_CONF,x,y,(rnd()-.5f)*130,-60-rnd()*80,1.6f+rnd()*.8f,(int)(rnd()*6)); }
void bolt(float x0,float y0,float x1,float y1,float j,int core,int glow){ if(j<1.6f){ int a=(int)x0,b=(int)y0,c=(int)x1,d=(int)y1; if(glow>=0){line(a+1,b,c+1,d,glow);line(a,b+1,c,d+1,glow);} line(a,b,c,d,core); return; }
 float m=.35f+rnd()*.3f, nx=y0-y1, ny=x1-x0, l=sqrtf(nx*nx+ny*ny)+.01f, o=(rnd()-.5f)*2*j; float x=x0+(x1-x0)*m+nx/l*o, y=y0+(y1-y0)*m+ny/l*o; bolt(x0,y0,x,y,j*.55f,core,glow); bolt(x,y,x1,y1,j*.55f,core,glow); if(j>5&&rnd()<.4f)bolt(x,y,x+(x1-x0)*.25f+(rnd()-.5f)*16,y+(y1-y0)*.25f+(rnd()-.5f)*16,j*.4f,glow<0?core:glow,-1); }
void bracket(int a,int b,int c,int d){ int k=E((int)(T*4)&1?Y4:WH); for(int i=0;i<4;i++){ px(a+i,b,k);px(a,b+i,k);px(c-i,b,k);px(c,b+i,k);px(a+i,d,k);px(a,d-i,k);px(c-i,d,k);px(c,d-i,k); } }
void pedestal(int x){ shadow(x,350,13,4); box(x-7,322,x+7,348,N(S4),N(K)); vl(x-6,323,347,N(S6)); hazard(x-6,338,x+6,342); box(x-10,317,x+10,322,N(Y3),N(K)); hl(x-9,x+9,318,N(Y4)); }
void d_button(int x){ int p=btn>2.3f; ell(x,315+p*2,7,2.4f,N(K)); if(!p)rect(x-6,312,x+6,314,N(R3)); ell(x,312+p*3,6,2,E(btn>0&&((int)(T*8)&1)?R4:R3)); hl(x-3,x,311+p*3,E(PK)); }
void clock_str(char*s,int utc){ static int v[2][2]; static int nx; if((int)T>=nx||nx>(int)T+2){ time_t t=time(0); struct tm m; localtime_s(&m,&t); v[0][0]=m.tm_hour;v[0][1]=m.tm_min; gmtime_s(&m,&t); v[1][0]=m.tm_hour;v[1][1]=m.tm_min; nx=(int)T+1; } int h=v[utc][0],m=v[utc][1]; s[0]=(char)('0'+h/10);s[1]=(char)('0'+h%10);s[2]=(int)T&1?':':' ';s[3]=(char)('0'+m/10);s[4]=(char)('0'+m%10);s[5]=0; }
static int caty(void){ return shelf(grid.frow)-2; }
static void d_cat(void){ static const char*const S[]={
 "..oo....oo..............",
 "..oao..oao....ooooooo...",
 "..oaaooaao..oodabdabdoo.",
 ".oaadaadaaoodabbdabbdaao",
 ".oaaaaaaaaaadaaadaaadaao",
 ".oaaaaaaaaaaaaaaaaaaaaao",
 ".oawwppwwaaaaaaaaaaaaaao",
 "..oawwwwaaaaaaaaaaaaaaao",
 "...oaaaaaaaaaaaaaaaaadao",
 "..owwoowwoaaaaaaaaaddao.",
 "..ooooooooooooooooooooo." };
 int x=96,y=caty()-11,br=(int)(sinf(T*1.6f)*.5f+.6f); if(catm>0&&((int)(T*8)&1))x+=0; hl(x+2,x+24,y+11,N(B1)); spr(x,y,S,LEN(S),0); if(br){ hl(x+14,x+20,y,N(K)); hl(x+14,x+20,y+1,N(Y3)); px(x+13,y+1,N(K)); px(x+21,y+1,N(K)); }
 int bl=(int)(T*10)%47<2; if(catm>0&&!bl){ px(x+3,y+4,N(K));px(x+4,y+3,N(K));px(x+5,y+4,N(K)); px(x+7,y+4,N(K));px(x+8,y+3,N(K));px(x+9,y+4,N(K)); } else if((hov==H_CAT||catm<0&&((int)(T)%23)<3)&&!bl){ rect(x+4,y+4,x+4,y+5,E(G4));rect(x+8,y+4,x+8,y+5,E(G4)); } else { hl(x+3,x+4,y+5,N(K));hl(x+8,x+9,y+5,N(K)); }
 float f=catm>0?6.f:1.4f; for(int i=0;i<7;i++){ int tx=x+23+(int)(sinf(T*f+i*.28f)*i*.22f+i*.25f), ty=y+8+i; px(tx-1,ty,N(K)); px(tx,ty,N(i%4==3?Y1:Y2)); px(tx+1,ty,N(i%4==3?Y1:Y3)); px(tx+2,ty,N(K)); if(i==6)hl(tx,tx+1,ty+1,N(K)); }
 if(catm<=0&&hov!=H_CAT){ int k=(int)(T*1.2f)%5; if(k>0)text(x+1-k,y-4-k*3,"Z",E(k>3?S4:S6)); } }
static void d_parts(void){ for(int i=0;i<np;i++){ int x=(int)pt[i].x,y=(int)pt[i].y; float q=pt[i].t/pt[i].life; switch(pt[i].k){
 case P_FOG:{ float r=2.5f+q*7; int cut=(int)((1-q)*11); for(int b=(int)-r;b<=(int)r;b++)for(int a=(int)(-r*1.5f);a<=(int)(r*1.5f);a++)if(a*a/2.2f+b*b<=r*r&&bayer4[(y+b)&3][(x+a)&3]<cut)px(x+a,y+b,b<-r*.3f?N(S7):N(S6)); break; }
 case P_BUB: px(x,y,E(WH)); break;
 case P_HEART:{ static const u8 h[]={0x1b,0x1f,0x1f,0x0e,0x04}; for(int b=0;b<5;b++)for(int a=0;a<5;a++)if(h[b]>>a&1&&(q<.7f||(a+b)&1))px(x+a,y+b,E(b==0||a?PK:WH)); break; }
 case P_STEAM:{ int c=liq[pt[i].c%5][2]; if(pt[i].c==3)c=S7; px(x,y,E(c)); if(q<.6f){px(x+1,y,E(c));px(x,y+1,E(c));} break; }
 case P_STAR:{ int n=(int)(4+pt[i].c); float l=sqrtf(pt[i].vx*pt[i].vx+pt[i].vy*pt[i].vy)+.01f; for(int j=0;j<n;j++)if(q<.8f||j&1)px((int)(pt[i].x-pt[i].vx/l*j),(int)(pt[i].y-pt[i].vy/l*j),E(j<2?WH:j<n/2?B4:B3)); break; }
 case P_CONF:{ static const u8 c[]={R4,Y4,G4,B4,P4,PK}; px(x,y,E(c[pt[i].c%6])); if((int)(pt[i].t*9+i)&1)px(x+1,y,E(c[pt[i].c%6])); else px(x,y+1,E(c[pt[i].c%6])); break; } } } }
static int hit(int x,int y){ int cy=caty(); if(x>=92&&x<=126&&y>=cy-15&&y<cy)return H_CAT; int r=S->hit?S->hit(x,y):0; if(r)return r; for(int i=0;i<S->nhot;i++){ const Hot*h=&S->hot[i]; if(x>=h->x0&&x<=h->x1&&y>=h->y0&&y<=h->y1)return h->id; } return 0; }
static void d_hover(void){ if(!hov||hov==H_CAT)return; for(int i=0;i<S->nhot;i++){ const Hot*h=&S->hot[i]; if(h->id!=hov||!h->tag||mx<h->x0||mx>h->x1||my<h->y0||my>h->y1)continue; bracket(h->x0-2,h->y0-2,h->x1+2,h->y1+2); int w=(int)strlen(h->tag)*4, x=(h->x0+h->x1)/2-w/2, y=h->y0-11; if(y<H-398)y=h->y0+4; if(x+w>W-3)x=W-3-w; rect(x-2,y-2,x+w,y+6,E(K)); text(x,y,h->tag,E(Y4)); return; } }
void scene_do(int id){ busy=1.5f; switch(id){ case H_CAT: catm=3.2f; for(int j=0;j<4;j++)emit(P_HEART,103+rnd()*22,caty()-16.f,(rnd()-.5f)*8,-10-rnd()*8,1.3f+rnd()*.9f,0); return; case H_LAMP: lights^=1; return; case H_BUTTON: btn=2.6f; catm=2; shake=.5f; break; } S->act(id); }
void scene_enter(int n){ cur=n<0||n>=NSCENE?0:n; S=all[cur]; np=0; hov=hold=0; btn=flash=shake=0; busy=1; qk=-1; if(S->enter)S->enter();
 cv=bg; memset(bg,0,W*H); mm=MM_RESET; px(0,0,0); mm=MM_OFF; S->paint(); mm=MM_MARK;
 int f1=(int)(grid.acol*grid.cw+.5f), bot=(int)(grid.oy+grid.rows*grid.ch)+6, fx0=(int)(grid.fcol*grid.cw)-4, fx1=(int)((grid.fcol+grid.fcols)*grid.cw+.5f)+4;
 for(int y=0;y<5;y++)for(int x=0;x<fx1+20;x++)if((x+y)&1)px(x,bot+1+y,DD(S1));
 cabinet(fx0,shelf(grid.frow)-2,fx1,bot,grid.fcol,grid.fcols,grid.frow,grid.rows-grid.frow,S->file,15,1); cabinet(-4,-3,f1+4,bot,0,grid.acol,0,grid.rows,S->app,17,0); mm=MM_OFF; }
int scene_step(float dt,int x,int y,int on,int down,int click){ T+=dt; frame++; mx=on?x:-1;my=on?y:-1; hov=on?hit(x,y):0; hold=on&&down?hov:0; if(on&&click&&hov)scene_do(hov);
 if(catm>0)catm-=dt; if(btn>0)btn-=dt; if(shake>0)shake-=dt; if(busy>0)busy-=dt; flash=flash>.02f?flash*powf(.02f,dt):0; amb+=((float)lights-amb)*fminf(1,dt*7); if(fabsf(amb-lights)<.02f)amb=(float)lights;
 int live=S->step(dt);
 for(int i=0;i<np;){ Part*p=&pt[i]; p->t+=dt; if(p->t>=p->life){*p=pt[--np];continue;} p->x+=p->vx*dt; p->y+=p->vy*dt;
  if(p->k==P_FOG){ if(p->y<346)p->vy+=46*dt; else{p->y=346+(float)(i%5);p->vy=0;if(fabsf(p->vx)<9)p->vx+=(i&1?14:-14)*dt;} p->vx*=1-dt*.35f; } if(p->k==P_CONF){p->vy+=150*dt; if(p->y>356){p->y=356;p->vy=p->vx=0;}} i++; }
 return live||busy>0||flash>0||shake>0||np>24||amb!=(float)lights||btn>0; }
int scene_palette(u32*o){ int k=S->pal(0),a=(int)(amb*8+.5f),f=(int)(flash*5+.5f); if(k==qk&&a==qa&&f==qf)return 0; qk=k;qa=a;qf=f; Pal p; memset(&p,0,sizeof p); S->pal(&p); u32 b[NC]; memcpy(b,base,sizeof b); for(int i=0;i<p.n;i++)b[p.over[i].i]=p.over[i].c; palette(o,b,a/8.f,p.gas,p.x,p.glow,f/5.f); return 1; }
void scene_draw(void){ memcpy(fr,bg,W*H); cv=fr; mm=MM_OFF; S->draw(); mm=MM_OFF; d_cat(); d_parts(); d_hover(); if(shake>0&&frame&1)memmove(fr,fr+W,W*(H-1)); }
u32 lerpc(u32 a,u32 b,float t){ u32 r=0; for(int s=0;s<24;s+=8){ int p=a>>s&255,q=b>>s&255; r|=(u32)(p+(q-p)*t)<<s; } return r; }
// A tapered sleeve or leg, drawn row by row; c = shade, base, light
void limb(int x0,int y0,int x1,int y1,int w0,int w1,const u8*c,int in){ int n=abs(y1-y0),d=y1>y0?1:-1; for(int i=0;i<=n;i++){ int x=x0+(int)roundf((float)(x1-x0)*i/(n?n:1)), w=(w0*(n-i)+w1*i+n/2)/(n?n:1), y=y0+i*d; hl(x-w,x+w,y,N(c[1])); px(x-w,y,N(c[2])); px(x+w,y,N(c[0])); px(x-w-1,y,N(in>0?c[0]:K)); px(x+w+1,y,N(in<0?c[0]:K)); } }
void seated(int x,const u8*h,const u8*c,int typing,int look,int hair){ int b=(int)(sinf(T*1.3f+x)*.5f+.5f), y=245+b, l=x+look*2, sk=hair==2?T3:C3;
 // five-star base and gas lift
 rect(x-1,317,x+1,337,N(S3)); vl(x-1,317,337,N(S5)); rect(x-3,317,x+3,325,N(K)); rect(x-2,317,x+2,324,N(S3)); vl(x-2,317,324,N(S5)); for(int i=-15;i<=15;i++){ int k=337+abs(i)/3; px(x+i,k,N(S4)); px(x+i,k+1,N(S2)); px(x+i,k+2,N(K)); } vl(x,337,343,N(S3)); for(int i=-1;i<2;i++){ int k=i?343:344; rect(x+i*15-1,k,x+i*15+1,k+2,N(K)); px(x+i*15-1,k,N(S4)); }
 // back, then the arms bent towards the keyboard
 for(int j=0;j<50;j++){ static const u8 sl[]={4,6,9,11,13}; int w=j<5?sl[j]:j<28?12:11,t=j>38,o=j<5||j>22?K:c[0]; hl(x-w,x+w,y+19+j,N(t?S2:c[1])); hl(x-w,x-w+(j<4?1:3),y+19+j,N(t?S3:c[j<5?2:1])); hl(x+w-2,x+w,y+19+j,N(t?S1:c[0])); px(x-w-1,y+19+j,N(o)); px(x+w+1,y+19+j,N(o)); if(j>12&&j<34)px(x,y+19+j,N(c[0])); }
 for(int s=-1;s<=1;s+=2){ int o=typing&&((int)(T*7)+(s>0))&1; limb(x+s*13,y+23,x+s*15,y+33,2,3,c,-s); limb(x+s*15,y+34,x+s*16,y+41-o,3,3,c,0); hl(x+s*16-2,x+s*16+2,y+42-o,N(c[0])); hl(x+s*16-2,x+s*16+2,y+43-o,N(K)); }
 // neck, head, hair
 rect(x-3,y+14,x+3,y+18,N(T2)); hl(x-3,x+3,y+15,N(sk)); hl(x-3,x+3,y+16,N(sk)); hl(x-5,x+5,y+19,N(c[2])); hl(x-4,x+4,y+20,N(c[0]));
 ell(l,y+8,7.5f,8.7f,N(K)); for(int s=-1;s<=1;s+=2){ rect(l+s*7-(s<0),y+8,l+s*7+(s>0),y+11,N(s<0?T2:sk)); vl(l+s*9,y+8,y+11,N(K)); }
 ell(l,y+8,6.5f,7.7f,N(h[1])); ell(l+4,y+9,2,5,N(h[0])); for(int i=-5;i<=2;i++){ int k=y+4+(i+1)*(i+1)/6; px(l+i,k,N(h[2])); if(i&1)vl(l+i,k,k+3,N(h[2])); } vl(l-4,y+10,y+13,N(h[0])); vl(l-1,y+9,y+13,N(h[0])); vl(l+2,y+8,y+13,N(h[0]));
 if(hair==1){ for(int j=0;j<17;j++){ int w=j<12?7:7-(j-11)/2; hl(l-w,l+w,y+8+j,N(h[1])); hl(l+w-2,l+w,y+8+j,N(h[0])); px(l-w-1,y+8+j,N(K)); px(l+w+1,y+8+j,N(K)); if(j<14){ px(l-3,y+8+j,N(h[2])); px(l+1,y+9+j,N(h[0])); } } hl(l-4,l+4,y+25,N(K)); }
 else { hl(l-4,l+4,y+14,N(h[0])); hl(l-3,l+3,y+15,N(h[0])); px(l-2,y+16,N(h[0])); px(l+2,y+16,N(h[0])); if(hair==2){ hl(l-1,l+2,y+3,N(h[0])); px(l-2,y+4,N(h[0])); px(l+3,y+4,N(h[0])); } }
 if(hair<2){ for(int i=-7;i<=7;i++){ int k=y-1+i*i/8; px(l+i,k,N(S4)); px(l+i,k-1,N(K)); } for(int s=-1;s<=1;s+=2){ int q=l+s*8; rect(q-1,y+5,q+1,y+12,N(S2)); vl(q-(s>0?-1:1),y+6,y+11,N(S5)); vl(q+s*2,y+6,y+11,N(K)); hl(q-1,q+1,y+4,N(K)); hl(q-1,q+1,y+13,N(K)); } }
 // chair: armrests, mesh back, cushion
 for(int s=-1;s<=1;s+=2){ rect(x+s*17-1,291,x+s*17+1,311,N(S2)); vl(x+s*17-1,291,311,N(S4)); rect(x+s*17-3,289,x+s*17+3,291,N(S1)); hl(x+s*17-3,x+s*17+3,289,N(S4)); hl(x+s*17-3,x+s*17+3,292,N(K)); }
 for(int j=0;j<29;j++){ int w=j<3?8+j:j<18?11:11-(j-17)/4; hl(x-w,x+w,280+j,N(S2)); px(x-w-1,280+j,N(K)); px(x+w+1,280+j,N(K)); px(x-w,280+j,N(S4)); px(x+w,280+j,N(S1)); if(j>2&&j<25)for(int i=-w+2;i<w-1;i++)if((i+j)&1)px(x+i,280+j,N(S1)); } hl(x-8,x+8,279,N(K)); hl(x-8,x+8,280,N(S5)); hl(x-10,x+10,296,N(S3)); hl(x-10,x+10,297,N(S1)); rect(x-2,300,x+2,311,N(S3)); vl(x-2,300,311,N(S5)); vl(x+3,300,311,N(K));
 for(int j=0;j<6;j++){ int w=j==0||j==5?14:16; hl(x-w,x+w,311+j,N(j<2?S4:j<4?S3:S2)); px(x-w-1,311+j,N(K)); px(x+w+1,311+j,N(K)); } hl(x-14,x+14,317,N(K)); }
void say(int x,int y,const char*s){ int w=(int)strlen(s)*4+4; if(x+w>W-4)x=W-4-w; rect(x-1,y,x+w+1,y+8,E(K)); rect(x,y-1,x+w,y+9,E(K)); rect(x,y,x+w,y+8,E(S7)); rect(x+4,y+9,x+7,y+10,E(S7)); px(x+4,y+11,E(S7)); px(x+3,y+11,E(K)); text(x+3,y+2,s,E(S1)); }
void window_frame(int a,int b,int c,int d,int n,const int*m){ for(int i=1;i<=5;i++){ int k=N(i==1?S1:i==2?S2:i==5?S6:S4); hl(a-i,c+i,b-i,k); hl(a-i,c+i,d+i,i==5?N(S2):k); vl(a-i,b-i,d+i,k); vl(c+i,b-i,d+i,i==5?N(S3):k); } for(int i=0;i<n;i++){ rect(m[i],b,m[i]+3,d,N(S3)); vl(m[i],b,d,N(S5)); vl(m[i]+3,b,d,N(S1)); } }
void monitor(int x,int y,int w,int h,int foot){ box(x-2,y-2,x+w+1,y+h+2,N(S2),N(K)); hl(x-1,x+w,y-1,N(S4)); rect(x,y,x+w-1,y+h-1,E(S1)); rect(x+w/2-3,y+h+3,x+w/2+3,foot-2,N(S3)); vl(x+w/2-3,y+h+3,foot-2,N(S5)); rect(x+w/2-9,foot-2,x+w/2+9,foot-1,N(S4)); hl(x+w/2-9,x+w/2+9,foot-2,N(S6)); }
