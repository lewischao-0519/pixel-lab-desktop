// Room 3: an office above a supercomputer hall. The hall is ray-cast once into the background.
#include "engine.h"
enum { A_HALL=1,A_CRADLE,A_DUCK,A_LAVA,A_BIN,A_COFFEE,A_MAN,A_MON,A_BOARD,A_PLANT };
#define X0 170
#define Y0 30
#define X1 633
#define Y1 212
#define VX 402
#define VY 74
#define F 190.f
#define HC 5.2f   // eye height above the hall floor, metres
#define HR 2.3f   // rack height
#define PIT 2.7f  // row pitch
#define RW 1.15f  // rack width
#define ZN 5.3f
#define ZF 34.f
#define HW 17.5f
#define XX(k) X((k)<0?0:(k)>9?9:(k))
static const Hot hot[]={ {546,310,566,348,H_BUTTON,"OVERCLOCK"},{196,22,292,28,H_LAMP,0},{506,22,602,28,H_LAMP,0},{212,236,250,263,A_CRADLE,"NEWTON"},{486,246,502,263,A_DUCK,"DEBUG DUCK"},{508,232,522,263,A_LAVA,"LAVA LAMP"},
 {168,306,200,347,A_BIN,"PAPER TOSS"},{584,238,634,282,A_COFFEE,"ESPRESSO"},{366,242,400,316,A_MAN,0},{262,220,344,258,A_MON,"CODE"},{352,218,476,258,A_MON,"CLUSTER"},{322,1,480,20,A_BOARD,0},{X0,Y0,X1,Y1,A_HALL,0} };
static struct { short x,y; u8 z,s; } led[900]; static int nl;
static float wave=99, hot_=0, swing=.0f, sv, cphase, quack, lava, brew, paper=-1, px0,py0, mant, robo, robd=1, autoW=6, load=.62f, fan; static int score, quip, lavac=2, mode, cradn=1;

