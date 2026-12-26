// Room 1: microwave plasma lab in front of a collider detector.
#include "engine.h"
#include "layout.h"
enum { H_CHAMBER=1,H_DET,H_TESLA,H_GLOBE,H_DEWAR,H_FLASK1,H_FLASK2,H_FLASK3,H_GAS0,H_GAS1,H_GAS2,H_GAS3,H_RACK,H_CRANE,H_WORK0,H_WORK1,H_WORK2,H_PUMP };
static void hall(void){
 rect(0,0,W-1,FLOOR_B,N(W3));
 for(int x=148;x<W;x+=46){ rect(x,0,x+7,FLOOR_B,N(W4)); vl(x,0,FLOOR_B,N(S4)); vl(x+7,0,FLOOR_B,N(W2)); vl(x+8,0,FLOOR_B,N(W1)); vl(x+9,0,FLOOR_B,N(W2)); for(int y=44;y<FLOOR_B;y+=24){px(x+2,y,N(W1));px(x+5,y,N(W1));} }
 for(int y=54;y<FLOOR_B;y+=52){ hl(0,W-1,y,N(W1)); hl(0,W-1,y+1,N(W4)); }
 // the cavern mouth behind the detector
 for(int y=0;y<=FLOOR_B;y++)for(int x=100;x<500;x++){ float d=sqrtf((float)((x-DX)*(x-DX)+(y-DY)*(y-DY)));
  if(d<139)px(x,y,N(W1)); else if(d<141)px(x,y,N(K)); else if(d<149){ int seg=(int)((atan2f((float)(y-DY),(float)(x-DX))+3.2f)*13)&1; px(x,y,N(d<143?S4:seg?W4:S3)); } else if(d<150)px(x,y,N(W1)); }
 for(int i=0;i<30;i++){ float a=i*6.2832f/30; int x=(int)(DX+134*cosf(a)),y=(int)(DY+134*sinf(a)); if(y<FLOOR_B-2){px(x,y,N(S3));px(x+1,y,N(S3));} }
 // roof trusses
 rect(0,0,W-1,5,N(W1)); hl(0,W-1,6,N(S3)); hl(0,W-1,7,N(S2)); hl(0,W-1,20,N(S3)); hl(0,W-1,21,N(S2));
 for(int x=0;x<W;x+=26){ line(x,7,x+13,20,N(S3)); line(x+13,20,x+26,7,N(S2)); rect(x+11,19,x+15,22,N(S3)); }
 // ventilation duct with bands
 hcyl(150,31,W-1,39,DK,4); for(int x=166;x<W;x+=34){ rect(x,30,x+2,40,N(S3)); vl(x,31,39,N(S4)); }
 // cable trays running down to the rack
 rect(588,40,622,130,N(S1)); for(int i=0;i<9;i++){ static const u8 c[]={B2,R3,Y2,S4,G2,B3,S5,P2,Y3}; int x=591+i*3+(i&1); vl(x,40,130,N(c[i])); vl(x+1,40,130,N(S1)); } for(int y=48;y<130;y+=11){ hl(587,623,y,N(S4)); hl(587,623,y+1,N(S2)); }
 vl(587,40,130,N(S4)); vl(623,40,130,N(S3));
 // cavern floor
 for(int y=FLOOR_B;y<DECK;y++){ hl(0,W-1,y,N(y<FLOOR_B+3?S4:W3)); } hl(0,W-1,FLOOR_B+3,N(W1));
 for(int i=-14;i<=14;i++) line(DX+i*22,FLOOR_B+4,DX+i*52,DECK,N(W2)); hl(0,W-1,278,N(W2)); hl(0,W-1,296,N(W2)); }

static void detector(void){
 for(int pass=0;pass<2;pass++){ int ox=pass?0:13, oy=pass?0:-7;
 for(int y=-124;y<=124;y++)for(int x=-126;x<=126;x++){
  float a=atan2f((float)y,(float)x), k=floorf((a+.2618f)/.5236f)*.5236f, ck=cosf(k),sk=sinf(k), p=x*ck+y*sk, t=-x*sk+y*ck, e=p*.2679f-fabsf(t), r=sqrtf((float)(x*x+y*y));
  if(p>118)continue; float l=.5f+.42f*(ck*-.45f+sk*-.89f); int c;
  if(!pass){ c=N(p>115?S3:p>112?K:R1); if(p>112&&((int)(t+40)%9)==0)c=N(S2); px(DX+x+ox,DY+y+oy,c); continue; }
  if(p>116)c=N(rp(ST,6,l+.15f)); else if(p>115)c=N(K);
  else if(p>58){ static const u8 edge[]={101,92,79,70}; int zone=p>101?0:p>92?1:p>79?2:p>70?3:4;
   int it=(int)(fabsf(t)), top=zone==0?115:edge[zone-1]; float q=top-p;
   if(zone&1){ float v=l*.8f+.12f; c=N(rp(ST,6,v)); if(q<1.2f)c=N(rp(ST,6,v+.22f)); if(p<edge[zone]+1.2f)c=N(S1); if(it%8==7)c=N(S2); if(it%8==3&&(int)p==edge[zone]+4)c=N(S1); }
   else { float v=l*1.0f; c=N(rp(RD,4,v)); if(q<1.2f)c=N(rp(RD,4,v+.3f)); if(zone<4&&p<edge[zone]+1.3f)c=N(R1); if(zone==0&&it%11==5&&((int)p==109||(int)p==108))c=N(R1); if(zone==0&&it<4&&(int)p==105)c=N(Y3); if(zone==2&&it%9==4&&(int)p==86)c=N(R1); if(zone==4&&p<59.2f)c=N(R1); }
   if(e<1.3f)c=N(K); else if(e<2.3f&&(zone&1)==0)c=N(R1); }
  else if(r>53)c=N(K);
  else { float ca=cosf(a+2.0f), v; int s;
   if(r>45){ v=.42f+.5f*(ca>0?ca:-.55f*ca); c=N(rp(ST,6,v)); if(r>51.8f)c=N(S6); if(r<46)c=N(S2); s=(int)((a+3.1416f)*32/6.2832f); float sa=(s+.5f)*6.2832f/32-3.1416f; if(hypotf(x-49*cosf(sa),y-49*sinf(sa))<.9f)c=N(S1); }
   else if(r>43.5f)c=N(K);
   else if(r>29){ float u=(a+3.1416f)*36/6.2832f; s=(int)u; v=.45f+.35f*ca; c=N(rp(CU,4,v+((s&1)?.14f:0))); if(u-s<.16f*36/r)c=N(C1); if(((int)r%4)==0)c=N(C1); }
   else if(r>27.5f)c=N(K);
   else if(r>17){ s=(int)((a+3.1416f)*28/6.2832f); int q=(int)(r/2.4f); c=N(((s+q)&1)?B3:B2); if(r>25.5f)c=N(B4); if(ca<-.3f)c=N(((s+q)&1)?B2:B1); }
   else if(r>15.5f)c=N(S5); else if(r>4.5f){ c=N(W1); int q=(int)r; if(q==12||q==8){ s=(int)((a+3.1416f)*q*.8f); c=N((s&1)?S4:S2);} }
   else if(r>2.7f)c=N(S6); else c=E(r<1.3f?WH:Y4); }
  px(DX+x,DY+y,c); } }
 // cable looms spilling out of the sector gaps
 static const u8 cc[]={Y2,B2,S4,R3}; for(int i=0;i<12;i++){ if(i==3)continue; float a=(i+.5f)*.5236f; for(int j=0;j<4;j++){ float b=a+(j-1.5f)*.012f; line((int)(DX+60*cosf(b)),(int)(DY+60*sinf(b)),(int)(DX+119*cosf(b)),(int)(DY+119*sinf(b)),N(j==1?cc[i&3]:j==2?S3:K)); } }
 // cradle
 for(int s=-1;s<=1;s+=2){ int x=DX+s*62; for(int y=230;y<=FLOOR_B;y++){ int w=9+(y-230)/3; hl(x-w,x+w,y,N(y<232?S5:S3)); px(x-w,y,N(S5)); px(x+w,y,N(K)); } rect(x-22,FLOOR_B-3,x+22,FLOOR_B,N(S4)); hl(x-22,x+22,FLOOR_B-3,N(S6)); for(int i=-2;i<3;i++)px(x+i*6,245,N(S1)); } }

