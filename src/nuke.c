// Room 4: reactor control room; the window looks into the pool, lit by Cherenkov light.
#include "engine.h"
enum { A_POOL=1,A_CORE,A_RODS,A_PHONE,A_GEIGER,A_DONUT,A_MAN,A_SUIT,A_DRUM,A_ANN,A_GAUGE,A_CHART,A_DUCK,A_RACK,A_W0,A_W1 };
#define X0 170
#define Y0 44
#define X1 633
#define Y1 214
#define SURF 98
#define KX 402
#define KY 176
static const Hot hot[]={ {570,310,590,348,H_BUTTON,"SCRAM"},{346,124,460,199,A_CORE,"PULSE CORE"},{366,82,438,116,A_RODS,"CONTROL RODS"},{242,130,322,198,A_RACK,"SPENT FUEL"},{484,130,566,198,A_RACK,"SPENT FUEL"},{210,234,290,262,A_GAUGE,"GAUGES"},{386,232,424,262,A_RODS,"ROD DRIVE"},{430,232,480,262,A_CHART,"RECORDER"},
 {500,250,524,268,A_PHONE,"HOTLINE"},{232,254,262,268,A_DONUT,"DONUTS"},{476,252,496,268,A_GEIGER,"GEIGER"},{316,242,350,316,A_MAN,0},{168,262,202,347,A_SUIT,"HAZMAT"},{600,296,634,347,A_DRUM,"DRUM"},{176,4,628,36,A_ANN,0},{X0,Y0,X1,51,H_LAMP,0},{X0,87,X1,Y1,A_POOL,0} };
static float pw=.86f, lift=.55f, liftt=.55f, pulse, scram, ring, gg, mant, suit, goo, rx=240, ry=150, rvx, tone, chartt; static int quip, donuts=5, rface=1, safe=128, annm; static u8 chart[48]; static struct { float x,y,v,y0; } bub[26]; static struct { float x,y,t,s; } rip[8]; static float rackt,duckt,gox,goy,stay; static struct { float x,d,w,hop; } wk[2]={{260,1,0,0},{520,-1,1,0}};

// The pool is ray-cast once: camera above the near edge looking down, rays bend at the water surface.
#define HC 16.f   // eye height above the deck, metres
#define FL 270.f  // focal length, pixels
#define YO 70     // screen row + YO = pixels below the horizon
#define PXH 13.f  // half width of the pool
#define PY0 16.f
#define PY1 28.f
#define WZ -.5f   // water level
#define DZ -8.f   // floor
typedef struct { float x0,y0,z0,x1,y1,z1; } Box3;
static const Box3 bx[3]={{-4.2f,20.6f,-7.6f,4.2f,26.2f,-5.f},{-12.2f,20.2f,DZ,-7.4f,26.2f,-6.2f},{7.4f,20.2f,DZ,12.2f,26.2f,-6.2f}};
static float frac(float v){ return v-floorf(v); }
static float cored(float x,float y,float z){ float dx=fmaxf(0,fabsf(x)-3.4f),dy=fmaxf(0,fabsf(y-23.4f)-2.2f),dz=fmaxf(0,fabsf(z+6)-.8f); return sqrtf(dx*dx+dy*dy+dz*dz); }
static int decky(float y){ return (int)(FL*HC/y)-YO; }
static int airy(float y,float z){ return (int)(FL*(HC-z)/y)-YO; }
static int airx(float x,float y){ return KX+(int)roundf(FL*x/y); }
static int watery(float x,float y,float z){ float a=1,b=y,r=sqrtf(1+x*x/(y*y)); for(int i=0;i<14;i++){ float e=(a+b)/2,s=e*r/sqrtf(e*e*r*r+(HC-WZ)*(HC-WZ))/1.33f,far=e+(WZ-z)*s/sqrtf(1-s*s)/r; if(far<y)a=e; else b=e; } return (int)(FL*(HC-WZ)/a)-YO; } // screen row of a point under water
static float halfw(int y){ return PXH*(y+YO)/HC; }
static int inpool(int x,int y){ return y>decky(PY1)+3&&y<decky(PY0)&&fabsf((float)(x-KX))<halfw(y)-3; }
static void put(int x,int y,float v){ int k=dith(x,y,v); px(x,y,X(k<0?0:k>7?7:k)); }
static void water(int x,int y,float u,float v){ float t=(HC-WZ)/v, r=sqrtf(1+u*u), len=sqrtf(1+u*u+v*v), h=r/len/1.33f, c=sqrtf(1-h*h), ox=u*t, oy=t, dx=u/r*h, dy=h/r, dz=-c;
 float best=(WZ-DZ)/c; int id=0; float tf=(PY1-oy)/dy; if(tf<best){best=tf;id=1;} if(dx!=0){ float ts=((dx>0?PXH:-PXH)-ox)/dx; if(ts<best){best=ts;id=2;} }
 int face=0; for(int i=0;i<3;i++){ const Box3*b=&bx[i]; float n0=0,n1=best; int f=0; const float o[3]={ox,oy,WZ},d[3]={dx,dy,dz},lo[3]={b->x0,b->y0,b->z0},hi[3]={b->x1,b->y1,b->z1}; int ok=1; for(int a=0;a<3&&ok;a++){ if(fabsf(d[a])<1e-6f){ if(o[a]<lo[a]||o[a]>hi[a])ok=0; continue; } float p=(lo[a]-o[a])/d[a],q=(hi[a]-o[a])/d[a]; if(p>q){float s=p;p=q;q=s;} if(p>n0){n0=p;f=a;} if(q<n1)n1=q; if(n0>n1)ok=0; } if(ok&&n0>0&&n0<best){ best=n0; id=3+i; face=f; } }
 float hx=ox+dx*best,hy=oy+dy*best,hz=WZ+dz*best, g=0; for(int i=0;i<20;i++){ float s=best*(i+.5f)/20,d=cored(ox+dx*s,oy+dy*s,WZ+dz*s); g+=expf(-d/1.5f)*best/20; }
 float d=cored(hx,hy,hz), a=atan2f(hy-23.4f,hx), ray=.5f+.5f*sinf(a*14)*sinf(a*9+1), l=1.85f+3.4f*expf(-d/7.5f)*(.82f+.36f*ray)+.95f*g;
 if(id==3){ // the core
  if(face==2){ float cx=(hx+4.2f)/.6f,cy=(hy-20.6f)/.7f,fx=frac(cx)-.5f,fy=frac(cy)-.5f; int i=(int)cx,j=(int)cy; if((i==0||i==13)&&(j==0||j==7)){ put(x,y,3); return; } float q=fx*fx+fy*fy; int rod=(i==3||i==5||i==8||i==10)&&(j==2||j==5); if(rod){ px(x,y,q<.17f?GAS(0):GAS(3)); return; } { float m=fmaxf(fabsf(fx),fabsf(fy)); px(x,y,m>.36f?GAS(1):m<.2f?GAS(5):GAS(4)); } return; }
  float s=face==0?hy*1.6f:hx/.6f; if(hz>-5.35f)px(x,y,X(7)); else if(hz<-7.25f)px(x,y,X(2)); else px(x,y,frac(s)<.3f?GAS(1):hz>-6.3f?X(6):GAS(2)); return; }
 if(id>3){ // racks: rows of square storage cells, some holding a spent bundle
  if(face==2){ float cx=(hx-bx[id-3].x0)/1.2f,cy=(hy-20.2f)/1.2f,fx=frac(cx),fy=frac(cy); int i=(int)cx,j=(int)cy; if(fx<.13f||fy<.17f){ put(x,y,l+1.3f); return; } int full=(hash(i*31+j*7+id*101)&7)>1; if(full&&fx>.3f&&fx<.84f&&fy>.36f&&fy<.86f)put(x,y,l+.2f+(((int)(fx*9)+(int)(fy*6))&1)*1.5f); else put(x,y,l-2.4f); return; }
  put(x,y,l-1.2f-(frac(hx/.8f)<.2f)*.7f); return; }
 float p=id==0?hx:id==1?hx:hy, q=id==0?hy:hz; if(frac(p/1.5f)<.07f||frac(q/1.5f)<(id==0?.1f:.08f))l-=.75f; if(id)l-=.45f; if(id==0&&(hy>PY1-.25f||fabsf(hx)>PXH-.2f))l-=1; put(x,y,l); }