static void hall(void){ nl=0; for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){ float dx=(x-VX+.5f)/F, dy=(y-VY+.5f)/F, z=ZF, v; int c=-1, kind=0; float X_=0,h=0;
  float zw=dx!=0?HW/fabsf(dx):1e9f, zfl=dy>0?HC/dy:1e9f, zc=dy<0?3.6f/-dy:1e9f; // side wall, floor, ceiling
  if(zw<z){z=zw;kind=1;} if(zfl<z){z=zfl;kind=2;} if(zc<z){z=zc;kind=3;}
  if(dy>0){ // rows of racks
   float hz=HC-dy*ZN, xz=dx*ZN, r=xz/PIT, fr_=r-floorf(r); float off=(fr_-.5f)*PIT; if(hz<HR&&fabsf(off)<RW/2){ z=ZN;kind=4;h=hz;X_=off+RW/2; }
   else { float zt=(HC-HR)/dy, xt=dx*zt; r=xt/PIT; off=(r-floorf(r)-.5f)*PIT; if(zt>=ZN&&zt<ZF-3&&fabsf(xt)<HW-2){ if(fabsf(off)<RW/2){ z=zt;kind=5;X_=off+RW/2; } else if(fabsf(dx)>1e-4f){ float cen=(floorf(xt/PIT)+.5f)*PIT, nx=dx>0?cen+PIT-RW/2:cen-PIT+RW/2; if(off<0&&dx>0)nx=cen-RW/2; if(off>0&&dx<0)nx=cen+RW/2; float zs=nx/dx; if(zs>zt&&zs<z&&zs<ZF-3){ z=zs;kind=6;h=HC-dy*zs; } } }
     else if(zt<ZN&&hz>=0&&fabsf(dx)>1e-4f){ float k=floorf(dx*ZN/PIT), cen=(k+.5f)*PIT, nx=dx>0?cen-RW/2:cen+RW/2; if((dx>0&&nx<dx*ZN)||(dx<0&&nx>dx*ZN))nx+=dx>0?PIT:-PIT; float zs=nx/dx; if(zs>=ZN&&zs<z&&HC-dy*zs<HR){ z=zs;kind=6;h=HC-dy*zs; } } } }
  float fog=(z-ZN)/(ZF-ZN); X_=X_; float wx=dx*z;
  switch(kind){
   case 0:{ float hh=HC-dy*z; v=3.2f+sinf(wx*2.2f)*.2f; if(fabsf(wx)<9.5f&&hh>3.2f&&hh<7.6f){ v=.6f; if(fabsf(wx)>9.2f||hh<3.4f||hh>7.4f)v=5; } else if(((int)(wx*1.1f+40))%4==0)v=2.4f; { int k_=dith(x,y,v); c=XX(k_); } break; }
   case 1:{ float hh=HC-dy*z; v=3.6f-fog*.6f; int p=(int)(z/2.4f); if(z/2.4f-p<.06f)v=1.6f; if(hh>4.6f&&hh<5.1f)v=5.2f; if(hh<.4f)v=1.4f; if(hh>6.3f&&hh<6.6f)v=1.8f; { int k_=dith(x,y,v); c=XX(k_); } break; }
   case 2:{ v=4.6f-fog*1.6f; float a=wx/.6f,b=z/.6f; if(z<16&&(a-floorf(a)<.07f*z/6||b-floorf(b)<.12f))v-=1.3f; float r=wx/PIT; int ai=(int)floorf(r+.0f); float mid=fabsf(r-ai-.0f); (void)mid; if(ai&1)v+=1.1f; v+=1.3f*expf(-fabsf(r-ai-.0f<.5f?r-ai:1-(r-ai))*9)*0; { int k_=dith(x,y,v); c=XX(k_); } break; }
   case 3:{ v=1.6f+fog*1.3f; float b=z/3.f, a=wx/PIT; if(b-floorf(b)<.10f)v=.6f; float q=a-floorf(a); if(q>.44f&&q<.56f&&(b-floorf(b))>.2f)v=9.3f-fog; else if(q<.09f||q>.91f){ c=N(Y2); if((int)(z*2.2f)&1)c=N(Y1); } if(c<0){ int k_=dith(x,y,v); c=XX(k_); } break; }
   case 4:{ v=3.4f+(X_/RW)*1.0f; float u=X_/RW; if(u<.04f||u>.96f)v=1; else if(u<.09f)v=6; if(h>HR-.09f)v=6.4f; if(h<.14f)v=1; if(u>.2f&&u<.8f&&h>.35f&&h<HR-.55f)v=((int)(h*16)&1)?1.6f:2.4f; { int k_=dith(x,y,v); c=XX(k_); } if(h>HR-.42f&&h<HR-.2f&&u>.2f&&u<.8f)c=E(B3); if(u>.45f&&u<.55f&&h>.35f&&h<HR-.55f)c=E(((int)(h*16)&1)?B4:B3); break; }
   case 5:{ float u=X_/RW, m=z/.7f, f=m-floorf(m); v=5.4f-fog*2; if(u<.05f||u>.95f)v+=1.6f; if(f<.10f&&z<20)v-=1.8f; { int k_=dith(x,y,v); c=XX(k_); } if(u>.2f&&u<.3f)c=z<24?N(B3):X(4); else if(u>.36f&&u<.46f)c=z<24?N(R3):X(4); else if(u>.58f&&u<.86f&&f>.25f&&f<.8f){ int k_=dith(x,y,v-2.4f); c=XX(k_); } break; }
   case 6:{ float m=z/.7f, f=m-floorf(m); int im=(int)m; v=2.5f-fog*.4f+.5f*(h/HR); if(f<.07f)v-=1.4f; if(h>HR-.1f)v=5; if(h<.12f)v=.4f; if(z<14&&((int)(h*13)&1)&&f>.42f)v-=.8f; { int k_=dith(x,y,v); c=XX(k_); }
     int ih=(int)(h/.19f); float q=h/.19f-ih; int col=(int)(f*7); if(h>.2f&&h<HR-.2f&&(z>13||(q>.3f&&q<.72f))&&(z>15?((im+ih)&1)||z<22:col>=1&&col<=2)){ u32 hs=hash(im*733+ih*97+(col&1)*13+(dx>0?5000:0)+(int)(wx/PIT+50)*3001); if((hs&7)<(z>15?3u:5u)){ c=E((hs>>4&15)<1?Y3:(hs>>4&15)<6?G3:B3); if(nl<LEN(led)&&(hs>>9&3)==0){ led[nl].x=(short)x;led[nl].y=(short)y;led[nl].z=(u8)(z*7>255?255:z*7);led[nl].s=(u8)(hs>>16);nl++; } } } break; } }
  px(x,y,c<0?X(0):c); }
 // jumbo screen on the far wall
 static const char*const t="NEBULA"; int w=62; (void)w; text(VX-12,VY-1,t,E(B4)); hl(VX-34,VX+34,VY+7,E(B2)); for(int i=0;i<30;i++)vl(VX-32+i*2+2,VY+6-(int)(hash(i)%3),VY+6,E(B3));
 for(int i=0;i<18;i++)px(VX-42+i*5,VY-8,E(i%3?B2:B3)); }
