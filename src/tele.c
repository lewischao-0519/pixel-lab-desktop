// Room 2: observatory control centre looking out over a desert telescope array.
#include "engine.h"
enum { A_SKY=1,A_DISH,A_DOME,A_MON,A_GLOBE,A_SCOPE,A_MAN,A_SPEC,A_MAP };
#define X0 170
#define Y0 32
#define X1 633
#define Y1 212
#define HY 150
#define MX 328
#define MY 218
#define MW 78
#define MH 40
static const Hot hot[]={ {546,310,566,348,H_BUTTON,"DO NOT PRESS"},{196,24,292,30,H_LAMP,0},{506,24,602,30,H_LAMP,0},
 {MX,MY,MX+MW,MY+MH,A_MON,"TARGET"},{208,226,256,258,A_SPEC,"SPECTRUM"},{466,226,514,258,A_MAP,"SKY MAP"},{168,268,200,346,A_GLOBE,"CELESTIAL GLOBE"},{582,226,630,346,A_SCOPE,"EYEPIECE"},{284,242,318,316,A_MAN,0},
 {198,102,274,170,A_DOME,"8M DOME"},{498,76,582,196,A_DISH,"70M DISH"},{446,128,480,180,A_DISH,0},{X0,Y0,X1,Y1,A_SKY,0} };
static const struct { short x,y,r; } ds[]={{364,150,4},{384,149,6},{412,147,10},{613,145,14},{462,143,17},{540,116,40}};
static float aim=-1.9f, aimt=-1.9f, fs=.55f, fst=.55f, las, spin, gl, meteo=3, truck=-1, truckt=6, ufo=-1, eye, mant; static float expo=9, cons=0; static int target, quip, eyek, con=-1; static u8 img[MW*MH];

static float land(int x){ return HY+4*sinf(x*.021f)+2*sinf(x*.057f+1); }
static float mesa(int x){ float h=0; static const short m[][4]={{160,206,20,5},{286,344,13,4},{352,378,8,3},{584,650,26,6},{560,596,12,4}}; for(int i=0;i<5;i++){ float a=(float)(x-m[i][0]),b=(float)(m[i][1]-x); float e=a<b?a:b; if(e>0){ float k=e/m[i][3]; k=k>1?1:k<.5f?.5f*k/.5f:k; float v=m[i][2]*k-(hash(x/3+i*99)%3); if(v>h)h=v; } } return h; }
static void outside(void){ for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){ float l=land(x); int c;
   if(y<l-mesa(x)){ float v=(float)(y-Y0)/(HY-Y0); v=v*v*.45f+v*.62f; float cl=sinf(x*.018f+y*.11f)+sinf(x*.041f-y*.07f+2); if(y>88&&y<132&&cl>1.25f&&(y&3))v+=.09f; int k=dith(x,y,v*5.9f-.2f); c=X(k<0?0:k>5?5:k); }
   else if(y<l){ c=X(6); if(mesa(x)-(l-y)<2&&(x&3))c=X(7); }
   else { float t=(y-l)/(Y1-l), n=sinf(x*(.05f-.03f*t)+t*t*26)+.7f*sinf(x*.013f-t*17+2); c=n>.35f?X(8):n>-.25f?X(dith(x,y,(n+.25f)/.6f)>0?8:7):n>-1.f?X(7):X(9); if(t<.08f)c=X(7); if((hash(x*131+y*977)&255)<2+t*4)c=X(9); }
   px(x,y,c); }
 // service road and rails to the array
 for(int y=158;y<=Y1;y++){ float t=(y-158)/54.f; int cx=(int)(290+t*t*46+8*sinf(t*4)), w=(int)(1+t*7); for(int x=cx-w;x<=cx+w;x++)px(x,y,X(x<cx-w+1+t*2||x>cx+w-1-t*2?9:7)); }
 for(int i=0;i<2;i++)for(int x=350;x<=X1;x++){ float t=(x-350)/283.f; int y=(int)(163+i*(1+t*4)+t*t*36); px(x,y,X(9)); if(x%5==0&&!i)px(x,y+1,X(9)); }
 for(int i=0;i<40;i++){ int x=X0+hash(i*17+3)%(X1-X0),y=168+hash(i*31+8)%40; int s=1+(y-160)/18; rect(x,y,x+s,y,X(9)); px(x+s/2,y-1,X(9)); px(x+s+1,y+1,X(9)); }
 // cacti
 static const short ca[][2]={{182,198},{332,196},{428,204},{590,206}}; for(int i=0;i<4;i++){ int x=ca[i][0],y=ca[i][1]; vl(x,y-13,y,N(G1));vl(x+1,y-13,y,N(G2)); hl(x-4,x-1,y-5,N(G1)); vl(x-4,y-9,y-5,N(G1)); hl(x+2,x+5,y-7,N(G2)); vl(x+5,y-12,y-7,N(G2)); hl(x-1,x+7,y+1,X(9)); } }