static void pool(void){ for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){ float u=(x-KX)/FL,v=(float)(y+YO)/FL,t=HC/v,wx=u*t; 
  if(t>33){ float X_=u*33; int c=N(((int)floorf(X_/5+50))&1?S4:S3); if(frac(X_/5)<.03f)c=N(S2); px(x,y,c); continue; }
  if(fabsf(wx)<PXH&&t>PY0&&t<PY1){ float tw=(HC-WZ)/v; if(tw>PY1||fabsf(u*tw)>PXH){ px(x,y,N(tw>PY1&&frac(wx/2)<.5f?S7:S6)); continue; } water(x,y,u,v); continue; }
  float ex=fmaxf(0,fabsf(wx)-PXH),ey=t<PY0?PY0-t:t>PY1?t-PY1:0,e=fmaxf(ex,ey); int c; if(e<.28f)c=N(S7); else if(e<.42f)c=N(S3); else if(e>.8f&&e<1.15f)c=N(Y3); else { c=N(S4); if(frac(wx/3)<.04f||frac(t/2)<.06f)c=N(S3); } px(x,y,c); }
 for(int i=0;i<5;i++){ int x=200+i*92; rect(x,Y0,x+34,Y0+1,N(S6)); rect(x+2,Y0+1,x+32,Y0+2,E(WH)); } text(214,51,"POOL HALL 1",N(Y3)); rect(546,48,566,61,N(S2)); vl(556,48,61,N(S1)); box(570,49,586,56,N(G2),N(S1)); hl(573,583,52,N(WH));
 // railing round the far side
 for(int s=-1;s<=1;s+=2)for(float y=17;y<29.5f;y+=1.9f){ int x=airx(s*14.6f,y); if(x>X0&&x<X1)vl(x,airy(y,1.1f),decky(y),N(Y2)); }
 for(int s=-1;s<=1;s+=2)for(int k=0;k<2;k++)line(airx(s*14.6f,16),airy(16,1.1f-k*.5f),airx(s*14.6f,29.4f),airy(29.4f,1.1f-k*.5f),N(k?Y2:Y3)); 
 for(int k=0;k<2;k++)hl(airx(-14.6f,29.4f),airx(14.6f,29.4f),airy(29.4f,1.1f-k*.5f),N(k?Y2:Y3)); for(int i=0;i<=14;i++)vl(airx(-14.6f+i*2.086f,29.4f),airy(29.4f,1.1f),decky(29.4f),N(Y2)); }