static void rail(int x0,int x1,int y,int l){ int c=l?N(Y3):N(Y2); hl(x0,x1,y-9,c); hl(x0,x1,y-5,N(Y1)); for(int x=x0;x<=x1;x+=8)vl(x,y-9,y-1,c); hl(x0,x1,y,N(S5)); hl(x0,x1,y+1,N(S3)); hl(x0,x1,y+2,N(K)); }
static void scaffold(int x0,int x1){ for(int y=70;y<FLOOR_B;y+=48){ int m=(y/48)&1; for(int i=0;i<=46;i++){ int x=m?x0+4+(x1-x0-8)*i/46:x1-4-(x1-x0-8)*i/46; if(y+i<FLOOR_B){ px(x,y+i,N(S5)); px(x,y+i+1,N(S2)); px(x,y+i-7,N(Y2)); } } rail(x0,x1,y,1); }
 vl(x0,60,FLOOR_B,N(S5)); vl(x0+1,60,FLOOR_B,N(S2)); vl(x1,60,FLOOR_B,N(S4)); vl(x1-1,60,FLOOR_B,N(S2)); }

static void back_details(void){
 scaffold(424,456);
 // control room window, two people on shift
 box(476,92,572,140,N(S2),N(K)); rect(478,94,570,138,E(S1)); rect(478,94,570,96,E(S2));
 for(int i=0;i<4;i++){ int x=481+i*23; box(x,100,x+18,112,E(B1),E(K)); for(int j=0;j<4;j++)hl(x+2,x+4+(int)(hash(i*7+j)%11),102+j*2+(j>2),E(j==1?G3:j==2?Y3:B3)); }
 hl(478,570,126,E(S3)); rect(478,127,570,138,E(S2)); 
 for(int i=0;i<3;i++){ int x=495+i*27; ell(x,117,3,3.4f,E(K)); rect(x-5,121,x+5,130,E(K)); px(x-5,121,E(S1));px(x+5,121,E(S1)); hl(x-2,x+1,114,E(B2)); }
 vl(508,94,138,N(S3)); vl(540,94,138,N(S3)); hl(476,572,91,N(S5)); hl(474,574,141,N(S5)); hl(474,574,142,N(S2));
 // LED board
 vl(492,40,50,N(S4)); vl(548,40,50,N(S4)); box(BRDX,BRDY,BRDX+100,BRDY+32,N(S1),N(S4)); hl(BRDX,BRDX+100,BRDY,N(S6)); rect(BRDX+2,BRDY+2,BRDX+98,BRDY+30,E(K));
 // crane rail
 rect(150,CRY,W-1,CRY+7,N(Y2)); hl(150,W-1,CRY,N(Y4)); hl(150,W-1,CRY+1,N(Y3)); hl(150,W-1,CRY+7,N(Y1)); hl(150,W-1,CRY+8,N(K)); for(int x=160;x<W;x+=16){vl(x,CRY+2,CRY+6,N(Y1));} text(330,CRY+2,"SWL 100 T",N(S1));
 rail(150,W-1,FLOOR_B,0); }

static void deck(void){
 rect(0,DECK,W-1,H-1,N(S3)); hl(0,W-1,DECK,N(S6)); hazard(0,DECK+1,W-1,DECK+4); hl(0,W-1,DECK+5,N(K)); hl(0,W-1,DECK+6,N(S4));
 for(int y=DECK+7;y<H;y++)for(int x=0;x<W;x++){ if(((x*3+y*5)%23)==0&&((x>>1)+y)%3==0)px(x,y,N(S4)); }
 static const int ry[]={336,350,370,396}; for(int i=0;i<4;i++){ hl(0,W-1,ry[i],N(S2)); hl(0,W-1,ry[i]+1,N(S4)); }
 for(int i=-12;i<=12;i++){ line(340+i*46,DECK+7,340+i*74,H,N(S2)); } }

static void tesla(void){ int x=TX; shadow(x,344,26,6);
 box(x-20,336,x+20,344,N(S3),N(K)); hl(x-19,x+19,337,N(S5)); hazard(x-19,340,x+19,342);
 for(int i=0;i<5;i++){ int w=18-i; hl(x-w,x+w,334-i*3,N(C3)); hl(x-w,x+w,335-i*3,N(C1)); px(x-w+3,334-i*3,N(Y4)); }
 for(int y=TY+10;y<322;y++)for(int i=-6;i<=6;i++)px(x+i,y,N((y&1)?C1:rp(CU,4,prof((i+6.5f)/13)))); vl(x-7,TY+10,321,N(K)); vl(x+7,TY+10,321,N(K));
 rect(x-3,TY+6,x+3,TY+9,N(S4));
 ell(x,TY,24,8,N(K)); ell(x,TY,23,7,N(S3)); ell(x,TY-1,22,5.5f,N(S5)); ell(x-2,TY-2,18,3.4f,N(S6)); hl(x-14,x+2,TY-4,N(S7)); hl(x-10,x-4,TY-3,N(WH)); hl(x-15,x+15,TY+3,N(S4)); }