static void room(void){ rect(0,0,W-1,H-1,N(W3)); rect(150,0,W-1,Y0-6,N(W2)); for(int x=164;x<W;x+=32)vl(x,0,Y0-6,N(W1)); hl(150,W-1,12,N(W1)); for(int x=8;x<164;x+=20)vl(x,0,330,N(W2)); rect(X1+6,0,W-1,320,N(W2)); hl(X0-5,W-1,Y1+6,N(K)); hl(X0-5,W-1,Y1+7,N(W4));
 for(int x=172;x<W;x+=12){ vl(x,Y1+8,321,N(W2)); vl(x+1,Y1+8,321,N(W4)); } // slatted wall
 rect(0,322,W-1,H-1,N(C2)); hl(0,W-1,320,N(S4)); hl(0,W-1,321,N(S2)); hl(0,W-1,322,N(K)); static const short ry[]={330,342,358,378,400}; for(int r=0;r<4;r++){ for(int y=ry[r];y<ry[r+1]&&y<H;y++)for(int x=0;x<W;x++){ int pl=(int)((x-400)*(1-(y-330)*.0034f)+800+r*37)/54; u32 h=hash(pl*31+r*7); int gr=(hash((x>>3)+y*977+pl*5)&15)==0; px(x,y,N(gr?C1:(h&7)==0&&((x+y)&1)?C1:C2)); } hl(0,W-1,ry[r],N(C1)); }
 // round rug
 for(int y=-15;y<=15;y++)for(int x=-150;x<=150;x++){ float d=x*x/22500.f+y*y/225.f; if(d<=1)px(383+x,364+y,N(d>.92f?B4:d>.8f?B1:d>.72f?B3:B2)); } }
static void desk(void){ int a=206,b=530; shadow(368,345,168,5); for(int y=262;y<=269;y++){ int k=(y-262)/2; hl(a-k,b+k,y,N(y<264?T1:T2)); } hl(a-4,b+4,270,N(T3)); hl(a-4,b+4,271,N(K)); hl(a+4,b-4,272,GAS(4)); hl(a+4,b-4,273,GAS(2));
 for(int i=0;i<2;i++){ int x=a+6+i*(b-a-20); rect(x,274,x+7,344,N(S5)); vl(x,274,344,N(S7)); vl(x+7,274,344,N(S3)); vl(x+8,274,344,N(K)); rect(x-7,343,x+15,346,N(S4)); hl(x-7,x+15,343,N(S6)); } rect(a+14,284,b-14,287,N(S3)); hl(a+14,b-14,284,N(S4));
 // tower PC: glass side with the board, memory and graphics card, front panel with a light strip; then the drawer unit
 box(230,288,271,342,N(S1),N(K)); hl(231,270,289,N(S5)); vl(231,290,341,N(S3)); rect(233,343,239,344,N(K)); rect(262,343,268,344,N(K)); box(233,292,261,340,E(K),N(S3)); rect(236,294,260,328,E(S1)); for(int i=0;i<4;i++){ int x=253+i*2; vl(x,297,308,E(S3)); vl(x,295,297,GAS(4)); } for(int i=0;i<5;i++)hl(237+i*5,239+i*5,310,E(S2)); rect(251,299,251,306,E(S2));
 rect(235,312,258,318,E(S3)); hl(235,258,312,E(S5)); hl(237,256,318,GAS(4)); hl(235,258,319,E(K)); for(int i=0;i<6;i++)px(238+i*2,315,E(S1)); rect(252,314,256,315,E(S5)); vl(259,309,313,E(S4)); rect(234,331,260,339,E(S2)); hl(234,260,331,E(S4)); rect(238,334,246,336,E(S3)); px(250,335,GAS(5));
 for(int y=291;y<340;y++)for(int x=263;x<270;x++)if((x+y)&1)px(x,y,N(S2)); vl(266,296,337,GAS(4)); vl(265,296,337,GAS(1)); vl(267,296,337,GAS(1)); rect(265,291,267,293,N(S5));
 box(446,292,492,344,N(T1),N(K));  for(int i=0;i<3;i++){ hl(447,491,292+i*17,N(T3)); hl(462,476,298+i*17,N(T3)); hl(462,476,299+i*17,N(S6)); }
 monitor(262,220,82,38,264); monitor(352,218,124,40,264); rect(300,265,340,268,N(S2)); hl(300,340,265,N(S4)); for(int i=0;i<13;i++)px(302+i*3,267,GAS(3+(i&1))); rect(364,265,402,268,N(S2)); hl(364,402,265,N(S4)); for(int i=0;i<12;i++)px(366+i*3,267,GAS(3+(i&1))); rect(408,265,412,267,N(S7)); 
 rect(212,262,250,263,N(C1)); vl(213,238,261,N(S6)); vl(249,238,261,N(S6)); hl(213,249,237,N(S7)); hl(213,249,236,N(S5));
 // lava lamp body
 trap(256,262,511,519,508,522,ST,6); for(int y=236;y<256;y++){ int w=y<246?3:4; hl(515-w,515+w,y,E(P1)); px(515-w-1,y,N(S6)); px(515+w+1,y,N(S4)); } trap(231,235,513,517,511,519,ST,6);
 rect(478,264,496,269,N(Y4)); hl(480,493,266,N(T3)); hl(480,490,268,N(T3)); }