static void trefoil(int x,int y,int r,int c){ disc(x,y,(float)r,N(Y4)); circ(x,y,(float)r,N(K)); for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){ int d=i*i+j*j; float t=atan2f((float)j,(float)i)+4.7124f; if((d>7&&d<(r-2)*(r-2)&&((int)(t/1.0472f+.5f)&1)==0)||d<3)px(x+i,y+j,c); } }
static int by0,by1,by2,cty,bubh; // bridge rows, screen row of the core top, how far a bubble climbs
static void geo(void){ by0=airy(24.3f,1); by1=airy(22.7f,1); by2=airy(22.7f,.45f); cty=watery(0,23.4f,-5); bubh=cty-watery(0,23.4f,WZ-.01f); }
static void bridge(void){
 rect(X0,by0,X1,by1,N(S5)); for(int x=X0;x<=X1;x+=3)for(int y=by0+1;y<by1;y+=2)px(x+(y&2)/2,y,N(S4)); hl(X0,X1,by0,N(S6)); rect(X0,by1,X1,by2,N(Y3)); hl(X0,X1,by1,N(Y4)); hl(X0,X1,by2,N(Y1)); hl(X0,X1,by2+1,N(K)); for(int x=X0+3;x<X1;x+=16)vl(x,by1+1,by2,N(Y2)); { int w=(int)strlen("REACTOR 1")*4; rect(258-3,by1+1,258+w+1,by2-0,N(Y3)); text(258,by1+1,"REACTOR 1",N(K)); }
 hl(X0,X1,by0-12,N(Y3)); hl(X0,X1,by0-6,N(Y2)); for(int x=X0+5;x<X1;x+=22)vl(x,by0-12,by0,N(Y2));
 box(KX-36,by0-13,KX+36,by1-1,N(S4),N(K)); hl(KX-35,KX+35,by0-12,N(S7)); hl(KX-35,KX+35,by0-11,N(S6)); for(int i=0;i<4;i++)box(KX-29+i*17,by0-8,KX-22+i*17,by1-4,N(S2),N(K)); trefoil(590,by0-2,9,N(K)); }
static void room(void){ rect(0,0,W-1,H-1,N(C1)); rect(0,0,W-1,40,N(S2)); for(int y=60;y<320;y+=30){ hl(0,163,y,N(S2)); hl(0,163,y+1,N(C2)); } for(int x=20;x<164;x+=48)vl(x,40,320,N(S2)); rect(X0-5,Y1+6,W-1,320,N(C1)); hl(X0-5,W-1,Y1+6,N(K)); hl(X0-5,W-1,Y1+7,N(C2));
 // annunciator panel
 box(174,2,630,38,N(S3),N(K)); hl(175,629,3,N(S5)); for(int r=0;r<2;r++)for(int i=0;i<20;i++)box(178+i*22+(i>9)*8,6+r*15,198+i*22+(i>9)*8,18+r*15,N(S1),N(S5));
 // checkerboard lino
 rect(0,320,W-1,H-1,N(T2)); hl(0,W-1,318,N(C3)); hl(0,W-1,319,N(S2)); hl(0,W-1,320,N(K)); static const short ry[]={321,331,344,361,382,404}; for(int r=0;r<5;r++)for(int y=ry[r];y<ry[r+1]&&y<H;y++)for(int x=0;x<W;x++){ float u=(x-400)/(.55f+(y-320)*.0066f); int q=(int)floorf(u/42); px(x,y,N((q+r)&1?T2:T3)); } }
static void dial(int x,int y,int r){ disc(x,y,(float)r+1,N(K)); disc(x,y,(float)r,N(T1)); circ(x,y,(float)r,N(S5)); for(int i=0;i<7;i++){ float a=2.5f+i*.72f; px((int)roundf(x+(r-2)*cosf(a)),(int)roundf(y+(r-2)*sinf(a)),N(i>4?R3:S2)); } }
static void console(void){ shadow(372,345,190,6); int a=206,b=540; for(int y=230;y<=266;y++){ int k=(y-230)/3; hl(a-k,b+k,y,N(y<232?C3:C2)); px(a-k-1,y,N(K)); px(b+k+1,y,N(K)); } hl(a-1,b+1,229,N(K));
 for(int y=266;y<=271;y++)hl(a-14,b+14,y,N(y==266?T1:y<270?T2:T3)); hl(a-14,b+14,272,N(K)); rect(a-8,273,b+8,336,N(C2)); hl(a-8,b+8,273,N(C1)); hl(a-8,b+8,274,N(C1)); for(int i=0;i<6;i++){ int x=a-8+i*58; vl(x,273,336,N(K)); vl(x+1,273,336,N(C3)); if(i&1)for(int y=286;y<324;y+=4)hl(x+10,x+48,y,N(C1)); else { box(x+6,282,x+52,328,N(C2),N(C1)); hl(x+7,x+51,283,N(C3)); rect(x+44,302,x+46,308,N(S6)); } } vl(b+8,273,336,N(K)); rect(a-6,337,b+6,344,N(S1)); hl(a-6,b+6,337,N(K));
 for(int i=0;i<4;i++)dial(220+i*19,242,7); for(int i=0;i<10;i++){ box(212+i*8,253,217+i*8,257,N(i%3==0?R3:i%3==1?Y3:G3),N(K)); }
 box(292,231,374,261,N(S3),N(K)); hl(293,373,232,N(S5)); rect(296,234,370,258,E(K)); // CRT
 box(384,231,426,261,N(S3),N(K)); for(int i=0;i<4;i++){ rect(388+i*9,234,393+i*9,252,E(K)); text(389+i*9,254,i==0?"A":i==1?"B":i==2?"C":"D",N(S6)); }
 box(431,231,483,261,N(S4),N(K)); rect(434,234,480,254,N(T1)); for(int i=434;i<480;i+=6)vl(i,234,254,N(T2)); hl(434,480,244,N(T2)); for(int i=0;i<5;i++)rect(436+i*9,257,440+i*9,258,N(S2));
 for(int j=0;j<3;j++)for(int i=0;i<6;i++)box(490+i*9,233+j*6,496+i*9,237+j*6,N(S2),N(K)); for(int i=0;i<4;i++){ int x=530+i*0; (void)x; }
 // desk-top bits: phone, donuts, geiger counter, mug, binder
 rect(502,261,522,267,N(R3)); hl(502,522,261,N(R4)); hl(502,522,268,N(K)); vl(501,261,267,N(K)); vl(523,261,267,N(K)); disc(512,264,2.4f,N(T1)); px(512,264,N(R2));
 rect(477,257,494,267,N(Y3)); hl(477,494,257,N(Y4)); hl(477,494,268,N(K)); vl(476,257,267,N(K)); vl(495,257,267,N(K)); rect(479,259,486,264,N(T1)); hl(481,490,254,N(S3)); vl(481,254,256,N(S3)); vl(490,254,256,N(S3)); rect(489,260,491,262,N(S2));
 rect(233,264,261,267,N(PK)); hl(233,261,264,N(WH)); hl(233,261,268,N(K)); rect(233,256,261,257,N(PK)); vl(232,256,267,N(K)); vl(262,256,267,N(K)); rect(233,258,261,263,N(R1)); rect(284,259,290,267,N(B2)); vl(285,260,266,N(B3)); hl(284,290,259,N(B4)); hl(285,289,260,N(C1)); px(291,262,N(B2));px(291,264,N(B2)); }