static void bench(void){ shadow(BX+52,349,58,5);
 rect(BX,BY,BX+104,BY+3,N(S6)); hl(BX,BX+104,BY,N(S7)); hl(BX,BX+104,BY+4,N(K)); rect(BX+2,BY+5,BX+102,BY+8,N(S3));
 for(int i=0;i<2;i++){ int x=BX+4+i*92; rect(x,BY+9,x+4,348,N(S4)); vl(x,BY+9,348,N(S6)); vl(x+5,BY+9,348,N(K)); }
 rect(BX+9,334,BX+95,336,N(S4)); hl(BX+9,BX+95,334,N(S5)); hl(BX+9,BX+95,337,N(K));
 // drawers and boxes under the bench
 box(BX+62,BY+9,BX+93,333,N(B2),N(K)); for(int i=0;i<3;i++){ int y=BY+10+i*8; hl(BX+63,BX+92,y,N(B3)); hl(BX+63,BX+92,y+7,N(B1)); hl(BX+74,BX+81,y+3,N(S6)); }
 box(BX+14,319,BX+36,333,N(C3),N(K)); hl(BX+15,BX+35,320,N(T2)); rect(BX+23,320,BX+26,326,N(T2)); text(BX+16,327,"CF100",N(C1)); box(BX+39,324,BX+55,333,N(R3),N(K)); hl(BX+40,BX+54,325,N(R4)); hl(BX+45,BX+49,328,N(S7));
 // plasma globe base
 trap(BY-8,BY-1,GX-7,GX+7,GX-11,GX+11,DK,4); hl(GX-6,GX+6,BY-6,N(S4)); disc(GX,GY,GR+1,N(K)); circ(GX,GY,GR,N(S5));
 // clamp stand and round flask
 int sx=BX+58; hl(sx-8,sx+10,BY-1,N(S3)); hl(sx-8,sx+10,BY-2,N(S5)); vl(sx,BY-44,BY-3,N(S6)); vl(sx+1,BY-44,BY-3,N(S3)); hl(sx+1,sx+13,BY-33,N(S5)); rect(sx+2,BY-34,sx+4,BY-31,N(R3));
 // coffee
 box(BX+92,BY-7,BX+98,BY-1,N(T1),N(K)); hl(BX+93,BX+97,BY-6,N(C1)); px(BX+100,BY-5,N(T1));px(BX+101,BY-4,N(T1));px(BX+100,BY-3,N(T1)); px(BX+95,BY-3,N(R3)); }

static void bottles(void){ static const u8*cl[4]={GN,DK,RD,BL}; static const char*nm[4]={"AR","N2","H2","HE"}; shadow(CYX+26,349,34,5);
 for(int i=0;i<4;i++){ int x=CYX+i*13; const u8*c=cl[i]; vcyl(x+1,270,x+10,346,i==1?ST:c,i==1?5:4); 
  for(int y=0;y<7;y++){ int w=(int)(1+4*sqrtf(1-(6-y)*(6-y)/49.f)+.5f); for(int k=-w+1;k<=w;k++)px(x+5+k,263+y,N(rp(i==3?CU:c,4,prof((k+w-.5f)/(2*w))+.1f))); px(x+5-w,263+y,N(K));px(x+6+w,263+y,N(K)); }
  rect(x+4,257,x+7,262,N(Y2)); vl(x+4,257,262,N(Y4)); hl(x+2,x+9,256,N(S5)); px(x+9,259,N(S6));px(x+10,259,N(S6)); disc(x+10,254,1.6f,N(WH)); px(x+10,254,N(R3));
  rect(x+2,290,x+9,299,N(T1)); hl(x+2,x+9,299,N(T2)); text(x+2,292,nm[i],N(K)); }
 hl(CYX-2,CYX+53,282,N(S6)); hl(CYX-2,CYX+53,283,N(K)); for(int x=CYX-1;x<CYX+53;x+=3)px(x,282,N(S3));
 // gas line to the chamber
 for(int i=0;i<2;i++){ hl(CYX+6,418,247+i*0,N(S6)); hl(CYX+6,418,248,N(S3)); } for(int i=0;i<4;i++){ vl(CYX+10+i*13,248,252,N(S5)); } vl(418,226,247,N(S6)); vl(419,226,248,N(S3)); }