static void dome(int cx,int cy,int r,int big){ int bh=big?30:r; for(int x=-r-(big?2:0);x<=r+(big?2:0);x++){ float f=(x+r)/(2.f*r); int c=f<.25f?LV(1,S5):f<.6f?N(S6):f<.86f?LV(4,S7):LV(3,S6); vl(cx+x,cy,cy+bh,c); } hl(cx-r-2,cx+r+2,cy+bh+1,X(9));
 for(int y=-r;y<=0;y++)for(int x=-r;x<=r;x++){ float d=(float)(x*x+y*y); if(d>r*r+r*.4f)continue; float l=(x*.62f-y*.45f)/r+.25f; int k=dith(cx+x,cy+y,l*3.2f+1.1f); int c=k<=0?LV(1,S4):k==1?LV(1,S6):k==2?N(S6):k==3?LV(4,S6):LV(4,S7); if(d>(r-1.2f)*(r-1.2f))c=LV(1,S4); px(cx+x,cy+y,c); }
 if(!big){ rect(cx,cy-r+1,cx+1,cy-2,N(S1)); hl(cx-r,cx+r,cy,LV(1,S4)); px(cx-r/2,cy+r/2,E(Y4)); return; }
 for(int i=-2;i<=2;i++){ if(!i)continue; for(int y=-r+3;y<0;y++){ int x=(int)(i*r/3.f*sqrtf(1-(float)y*y/(r*r))); px(cx+x-6,cy+y,LV(1,S5)); } }
 for(int y=-r-2;y<-4;y++){ float k=sqrtf(fmaxf(0,1-(float)(y*y)/((r+3.f)*(r+3)))); int a=cx+4+(int)(3*k),b=cx+9+(int)(12*k); hl(a,b,cy+y,N(K)); px(a-1,cy+y,N(S7)); px(a-2,cy+y,N(S5)); px(b+1,cy+y,LV(4,S7)); px(b+2,cy+y,N(S4)); } // slit
 for(int i=0;i<20;i++){ int x=cx+5+i/2,y=cy-7-i; hl(x,x+7,y,N(i%5==0?S5:S2)); px(x,y,N(S5)); px(x+7,y,N(S6)); } hl(cx+13,cx+23,cy-27,N(B3)); hl(cx+13,cx+23,cy-28,N(S7)); // truss tube with the mirror end in the dark
 hl(cx-r-4,cx+r+4,cy,LV(1,S3)); hl(cx-r-4,cx+r+4,cy+1,N(S5)); for(int x=cx-r-4;x<=cx+r+4;x+=5)vl(x,cy-4,cy,LV(1,S5)); hl(cx-r-4,cx+r+4,cy-4,LV(1,S6));
 for(int i=0;i<5;i++){ int x=cx-28+i*12; rect(x,cy+9,x+5,cy+14,N(S1)); rect(x+1,cy+10,x+4,cy+13,E(i==1||i==3?Y3:B2)); } rect(cx+22,cy+17,cx+29,cy+30,N(S2)); vl(cx+22,cy+17,cy+30,N(S4)); hl(cx-r-2,cx+r+2,cy+21,LV(1,S4)); text(cx-22,cy+23,"ELT-8",N(S3)); }
static void room(void){ rect(150,0,W-1,Y0-6,N(W2)); for(int x=150;x<W;x+=40)vl(x,0,Y0-6,N(W1)); hl(150,W-1,10,N(W1)); rect(150,0,X0-6,H-1,N(W3)); rect(0,0,163,H-1,N(W3)); hl(0,163,30,N(W2)); for(int y=66;y<330;y+=36){ hl(0,163,y,N(W2)); hl(0,163,y+1,N(W4)); }
 rect(X1+6,0,W-1,H-1,N(W2)); rect(X0-5,Y1+6,W-1,322,N(W3)); hl(X0-5,W-1,Y1+6,N(K)); hl(X0-5,W-1,Y1+7,N(W4)); hl(X0-5,W-1,250,N(W2)); for(int x=190;x<W;x+=48)vl(x,Y1+8,322,N(W2));
 static const int m[]={322,484}; window_frame(X0,Y0,X1,Y1,2,m);
 for(int i=0;i<2;i++){ int x=196+i*310; rect(x,24,x+96,27,N(S4)); hl(x,x+96,24,N(S5)); }
 box(326,3,476,21,N(S1),N(S4)); hl(326,476,3,N(S6)); rect(328,5,474,19,E(K)); text(332,10,"LOCAL",E(T3)); text(406,10,"UTC",E(T3));
 // carpet floor
 rect(0,322,W-1,H-1,N(B1)); hl(0,W-1,322,N(S5)); hl(0,W-1,323,N(K)); hl(0,W-1,324,N(S3)); for(int y=325;y<H;y++)for(int x=0;x<W;x++)if((hash(x*7919+y*104729)&15)==0)px(x,y,N((x+y)&1?W4:W3)); for(int i=-9;i<=9;i++)line(400+i*46,325,400+i*78,H,N(W3)); hl(0,W-1,352,N(W3)); hl(0,W-1,378,N(W3)); }
static void desk(void){ shadow(366,344,176,6); int a=204,b=528; for(int y=262;y<=270;y++){ int k=(y-262)/2; hl(a-k,b+k,y,N(y==262?C3:C2)); } hl(a-5,b+5,271,N(C1)); hl(a-5,b+5,272,N(K));
 rect(a,273,b,336,N(S2)); for(int x=a;x<b;x+=54){ vl(x,273,336,N(K)); vl(x+1,273,336,N(S4)); } hl(a,b,273,N(S1)); hl(a,b,274,N(S1)); hl(a+2,b-2,277,GAS(3)); hl(a+2,b-2,278,GAS(1)); for(int i=0;i<6;i++){ int x=a+10+i*54; if(i==1||i==4)for(int y=290;y<318;y+=4)hl(x,x+34,y,N(S1)); else { box(x,288,x+34,302,N(S3),N(K)); hl(x+1,x+33,289,N(S4)); hl(x+12,x+22,294,N(S6)); box(x,306,x+34,328,N(S3),N(K)); hl(x+1,x+33,307,N(S4)); hl(x+12,x+22,312,N(S6)); } } rect(a,337,b,340,N(K));
 monitor(208,226,48,32,264); monitor(264,222,56,36,264); monitor(MX,MY,MW,MH,264); monitor(414,222,44,36,264); monitor(466,226,48,32,264);
 rect(276,265,304,268,N(S2)); hl(276,304,265,N(S5)); for(int x=278;x<304;x+=3)px(x,267,N(S5)); rect(350,265,382,268,N(S2)); hl(350,382,265,N(S5)); for(int x=352;x<382;x+=3)px(x,267,N(S5)); rect(388,265,391,267,N(S6));
 rect(438,264,456,269,N(T1)); hl(440,452,266,N(B2)); hl(440,449,268,N(T3)); box(418,257,425,266,N(R3),N(K)); vl(419,258,265,N(R4)); px(427,260,N(R3));px(427,262,N(R3)); hl(419,424,258,N(C1)); }