static void things(void){ int x=617; // drum
 shadow(x,346,18,4); vcyl(x-13,302,x+13,344,YL,4); for(int i=0;i<3;i++){ hl(x-13,x+13,302+i*21,N(Y1)); hl(x-13,x+13,303+i*21-(i==2)*2,N(Y4)); } ell(x,301,14,3,N(K)); trefoil(x,324,9,N(K));
 pedestal(580); }
static void wall(void){ int x=92; box(x,44,x+50,98,N(T1),N(K)); rect(x+2,46,x+48,82,N(B1)); for(int i=0;i<18;i++){ hl(x+25-i,x+25+i,50+i,N(i<5?B4:i<11?B3:B2)); } vl(x+25,48,80,N(WH)); disc(x+25,50,1.6f,N(Y4)); for(int i=0;i<3;i++){ circ(x+25,70,4.f+i*4,N(B3)); } text(x+6,85,"CHERENKOV",N(B2)); hl(x+8,x+42,93,N(T2));
 box(x-2,108,x+52,130,N(G2),N(K)); text(x+5,111,"DAYS SAFE",N(WH)); rect(x+14,118,x+36,127,E(K));
 int cx=x+13,cy=150; for(int y=0;y<20;y++){ hl(cx-y/2-1,cx+y/2+1,cy-12+y,N(K)); if(y>1&&y<19)hl(cx-y/2+1,cx+y/2-1,cy-12+y,N(Y3)); } disc(cx,cy+1,1.2f,N(K)); for(int i=0;i<3;i++){ float a=-1.571f+i*2.094f+3.1416f; for(int r=3;r<6;r++)for(int j=-1;j<=1;j++)px((int)roundf(cx+r*cosf(a+j*.28f)),(int)roundf(cy+1+r*sinf(a+j*.28f)),N(K)); } box(x+28,140,x+50,157,N(R3),N(K)); text(x+31,143,"EXIT",N(WH)); hl(x+33,x+44,151,N(WH)); px(x+43,150,N(WH));px(x+43,152,N(WH)); }
static int lightf(int x,int y,float b){ if(x>=X0&&x<=X1&&y>=Y0&&y<=Y1){ if(y>decky(PY1)){ float g=1.1f-fabsf(x-KX)/300.f; return g>.5f+b*.5f?3:2; } return 2; } float l=.62f, dx=fabsf(x-400.f); if(y>220)l+=.24f*fmaxf(0.f,1.f-dx/330); if(y>322)l-=(y-322)*.0024f; float g=0; if(y>Y1&&y<Y1+7)g=1; else if(y>Y1&&y<272)g=.86f-dx/340-(y-Y1)*.004f; else if(y>320)g=.62f-dx/340-(y-320)*.004f; if(g>.62f+b*.2f)return 4; if(g>.3f+b*.3f)return 3; return l>.68f+b*.14f?2:l>.42f+b*.14f?1:0; }
static int wky(int i){ return i==0?by0+3:decky(30.3f); }
static int duckx(void){ return (int)(300+46*sinf(T*.05f)); } static int ducky(void){ return 197+(int)(sinf(T*1.6f)*.6f+.5f); }
static void newbub(int i){ bub[i].x=KX-44+rnd()*88; bub[i].y0=bub[i].y=cty-16+rnd()*34; bub[i].v=7+rnd()*10; }
static void enter(void){ geo(); rackt=duckt=stay=0; scram=pulse=0; pw=.86f; lift=liftt=.55f; for(int i=0;i<LEN(bub);i++){ newbub(i); bub[i].y-=rnd()*bubh; } for(int i=0;i<LEN(rip);i++)rip[i].t=9; memset(chart,8,sizeof chart); }
static const signed char rodx[4]={-26,-9,8,25};
static void ripple(float x,float y,float s){ static int n; rip[n].x=x; rip[n].y=y; rip[n].t=0; rip[n].s=s; n=(n+1)%LEN(rip); }
static void lit(int x,int y,int n){ int c=gp(x,y); if(c>=X(0)&&c<=X(7)){ c+=n; px(x,y,c>X(7)?X(7):c); } else if(c>=GAS(0)&&c<GAS(4))px(x,y,c+1); }
static void paint(void){ room(); wall(); pool(); bridge(); static const int m[]={322,480}; window_frame(X0,Y0,X1,Y1,0,m); mm=MM_MARK; for(int i=0;i<2;i++){ rect(m[i],Y0,m[i]+3,Y1,N(S3)); vl(m[i],Y0,Y1,N(S5)); vl(m[i]+3,Y0,Y1,N(S1)); } console(); things(); mm=MM_OFF; relight(lightf); }
static void act(int id){ if(inpool(mx,my)&&my>by2+8&&mx>X0+12&&mx<X1-12){ gox=(float)mx; goy=(float)(my>Y1-10?Y1-10:my); stay=25; } // the robot comes when called, waits a while, then wanders off
 switch(id){ case A_CORE: if(scram<=0){ pulse=1.6f; for(int i=0;i<8;i++){ newbub(i); bub[i].v=30; } ripple(KX,(float)(cty-bubh),3); } break; case A_RODS: liftt=liftt>.9f?.2f:liftt+.27f; if(scram>0)liftt=0; break; case A_PHONE: ring=2.4f; break; case A_GEIGER: gg=3; break; case A_DONUT: donuts=donuts?donuts-1:5; for(int i=0;i<5;i++)emit(P_CONF,246,256,(rnd()-.5f)*36,-22-rnd()*20,.7f,5); break;
 case A_MAN: mant=2.6f; quip=(quip+1)%6; break; case A_SUIT: suit=2; break; case A_DRUM: goo=4; for(int i=0;i<8;i++)emit(P_STEAM,608+rnd()*18,298,(rnd()-.5f)*8,-10-rnd()*14,.8f+rnd(),1); break; case A_ANN: annm=(annm+1)&3; busy=2; break; case A_GAUGE: case A_CHART: tone=2; break;
 case A_POOL: if(inpool(mx,my)){ ripple((float)mx,(float)my,1); for(int i=0;i<6;i++){ bub[i].x=mx+rnd()*12-6; bub[i].y0=bub[i].y=my+rnd()*6; bub[i].v=12+rnd()*10; } } break; case A_RACK: rackt=2.6f; break; case A_DUCK: duckt=1.2f; ripple((float)duckx(),(float)ducky()+2,1.2f); break; case A_W0: case A_W1: wk[id-A_W0].hop=.5f; wk[id-A_W0].w=1; break;
 case H_BUTTON: if(scram<=0){ scram=7; liftt=0; pulse=0; safe=0; ring=2; mant=2.4f; } else btn=0; break; } }