static void chamber(void){ int cx=CX,cy=CY; shadow(cx,348,62,7);
 // frame of aluminium profile
 static const int lx[]={-44,38}; for(int i=0;i<2;i++){ int x=cx+lx[i]; rect(x,cy+20,x+6,344,N(S5)); vl(x,cy+20,344,N(S7)); vl(x+3,cy+20,344,N(S3)); vl(x+7,cy+20,344,N(K)); vl(x-1,cy+20,344,N(K)); rect(x-2,345,x+8,347,N(S2)); }
 rect(cx-44,322,cx+44,327,N(S5)); hl(cx-44,cx+44,322,N(S7)); hl(cx-44,cx+44,325,N(S3)); hl(cx-44,cx+44,328,N(K)); rect(cx-48,cy+38,cx+48,cy+43,N(S4)); hl(cx-48,cx+48,cy+38,N(S6)); hl(cx-48,cx+48,cy+44,N(K));
 // roughing pump in the frame
 hcyl(cx-30,304,cx-2,320,BL,4); for(int x=cx-28;x<cx-4;x+=4)vl(x,305,319,N(B1)); hcyl(cx,307,cx+14,318,ST,5); vcyl(cx+4,296,cx+9,305,ST,6); rect(cx-28,321,cx+12,321,N(K));
 // arms: left gas/gauge port, right gate valve + turbo
 hcyl(cx-60,cy-7,cx-40,cy+7,ST,6); hcyl(cx-63,cy-11,cx-60,cy+11,ST,6); hcyl(cx-58,cy-11,cx-55,cy+11,ST,6); vl(cx-59,cy-11,cy+11,N(K));
 vcyl(cx-54,cy-26,cx-49,cy-8,ST,6); rect(cx-56,cy-28,cx-47,cy-26,N(S5));
 hcyl(cx+40,cy-10,cx+52,cy+10,ST,6); hcyl(cx+53,cy-15,cx+56,cy+15,ST,6); box(cx+58,cy-22,cx+66,cy+16,N(S4),N(K)); vl(cx+59,cy-21,cy+15,N(S6)); vcyl(cx+60,cy-36,cx+64,cy-24,YL,4); rect(cx+58,cy-38,cx+66,cy-37,N(R3)); hcyl(cx+68,cy-15,cx+71,cy+15,ST,6);
 // elbow down to the turbo pump
 for(int y=0;y<30;y++)for(int x=0;x<30;x++){ float r=sqrtf((float)(x*x+(29-y)*(29-y))); if(r>8.5f&&r<29.5f)px(cx+72+x,cy-11+y,N(r>28.5f||r<9.5f?K:rp(ST,6,prof(1-(r-9)/20)))); }
 int tx=cx+91; rect(tx-14,cy+19,tx+14,cy+22,N(S5)); hl(tx-14,tx+14,cy+19,N(S7)); hl(tx-14,tx+14,cy+23,N(K)); for(int i=-12;i<=12;i+=4)px(tx+i,cy+21,N(S2));
 vcyl(tx-11,cy+24,tx+11,cy+58,ST,6); for(int y=cy+28;y<cy+44;y+=3){ hl(tx-11,tx+11,y,N(S2)); } rect(tx-7,cy+47,tx+7,cy+54,N(S1)); text(tx-6,cy+48,"TMP",E(G3)); trap(cy+60,cy+66,tx-11,tx+11,tx-7,tx+7,ST,5); vcyl(tx-5,cy+67,tx+5,cy+86,DK,4); rect(tx-13,cy+87,tx+13,cy+90,N(S4)); hl(tx-13,tx+13,cy+87,N(S6)); vcyl(tx-11,cy+92,tx-8,346,ST,5); vcyl(tx+8,cy+92,tx+11,346,ST,5);
 for(int i=0;i<4;i++)cable(tx-8,cy+78+i,cx+7,295+i/2,8,N(i==0?S6:i==3?S2:S4),-1);
 // top port, tuner and rectangular waveguide to the 2.45 GHz head
 vcyl(cx-13,cy-60,cx+13,cy-40,ST,6); rect(cx-19,cy-64,cx+19,cy-59,N(S5)); hl(cx-19,cx+19,cy-64,N(S7)); hl(cx-19,cx+19,cy-58,N(K)); hl(cx-19,cx+19,cy-65,N(K)); for(int i=-17;i<=17;i+=5)rect(cx+i,cy-62,cx+i+1,cy-61,N(S2));
 for(int y=0;y<17;y++){ int c=rp(CU,4,prof((y+.5f)/17)); hl(cx-17,cx+104,cy-82+y,N(c)); } hl(cx-17,cx+104,cy-83,N(K)); hl(cx-17,cx+104,cy-65,N(K)); vl(cx-18,cy-83,cy-65,N(K));
 for(int i=0;i<4;i++){ int x=cx+24+i*26; rect(x,cy-85,x+3,cy-63,N(S5)); vl(x,cy-85,cy-63,N(S7)); vl(x+4,cy-85,cy-63,N(K)); }
 for(int i=0;i<3;i++){ int x=cx-10+i*10; vcyl(x,cy-94+i*2,x+3,cy-84,ST,6); rect(x-1,cy-97+i*2,x+4,cy-95+i*2,N(S4)); hl(x-1,x+4,cy-97+i*2,N(S6)); }
 text(cx+30,cy-76,"2.45",N(K)); text(cx+58,cy-76,"GHZ",N(K));
 // body
 for(int y=-50;y<=50;y++)for(int x=-50;x<=50;x++){ float r=sqrtf((float)(x*x+y*y)); if(r>49.5f)continue; float a=atan2f((float)y,(float)x), l=cosf(a+2.2f), l2=cosf(a-.75f); float v=.40f+.5f*(l>0?l:.0f)+.24f*(l2>.6f?(l2-.6f)*2:0)-.14f*(l<-.2f); int c;
  if(r>48.3f)c=K; else if(r>40)c=rp(ST,6,v-.06f+(r>46.5f?.16f:0)-(r<41.5f?.2f:0)); else if(r>39)c=K;
  else if(r>28.5f){ c=rp(ST,6,v+.1f); if(r>37.7f)c=rp(ST,6,v+.3f); if(r<29.8f)c=S2; } else c=K; px(cx+x,cy+y,N(c)); }
 for(int i=0;i<20;i++){ float a=(i+.5f)*6.2832f/20; int x=(int)roundf(cx+34*cosf(a)),y=(int)roundf(cy+34*sinf(a)); disc(x,y,1.2f,N(S2)); px(x-1,y-1,N(S7)); px(x,y,N(S4)); }
 for(int i=0;i<4;i++){ float a=.7854f+i*1.5708f; int x=(int)(cx+48*cosf(a)),y=(int)(cy+48*sinf(a)); disc(x,y,7,N(K)); disc(x,y,6,N(S5)); circ(x,y,5.f,N(i<2?S6:S4)); disc(x,y,3,N(S1)); for(int j=0;j<6;j++){ float b=j*1.047f; px((int)roundf(x+4.6f*cosf(b)),(int)roundf(y+4.6f*sinf(b)),N(S2)); } if(i==0||i==1){ disc(x,y,2.4f,GAS(1)); px(x-1,y-1,GAS(4)); } }
 // nameplate
 box(cx-14,cy+53,cx+14,cy+61,N(Y3),N(K)); text(cx-11,cy+55,"PLASMA",N(K));
 }

static void rack(void){ int x=RX,y=RY; shadow(x+32,350,36,5);
 box(x,y,x+62,348,N(S2),N(K)); vl(x+1,y+1,347,N(S5)); vl(x+2,y+1,347,N(S3)); vl(x+61,y+1,347,N(S1)); hl(x+1,x+61,y+1,N(S6)); hl(x+1,x+61,y+2,N(S4)); rect(x+4,y+4,x+58,344,N(K));
 static const u8 h[]={24,40,20,26,22,26,22}; int yy=y+5; for(int i=0;i<7;i++){ int b=yy+h[i]-2; static const u8 f[]={S4,S6,S3,S4,S2,S4,S3}; rect(x+5,yy,x+57,b,N(f[i])); hl(x+5,x+57,yy,N(f[i]==S2?S3:f[i]+1)); hl(x+5,x+57,b,N(f[i]-1)); for(int s=0;s<2;s++){ px(x+7+s*48,yy+2,N(K)); px(x+7+s*48,b-2,N(K)); } yy=b+2; }
 int a=y+5; // microwave source
 rect(x+10,a+4,x+36,a+12,E(K)); text(x+10,a+15,"MW SRC",N(S7)); disc(x+46,a+10,4.5f,N(K)); disc(x+46,a+10,3.5f,N(S5)); line(x+46,a+10,x+48,a+7,N(WH));
 a+=24; // oscilloscope
 box(x+9,a+4,x+39,a+30,N(S2),N(K)); rect(x+11,a+6,x+37,a+28,E(W2)); for(int i=0;i<3;i++){ disc(x+48,a+8+i*9,2.6f,N(S3)); px(x+47,a+7+i*9,N(S7)); } for(int i=0;i<4;i++)rect(x+11+i*7,a+33,x+14+i*7,a+34,N(i==1?B3:S4));
 a+=40; rect(x+10,a+4,x+34,a+12,E(K)); for(int i=0;i<3;i++)rect(x+39+i*5,a+5,x+41+i*5,a+11,N(S5)); text(x+39,a+13,"",N(S7));
 a+=20; // patch panel
 for(int r=0;r<2;r++)for(int i=0;i<8;i++){ box(x+9+i*6,a+4+r*9,x+12+i*6,a+7+r*9,N(K),N(S6)); } static const u8 pc[]={Y3,B3,R3,G3}; for(int i=0;i<6;i++)cable(x+10+i*7,a+6+(i&1)*9,x+16+((i*3)%6)*7,a+14-(i&1)*6,6,N(pc[i&3]),-1);
 a+=26; // server LEDs drawn live
 for(int i=0;i<3;i++)hl(x+9,x+30,a+5+i*5,N(K));
 a+=22; for(int i=0;i<4;i++){ disc(x+14+i*11,a+9,3.6f,N(K)); disc(x+14+i*11,a+9,2.6f,N(S6)); line(x+14+i*11,a+9,x+14+i*11+(i-1),a+7,N(R3)); hl(x+12+i*11,x+16+i*11,a+17,N(S2)); }
 a+=26; for(int i=0;i<12;i++)vl(x+10+i*4,a+4,a+14,N(K));
 rect(x+6,345,x+56,346,N(S1)); }