static void things(void){ // globe stand, brass refractor, button
 shadow(184,346,18,4); vcyl(181,304,187,336,CU,4); trap(337,345,176,192,170,198,CU,4); ell(184,286,18,18,N(K)); circ(184,286,17,N(Y3)); circ(184,286,18,N(Y2)); rect(165,285,203,287,N(C2)); hl(165,203,285,N(Y3)); 
 int x=606; shadow(x,347,24,4); for(int i=-1;i<=1;i++){ line(x,268,x+i*19,346,N(C3)); line(x+1,268,x+1+i*19,346,N(C1)); line(x-1,268,x-1+i*19,346,N(K)); } hl(x-9,x+9,310,N(C1)); disc(x,266,5,N(K)); disc(x,266,4,N(Y2)); px(x-1,264,N(Y4));
 for(int i=-26;i<=22;i++){ int cx=x+i,cy=257+(int)(i*.55f),r=i<-20?7:i<12?5:i<18?3:4; for(int j=-r;j<=r;j++)px(cx,cy+j,N(rp(YL,4,prof((j+r+.5f)/(2*r+1))))); px(cx,cy-r-1,N(K)); px(cx,cy+r+1,N(K)); if(i==-20||i==11||i==17)vl(cx,cy-r,cy+r,N(Y1)); } vl(x-27,236,250,N(K)); vl(x-26,237,249,N(B4)); 
 pedestal(556); }
static void wall(void){ int x=92; box(x,28,x+50,86,N(W1),N(K)); hl(x+1,x+49,29,N(S4)); disc(x+25,53,20,N(B1)); circ(x+25,53,20,N(B3)); circ(x+25,53,11,N(B2)); hl(x+5,x+45,53,N(B2)); vl(x+25,33,73,N(B2));
 static const signed char st[][2]={{-12,-8},{-7,-11},{-2,-7},{4,-9},{9,-4},{6,3},{-4,8},{-11,5}}; for(int i=0;i<8;i++){ if(i&&i!=6)line(x+25+st[i-1][0],53+st[i-1][1],x+25+st[i][0],53+st[i][1],N(B3)); } for(int i=0;i<8;i++)rect(x+25+st[i][0],53+st[i][1],x+26+st[i][0],53+st[i][1],N(WH)); text(x+8,77,"STAR MAP",N(T1));
 box(x-2,96,x+52,130,N(R2),N(K)); rect(x,98,x+50,128,N(R3)); text(x+15,102,"QUIET",N(WH)); text(x+7,110,"RADIO ZONE",N(WH)); hl(x+4,x+46,118,N(WH)); text(x+7,121,"PHONES OFF",N(Y4));
 for(int i=0;i<2;i++){ int a=x+4+i*24; box(a,140,a+18,158,N(T1),N(K)); rect(a+2,142,a+16,153,N(K)); } ell(x+13,147,6,2.4f,N(P3)); disc(x+13,147,1.4f,N(Y4)); disc(x+37,147,3,N(Y3)); hl(x+31,x+43,148,N(T2)); }
static int lightf(int x,int y,float b){ if(x>=X0&&x<=X1&&y>=Y0&&y<=Y1)return -1; float l=.52f; float dx=fminf(fabsf(x-244.f),fabsf(x-554.f)); if(y>28)l+=.4f*fmaxf(0,1-dx/(60+(y-28)*.9f)); if(y>322)l-=(y-322)*.0022f; if(y<24)l-=.12f; if(x<166)l+=.06f;
 float g=0; if(x>X0&&x<X1){ if(y>Y1&&y<260)g=.55f-(y-Y1)*.006f; if(y>322)g=.5f-fabsf(x-400.f)/420-(y-322)*.004f; } if(y>Y1&&y<Y1+7)g=.7f; if(g>.32f+b*.3f)return 3; return l>.72f+b*.14f?2:l>.4f+b*.14f?1:0; }