static int hit(int x,int y){ for(int i=0;i<2;i++)if(abs(x-(int)wk[i].x)<6&&y>wky(i)-18&&y<=wky(i))return A_W0+i; if(abs(x-duckx())<9&&abs(y-ducky()+2)<8)return A_DUCK; return 0; }
static int step(float dt){ if(scram>0){ scram-=dt; if(scram<=0)liftt=.55f; } lift+=(liftt-lift)*fminf(1,dt*(scram>0?5:1.2f)); float want=scram>0?.05f:.46f+lift*.72f; pw+=(want-pw)*fminf(1,dt*(scram>0?2.2f:.9f)); if(pulse>0)pulse-=dt; if(ring>0)ring-=dt; if(gg>0)gg-=dt; if(mant>0)mant-=dt; if(suit>0)suit-=dt; if(goo>0)goo-=dt; if(tone>0)tone-=dt;
 if((chartt+=dt)>.4f){ chartt=0; memmove(chart,chart+1,45); float v=pw*11+(pulse>.8f?6:0)+(rnd()-.5f)*2+(tone>0?4*sinf(T*8):0); chart[45]=(u8)(v<0?0:v>19?19:v); }
 for(int i=0;i<LEN(bub);i++){ bub[i].y-=bub[i].v*dt*(1+(pulse>0)); bub[i].x+=sinf(T*3+i)*dt*4; if(bub[i].y<bub[i].y0-bubh){ if(i%5==0)ripple(bub[i].x,bub[i].y,.25f); newbub(i); } } for(int i=0;i<LEN(rip);i++)if(rip[i].t<9)rip[i].t+=dt; if(rackt>0)rackt-=dt; if(duckt>0)duckt-=dt;
 float tx=KX+150*sinf(T*.12f),ty=172+18*sinf(T*.19f); int f=0; if(stay>0){ stay-=dt; tx=gox; ty=goy; f=fabsf(rx-tx)+fabsf(ry-ty)>3; } float k=fminf(1,dt*(f?1.5f:.5f)),ox=rx; rx+=(tx-rx)*k; ry+=(ty-ry)*k; rvx=(rx-ox)/dt; if(rvx>3)rface=1; if(rvx<-3)rface=-1;
 for(int i=0;i<2;i++){ if(wk[i].hop>0)wk[i].hop-=dt; if(wk[i].w>0){wk[i].w-=dt;continue;} wk[i].x+=wk[i].d*dt*8; if(wk[i].x<X0+12)wk[i].d=1; if(wk[i].x>X1-12)wk[i].d=-1; if(rnd()<dt*.15f){ wk[i].w=2+rnd()*4; if(rnd()<.4f)wk[i].d=-wk[i].d; } }
 float rl=9; for(int i=0;i<LEN(rip);i++)if(rip[i].s>=1)rl=fminf(rl,rip[i].t); return rl<1.6f||rackt>0||duckt>0||pulse>0||scram>4||ring>0||suit>0||goo>0||f||mant>0||gg>0; }
static int pal(Pal*p){ float q=pw+(pulse>0?(pulse>1.3f?(1.6f-pulse)*4:pulse*.75f):0); if(q>1.5f)q=1.5f; int k=(int)(q*14+.5f), al=scram>3&&((int)(T*2)&1); if(p){ static const u32 x[10]={0x020814,0x03132e,0x062654,0x0a4283,0x1069b8,0x1d99e6,0x4fc9fb,0xa4eeff,0x0b3560,0x1a5a8c}, dim[10]={0x01040b,0x020816,0x030f26,0x05183a,0x082651,0x0b3766,0x124c80,0x1c6296,0x04142a,0x0a2340}, g[6]={0x0a4a9a,0x1478d2,0x2ba6f6,0x66d4ff,0xb8f3ff,0xffffff}, gd[6]={0x04142c,0x07203f,0x0a2f58,0x0e4070,0x14548a,0x1c6aa4};
  float t=k/14.f, u=t>1?1:t, o=t>1?(t-1)*.9f:0; for(int i=0;i<10;i++)p->x[i]=lerpc(lerpc(dim[i],x[i],u),0xd8f8ff,o*(i/9.f+.15f)); for(int i=0;i<6;i++)p->gas[i]=lerpc(lerpc(gd[i],g[i],u),0xffffff,o); p->gas[3]=lerpc(lerpc(0x04142c,0x35b6ff,u),0x9fe6ff,o); if(al)p->gas[3]=0xff3a30; p->glow=.5f+.7f*t; if(p->glow>1.4f)p->glow=1.4f;
  p->n=3; p->over[0].i=C1;p->over[0].c=0x2f4b4a; p->over[1].i=C2;p->over[1].c=0x5f877d; p->over[2].i=C3;p->over[2].c=0x9cc3b0; } return k*2+al; }