static void things(void){ // bin and hoop
 shadow(184,346,18,4); trap(316,345,171,197,175,193,DK,4); for(int y=318;y<345;y+=4)hl(173,195,y,N(S1)); hl(169,199,314,N(S5)); hl(169,199,315,N(K)); vl(185,302,313,N(S5)); vl(186,302,313,N(S3)); rect(177,286,193,300,N(T1)); hl(177,193,286,N(R3)); hl(177,193,300,N(R3)); vl(177,286,300,N(R3)); vl(193,286,300,N(R3)); box(181,291,189,297,N(T1),N(R3));
 // coffee bar
 int x=584; shadow(609,346,30,4); box(x-2,283,x+50,346,N(C2),N(K)); rect(x-4,280,x+52,283,N(S7)); hl(x-4,x+52,284,N(K)); vl(x+24,286,345,N(K)); vl(x-1,284,345,N(C3)); vl(x+25,286,345,N(C3)); rect(x+18,308,x+20,316,N(S6)); rect(x+28,308,x+30,316,N(S6));
 box(x+4,242,x+34,279,N(R3),N(K)); hl(x+5,x+33,243,N(R4)); rect(x+5,244,x+33,251,N(S5)); hl(x+5,x+33,244,N(S7)); rect(x+8,256,x+30,274,N(S1)); rect(x+15,252,x+23,258,N(S5)); hl(x+15,x+23,252,N(S7)); rect(x+16,259,x+17,261,N(S6)); rect(x+21,259,x+22,261,N(S6)); hl(x+6,x+32,275,N(S6)); hl(x+6,x+32,276,N(S3)); disc(x+10,247,1.6f,N(G3)); disc(x+27,247,2.2f,N(T1)); px(x+27,246,N(R3));
 for(int i=0;i<3;i++){ box(x+38,274-i*6,x+45,279-i*6,N(i==1?B4:T1),N(K)); } text(x+4,234,"COFFEE",N(T1));
 // tall plant beside the window
 pedestal(556); }