static void picture(void){ for(int y=0;y<MH;y++)for(int x=0;x<MW;x++){ float a=(x-MW/2)*1.f,b=(y-MH/2)*1.f; int c=E(K); u32 h=hash(x*331+y*7919+target*77); if((h&127)==0)c=E(S5); if((h&511)==1)c=E(WH); float v; int k;
  if(target==0){ float u=a*.95f+b*.25f,w=(b*1.7f-a*.35f),r=sqrtf(u*u+w*w),t=atan2f(w,u); v=(.5f+.5f*cosf(2*t-r*.42f))*expf(-r*.05f)*4.6f+4*expf(-r*.28f)-.7f; k=dith(x,y,v); static const u8 q[]={P1,B1,P2,B3,B4,Y4,WH}; if(k>0)c=E(q[k>6?6:k]); }
  else if(target==1){ float r=sqrtf(a*a+b*b),u=a*.94f+b*.34f,w=(-a*.34f+b*.94f)*3.2f,q=sqrtf(u*u+w*w); if(r<12){ k=dith(x,y,2.2f+(-a-b)*.09f+.5f*sinf(w*.6f)); static const u8 z[]={C1,C2,C3,Y3,Y4}; c=E(z[k<0?0:k>4?4:k]); } if(q>16&&q<30&&!(q>22.5f&&q<24)&&!(r<12&&w<0))c=E(q<19?C2:q<22.6f?T1:q<27?T2:T3); }
  else if(target==2){ float r=sqrtf(a*a+b*b*1.12f),t=atan2f(b,a); v=5.2f*expf(-(r-11)*(r-11)*.045f)*(.72f+.38f*sinf(t+.35f))+.2f; k=dith(x,y,v); static const u8 z[]={K,R1,R2,R3,Y2,Y3,Y4}; c=k>0?E(z[k>6?6:k]):r<14?E(K):c; }
  else if(target==4){ float r=sqrtf(a*a+b*b*1.1f); if(r<16){ float s=sqrtf(256-r*r)/16, bnd=b+1.2f*sinf(a*.3f+b); k=dith(x,y,s*2.4f+1.1f+.9f*sinf(bnd*.75f)); static const u8 z[]={C1,C2,C3,T2,T1}; c=E(z[k<0?0:k>4?4:k]); float u=(a-5)/4.2f,w=(b-5)/2.2f; if(u*u+w*w<1)c=E(u*u+w*w<.4f?R3:R2); } else if(y==20&&(x==6||x==13||x==64||x==72))c=E(x==64?Y4:WH); }
  else if(target==5){ float r=sqrtf(a*a*.62f+b*b),t=atan2f(b,a); v=6*expf(-(r-10)*(r-10)*.09f)*(.8f+.2f*sinf(t*5+r))+1.9f*expf(-r*r*.02f); static const u8 q[]={K,R2,R3,Y3,G4,B4,WH}; static const u8 in[]={K,B1,B2,G3,G4,B4,WH}; k=dith(x,y,v); if(k>0)c=E((r<9.5f?in:q)[k>6?6:k]); if(fabsf(a)<1&&fabsf(b)<1)c=E(WH); }
  else if(target==6){ float r=sqrtf(a*a*.12f+b*b*1.6f), bul=sqrtf(a*a*.55f+b*b); v=5*expf(-r*.33f)+5*expf(-bul*.24f); k=dith(x,y,v); static const u8 z[]={K,P1,C1,C2,Y3,Y4,WH}; if(k>0)c=E(z[k>6?6:k]); float lane=b-1.5f+a*a*.0012f; if(fabsf(lane)<1.1f&&fabsf(a)<33)c=E(fabsf(a)<27?R1:P1); }
  else if(target==7){ float u=(a+18)*.9f-(b-7)*.42f, w=(a+18)*.42f+(b-7)*.9f, ion=(a+18)*.34f+(b-7)*.94f; v=u>0?5*expf(-u*.045f)*expf(-w*w/(3+u*.9f)):0; float io=u>0?3.4f*expf(-u*.03f)*expf(-ion*ion/5):0, h2=6.5f*expf(-(u*u+w*w)*.05f); k=dith(x,y,v+h2); static const u8 z[]={K,C1,T3,T2,Y4,WH,WH}; if(k>0)c=E(z[k>6?6:k]); else if((k=dith(x,y,io))>0)c=E(k>2?B4:k>1?B3:B2); }
  else { v=2.6f+sinf(x*.13f+sinf(y*.21f)*1.4f)*1.3f+sinf(y*.17f-x*.07f)*1.4f+sinf((x+y)*.31f)*.5f; float col=fabsf(a+6-6*sinf(y*.2f))-(4+y*.12f); if(y>9&&(col<0||fabsf(a-17-2*sinf(y*.3f))<2+y*.07f)&&y>12)c=E(col<-3?C1:C2),v=-9; k=dith(x,y,v); static const u8 z[]={P1,B1,P2,B2,PK,Y3,Y4}; if(v>-5&&(h&127))c=E(z[k<0?0:k>6?6:k]); }
  img[y*MW+x]=(u8)c; } }
static void enter(void){ expo=9; cons=0; aim=aimt=-1.9f; fs=fst=.55f; las=0; truck=ufo=-1; eye=0; picture(); }
static void paint(void){ room(); outside(); dome(236,140,36,1); dome(308,160,8,0); dome(188,164,6,0); static const int m[]={322,484}; window_frame(X0,Y0,X1,Y1,2,m); wall();
 mm=MM_MARK; for(int i=0;i<2;i++)rect(m[i],Y0,m[i]+3,Y1,N(S3)),vl(m[i],Y0,Y1,N(S5)),vl(m[i]+3,Y0,Y1,N(S1)); hl(X0-5,X1+5,Y0-1,N(S1)); rect(150,0,W-1,Y0-6,0); mm=MM_OFF; rect(150,0,W-1,Y0-6,N(W2)); for(int x=150;x<W;x+=40)vl(x,0,Y0-6,N(W1)); hl(150,W-1,10,N(W1));
 for(int i=0;i<2;i++){ int x=196+i*310; rect(x,24,x+96,27,N(S4)); hl(x,x+96,24,N(S5)); } box(326,3,476,21,N(S1),N(S4)); hl(326,476,3,N(S6)); rect(328,5,474,19,E(K)); text(332,10,"LOCAL",E(T3)); text(406,10,"UTC",E(T3));
 mm=MM_MARK; desk(); things(); mm=MM_OFF; relight(lightf); }