static void props(void){
 // LN2 dewar
 int x=WX; shadow(x,349,16,4); vcyl(x-9,322,x+9,346,ST,6); for(int y=0;y<6;y++){ int w=(int)(9-y*y*.17f); for(int k=-w;k<=w;k++)px(x+k,321-y,N(rp(ST,6,prof((k+w+.5f)/(2*w+1))))); px(x-w-1,321-y,N(K));px(x+w+1,321-y,N(K)); } vcyl(x-3,309,x+3,315,ST,6); rect(x-5,306,x+5,308,N(S3)); hl(x-5,x+5,306,N(S5)); hl(x-9,x+9,343,N(S3)); rect(x-7,328,x+7,335,N(B2)); text(x-5,329,"LN2",N(WH));
 // the button
 pedestal(PX);
 cable(PX+8,346,RX+4,344,4,N(K),-1); cable(TX+20,341,BX+9,343,6,N(S1),-1); cable(CX-50,346,CYX+54,344,5,N(R2),-1);
 // lamps: housings
 for(int i=0;i<3;i++){ int lx=LAMPX(i); vl(lx,41,LAMPY-6,N(S2)); trap(LAMPY-6,LAMPY,lx-4,lx+4,lx-12,lx+12,GN,4); } }

static void wall_left(void){ // above the filing cabinet
 int x=94; 
 // tokamak poster
 box(x,60,x+46,118,N(T1),N(K)); rect(x+2,62,x+44,96,N(B1)); for(int i=0;i<3;i++){ ell(x+23,79,17-i*2.f,11-i*2.f,N(i==0?P2:i==1?P3:P4)); } ell(x+23,79,8,5,N(B1)); ell(x+23,79,3,9,N(S5)); vl(x+22,70,88,N(S7)); text(x+7,100,"TOKAMAK",N(R3)); hl(x+7,x+38,108,N(T2)); hl(x+7,x+30,111,N(T2)); px(x+2,62,N(R3)); 
 // pegboard with spanners
 box(x-4,128,x+50,164,N(C2),N(K)); hl(x-3,x+49,129,N(C3)); for(int j=133;j<163;j+=5)for(int i=x;i<x+48;i+=5)px(i,j,N(C1));
 for(int i=0;i<5;i++){ int tx=x+4+i*7,l=22-i*3; rect(tx,136,tx+1,134+l,N(S6)); vl(tx+1,137,134+l,N(S4)); px(tx-1,134,N(S7));px(tx-1,135,N(S6));px(tx+2,134,N(S6));px(tx+2,135,N(S4)); disc(tx,136+l,1.5f,N(S5)); px(tx,136+l,N(C1)); }
 rect(x+40,134,x+43,143,N(R3)); vl(x+40,134,143,N(R4)); vl(x+41,144,155,N(S6)); vl(x+42,144,155,N(S4));
 // high-voltage sign
 for(int y=0;y<17;y++){ hl(x+12-y/2-1,x+12+y/2+1,34+y,N(K)); if(y>1&&y<16)hl(x+12-y/2+1,x+12+y/2-1,34+y,N(Y3)); } vl(x+12,40,43,N(K)); px(x+11,44,N(K));px(x+11,43,N(K));px(x+13,44,N(K));px(x+12,45,N(K));px(x+12,46,N(K)); text(x+24,38,"HIGH",N(Y3)); text(x+24,45,"VOLTAGE",N(Y3)); }
static void lighting(void){ for(int y=0;y<H;y++)for(int x=0;x<W;x++){ int c=cv[y*W+x]; if(c<80||c>=120)continue; c-=80;
  float l=.46f, b=(bayer4[y&3][x&3]+.5f)/16.f; for(int i=0;i<3;i++){ float dy=(float)(y-LAMPY+14), dx=(float)abs(x-LAMPX(i)); if(y>LAMPY){ float w=dx/(dy*.62f); if(w<1.1f)l+=(w<.75f?.46f:.46f*(1.1f-w)/.35f)*(1-dy/520); } }
  if(y>DECK)l+=.18f; if(y<30)l-=.18f; if(x<150)l+=.05f; if(y>376)l-=(y-376)*.012f;
  float d=hypotf((float)(x-CX),(float)(y-CY)*(y>CY?.8f:1.f)), p=1-(d-30)/86; int lv; if(p>.62f+b*.2f)lv=4; else if(p>.12f+b*.3f)lv=3; else lv=l>.66f+b*.12f?2:l>.30f+b*.12f?1:0;
  if(d<49)lv=(d<40)?4:3; cv[y*W+x]=(u8)(lv*40+c); } }
static void paint(void){ hall(); detector(); back_details(); wall_left(); mm=MM_MARK; deck(); tesla(); bottles(); bench(); chamber(); rack(); props(); mm=MM_OFF; lighting(); }
static const Hot hot[]={
 {PX-10,310,PX+10,348,H_BUTTON,"DO NOT PRESS"},{WX-10,304,WX+10,347,H_DEWAR,"LN2"},
 {CYX,250,CYX+11,346,H_GAS0,"ARGON"},{CYX+13,250,CYX+24,346,H_GAS1,"NITROGEN"},{CYX+26,250,CYX+37,346,H_GAS2,"HYDROGEN"},{CYX+39,250,CYX+50,346,H_GAS3,"HELIUM"},
 {GX-GR-1,GY-GR-1,GX+GR+1,BY-1,H_GLOBE,"PLASMA GLOBE"},{BX+37,BY-22,BX+53,BY-1,H_FLASK1,"FLASK"},{BX+63,BY-40,BX+81,BY-10,H_FLASK2,"FLASK"},{BX+82,BY-14,BX+91,BY-1,H_FLASK3,"SAMPLES"},
 {TX-25,TY-10,TX+25,344,H_TESLA,"TESLA COIL"},{CX-41,CY-41,CX+41,CY+41,H_CHAMBER,"CHAMBER"},{CX+78,CY+18,CX+104,CY+92,H_PUMP,"TURBO PUMP"},
 {RX,RY,W-1,347,H_RACK,"RACK"},{150,CRY-1,W-1,CRY+8,H_CRANE,"CRANE"},{DX-118,46,DX+118,248,H_DET,"DETECTOR"} };