static void wall(void){ int x=88; box(x,28,x+58,92,N(S7),N(S4)); rect(x+1,29,x+57,91,N(S7)); static const u8 bars[]={4,6,5,9,12,11,15,20}; for(int i=0;i<8;i++)rect(x+6+i*4,62-bars[i],x+8+i*4,61,N(i==7?R3:B3)); hl(x+4,x+38,62,N(S3)); vl(x+4,34,62,N(S3)); text(x+26,33,"N LOG N",N(R3)); box(x+42,52,x+53,60,N(S7),N(G2)); line(x+47,60,x+47,68,N(G2)); box(x+40,68,x+55,76,N(S7),N(G2)); text(x+42,70,"GPU",N(G2)); text(x+5,70,"TODO",N(R3)); for(int i=0;i<3;i++){ rect(x+5,78+i*4,x+6,79+i*4,N(S3)); hl(x+9,x+30-i*5,79+i*4,N(S4)); } rect(x+44,82,x+53,89,N(Y4)); hl(x+46,x+51,84,N(Y1)); hl(x+46,x+50,86,N(Y1)); rect(x+4,93,x+54,94,N(S4)); rect(x+20,92,x+27,92,N(B3));
 box(x+4,150,x+54,152,N(C2),N(C1)); static const u8 bk[]={R3,B3,G3,Y3,S6,P3,R2,B2,T1}; for(int i=0;i<9;i++){ int bx=x+7+i*4,h=12+hash(i*3)%7; rect(bx,150-h,bx+2,149,N(bk[i])); px(bx+1,150-h+3,N(T1)); } rect(x+44,140,x+51,149,N(R2)); hl(x+44,x+51,140,N(R3)); static const signed char lf[][2]={{0,-9},{-5,-7},{5,-7},{-7,-2},{7,-3},{-3,-11},{3,-12}}; for(int i=0;i<7;i++){ line(x+47,140,x+47+lf[i][0],140+lf[i][1],N(G2)); disc(x+47+lf[i][0],140+lf[i][1],1.5f,N(G3)); } }
static int lightf(int x,int y,float b){ if(x>=X0&&x<=X1&&y>=Y0&&y<=Y1)return -1; float l=.55f, dx=fminf(fabsf(x-244.f),fabsf(x-554.f)); if(y>26)l+=.42f*fmaxf(0,1-dx/(66+(y-26)*.9f)); if(y>330)l-=(y-330)*.0028f; if(y<22)l-=.14f; if(x<166)l+=.06f; float g=0; if(x>X0&&x<X1&&y>Y1&&y<262)g=.5f-(y-Y1)*.006f; if(y>Y1&&y<Y1+7)g=.7f; if(y>322)g=.42f-fabsf(x-400.f)/400-(y-322)*.004f; if(g>.3f+b*.3f)return 3; return l>.70f+b*.14f?2:l>.4f+b*.14f?1:0; }
static void enter(void){ wave=99; hot_=0; swing=0; paper=-1; robo=20; }
static void paint(void){ room(); wall(); hall(); window_frame(X0,Y0,X1,Y1,0,0); mm=MM_MARK; static const int m[]={286,514}; for(int i=0;i<2;i++){ rect(m[i],Y0,m[i]+3,Y1,N(S3)); vl(m[i],Y0,Y1,N(S5)); vl(m[i]+3,Y0,Y1,N(S1)); }
 for(int i=0;i<2;i++){ int x=196+i*310; rect(x,22,x+96,25,N(S4)); hl(x,x+96,22,N(S5)); } box(322,1,480,20,N(S1),N(S4)); hl(322,480,1,N(S6)); rect(324,3,478,18,E(K)); desk(); things(); mm=MM_OFF; relight(lightf); }
static void act(int id){ switch(id){ case A_HALL: wave=0; load=fminf(1,load+.2f); break; case A_CRADLE: cradn=1+(cradn%3); swing=.9f; sv=0; break; case A_DUCK: quack=1.2f; for(int i=0;i<3;i++)emit(P_BUB,490+rnd()*8,246,(rnd()-.5f)*14,-14-rnd()*8,.7f,0); break; case A_LAVA: lavac=(lavac+1)%5; lava=4; break;
 case A_BIN: if(paper<0){ paper=0; px0=402; py0=258; } break; case A_COFFEE: brew=3.5f; break; case A_MAN: mant=2.6f; quip=(quip+1)%6; break; case A_MON: mode^=1; break; case A_BOARD: load=1; wave=0; break;
 case H_BUTTON: hot_=5; wave=0; load=1; flash=.4f; swing=1.1f; lava=5; quack=1.5f; brew=3; confetti(556,314); break; } }