static void meteor(float x,float y){ float a=2.5f+rnd()*.4f,v=170+rnd()*110; if(x<X0+90)x=X0+90.f; emit(P_STAR,x,y,v*cosf(a),v*sinf(a),.35f+rnd()*.25f,10); }
static void slew(int x,int y){ float dx=(float)(x-540),dy=(float)(y-116); if(dy>-12)dy=-12; aimt=atan2f(dy,dx); float d=sqrtf(dx*dx+dy*dy); fst=.86f-d/330; if(fst<.34f)fst=.34f; }
// constellations: star x,y (in a 100x70 field), then pairs of joined stars
typedef struct { const char*nm; u8 n,m; signed char s[12][2]; u8 l[14][2]; } Con;
static const Con cs[6]={
 {"ORION",8,9,{{28,6},{68,10},{40,34},{49,32},{58,29},{34,64},{74,60},{47,0}},{{0,2},{1,4},{2,3},{3,4},{2,5},{4,6},{0,7},{7,1},{5,6}}},
 {"BIG DIPPER",7,7,{{2,12},{20,8},{34,16},{48,24},{54,42},{84,44},{88,22}},{{0,1},{1,2},{2,3},{3,4},{4,5},{5,6},{6,3}}},
 {"CASSIOPEIA",5,4,{{4,16},{26,46},{48,24},{70,52},{94,20}},{{0,1},{1,2},{2,3},{3,4}}},
 {"SCORPIUS",12,11,{{78,2},{88,14},{84,28},{66,18},{58,24},{50,32},{44,48},{36,60},{22,64},{10,58},{8,46},{16,42}},{{0,3},{1,3},{2,3},{3,4},{4,5},{5,6},{6,7},{7,8},{8,9},{9,10},{10,11}}},
 {"CYGNUS",7,6,{{12,8},{32,22},{54,38},{84,60},{44,4},{22,46},{6,62}},{{0,1},{1,2},{2,3},{4,1},{1,5},{5,6}}},
 {"LEO",9,9,{{18,42},{20,28},{30,20},{42,10},{52,14},{36,30},{74,34},{94,48},{72,50}},{{0,1},{1,5},{5,2},{2,3},{3,4},{5,6},{6,7},{7,8},{8,0}}} };
#define CX0 352
#define CY0 40
static void sfield(void){ aimt=atan2f(CY0+38-116.f,CX0+60-540.f); fst=.5f; for(int i=0;i<cs[con].n;i++)emit(P_SPARK,CX0+cs[con].s[i][0]*1.2f,CY0+(float)cs[con].s[i][1],(rnd()-.5f)*14,(rnd()-.5f)*14,.5f+rnd()*.4f,0); }
static void act(int id){ switch(id){ case A_SKY: slew(mx,my); if(my<HY-10)meteor((float)mx,(float)my); break; case A_DISH: aimt=-2.7f+rnd()*2.2f; fst=.35f+rnd()*.45f; break; case A_DOME: las=5; break;
 case A_MON: target=(target+1)&7; picture(); expo=0; aimt=-2.5f+rnd()*1.8f; fst=.4f+rnd()*.35f; break; case A_MAP: con=(con+1)%6; cons=11; sfield(); break; case A_SPEC: gl=3; break; case A_GLOBE: spin=9; break; case A_SCOPE: eye=3.2f; eyek=(eyek+1)%3; break; case A_MAN: mant=2.4f; quip=(quip+1)%5; break;
 case H_BUTTON: ufo=0; las=4; gl=4; for(int i=0;i<9;i++)meteor(X0+120+rnd()*330,Y0+rnd()*50); aimt=-2.2f; fst=.7f; confetti(556,314); break; } }
static int step(float dt){ float k=fminf(1,dt*1.7f); int mov=fabsf(aim-aimt)>.01f; aim+=fmaxf(-.7f*dt,fminf(.7f*dt,aimt-aim)); fs+=(fst-fs)*k; if(ufo>=0){ aimt=atan2f(70-116.f,X0+ufo*150-540); }
 if(expo<9)expo+=dt; if(cons>0){ cons-=dt; } if(las>0)las-=dt; if(gl>0)gl-=dt; if(eye>0)eye-=dt; if(mant>0)mant-=dt; spin+=(.5f-spin)*fminf(1,dt*.8f); static float dummy; dummy=0; if((meteo-=dt)<0){ meteo=5+rnd()*11; if(amb<.6f||rnd()<.4f)meteor(X0+100+rnd()*340,Y0+6+rnd()*40); }
 if(truck>=0){ truck+=dt*17; if(truck>300)truck=-1,truckt=25+rnd()*30; } else if((truckt-=dt)<0)truck=0; if(ufo>=0){ ufo+=dt; if(ufo>3.6f)ufo=-1; }
 for(int i=0;i<np;i++)if(pt[i].k==P_STAR&&(pt[i].x<X0||pt[i].y>HY-12))pt[i].t=99; return mov||expo<3||cons>9||(cons>0&&cons<.6f)||ufo>=0||eye>0||mant>0||spin>1.5f||gl>0; }
static int pal(Pal*p){ static const u32 dk[10]={0x141338,0x2c1f5c,0x5e2d76,0xac4871,0xec7f52,0xfdcb74,0x6a3160,0xa4524a,0xd48148,0x743449}, nt[10]={0x04061a,0x080d2b,0x0e1a42,0x16295a,0x213f70,0x355e86,0x0b1229,0x15213f,0x223655,0x0a1024}; static const u32 g[6]={0x2a1030,0x7a2f3a,0xc4583f,0xf59a4e,0xffd08a,0xfff4d8}, gn[6]={0x0c1230,0x1c3066,0x2c549c,0x4a8ad6,0x9fd0f5,0xf0fbff};
 if(p){ for(int i=0;i<10;i++)p->x[i]=lerpc(nt[i],dk[i],amb); for(int i=0;i<6;i++)p->gas[i]=lerpc(gn[i],g[i],amb); p->glow=.45f+.55f*amb; } return 0; }