static struct { float a,k,len; u8 c,hit; } tr[28]; static int ntr; static float trt=99;
static struct { float x,dir,wait,hop; } wk[3]={{262,1,0,0},{428,-1,2,0},{318,-1,1,0}};
static float pw=.42f, bx,by, charge, globe, gang, crx=430,crt=430, fogt, fl[3], autoT=9, stim, pump; static int gas, wave, fcol[3]={2,0,1};
static const u32 gases[4][6]={
 {0x180e38,0x40207e,0x7a36c8,0xb067f5,0xe2b4ff,0xffffff},   // Ar  violet
 {0x2a0f2c,0x6a2050,0xc23a62,0xf47a5c,0xffc68c,0xfffbe8},   // N2  pink-orange
 {0x2a0a24,0x6e1238,0xcf2350,0xff5a80,0xffb3c8,0xffffff},   // H2  Balmer red
 {0x26121c,0x6b2a2c,0xc65a34,0xf79a4e,0xffd99a,0xfffdf0} }; // He  peach
static void collide(int n){ ntr=n; trt=0; static const u8 c[]={Y4,B4,G4,R4,WH,PK,P4,Y3}; for(int i=0;i<n;i++){ tr[i].a=rnd()*6.2832f; float s=rnd()*2-1; tr[i].k=s*s*s*.055f; tr[i].len=rnd()<.25f?112:30+rnd()*24; tr[i].c=c[(int)(rnd()*8)]; tr[i].hit=(u8)(3+rnd()*10); } }
static void fogburst(int n){ for(int i=0;i<n;i++){ float a=rnd(); emit(P_FOG,WX-4+a*8,307,(rnd()-.5f)*46,-14-rnd()*16,2.2f+rnd()*2.2f,0); } }
static void act(int id){ switch(id){
 case H_CHAMBER: pw=fminf(pw+.35f,1.15f); break;
 case H_DET: collide(26); break;
 case H_TESLA: charge=fmaxf(charge,.9f); break;
 case H_GLOBE: globe=1.4f; break;
 case H_DEWAR: fogburst(46); break;
 case H_FLASK1: case H_FLASK2: case H_FLASK3: { int i=id-H_FLASK1; fcol[i]=(fcol[i]+1)%5; fl[i]=2.4f; static const short px_[3]={BX+45,BX+72,BX+87}, py_[3]={BY-23,BY-38,BY-15}; for(int j=0;j<9;j++)emit(P_STEAM,px_[i]+rnd()*4-2,(float)py_[i],(rnd()-.5f)*14,-12-rnd()*18,.8f+rnd()*.8f,fcol[i]); break; }
 case H_GAS0: case H_GAS1: case H_GAS2: case H_GAS3: gas=id-H_GAS0; pw=fmaxf(pw,.85f); for(int j=0;j<8;j++)emit(P_STEAM,CYX+15.f+gas*13,254,14+rnd()*22,(rnd()-.6f)*14,.5f+rnd()*.4f,3); break;
 case H_RACK: wave=(wave+1)%4; break;
 case H_PUMP: pump=2.5f; break;
 case H_CRANE: crt=(float)(mx<172?172:mx>620?620:mx); busy=2; break;
 case H_WORK0: case H_WORK1: case H_WORK2: wk[id-H_WORK0].hop=.5f; wk[id-H_WORK0].wait=.9f; break;
 case H_BUTTON: collide(28); charge=2.2f; pw=1.15f; globe=2; fogburst(50); flash=.8f; for(int i=0;i<3;i++){wk[i].hop=.5f;wk[i].wait=1.5f;} confetti(PX,314); break; } }
static int hit(int x,int y){ 
 for(int i=0;i<3;i++)if(abs(x-LAMPX(i))<13&&y>=42&&y<=LAMPY+4)return H_LAMP;
 for(int i=0;i<3;i++)if(fabsf(x-wk[i].x)<6&&y>FLOOR_B-15&&y<=FLOOR_B)return H_WORK0+i; return 0; }
static int step(float dt){ int x=mx,y=my,on=mx>=0;
 if(hold==H_CHAMBER){pw=fminf(pw+dt*.8f,1.15f);busy=.5f;} if(hold==H_TESLA){charge=fmaxf(charge,.25f);busy=.5f;}
 if(hov==H_GLOBE)globe=fmaxf(globe,.3f);
 pw+=(.42f-pw)*dt*.55f; if(charge>0)charge-=dt; if(globe>0)globe-=dt; if(pump>0)pump-=dt; for(int i=0;i<3;i++)if(fl[i]>0)fl[i]-=dt;
 trt+=dt; stim+=dt*(.6f+pw); gang+=dt*.7f; fogt-=dt;
 { float tx=sinf(T*.7f)*3,ty=cosf(T*.9f)*2-1; float dx=(float)(x-CX),dy=(float)(y-CY),d=sqrtf(dx*dx+dy*dy); if(on&&d<95&&d>1){ float m=fminf(d,14); tx=dx/d*m; ty=dy/d*m; } float k=fminf(1,dt*6); bx+=(tx-bx)*k; by+=(ty-by)*k; }
 if((autoT-=dt)<0){ autoT=16+rnd()*18; float r=rnd(); if(r<.55f)collide(12+(int)(rnd()*8)); else if(r<.75f)charge=.35f; else crt=200+rnd()*380; }
 crx+=fmaxf(-34*dt,fminf(34*dt,crt-crx));
 if(fogt<0){ fogt=.45f; emit(P_FOG,WX-3+rnd()*6,307,(rnd()-.5f)*10,-3-rnd()*4,1.6f+rnd(),0); if(hash(frame)&1)emit(P_STEAM,BX+95.f,BY-9.f,(rnd()-.5f)*3,-6,1.1f,3); }
 for(int i=0;i<3;i++)if(fl[i]>0&&rnd()<dt*9){ static const short a[3]={BX+45,BX+72,BX+87}; emit(P_BUB,a[i]+rnd()*6-3,BY-4.f-(i==1?10:0),0,-11,.7f,0); }
 for(int i=0;i<3;i++){ if(wk[i].hop>0)wk[i].hop-=dt; if(wk[i].wait>0){wk[i].wait-=dt;continue;} wk[i].x+=wk[i].dir*dt*(9+i*2); if(wk[i].x<165)wk[i].dir=1; if(wk[i].x>625)wk[i].dir=-1; if(rnd()<dt*.12f){wk[i].wait=1.5f+rnd()*4; if(rnd()<.4f)wk[i].dir=-wk[i].dir;} }
 return charge>0||globe>0||trt<2.2f||fabsf(crx-crt)>1||pw>.55f; }