static int step(float dt){ if(wave<50)wave+=dt*22; else if((autoW-=dt)<0){ autoW=7+rnd()*9; wave=0; } if(hot_>0){ hot_-=dt; if(wave>34)wave=0; } load+=((hot_>0?1:.62f+.1f*sinf(T*.11f))-load)*fminf(1,dt*.4f); fan+=dt*(6+load*16);
 if(swing>.01f){ cphase+=dt*5.6f; swing*=1-dt*.055f; } if(quack>0)quack-=dt; if(lava>0)lava-=dt; if(mant>0)mant-=dt; if(brew>0){ brew-=dt; if(rnd()<dt*8)emit(P_STEAM,601+rnd()*5,268,(rnd()-.5f)*5,-9,1.1f,3); }
 if(paper>=0){ paper+=dt*1.15f; if(paper>1){ paper=-1; if(rnd()<.8f){ score++; for(int i=0;i<5;i++)emit(P_CONF,184,312,(rnd()-.5f)*50,-30-rnd()*25,.8f,i); } } }
 robo+=robd*dt*2.2f; if(robo>27)robd=-1; if(robo<8)robd=1; return wave<34||swing>.12f||paper>=0||brew>0||quack>0||mant>0; }
static int pal(Pal*p){ int k=hot_>0?2:0; if(p){ static const u32 x[10]={0x060a16,0x0b1428,0x12203c,0x1b3254,0x294870,0x3b648e,0x5686ac,0x80aec9,0xb6d9e7,0xf0fbff}; static const u32 c[6]={0x0a1c34,0x134a78,0x1f86c0,0x3cc4f0,0x9beaff,0xffffff},r[6]={0x2a0c18,0x6e1a26,0xc43a30,0xff7a45,0xffc27a,0xffffff}; for(int i=0;i<10;i++){ p->x[i]=lerpc(lerpc(0,x[i],.62f),x[i],amb); if(k)p->x[i]=lerpc(p->x[i],0xc43a30,.16f); } memcpy(p->gas,k?r:c,24); p->glow=.8f; } return k; }
static void d_hall(void){ mm=MM_CLIP; int tk=(int)(T*3); for(int i=0;i<nl;i++){ float z=led[i].z/7.f; int near_=fabsf(z-ZN-wave)<1.6f; u32 h=hash(led[i].s*911+tk/(1+(led[i].s&3))+i); if(near_)px(led[i].x,led[i].y,E(hot_>0?R4:WH)); else if((h&3)==0)px(led[i].x,led[i].y,X(2)); else if(hot_>0)px(led[i].x,led[i].y,E((h&4)?R4:Y3)); else if((h&31)==1)px(led[i].x,led[i].y,E(WH)); }
 // service robot trundling down the centre aisle
 float s=F/robo; int x=VX,y=(int)(VY+HC*s),w=(int)(.34f*s),h=(int)(1.5f*s); rect(x-w,y-h/3,x+w,y,X(7)); hl(x-w,x+w,y-h/3,X(9)); hl(x-w,x+w,y,X(1)); rect(x-w/3,y-h,x+w/3,y-h/3,X(5)); rect(x-w/2,y-h-w/2,x+w/2,y-h,X(8)); hl(x-w/3,x+w/3,y-h-w/4,E((int)(T*3)&1?R4:Y4)); if(w>3)px(x,y+1,X(8)); mm=MM_OFF; }
static void d_mon(void){ int t=(int)(T*3); static const u8 c[]={B4,P4,G4,Y4,S6,PK}; for(int i=0;i<9;i++){ u32 h=hash((t/2+i)*(mode?37:19)); int x=265+(h&3)*4; for(int k=0;k<3;k++){ int l=4+(h>>(k*5+4)&15); if(x+l>340)break; hl(x,x+l,222+i*4,E(c[(h>>(k*3+8))%6])); x+=l+3; } } if((int)(T*2)&1)rect(266,254,268,256,E(WH));
 for(int i=0;i<16;i++)for(int j=0;j<8;j++){ u32 h=hash(i*31+j*17+t/3); float v=(h&255)/255.f*.5f+load*.6f; int k=v>.98f?R4:v>.8f?Y3:v>.55f?G3:v>.35f?B3:B2; if(hot_>0)k=(h&3)?R4:Y4; rect(355+i*4,221+j*4,357+i*4,223+j*4,E(k)); } int py=0; for(int i=0;i<50;i++){ float v=load*22+4*sinf(i*.5f+T*2)+(hash(i+t)&3); int y=254-(int)(v>32?32:v); if(!i)py=y; vl(423+i,y<py?y:py,y<py?py:y,E(hot_>0?R4:G4)); if(!(i&3))px(423+i,238,E(S3)); py=y; } text(424,220,"PFLOPS",E(S6)); }