static int insky(int x,int y){ int g=gp(x,y); return x>=X0&&x<=X1&&y>=Y0&&y<=Y1&&g>=X(0)&&g<=X(5); }
static void d_sky(void){ int n=(int)(46+260*(1-amb)); for(int i=0;i<n;i++){ u32 h=hash(i*2654435u+11); int x=X0+h%(X1-X0),y=Y0+(h>>10)%((int)(60+55*(1-amb))); if(!insky(x,y))continue; int tw=(hash(i+(int)(T*1.5f)*(i%7==0))&7)==0; px(x,y,E(i%9==0?(tw?S5:WH):i%3?S4:S6)); if(i%31==0&&!tw){ px(x-1,y,E(B3));px(x+1,y,E(B3));px(x,y-1,E(B3));px(x,y+1,E(B3)); } }
 if(amb<.6f){ for(int i=0;i<900;i++){ u32 h=hash(i*7349+5); float u=(h&1023)/1023.f, s=((h>>10&255)+(h>>18&255)-255)/255.f; int x=(int)(X0+20+u*430),y=(int)(Y1-70-u*118+s*20+6*sinf(u*9)); if(insky(x,y)&&fabsf(s)<.95f)px(x,y,E(fabsf(s)<.25f&&(h&3)==0?P4:fabsf(s)<.5f?B3:B2)); } disc(604,56,9,E(S7)); for(int y=-9;y<=9;y++)for(int x=-9;x<=9;x++)if(x*x+y*y<=85&&(x+4)*(x+4)+(y+2)*(y+2)<78)px(604+x,56+y,X(0)); }
 int sy=(int)(143+(1-amb)*30); for(int y=-13;y<=13;y++)for(int x=-13;x<=13;x++){ int d=x*x+y*y; if(insky(350+x,sy+y)&&(d<100||(d<170&&bayer4[(sy+y)&3][x&3]<6)))px(350+x,sy+y,E(d<100?(y>3&&y%3==0?Y3:WH):Y4)); } }
static void ellr(float cx,float cy,float R,float r,float dx,float dy,int mode){ int m=(int)R+2; for(int y=-m;y<=m;y++)for(int x=-m;x<=m;x++){ float a=(-x*dy+y*dx)/R, b=(x*dx+y*dy)/r, d=a*a+b*b; if(d>1)continue; int c; if(mode==0){ float l=.5f+x*.018f*40/R*.5f-y*.3f/R; c=l>.72f?LV(4,S6):l>.45f?LV(3,S5):LV(1,S5); }
   else { float l=.55f-b*.42f+a*.12f*(dx>0?1:-1); int k=dith((int)cx+x,(int)cy+y,l*4); c=k>=3?LV(4,S7):k==2?N(S7):k==1?N(S6):LV(1,S6); if(d>.9f)c=LV(4,S7); if(R>30){ if(fabsf(d-.4f)<.025f)c=N(S5); float t=atan2f(b,a)*2.546f; if(d>.05f&&fabsf(t-roundf(t))*sqrtf(d)<.035f)c=N(S5); } } px((int)roundf(cx)+x,(int)roundf(cy)+y,c); } }
static void dish(int x,int y,int R){ float dx=cosf(aim),dy=sinf(aim),s=sqrtf(1-fs*fs),h=R*.42f*s; int g=y+(int)(R*1.9f), w=R/5+1; // pedestal
 for(int j=y;j<=g;j++){ float t=(float)(j-y)/(g-y); int a=(int)(w*(.7f+1.1f*t)); if(R>30){ px(x-a,j,LV(1,S5));px(x-a+1,j,N(S6));px(x+a,j,LV(4,S6));px(x+a-1,j,N(S5)); int k=(j-y)%14; int q=(int)((k/14.f*2-1)*a); px(x+q,j,N(S5)); px(x-q,j,LV(1,S5)); if(k==0)hl(x-a,x+a,j,N(S5)); } else hl(x-a/2,x+a/2,j,j&1?LV(1,S5):N(S6)); }
 if(R>30){ rect(x-18,g-5,x+18,g,N(S5)); hl(x-18,x+18,g-5,LV(4,S7)); hl(x-20,x+20,g+1,X(9)); rect(x-6,g-14,x+6,g-6,N(S3)); rect(x-4,g-12,x-2,g-10,E(Y3)); box(x-8,y-6,x+8,y+8,N(S4),N(S2)); } else hl(x-w,x+w,g+1,X(9));
 float bx=x+dx*h*.2f,by=y+dy*h*.2f; int n=R>30?8:4; for(int i=0;i<=n;i++){ float t=(float)i/n, r=R*sqrtf(t); if(r<1)r=1; ellr(bx+dx*h*t,by+dy*h*t,r,r*fs<1?1:r*fs,dx,dy,0); } float cx=bx+dx*h,cy=by+dy*h; ellr(cx,cy,(float)R,R*fs,dx,dy,1);
 float f=R*.78f*s, fx=cx+dx*f, fy=cy+dy*f; for(int i=-1;i<=1;i+=2){ line((int)(cx-dy*R*.62f*i),(int)(cy+dx*R*.62f*i),(int)fx,(int)fy,N(R>30?S3:S4)); } if(R>12)line((int)(cx-dx*R*fs*.6f),(int)(cy-dy*R*fs*.6f),(int)fx,(int)fy,N(S3)); if(R>30){ rect((int)fx-3,(int)fy-3,(int)fx+3,(int)fy+3,N(S2)); rect((int)fx-2,(int)fy-2,(int)fx+1,(int)fy+1,LV(4,S6)); px((int)fx,(int)fy-5,E((int)(T*1.5f)&1?R4:R1)); } else if(R>8)rect((int)fx-1,(int)fy-1,(int)fx,(int)fy,N(S3)); }