static int pal(Pal*p){ int g=(int)(pw*5+.5f); if(p){ memcpy(p->gas,gases[gas],24); p->glow=.45f+g/5.f*.75f; } return gas*16+g; }
static void d_plasma(void){ float r2=VR*VR+VR*.4f, sz=.42f+.5f*pw; for(int y=-VR;y<=VR;y++)for(int x=-VR;x<=VR;x++){ float d2=(float)(x*x+y*y); if(d2>r2)continue; float ux=x-bx, uy=(y-by)*1.18f, d=sqrtf(ux*ux+uy*uy)/VR;
   float v=pw*.55f+.62f-d/sz*.62f + .055f*sinf(x*.42f+stim*3.1f+y*.17f)+.05f*sinf(y*.38f-stim*2.3f)+.03f*sinf((x-y)*.23f+stim*4.f); v+=.10f*(1-sqrtf(d2)/VR); int l=(int)(v*5.6f+(bayer4[y&3][x&3]+.5f)/16.f-.25f); px(CX+x,CY+y,l<0?GAS(0):GAS(l>5?5:l)); }
 // substrate stage in silhouette, a rim of light on the wafer
 for(int y=16;y<=VR;y++){ int w=y<18?13:y<21?10:4; for(int x=-w;x<=w;x++)if(x*x+y*y<r2)px(CX+x,CY+y,E(y<18?S1:K)); } hl(CX-12,CX+12,CY+15,GAS(pw>.7f?5:4)); hl(CX-11,CX+11,CY+16,GAS(2));
 for(int i=0;i<9;i++){ float a=3.55f+i*.085f; px(CX+(int)roundf(24.5f*cosf(a)),CY+(int)roundf(24.5f*sinf(a)),i<7?E(S7):GAS(4)); } px(CX+18,CY+15,GAS(4));px(CX+17,CY+16,GAS(4)); }
static void d_tracks(void){ if(trt>2.2f)return; mm=MM_CLIP; float g=trt/.45f; for(int i=0;i<ntr;i++){ float x=0,y=0,a=tr[i].a; int n=(int)(tr[i].len*fminf(g,1)); int skip=trt<1.1f?1:trt<1.7f?2:4;
   for(int s=0;s<n;s++){ x+=cosf(a);y+=sinf(a);a+=tr[i].k; if(s%skip==0&&!(skip>1&&((s>>1)+i)%skip))px(DX+(int)x,DY+(int)y,E(tr[i].c)); }
   if(g>=1&&trt<1.9f){ float b=atan2f(y,x); int h=(int)(tr[i].hit*fminf(1,(g-1)*2)*(trt>1.3f?.5f:1)); for(int s=0;s<h;s++)for(int w=-1;w<=1;w++){ float r=sqrtf(x*x+y*y)+2+s; px(DX+(int)(r*cosf(b)-w*sinf(b)),DY+(int)(r*sinf(b)+w*cosf(b)),E(s<h/2?tr[i].c:w?tr[i].c:WH)); } } }
 if(trt<.5f){ circ(DX,DY,trt*90,E(trt<.25f?WH:B4)); disc(DX,DY,5-trt*8,E(WH)); } mm=MM_OFF; }
static void d_workers(void){ mm=MM_CLIP; for(int i=0;i<3;i++){ int x=(int)wk[i].x,y=FLOOR_B-1; if(wk[i].hop>0)y-=(int)(5*sinf(wk[i].hop/.5f*3.14f)); int st=wk[i].wait>0?0:(int)(T*5+i)&1; int v=i==1?B3:Y3; rect(x-1,y-11,x+1,y-10,N(i==1?S7:Y4)); px(x+(wk[i].dir>0?2:-2),y-10,N(Y4)); rect(x-1,y-9,x+1,y-8,N(C3)); rect(x-1,y-7,x+1,y-4,N(v)); hl(x-1,x+1,y-5,N(S7)); if(wk[i].hop>0){px(x-2,y-8,N(v));px(x+2,y-8,N(v));}else px(x+(st?1:-1),y-3,N(T3)); vl(x-1,y-3,y-(st?1:0),N(B1)); vl(x+1,y-3,y-(st?0:1),N(B1)); if(wk[i].wait>0&&wk[i].hop>-.3f&&wk[i].wait<1.4f&&hov==H_WORK0+i)text(x,y-19,"!",E(Y4)); } mm=MM_OFF; }
static void d_crane(void){ mm=MM_CLIP; int x=(int)crx,y=CRY; box(x-14,y-3,x+14,y+10,N(Y3),N(K)); hl(x-13,x+13,y-2,N(Y4)); hl(x-13,x+13,y+9,N(Y2)); for(int i=0;i<2;i++){ disc(x-8+i*16,y+3,2.4f,N(S2)); px(x-8+i*16,y+3,N(S6)); } px(x,y+3,E(fabsf(crx-crt)>1&&((int)(T*6)&1)?R4:R1));
 int sw=(int)(sinf(T*2.2f)*(fabsf(crx-crt)>1?2.4f:.6f)); line(x-3,y+11,x-3+sw,y+24,N(S6)); line(x+3,y+11,x+3+sw,y+24,N(S6)); x+=sw; rect(x-4,y+24,x+4,y+28,N(Y2)); hl(x-4,x+4,y+24,N(Y4)); vl(x,y+29,y+31,N(S6)); hl(x-1,x+3,y+34,N(S6)); px(x+1,y+32,N(S6)); px(x+3,y+33,N(S6)); px(x-2,y+33,N(S5)); mm=MM_OFF; }
static void d_lamps(void){ for(int i=0;i<3;i++){ int x=LAMPX(i),y=LAMPY; int on=lights&&amb>.3f; hl(x-9,x+9,y+1,E(on?Y4:S3)); hl(x-7,x+7,y+2,E(on?WH:S2)); hl(x-4,x+4,y+3,E(on?Y4:S2)); } }
static void d_glass(void){ int x=BX+45,y=BY-1; const u8*c=liq[fcol[0]]; // erlenmeyer
 for(int i=0;i<14;i++){ int w=2+i/2; for(int k=-w;k<=w;k++){ if(i>5)px(x+k,y-13+i,E(i==6?c[2]:k<-w/2?c[1]:c[0])); } px(x-w-1,y-13+i,N(S7));px(x+w+1,y-13+i,N(S5)); } hl(x-8,x+8,y,N(S5)); for(int i=0;i<6;i++){px(x-2,y-19+i,N(S7));px(x+2,y-19+i,N(S5));} hl(x-3,x+3,y-20,N(S7)); px(x-3,y-4,E(WH));px(x-4,y-3,E(WH));
 x=BX+72;y=BY-19;c=liq[fcol[1]]; disc(x,y,8,N(S2)); for(int j=0;j<=7;j++){ int w=(int)sqrtf(56.f-j*j); hl(x-w,x+w,y+j,E(j==0?c[2]:j<4?c[1]:c[0])); } circ(x,y,8,N(S6)); rect(x-2,y-18,x+2,y-8,N(S2)); vl(x-2,y-18,y-8,N(S7));vl(x+2,y-18,y-8,N(S5)); hl(x-3,x+3,y-19,N(S7)); px(x-5,y-3,E(WH));px(x-4,y-4,E(WH));px(x-5,y-2,E(WH));
 hl(BX+61,BX+71,BY-33,N(S5)); rect(x-3,BY-34,x-2,BY-31,N(S4)); // burner
 rect(x-2,BY-6,x+2,BY-1,N(S4)); vl(x-2,BY-6,BY-1,N(S6)); int f=(int)(T*9)&1; px(x,BY-9-f,E(fl[1]>0?Y4:B4)); hl(x-1,x+1,BY-8,E(fl[1]>0?Y3:B3)); hl(x-1,x+1,BY-7,E(B2));
 for(int i=0;i<3;i++){ int a=BX+83+i*3; c=liq[(fcol[2]+i)%5]; vl(a,BY-13,BY-3,N(S6)); vl(a,BY-9+i,BY-3,E(c[1])); px(a,BY-9+i,E(c[2])); vl(a+1,BY-13,BY-3,N(S2)); vl(a+1,BY-9+i,BY-3,E(c[0])); } hl(BX+82,BX+91,BY-6,N(C3)); hl(BX+82,BX+91,BY-1,N(C3)); hl(BX+82,BX+91,BY-2,N(C1)); }