static void d_pool(void){ mm=MM_CLIP; int top=decky(PY1)+3,bot=decky(PY0);
 // the surface: rows of the picture below sway a little, slowly enough to stay cheap
 for(int y=top;y<=bot;y++){ int o=(int)roundf(sinf(y*.34f+(int)(T*5)*.2f)*.8f+sinf(y*.13f-(int)(T*5)*.14f)*.6f); if(!o)continue; int h=(int)halfw(y),a=KX-h>X0?KX-h:X0+1,b=KX+h<X1?KX+h:X1-1; const u8*s=bg+y*W; for(int x=a;x<=b;x++)if(s[x]>=GAS(0)&&x+o>=a&&x+o<=b&&s[x+o]>=GAS(0))px(x,y,s[x+o]); }
 for(int i=0;i<34;i++){ int y=top+2+(int)((hash(i*29)%100)*(hash(i*29)%100)*(bot-top-6)/10000), h=(int)halfw(y)-14; int x=KX-h+(int)(hash(i*13)%(2*h))+(int)(5*sinf(T*.5f+i)); if((hash(i*3+(int)(T*1.2f+i*.37f))&3)<2){ int w=2+(y-top)/14+(i&3); for(int k=0;k<w;k++)lit(x+k,y,2); for(int k=2;k<w-1;k++)lit(x+k+2,y+1,1); } }
 for(int i=0;i<18;i++)if((hash(i*7+(int)(T*6))&7)==0&&pw>.2f){ int x=KX-44+(int)(hash(i*5)%88),y=cty-20+(int)(hash(i*11)%40); if(gp(x,y)>=GAS(2)&&gp(x,y)<=GAS(5))px(x,y,GAS(5)); }
 if(pulse>.9f)for(int y=-60;y<=60;y++)for(int x=-120;x<=120;x++){ float d=sqrtf(x*x*.5f+y*y*1.7f); if(d<(1.6f-pulse)*130&&bayer4[y&3][x&3]>d*.2f&&gp(KX+x,cty+y)>=GAS(0))px(KX+x,cty+y,GAS(d<28?5:4)); }
 // control rods hang from the bridge into the core; lifting them pushes their tops up through the drive box
 for(int i=0;i<4;i++){ int x=KX+rodx[i],up=(int)(lift*18)-(i&1)*2; if(up<0)up=0; rect(x-1,by0-13-up,x+1,by0-13,N(S6)); vl(x+1,by0-13-up,by0-13,N(S3)); rect(x-2,by0-15-up,x+2,by0-13-up,N(R3)); hl(x-2,x+2,by0-15-up,N(R4)); px(x,by0-4,E(scram>0?R4:G4)); int wy=cty-bubh; vl(x-1,by2+1,wy,N(S6)); vl(x,by2+1,wy,N(S5)); vl(x+1,by2+1,wy,N(S2)); for(int y=wy;y<cty-4;y++){ int o=((y+(int)(T*3))/4)&1; px(x-1+o,y,X(5)); px(x+o,y,X(1)); px(x+1+o,y,X(0)); } hl(x-4,x+4,wy,X(7)); int k=cty-4-(int)(lift*9); rect(x-2,k-1,x+3,k+3,X(1)); hl(x-2,x+3,k-1,X(6)); }
 for(int i=0;i<LEN(bub);i++){ int x=(int)bub[i].x,y=(int)bub[i].y; if(x<=X0||x>=X1||gp(x,y)<GAS(0))continue; px(x,y,X(7)); if(i%3==0){ px(x+1,y,X(6)); px(x,y+1,X(5)); } }
 for(int i=0;i<LEN(rip);i++)if(rip[i].t<1.6f){ float r=rip[i].s*(2+rip[i].t*16),n=1-rip[i].t/1.6f; for(int k=0;k<2;k++){ float q=r-k*5; if(q<1)break; int st=(int)(q*5)+8; for(int j=0;j<st;j++){ float a=j*6.2832f/st; int x=(int)roundf(rip[i].x+q*cosf(a)),y=(int)roundf(rip[i].y+q*.55f*sinf(a)); if(n*16>bayer4[y&3][x&3])lit(x,y,k?1:3); } } }
 if(rackt>0)for(int s=0;s<2;s++)for(int i=0;i<4;i++)for(int j=0;j<5;j++){ float wx=bx[1+s].x0+(i+.57f)*1.2f,wy=20.2f+(j+.6f)*1.2f; if(sinf(rackt*7+i*.7f+j*.9f)>.55f){ int y=watery(wx,wy,-6.2f); int x=airx(wx,wy); if(gp(x,y)>=GAS(0)){ rect(x-3,y-1,x+3,y+2,GAS(4)); rect(x-1,y,x+1,y+1,GAS(5)); } } }
 { int x=(int)rx,y=(int)(ry+sinf(T*1.7f)*1.5f),s=rface; // inspection ROV seen from above
   for(int j=0;j<40;j++)for(int i=-j/3-1;i<=j/3+1;i++)if(bayer4[(y+i)&3][(x+j)&3]<9-j/5)lit(x+s*(9+j),y+i,1);
   for(int i=0;i<34;i++)lit(x-s*(9+i),y+(int)(2.2f*sinf(i*.28f-T*2)),i<30?3:1);
   rect(x-8,y-6,x+8,y+6,E(K)); rect(x-7,y-5,x+7,y-3,E(Y3)); rect(x-7,y+3,x+7,y+5,E(Y2)); hl(x-7,x+7,y-5,E(Y4)); rect(x-5,y-2,x+5,y+2,E(S5)); hl(x-5,x+5,y-2,E(S6)); int f=(int)(T*10)&1; rect(x-s*3-1,y-1,x-s*3+1,y+1,E(K)); px(x-s*3+f,y,E(S7)); px(x-s*3-1+f,y+(f?1:-1),E(S7)); rect(x+s*8-(s<0),y-2,x+s*8+(s>0),y+2,E(S3)); px(x+s*9,y-1,E(WH)); px(x+s*9,y+1,E(WH)); }
 { int x=duckx(),y=ducky(); if(((int)(T*2)&3)==0)for(int k=-9;k<=9;k++)if(abs(k)>5)lit(x+k,y+3,2); hl(x-5,x+5,y+3,X(6)); ell(x,y,5,2,N(Y3)); hl(x-4,x+3,y-1,N(Y4)); hl(x-3,x+3,y+2,N(Y2)); disc(x+4,y-5,2.4f,N(Y4)); px(x+5,y-6,N(K)); hl(x+7,x+8,y-4,N(Y2)); px(x-6,y-2,N(Y4)); if(duckt>0)say(x+6,y-14,"QUACK"); }
 for(int i=0;i<2;i++){ int x=(int)wk[i].x,y=wky(i)-1,b=i==0,d=wk[i].d>0?1:-1; if(wk[i].hop>0)y-=(int)(5*sinf(wk[i].hop*6.28f)); int st=wk[i].w>0?0:(int)(T*5+i)&1,h=b?2:0; rect(x-1-(b&&d<0),y-12-h*2,x+1+(b&&d>0),y-10-h,N(WH)); px(x+d,y-10-h,N(S3)); rect(x-2,y-9-h,x+2,y-4,N(S7)); vl(x-2*d,y-9-h,y-4,N(S5)); if(b)hl(x-2,x+2,y-7,N(Y3)); vl(x-1,y-3,y-st,N(S6)); vl(x+1,y-3,y-1+st,N(S6)); if(hov==A_W0+i)text(x,y-22-h,"!",E(Y4)); } mm=MM_OFF; }