static void d_fan(int cx,int cy,int r,float a){ for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){ int q=i*i+j*j; if(q>r*r+r)continue; if(q>(r-1)*(r-1)+r-1){ px(cx+i,cy+j,GAS(3)); continue; } if(q<3){ px(cx+i,cy+j,E(S5)); continue; } float u=(atan2f((float)j,(float)i)-a+sqrtf((float)q)*.16f)*.9549f; u-=floorf(u); px(cx+i,cy+j,u<.55f?GAS(q>r*r/3?2:1):E(S1)); } }
static void draw(void){ d_hall(); for(int i=0;i<2;i++){ int x=196+i*310,o=amb>.4f; hl(x+2,x+94,26,E(o?WH:S3)); hl(x+2,x+94,27,E(o?S7:S2)); }
 { char s[24]; int v=(int)(load*2210)+(hash((int)(T*4))%7); s[0]=(char)('0'+v/1000);s[1]='.';s[2]=(char)('0'+v/100%10);s[3]=(char)('0'+v/10%10);s[4]=(char)('0'+v%10);s[5]=0; int x=text(328,8,s,E(hot_>0?R4:B4)); text(x+3,8,"EXAFLOPS",E(S6)); char c[6]; clock_str(c,0); big(428,5,c,E(hot_>0?R4:B4),E(S1)); text(390,8,hot_>0?"TURBO!":"RANK 1",E(hot_>0?Y4:G3)); }
 d_mon();
 for(int i=0;i<5;i++){ float s=swing*sinf(cphase),a=0; if(s<0&&i<cradn)a=s; if(s>0&&i>=5-cradn)a=s; int x0=223+i*4,x=(int)(x0+17*sinf(a)+.5f),y=(int)(239+17*cosf(a)+.5f); line(x0,238,x,y-2,N(S5)); disc(x,y,1.9f,N(S6)); px(x-1,y-1,N(WH)); px(x+1,y+1,N(S3)); }
 { int y=quack>0?-(int)(3*fabsf(sinf(quack*9))):0; ell(494,258+y,6,3.4f,N(Y3)); ell(494,257+y,5,2.2f,N(Y4)); disc(498,251+y,3.4f,N(Y4)); px(499,250+y,N(K)); rect(501,251+y,503,252+y,N(Y2)); px(488,255+y,N(Y4)); px(487,254+y,N(Y4)); hl(489,499,262,N(K)); if(quack>0)say(478,234,(int)quack?"QUACK!":"FIXED IT"); }
 for(int i=0;i<4;i++){ float p=T*(lava>0?1.1f:.35f)*(1+i*.23f)+i*1.9f; int y=(int)(246+7.5f*sinf(p)); ell(515+(int)(1.4f*sinf(p*1.7f+i)),y,1.6f+(i&1),1.5f+(i==2),E(liq[lavac][i&1?2:1])); } hl(512,518,255,E(liq[lavac][1]));
 d_fan(244,302,6,fan); d_fan(241,325,4,-fan); d_fan(253,325,4,-fan*1.1f);
 if(paper>=0){ float t=paper; int x=(int)(px0+(184-px0)*t),y=(int)(py0+(312-py0)*t-130*t*(1-t)); disc(x,y,2.4f,N(S7)); px(x-1,y,N(S5)); px(x+1,y+1,N(S5)); } { char s[8]="X000"; s[1]=(char)('0'+score/100%10);s[2]=(char)('0'+score/10%10);s[3]=(char)('0'+score%10); text(177,303,s,E(Y4)); }
 if(brew>0){ vl(601,262,270,E(C2)); vl(606,262,270,E(C2)); } box(600,268,607,274,N(T1),N(K)); if((int)(T*3)&1||brew>0)px(614,247,E(G4));
 seated(383,DK,GN,1,mant>0?1:0,1); if(mant>0){ static const char*q[]={"IT COMPILES!","ASK THE DUCK","99 JOBS QUEUED","NAN AGAIN?!","MORE COFFEE","SEGFAULT..."}; say(394,228,q[quip%6]); } d_button(556); }
static const u8 app[4]={S1,S2,S4,S5}, file[4]={G1,G1,G2,G3};
const Scene s_super={enter,paint,draw,act,step,0,pal,hot,LEN(hot),app,file};