static void d_globe(void){ int m=0; float a=0; if(mx>=0){ float dx=(float)(mx-GX),dy=(float)(my-GY); if(dx*dx+dy*dy<60*60){m=1;a=atan2f(dy,dx);} } disc(GX,GY,GR-1,E(P1)); for(int y=-GR;y<=GR;y++)for(int x=-GR;x<=GR;x++){ int d=x*x+y*y; if(d<=(GR-1)*(GR-1)&&d>90&&bayer4[y&3][x&3]<8)px(GX+x,GY+y,E(S1)); }
 int n=globe>0?8:5; for(int i=0;i<n;i++){ float b=m?a+(i-n/2.f+.5f)*.16f+(rnd()-.5f)*.2f:gang*(i&1?1:-.6f)+i*6.2832f/n+sinf(T*1.3f+i)*.4f; bolt((float)GX,(float)GY,GX+(GR-1.4f)*cosf(b),GY+(GR-1.4f)*sinf(b),4,E(i&1?P4:PK),E(P2)); px(GX+(int)((GR-1)*cosf(b)),GY+(int)((GR-1)*sinf(b)),E(WH)); } disc(GX,GY,2.2f,E(WH)); circ(GX,GY,3,E(P4)); px(GX-7,GY-8,E(S7));px(GX-8,GY-7,E(S7));px(GX-6,GY-9,E(S7)); }
static void d_tesla(void){ if(charge<=0)return; int n=charge>1?4:3; for(int i=0;i<n;i++){ float x1,y1,a; if(mx>=0&&i<2&&hypotf((float)(mx-TX),(float)(my-TY))<150&&!(mx<150)){ x1=(float)mx;y1=(float)my; } else { a=-3.0f+rnd()*2.9f; float r=40+rnd()*46; x1=TX+r*cosf(a);y1=TY+r*.9f*sinf(a); if(rnd()<.25f){x1=TX+(rnd()<.5f?-22.f:28.f);y1=334;} } if(x1<166)x1=166; float s=x1>TX?1.f:-1.f; bolt(TX+s*(14+rnd()*8),TY-3+rnd()*4,x1,y1,14,E(WH),E(i&1?P4:B4)); } hl(TX-14,TX+14,TY-6,E(P4)); }
static void d_rack(void){ int x=RX+5,a=RY+5; char s[8]; 
 int wv=(int)(pw*400+.5f); if(wv>200)wv=200; s[0]=(char)('0'+wv/100);s[1]=(char)('0'+wv/10%10);s[2]=(char)('0'+wv%10);s[3]='W';s[4]=0; text(x+9,a+6,s,E(pw>.7f?R4:G4)); px(x+28,a+7,E((int)(T*2)&1?R4:R1)); px(x+28,a+10,E(G3));
 a+=24; static const u8 wc[4]={G4,Y4,B4,PK}; int py=0; for(int i=0;i<27;i++){ if(i%9==4)for(int j=0;j<23;j+=3)px(x+6+i,a+6+j,E(W4)); if(!(i&1))px(x+6+i,a+17,E(W4)); }
 for(int i=0;i<27;i++){ float p=i*.36f+T*4,v=wave==0?sinf(p):wave==1?(sinf(p)>0?.8f:-.8f):wave==2?sinf(p*2.7f)*expf(-(i%14)*.2f)*1.2f:(rnd()-.5f)*(.6f+pw); int y=a+17+(int)(v*(5+5*fminf(pw,1))); if(!i)py=y; int lo=y<py?y:py,hi=y<py?py:y; vl(x+6+i,lo<a+6?a+6:lo,hi>a+28?a+28:hi,E(wc[wave])); py=y; }
 a+=40; int e=3+(int)(pw*6); s[0]=(char)('0'+(gas*3+2)%9);s[1]='.';s[2]=(char)('0'+(hash((u32)(T*2))%10));s[3]='E';s[4]='-';s[5]=(char)('0'+(pump>0?6:e>7?2:3));s[6]=0; text(x+7,a+6,s,E(Y4));
 a+=20+26; for(int r=0;r<3;r++)for(int i=0;i<6;i++){ u32 h=hash((u32)(T*(4+r))*31+(u32)(i*7+r*131)); px(x+30+i*3,a+5+r*5,E(h&3?(i==5?Y3:G3):S2)); }
 a+=22+26; for(int i=0;i<2;i++)px(x+45,a+13+i*3,E((int)(T*1.4f+i)&1?B4:B1)); }
static void d_board(void){ char s[6]; clock_str(s,0); big(BRDX+6,BRDY+5,s,E(Y3),E(S1));
 const char*m=btn>0?"BEAM DUMP!":trt<2.2f?"COLLISION":charge>0?"HV ACTIVE":pw>.7f?"IGNITION":"STABLE BEAMS"; int c=btn>0||charge>0?R4:trt<2.2f?Y4:G3; text(BRDX+6,BRDY+23,m,E(c)); 
 for(int i=0;i<12;i++){ int h=2+(int)((sinf(T*.8f+i*.9f)+1)*4+pw*5); if(h>18)h=18; for(int j=0;j<h;j+=2)hl(BRDX+57+i*3,BRDX+58+i*3,BRDY+20-j,E(j>11?R4:j>7?Y3:G3)); } if((int)(T*2)&1)rect(BRDX+92,BRDY+24,BRDX+94,BRDY+26,E(c)); }
static void draw(void){
 d_tracks(); d_workers(); d_crane(); mm=MM_CLIP; d_board(); mm=MM_OFF; d_lamps(); d_plasma(); d_rack(); d_globe(); d_glass();
 d_button(PX);
 if(pump>0){ int k=(int)(T*30)%4; for(int i=0;i<4;i++)hl(CX+80,CX+102,CY+29+((i*4+k)%15),E(i&1?G4:B4)); }
 d_tesla(); }
static const u8 app[4]={S3,S4,S5,S6};
const Scene s_lab={0,paint,draw,act,step,hit,pal,hot,LEN(hot),app,NV};