static void d_panel(void){ static const char*nm[]={"FLUX","TEMP","FLOW","PH","RODS","GATE","PUMP","VENT","TRIP","PWR"}; for(int r=0;r<2;r++)for(int i=0;i<20;i++){ int x=179+i*22+(i>9)*8,y=7+r*15; u32 h=hash(i*7+r*131+annm*17); int on=scram>0?(((int)(T*4)+i+r)&1):annm==3?(((int)(T*6)+i)%5==0):(h&15)<3&&((h&16)||((int)(T*1.5f+i)&1)); int c=scram>0?R3:(h>>5&3)==0?R3:(h>>5&3)==1?Y3:(h>>5&3)==2?G3:T1; if(on)rect(x,y,x+18,y+10,E(c)); const char*s=nm[(i+r*3)%10]; text(x+9-(int)strlen(s)*2+1,y+3,s,on?E(S1):N(S4)); }
 { int v=scram>0?0:safe; char s[4]={(char)('0'+v/100%10),(char)('0'+v/10%10),(char)('0'+v%10),0}; text(110,121,s,E(scram>0?R4:G4)); }
 for(int i=0;i<4;i++){ int x=220+i*19,y=242; float v=i==0?pw:i==1?pw*.7f+.1f:i==2?.6f+.04f*sinf(T*2):.4f+.1f*sinf(T*.4f+i); if(pulse>.4f)v+=.35f; v+=.02f*sinf(T*9+i); if(tone>0)v=.5f+.5f*sinf(T*7+i); float a=2.5f+fminf(v,1.1f)*4.2f; line(x,y,(int)roundf(x+5*cosf(a)),(int)roundf(y+5*sinf(a)),N(R3)); px(x,y,N(K)); }
 // CRT core map
 for(int j=0;j<5;j++)for(int i=0;i<7;i++){ if((j==0||j==4)&&(i==0||i==6))continue; float v=pw*(1.25f-.16f*(abs(i-3)+abs(j-2)))+((hash(i*9+j*31+(int)(T*3))&3)*.03f); if(pulse>.5f)v+=.5f; int c=scram>0&&v<.25f?G1:v>.9f?Y4:v>.62f?G4:v>.35f?G3:G2; rect(299+i*5,235+j*5-1+(j?0:1),302+i*5,238+j*5-1,E(c)); }
 { char s[8]; int v=(int)((pw*180)+(pulse>.8f?760:0)); s[0]=(char)('0'+v/100%10);s[1]=(char)('0'+v/10%10);s[2]=(char)('0'+v%10);s[3]='M';s[4]='W';s[5]=0; text(338,236,s,E(G4)); text(338,244,scram>0?"SCRAM":pulse>0?"PULSE":"CRIT",E(scram>0?R4:G3)); char c[6]; clock_str(c,0); text(338,252,c,E(Y3)); }
 for(int i=0;i<4;i++){ int h=(int)(lift*15)-(i&1); if(h<0)h=0; rect(389+i*9,251-h,392+i*9,251,E(scram>0?R4:B4)); hl(388+i*9,393+i*9,251-h,E(WH)); }
 for(int i=0;i<45;i++){ int a=253-chart[i],b=253-chart[i+1]; vl(435+i,a<b?a:b,a<b?b:a,N(R3)); }
 for(int j=0;j<3;j++)for(int i=0;i<6;i++){ u32 h=hash(i*5+j*77+(int)(T*.9f+j)); if(scram>0?(((int)(T*5)+i+j)&1):(h&3)==0)rect(491+i*9,234+j*6,495+i*9,236+j*6,E(scram>0?R4:(h>>4&1)?Y4:G4)); } }