static void star(int x,int y,int big,int c){ px(x,y,c); px(x-1,y,c);px(x+1,y,c);px(x,y-1,c);px(x,y+1,c); if(big){ px(x-2,y,E(B4));px(x+2,y,E(B4));px(x,y-2,E(B4));px(x,y+2,E(B4)); } }
static void d_cons(void){ if(cons<=0||con<0)return; const Con*c=&cs[con]; float t=11-cons, fade=cons<.6f?cons/.6f:1; // lines are drawn star by star, then fade
 for(int i=0;i<c->m;i++){ float p=t*3.2f-i*.8f; if(p<=0)continue; if(p>1)p=1; const signed char*a=c->s[c->l[i][0]],*b=c->s[c->l[i][1]]; float x0=CX0+a[0]*1.2f,y0=(float)CY0+a[1],x1=CX0+b[0]*1.2f,y1=(float)CY0+b[1]; int n=(int)(fabsf(x1-x0)+fabsf(y1-y0))+1; for(int k=0;k<=n*p;k++){ int x=(int)(x0+(x1-x0)*k/n+.5f),y=(int)(y0+(y1-y0)*k/n+.5f); if(k%4!=3&&bayer4[y&3][x&3]<16*fade)px(x,y,E(B4)); } if(p<1)star((int)(x0+(x1-x0)*p),(int)(y0+(y1-y0)*p),0,E(WH)); }
 if(fade>=1)for(int i=0;i<c->n;i++)star(CX0+(int)(c->s[i][0]*1.2f),CY0+c->s[i][1],((int)(T*3)+i)%5==0,E(i%4==1?Y4:WH)); if(t>1.2f&&fade>=1){ int w=(int)strlen(c->nm)*4; rect(CX0+60-w/2-2,CY0+73,CX0+60+w/2,CY0+81,E(K)); text(CX0+60-w/2,CY0+75,c->nm,E(Y4)); } }
static void skymap(void){ int x0=490,y0=242; if(cons>0&&con>=0){ const Con*c=&cs[con]; for(int i=0;i<c->m;i++){ const signed char*a=c->s[c->l[i][0]],*b=c->s[c->l[i][1]]; line(470+a[0]*2/5,228+a[1]*3/10,470+b[0]*2/5,228+b[1]*3/10,E(B3)); } for(int i=0;i<c->n;i++){ int x=470+c->s[i][0]*2/5,y=228+c->s[i][1]*3/10; px(x,y,E(WH)); if(i&1)px(x+1,y,E(WH)); } int w=(int)strlen(c->nm)*4; text(490-w/2,251,c->nm,E(Y4)); return; }
 circ(x0,y0,13,E(B2)); circ(x0,y0,6,E(B1)); for(int i=0;i<12;i++){ u32 h=hash(i*77+2); px(x0-12+h%24,y0-11+(h>>8)%22,E(S5)); } float a=T*.7f; for(int r=1;r<13;r++){ px((int)(x0+r*cosf(a)),(int)(y0+r*sinf(a)),E(G4)); px((int)(x0+r*cosf(a-.16f)),(int)(y0+r*sinf(a-.16f)),E(G2)); } int ax=(int)(x0+14*fs*cosf(aim)),ay=(int)(y0+14*fs*sinf(aim)); hl(ax-3,ax+3,ay,E(R4)); vl(ax,ay-3,ay+3,E(R4)); }
static void screens(void){ int t=(int)(T*4); for(int i=0;i<48;i++){ float v=3+2*sinf(i*.5f+t*.3f)+(hash(i*31+t)&3); if(abs(i-31)<2)v+=gl>0?20:12-3*abs(i-31); int h=(int)(v>28?28:v); vl(208+i,226+31-h,226+31,E(h>14?Y4:h>7?G4:G3)); } text(211,229,gl>0?"WOW!":"1420MHZ",E(gl>0?R4:B4));
 for(int y=0;y<36;y++)for(int x=0;x<56;x+=2){ u32 h=hash(x*57+(y-t)*8111)&15; int s=abs(x-(26+(int)(8*sinf((y-t)*.08f))))<3; int c=s?(h>5?Y4:Y3):h>13?B4:h>9?B2:h>4?B1:P1; px(264+x,222+y,E(c)); px(265+x,222+y,E(c)); }
 if(expo>=2.6f)for(int y=0;y<MH;y++)memcpy(fr+(MY+y)*W+MX,img+y*MW,MW); else for(int y=0;y<MH;y++)for(int x=0;x<MW;x++){ float p=expo/2.6f; u32 h=hash(x*911+y*3571+(int)(T*14)*77); int ok=(hash(x*37+y*1013)&255)<p*p*300; fr[(MY+y)*W+MX+x]=ok?img[y*MW+x]:(u8)((h&15)<3+5*(1-p)?E((h>>5&7)==0?S6:(h>>5&1)?S4:S3):E(K)); } static const char*nm[]={"M51","SATURN","M87 CORE","PILLARS","JUPITER","RING NEB","SOMBRERO","COMET"}; text(MX+3,MY+3,nm[target],E(Y4)); int cx=MX+MW/2,cy=MY+MH/2,q=(int)(T*2)&1?14:15; for(int i=0;i<4;i++){ px(cx-q+i,cy-q,E(G4));px(cx-q,cy-q+i,E(G4));px(cx+q-i,cy+q,E(G4));px(cx+q,cy+q-i,E(G4)); } if(expo<2.6f){ rect(MX+1,MY+MH-11,MX+36,MY+MH-1,E(K)); rect(MX+1,MY+1,MX+4+(int)strlen(nm[target])*4,MY+9,E(K)); text(MX+3,MY+3,nm[target],E(Y4)); text(MX+3,MY+MH-9,"EXPOSING",E(R4)); hl(MX+3,MX+MW-4,MY+MH-3,E(S3)); hl(MX+3,MX+3+(int)((MW-7)*expo/2.6f),MY+MH-3,E(Y4)); } else text(MX+MW-24,MY+MH-7,"TRACK",E((int)(T*2)&1?G4:G2));
 for(int i=0;i<6;i++){ int l=(int)(hash((t/3+i)*13)%30)+6; hl(417,417+l,226+i*5,E(i==5?G4:G2)); } if((int)(T*3)&1)rect(417,252,419,255,E(G4));
 skymap(); }
static void draw(void){ mm=MM_CLIP; d_sky(); d_cons(); if(las>0||amb<.4f){ int f=(int)(T*20)&1; for(int i=0;i<90;i++){ int x=(int)(252+i*.62f),y=(int)(110-i*1.0f); if(y<Y0)break; px(x,y,E(f&&i%5==0?WH:Y4)); px(x+1,y,E(Y3)); if(las>0)px(x-1,y,E(Y2)); } }
 if(truck>=0){ int x=(int)(620-truck),y=(int)(187+4*sinf(truck*.02f)); rect(x,y-3,x+11,y-1,N(R3)); rect(x+3,y-6,x+7,y-4,N(R3)); rect(x+3,y-5,x+4,y-4,N(B4)); rect(x+2,y,x+3,y+1,N(K));rect(x+8,y,x+9,y+1,N(K)); px(x-1,y-2,E(Y4)); for(int i=0;i<9;i++){ int d=i*4+(int)(T*12)%4; if(hash(i+(int)(T*6))&1)rect(x+13+d,y-1-i/2,x+14+d+i/4,y-i/3,X(8)); } }
 for(int i=0;i<LEN(ds);i++)dish(ds[i].x,ds[i].y,ds[i].r);
 if(ufo>=0){ int x=(int)(X0-10+ufo*150),y=(int)(74+8*sinf(ufo*4)); for(int j=0;j<60;j++)for(int i=-3-j/4;i<=3+j/4;i++)if(bayer4[(y+j)&3][(x+i)&3]<6-j/12)px(x+i,y+5+j,E(G4)); ell(x,y,17,4,E(K)); ell(x,y,16,3.2f,E(S5)); ell(x,y-4,7,5,E(B4)); ell(x-2,y-5,3,2,E(WH)); hl(x-14,x+14,y,E(S7)); for(int i=-2;i<=2;i++)rect(x+i*6,y+2,x+i*6+1,y+2,E(((int)(T*8)+i)&1?R4:Y4)); }
 for(int i=0;i<np;i++)if(pt[i].k==P_STAR&&!insky((int)pt[i].x,(int)pt[i].y))pt[i].t=99; mm=MM_OFF;
 for(int i=0;i<2;i++){ int x=196+i*310,o=amb>.4f; hl(x+2,x+94,28,E(o?WH:R3)); hl(x+2,x+94,29,E(o?Y4:R1)); }
 char s[6]; clock_str(s,0); big(354,6,s,E(Y3),E(S1)); clock_str(s,1); big(422,6,s,E(R4),E(S1)); screens();
 { static float a; a+=spin*.016f; disc(184,286,15,N(B1)); for(int y=-15;y<=15;y++){ int w=(int)sqrtf(225.f-y*y); for(int i=0;i<5;i++){ float q=a+i*1.2566f; if(cosf(q)>0)px(184+(int)(w*sinf(q)),286+y,N(B2)); } if(y%7==0)for(int x=-w;x<=w;x+=2)px(184+x,286+y,N(B2)); } for(int i=0;i<16;i++){ u32 h=hash(i*91+4); float q=a+(h&255)*.0245f,y=((h>>8&255)/255.f-.5f)*26,w=sqrtf(225-y*y); if(cosf(q)>0)rect(184+(int)(w*sinf(q)),286+(int)y,184+(int)(w*sinf(q))+(i&1),286+(int)y,N(i%4?Y4:WH)); } px(178,277,N(WH));px(179,276,N(WH));px(177,278,N(B4)); }
 seated(301,CU,RD,1,mant>0?1:0,0); if(mant>0){ static const char*q[]={"CLEAR SKY!","COFFEE?","IS IT ALIENS?","GOOD SEEING","0.4 ARCSEC"}; say(312,228,q[quip%5]); }
 if((int)(T*2.2f)%3==0)emit(P_STEAM,421+rnd()*3,255,(rnd()-.5f)*3,-7,.9f,3); d_button(556);
 if(eye>0){ int cx=574,cy=196,r=(int)(fminf(1,fminf(eye,3.2f-eye)*4)*24); disc(cx,cy,r+2.f,E(K)); circ(cx,cy,r+2.f,E(Y3)); if(r>18){ if(eyek==0){ ell(cx,cy,20,4,E(T2)); ell(cx,cy,15,2,E(K)); disc(cx,cy,9,E(Y3)); hl(cx-8,cx+8,cy-3,E(C3)); hl(cx-8,cx+8,cy+4,E(C3)); hl(cx-19,cx+19,cy+2,E(T1)); } else if(eyek==1){ disc(cx,cy,14,E(T1)); for(int y=-13;y<=13;y+=1){ int w=(int)sqrtf(196.f-y*y); if(y%5==-3||y%5==2)hl(cx-w,cx+w,cy+y,E(C3)); if(y==-6||y==5)hl(cx-w,cx+w,cy+y,E(C2)); } ell(cx+5,cy+4,3,1.6f,E(R3)); for(int i=0;i<3;i++)px(cx-20+i*3+(i==2)*32,cy+i-1,E(WH)); } else { disc(cx,cy,19,E(S6)); for(int i=0;i<16;i++){ u32 h=hash(i*7+1); int x=(int)(h%29)-14,y=(int)((h>>8)%29)-14; if(x*x+y*y<230){ disc(cx+x,cy+y,1.f+(h>>16)%4,E(S5)); px(cx+x-1,cy+y-1,E(S7)); } } } } } }
static const u8 app[4]={C1,C2,C3,T2}, file[4]={P1,P1,P2,P3};
const Scene s_tele={enter,paint,draw,act,step,0,pal,hot,LEN(hot),app,file};