static void d_suit(void){ int x=184,w; static const u8 c[]={Y2,Y3,Y4},g[]={S1,S2,S4}; shadow(x,346,15,4); // loose coverall with a sealed hood
 for(int s=-1;s<=1;s+=2){ limb(x+s*6,311,x+s*6,335,5,5,c,0); hl(x+s*6-5,x+s*6+5,335,N(Y1)); limb(x+s*6,336,x+s*6,342,4,5,g,0); rect(x+s*6-5,343,x+s*6+5,345,N(K)); }
 for(int y=282;y<=315;y++){ w=y<287?8+(y-282):y<300?12:y<309?11:12; hl(x-w,x+w,y,N(Y3)); hl(x-w,x-w+3,y,N(Y4)); hl(x+w-3,x+w,y,N(Y2)); px(x-w-1,y,N(K)); px(x+w+1,y,N(K)); } vl(x,315,334,N(K)); vl(x,286,314,N(Y1)); vl(x+1,286,314,N(S5)); hl(x-11,x+11,307,N(Y1)); hl(x-11,x+11,308,N(S2)); rect(x-2,306,x+2,309,N(S5)); px(x,308,N(K));
 rect(x-9,292,x-4,298,N(WH)); hl(x-8,x-5,294,N(S5)); hl(x-8,x-6,296,N(S5)); disc(x+6,295,3.4f,N(K)); disc(x+6,295,2.4f,N(P2)); px(x+5,294,N(P4));
 for(int s=-1;s<=1;s+=2){ if(s>0&&suit>0){ int o=((int)(T*6)&1)*2; limb(x+13,293,x+19,283,3,3,c,0); limb(x+19,282,x+19+o,272,3,3,c,0); hl(x+16+o,x+22+o,271,N(Y1)); limb(x+19+o,270,x+19+o,264,3,3,g,0); hl(x+17+o,x+21+o,263,N(K)); vl(x+18+o,264,266,N(K)); vl(x+20+o,264,266,N(K)); }
  else { limb(x+s*13,287,x+s*15,301,2,3,c,-s); limb(x+s*15,302,x+s*15,314,3,3,c,0); hl(x+s*15-3,x+s*15+3,314,N(Y1)); limb(x+s*15,315,x+s*15,321,3,2,g,0); hl(x+s*15-2,x+s*15+2,322,N(K)); } }
 for(int y=261;y<=285;y++){ w=y<272?(int)sqrtf(100.f-(271-y)*(271-y)*.95f)+1:y<280?11:11-(y-279)/2; hl(x-w,x+w,y,N(Y3)); hl(x-w,x-w+3,y,N(Y4)); hl(x+w-3,x+w,y,N(Y2)); px(x-w-1,y,N(K)); px(x+w+1,y,N(K)); } hl(x-3,x+3,260,N(K)); hl(x-8,x+8,286,N(Y1));
 rect(x-8,266,x+8,275,N(K)); rect(x-7,265,x+7,276,N(K)); rect(x-7,267,x+7,274,E(suit>0?G3:S1)); hl(x-6,x+6,266,E(suit>0?G3:S1)); hl(x-6,x+6,275,E(suit>0?G3:S1)); if(suit>0){ rect(x-4,268,x-3,270,E(WH)); rect(x+3,268,x+4,270,E(WH)); hl(x-2,x+2,273,E(WH)); say(192,248,"HI!"); } else { line(x-6,271,x-2,267,E(B3)); line(x-5,272,x-3,270,E(B2)); }
 disc(x,280,3.6f,N(K)); disc(x,280,2.6f,N(S4)); hl(x-1,x+1,279,N(S6)); hl(x-1,x+1,281,N(S2)); }
static void draw(void){ d_pool(); d_panel();
 { int o=ring>0?((int)(T*22)&1)*2-1:0; rect(501+o,256-(ring>0?2:0),523+o,258-(ring>0?2:0),N(R3)); hl(501+o,523+o,256-(ring>0?2:0),N(R4)); rect(501+o,259-(ring>0?2:0),504+o,259,N(R2)); rect(520+o,259-(ring>0?2:0),523+o,259,N(R2)); if(ring>0)say(506,240,((int)(ring*2)&1)?"RING!":"RING RING"); }
 for(int i=0;i<donuts;i++){ int x=237+i*5; ell(x,260,2.4f,2,N(i&1?PK:C1+0)); px(x,260,N(K)); px(x-1,259,N(i&1?WH:Y4)); }
 { int n=gg>0?(hash(frame)&1):(hash((int)(T*5))&7)==0; px(482+(n?2:0),261,N(R3)); px(482,262,N(R3)); px(490,261,E(n?R4:R1)); if(gg>0){ text(478,246,n?"TIK":"  TIK",E(Y4)); } }
 d_suit();
 if(goo>0){ ell(617,300,12,2.2f,E(G3)); for(int i=0;i<4;i++){ int k=(int)(T*5+i*3)%6; circ(608+i*6,300-k/2,1.f+(k&1),E(G4)); } for(int i=0;i<3;i++)vl(607+i*8,302,304+(int)((4-goo)*4)+i*2,E(G3)); }
 seated(333,DK,ST+3,1,mant>0?-1:0,2); if(mant>0){ static const char*q[]={"ALL NOMINAL","SO BLUE...","WHO ATE IT?","NOT AGAIN!","3.6 ROENTGEN","NICE GLOW"}; say(342,226,scram>0?"NOT AGAIN!":q[quip%6]); }
 if((int)(T*2.2f)%3==0)emit(P_STEAM,285+rnd()*4,256,(rnd()-.5f)*3,-7,.8f,3); d_button(580); }
static const u8 app[4]={C1,C1,C2,C3}, file[4]={Y1,Y1,Y2,Y3};
const Scene s_nuke={enter,paint,draw,act,step,hit,pal,hot,LEN(hot),app,file};
