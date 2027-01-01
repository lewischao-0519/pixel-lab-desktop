// Room 1: high-energy physics. A toroidal collider detector seen end-on from the shift platform.
// The detector is a signed-distance model, ray-marched once when the room is painted.
#include "engine.h"
enum { A_DET=1,A_COIL,A_HALL,A_EVD,A_HIST,A_BEAM,A_POST,A_M0,A_M1 };
#define CX 402
#define HZ 152      // horizon row
#define FO 262.f    // focal length, pixels
#define CY 1.3f     // camera height above the beam axis, metres
#define ZF 20.f     // calorimeter face
#define VX0 164
#define FLOOR 322
#define EX 432      // event display
#define SY 246
#define HX 503      // mass histogram
#define BX 574      // beam page
static const Hot hot[]={ {EX,SY,EX+63,SY+45,A_EVD,"EVENT DISPLAY"},{HX,SY,HX+63,SY+45,A_HIST,"TAKE DATA"},{BX,SY,BX+55,SY+45,A_BEAM,"BEAM DUMP"},{92,40,146,108,A_POST,"STANDARD MODEL"},{230,262,262,344,A_M0,0},{278,262,310,344,A_M1,0},{164,0,639,9,H_LAMP,0} };

// ---- model -------------------------------------------------------------------------------
enum { M_NONE,M_COIL,M_RIB,M_RING,M_MUON,M_CAL,M_WALL,M_SLAB,M_POST,M_RAIL };
typedef struct { float d; int id; } Hit;
#define CN .92388f
#define SN .38268f
static float box2(float a,float b){ float x=fmaxf(a,0),y=fmaxf(b,0); return sqrtf(x*x+y*y)+fminf(fmaxf(a,b),0); }
static float rep(float v,float p){ return v-p*floorf(v/p+.5f); }
static Hit map(float x,float y,float z){ Hit h={99,M_NONE}; float r=sqrtf(x*x+y*y);
#define PUT(v,k) { float d_=(v); if(d_<h.d){ h.d=d_; h.id=k; } }
 if(r<13.f){ float ax=fabsf(x),ay=fabsf(y),pr,pt; if(ax<ay){ float t=ax; ax=ay; ay=t; } pr=ax*CN+ay*SN; pt=ay*CN-ax*SN; float at=fabsf(pt); // fold into one octant, a coil down its middle
  float q=box2(fabsf(pr-7.45f)-1.05f,fabsf(z-26)-10.8f)-1.2f; PUT(sqrtf(q*q+pt*pt)-.66f,M_COIL)
  float zr=rep(z-17,3.2f), pc=fmaxf(5.4f,fminf(9.5f,pr)); PUT(z>15&&z<37?sqrtf(zr*zr+at*at+(pr-pc)*(pr-pc))-.17f:fmaxf(.4f,fmaxf(15-z,z-37)+.4f),M_RIB)
  float n=pr*CN+at*SN, tt=at*CN-pr*SN, zs=rep(z-18.6f,6.4f); PUT(z>14&&z<38?box2(fabsf(n-8.4f)-.16f,fabsf(zs)-.34f):9,M_RING)
  float zm=z-17.6f-4.4f*fmaxf(0,floorf((z-17.6f)/4.4f+.5f)); PUT(box2(fmaxf(fabsf(n-10.95f)-.2f,fabsf(tt)-3.3f),fabsf(zm)-2.05f),M_MUON)
  PUT(box2(r-4.25f,ZF-z)-.08f,M_CAL) }
 else PUT(r-12.2f,M_NONE)
 float ax=fabsf(x); PUT(17-ax,M_WALL) PUT(y+12.2f,M_WALL) PUT(46-z,M_WALL) PUT(15-y,M_WALL)
 if(ax<=11){ PUT(13-ax,M_NONE) } else { float ys=rep(y+1,3.7f); PUT(box2(13.1f-ax,fabsf(ys)-.13f),M_SLAB) float zp=rep(z,4.2f); PUT(sqrtf((ax-13.3f)*(ax-13.3f)+zp*zp)-.15f,M_POST) float yr=rep(y-.15f,3.7f); PUT(sqrtf((ax-13.15f)*(ax-13.15f)+yr*yr)-.06f,M_RAIL) }
 return h; }
static int march(int sx,int sy,float*o){ float dx=(sx-CX)/FO,dy=(HZ-sy)/FO,l=sqrtf(1+dx*dx+dy*dy),t=12.6f*l; dx/=l;dy/=l; float dz=1/l; Hit h; for(int i=0;i<130;i++){ h=map(dx*t,CY+dy*t,dz*t); if(h.d<.0016f*t)break; t+=h.d*.86f; if(dz*t>47)break; } o[0]=dx*t;o[1]=CY+dy*t;o[2]=dz*t; return h.id; }
static int coilof(float x,float y){ return (int)floorf(atan2f(y,x)/.7854f+8)&7; }
static int PX(float x,float z){ return CX+(int)roundf(FO*x/z); }
static int PY(float y,float z){ return HZ-(int)roundf(FO*(y-CY)/z); }

static const u8 r_steel[6]={S1,S2,S3,S5,S6,S7}, r_or[6]={R1,Y1,Y1,Y2,Y3,Y4}, r_mu[6]={W1,W2,S2,S3,S4,S5}, r_ring[6]={S1,S1,S2,S3,S4,S5}, r_wall[6]={K,W1,W1,W2,W3,W4}, r_slab[6]={S1,S1,S2,S3,S4,S5}, r_yel[6]={C1,Y1,Y1,Y2,Y3,Y4};
static int calface(float x,float y,int sx,int sy,int*lv){ float r=sqrtf(x*x+y*y),a=atan2f(y,x)/6.2832f+.5f; *lv=2; // concentric sub-detectors
 if(r<.2f)return GAS(5); if(r<1.12f){ int k=(int)(r*7.2f); float f=a*(8+k*5); f-=floorf(f); return k&1?GAS(1):f<.72f?GAS(3):GAS(2); }
 if(r<1.3f)return N(S7); if(r<2.18f){ float f=a*48+r*1.4f; f-=floorf(f); return N(f<.34f?C1:f<.72f?Y2:Y3); } if(r<2.38f)return N(r<2.28f?S7:S5);
 if(r<4.02f){ float f=a*32; int w=(int)f; f-=w; if(f<.1f)return N(K); float q=(r-2.38f)/.41f; int k=(int)q; if(q-k<.18f)return N(R1); return N(((w+k)&1)?R3:R2); } return N(r<4.12f?S3:S6); }
static void detector(void){ static const float L[3]={.42f,.72f,-.553f}; for(int sy=0;sy<FLOOR+2;sy++)for(int sx=VX0;sx<W;sx++){ float p[3]; int id=march(sx,sy,p); float x=p[0],y=p[1],z=p[2],e=.05f; Hit h=map(x,y,z);
   float nx=map(x+e,y,z).d-h.d,ny=map(x,y+e,z).d-h.d,nz=map(x,y,z+e).d-h.d,l=1/(sqrtf(nx*nx+ny*ny+nz*nz)+1e-6f); nx*=l;ny*=l;nz*=l;
   float dif=fmaxf(0,nx*L[0]+ny*L[1]+nz*L[2]), ao=fmaxf(.25f,fminf(1,map(x+nx*.7f,y+ny*.7f,z+nz*.7f).d/.7f)), fog=1-(z-13)/40, v=(.2f+.82f*dif+.12f*fmaxf(0,-nz))*(.45f+.55f*ao)*fog;
   float gx=-x,gy=-y,gz=ZF-1.5f-z,gd=sqrtf(gx*gx+gy*gy+gz*gz)+.01f,g=fmaxf(0,(nx*gx+ny*gy+nz*gz)/gd)*fminf(1.2f,26/(gd*gd))*(.4f+.6f*ao); // light spilling out of the tracker
   const u8*r=r_steel; float r2=sqrtf(x*x+y*y); switch(id){ case M_CAL: if(z<ZF+.12f&&r2<4.2f){ int lv,c=calface(x,y,sx,sy,&lv); px(sx,sy,c); continue; } break;
    case M_COIL: { float ax=fabsf(x),ay=fabsf(y); if(ax<ay){ float t=ax;ax=ay;ay=t; } float pr=ax*CN+ay*SN, s=pr>6.3f&&pr<8.6f&&z<16.5f?(pr-6.3f)/2.3f+.08f:(z-14.2f)/2.3f; s-=floorf(s); if(s<.4f)r=r_or; if(s<.05f||(s>.4f&&s<.45f))v*=.6f; } break;
    case M_RIB: r=r_ring; v+=.15f; break; case M_RING: r=r_yel; v*=.8f; break;
    case M_MUON: { r=r_mu; float a=atan2f(y,x),n=roundf(a/.7854f)*.7854f,tt=r2*sinf(a-n); float f=tt/.55f; f-=floorf(f); if(f<.16f)v*=.55f; float zm=rep(z-17.6f,4.4f); if(fabsf(zm)>1.8f)v*=1.5f; } break;
    case M_WALL: r=r_wall; v=(v+.1f)*1.2f; if(y<-12){ float f=x/2.5f; f-=floorf(f); if(f<.06f)v*=.6f; } else { float f=(fabsf(x)>16.9f?z:x)/3.3f; f-=floorf(f); float k=y/2.6f; k-=floorf(k); if(f<.05f||k<.05f)v*=.55f; } break;
    case M_SLAB: r=r_slab; v*=1.2f; break; case M_POST: r=r_ring; break; case M_RAIL: r=r_yel; v+=.25f; break; }
   int k=dith(sx,sy,v*5.6f+.05f); k=k<0?0:k>5?5:k; float b=(bayer4[sy&3][sx&3]+.5f)/16; int lv=g>.42f+b*.4f?4:g>.13f+b*.22f?3:v<.16f?1:2; px(sx,sy,LV(lv,r[k])); } }
static void pipe(void){ for(int y=PY(0,ZF-.1f);y<FLOOR+4;y++){ float z=FO*CY/(y-HZ); if(z>ZF)continue; float w=FO*.17f/z; float fl=z*.5f; fl-=floorf(fl); int f=fl<.05f+.012f*(20-z)*.2f; if(f)w*=1.7f; int a=(int)roundf(w); for(int x=-a;x<=a;x++)px(CX+x,y,LV(3,rp(r_steel+1,5,prof((x+a+.5f)/(2*a+1))))); px(CX-a-1,y,N(K)); px(CX+a+1,y,N(K)); } }
static const char*const sm[4][4]={{"U","C","T","G"},{"D","S","B","A"},{"E","M","T","Z"},{"N","N","N","W"}};
static void wall(void){ rect(0,0,VX0-1,H-1,N(W3)); for(int y=20;y<FLOOR;y+=44){ hl(0,VX0-1,y,N(W1)); hl(0,VX0-1,y+1,N(W4)); } for(int x=14;x<VX0;x+=74)for(int y=0;y<FLOOR;y++)px(x+((y/44)&1)*30,y,N(W2)); vl(VX0-1,0,FLOOR,N(K)); vl(VX0-2,0,FLOOR,N(S4)); vl(VX0-3,0,FLOOR,N(S2));
 int x=92; box(x,40,x+54,108,N(T1),N(K)); text(x+9,43,"STD MODEL",N(S1)); for(int j=0;j<4;j++)for(int i=0;i<4;i++){ int c=i==3?R3:j<2?P2:G2, a=x+3+i*10+(i==3)*1,b=51+j*13; box(a,b,a+8,b+11,N(c),N(S1)); hl(a+1,a+7,b+1,N(c+1)); text(a+3,b+4,sm[j][i],N(WH)); } box(x+45,64,x+52,88,N(Y3),N(S1)); text(x+47,74,"H",N(S1));
 box(x-1,118,x+55,136,N(Y3),N(K)); text(x+7,121,"MAGNETIC",N(K)); text(x+13,129,"FIELD",N(K)); hl(x+37,x+47,131,N(K)); px(x+46,130,N(K)); px(x+46,132,N(K)); }
static void deck(void){ // shift platform
 rect(0,FLOOR,W-1,H-1,N(S2)); hl(0,W-1,FLOOR,N(S6)); hl(0,W-1,FLOOR+1,N(S4)); hazard(VX0,FLOOR+2,W-1,FLOOR+6); rect(0,FLOOR+2,VX0-1,FLOOR+6,N(S3)); hl(0,W-1,FLOOR+7,N(K)); for(int y=FLOOR+8;y<H;y++){ int d=y-FLOOR; for(int x=0;x<W;x++){ float u=(x-CX)/(1+d*.012f); int a=(int)floorf(u/3.f), b=(int)(420.f/(d+14)); px(x,y,N(((a&1)&&(b*7+d)%3)?S1:S2)); } } for(int i=-8;i<=8;i++)line(CX+i*52,FLOOR+8,CX+i*98,H,N(S3)); hl(0,W-1,346,N(S3)); hl(0,W-1,376,N(S3));
 for(int x=VX0+10;x<W;x+=46){ rect(x,286,x+2,FLOOR,N(S5)); vl(x,286,FLOOR,N(S6)); vl(x+3,286,FLOOR,N(K)); } rect(VX0,284,W-1,286,N(Y3)); hl(VX0,W-1,284,N(Y4)); hl(VX0,W-1,287,N(K)); hl(VX0,W-1,303,N(Y2)); hl(VX0,W-1,304,N(Y1)); }
static void desk(void){ shadow(530,352,112,5); int a=424,b=636; for(int y=300;y<=307;y++)hl(a-(y-300)/2,b,y,N(y==300?S7:y<303?S5:S4)); hl(a-4,b,308,N(K)); rect(a+2,309,b,346,N(S2)); hl(a+2,b,309,N(S1)); hl(a+2,b,310,N(S1)); vl(a+1,309,346,N(K)); for(int i=0;i<3;i++){ int x=a+8+i*70; box(x,315,x+60,341,N(S3),N(K)); hl(x+1,x+59,316,N(S4)); for(int k=0;k<4;k++)hl(x+8,x+52,322+k*4,N(S1)); } hl(a+2,b,346,N(K));
 monitor(EX,SY,64,46,302); monitor(HX,SY,64,46,302); monitor(BX,SY,56,46,302); for(int i=0;i<2;i++){ int x=446+i*72; rect(x,302,x+36,305,N(S2)); hl(x,x+36,302,N(S5)); for(int k=x+2;k<x+36;k+=3)px(k,304,N(S5)); } }
static int lightf(int x,int y,float b){ float l=.62f; if(x<VX0){ l=.7f-fabsf(y-190.f)*.0011f; } else if(y>=FLOOR){ l=.78f-(y-FLOOR)*.0036f-fabsf(x-CX)*.0004f; float g=.8f-fabsf(x-CX)/210.f-(y-FLOOR)*.007f; if(g>.2f+b*.5f)return 3; } else { float dx=(float)(x-CX),dy=(float)(y-170); l=.98f-sqrtf(dx*dx+dy*dy)*.0016f; if(y>240&&x>420)l+=.1f; } return l>.55f+b*.14f?2:l>.34f+b*.14f?1:0; }

// ---- events ------------------------------------------------------------------------------
typedef struct { float phi,slope,bend,len,dep; u8 c,w,mu,on; } Trk;
enum { E_GG,E_4MU,E_TT,E_ZEE,E_WMU,E_JJ,E_NEW }; static const char*const ename[]={"H > 2 GAMMA","H > 4 MU","T TBAR","Z > E E","W > MU NU","DIJET","NEW PHYSICS?"};
static Trk tk[36]; static int ntk, ety=E_JJ, evno=482; static float et=9, nextev=3, bk[22], sg[22], disc_, wave[8], mag=1, beam=1, dump, m0,m1, post, runt; static int quip, run; static struct { float x; int d; float w; } wk[3];
static Trk*trk(float phi,int c,float len){ if(ntk>=LEN(tk))return &tk[LEN(tk)-1]; Trk*t=&tk[ntk++]; memset(t,0,sizeof*t); t->phi=phi; t->c=(u8)c; t->len=len; t->slope=.1f+rnd()*.55f; t->bend=(rnd()-.5f)*.5f; return t; }
static void jet(float phi,int n,float e){ for(int i=0;i<n;i++){ Trk*t=trk(phi+(rnd()-.5f)*.36f,i%3==0?Y4:i%3==1?Y3:G4,2.3f+rnd()*.4f); t->bend*=3; if(i<4)t->dep=e*(.5f+rnd()*.7f); t->w=1; } }
static float sigma(void){ float s=0,b=0; for(int i=11;i<=13;i++){ s+=sg[i]; b+=bk[i]; } return s/sqrtf(b+.5f); }
static void fire(int type){ static int seq; ntk=0; et=0; evno++; if(type<0){ static const u8 order[]={E_JJ,E_GG,E_TT,E_4MU,E_ZEE,E_WMU,E_GG,E_JJ,E_4MU,E_TT}; type=order[seq++%LEN(order)]; if(rnd()<.05f)type=E_NEW; } ety=type; float a=rnd()*6.28f;
 for(int i=0;i<(type==E_NEW?4:9);i++){ Trk*t=trk(rnd()*6.28f,S6,1.2f+rnd()); t->bend=(rnd()-.5f)*5; t->slope*=1.6f; }
 switch(type){ case E_GG: for(int i=0;i<2;i++){ Trk*t=trk(a+i*(2.7f+rnd()*.5f),G4,2.2f); t->dep=2.f; t->bend=0; t->w=2; t->on=1; } break; case E_4MU: for(int i=0;i<4;i++){ Trk*t=trk(a+i*1.4f+rnd()*.6f,R4,12.5f); t->mu=1; t->w=1; t->bend*=.4f; } break;
  case E_TT: jet(a,6,1.5f); jet(a+1.3f,5,1); jet(a+3.f,6,1.4f); jet(a+4.2f,5,1); { Trk*t=trk(a+5.3f,R4,12.5f); t->mu=1; t->w=1; } break; case E_ZEE: for(int i=0;i<2;i++){ Trk*t=trk(a+i*3.05f,B4,2.3f); t->dep=1.7f; t->w=1; t->bend*=.4f; } break;
  case E_WMU: { Trk*t=trk(a,R4,12.5f); t->mu=1; t->w=1; t=trk(a+3,PK,11); t->on=2; } break; case E_JJ: jet(a,9,2.f); jet(a+3.1f,9,1.8f); break; default: for(int i=0;i<26;i++){ Trk*t=trk(i*.2417f+rnd()*.1f,i&1?P4:PK,3+rnd()*9.5f); t->mu=t->len>11; t->w=1; t->dep=(i&1)*1.5f; } }
 if(disc_<=0){ if(type==E_GG||type==E_4MU){ sg[12]+=2.1f; sg[11]+=1.6f*rnd(); sg[13]+=1.5f*rnd(); } for(int i=0;i<4;i++){ int k=(int)(rnd()*rnd()*22); bk[k]+=.35f; } if(sigma()>=5){ disc_=9; run=2; runt=2.6f; } } }
static void reset(void){ for(int i=0;i<22;i++){ bk[i]=13*expf(-i*.085f)*(.86f+.28f*rnd()); sg[i]=0; } disc_=0; }
static void tpos(const Trk*t,float r,int*x,int*y){ float in=fminf(r,1.3f), a=t->phi+t->bend*in*.5f*mag+(r>1.3f?t->bend*mag*.65f*(r-1.3f)/r:0), z=ZF-.1f-t->slope*r; if(t->mu&&r>5)z-=(r-5)*(r-5)*.045f*mag*(t->bend>0?1:-1); if(z<11)z=11; *x=PX(r*cosf(a),z); *y=PY(r*sinf(a),z); }
static void enter(void){ beam=1; dump=0; et=9; ntk=0; nextev=2; run=0; m0=m1=post=0; memset(wave,0,sizeof wave); reset(); for(int i=0;i<3;i++){ wk[i].x=15.6f+i*.9f; wk[i].d=i&1?-1:1; wk[i].w=1; } }
static void paint(void){ wall(); detector(); pipe(); relight(lightf); mm=MM_MARK; deck(); desk(); mm=MM_OFF; relight(lightf); }
static int hit(int x,int y){ if(x<=VX0||y<10||y>=FLOOR||(y>=SY-4&&x>=EX-6)||(y>282&&y<289))return 0; for(int i=0;i<LEN(hot);i++)if(x>=hot[i].x0&&x<=hot[i].x1&&y>=hot[i].y0&&y<=hot[i].y1)return 0; float p[3]; int id=march(x,y,p); return id==M_CAL?A_DET:id==M_COIL||id==M_RIB||id==M_RING?A_COIL:A_HALL; }
static void act(int id){ switch(id){ case A_DET: case A_EVD: if(dump>0||et<.4f)break; fire(-1); nextev=6; break; case A_HALL: if(dump<=0&&et>=.4f){ fire(E_4MU); nextev=6; } break;
 case A_COIL: { float p[3]; if(march(mx,my,p)==M_NONE)break; wave[coilof(p[0],p[1])]=1.8f; } break; case A_HIST: if(!run&&disc_<=0&&dump<=0){ run=5; runt=0; } break; case A_BEAM: if(dump<=0){ dump=9; et=9; } break;
 case A_POST: post=6; break; case A_M0: m0=2.6f; quip=(quip+1)%6; break; case A_M1: m1=2.6f; quip=(quip+1)%6; break; } }
static int step(float dt){ et+=dt; if(disc_>0){ disc_-=dt; if(disc_<=0)reset(); } if(dump>0)run=0; if(run>0&&(runt-=dt)<=0){ run--; runt=1.8f; nextev=7; fire(-1); } if(dump>0){ dump-=dt; beam=dump>8?dump-8:dump>5?0:1-dump/5; if(dump<=0){ beam=1; fire(-1); } } else if((nextev-=dt)<0){ nextev=7+rnd()*8; fire(-1); }
 for(int i=0;i<8;i++)if(wave[i]>0)wave[i]-=dt; if(m0>0)m0-=dt; if(m1>0)m1-=dt; if(post>0)post-=dt; for(int i=0;i<3;i++){ if(wk[i].w>0){ wk[i].w-=dt; continue; } wk[i].x+=wk[i].d*dt*.45f; if(wk[i].x<15.3f)wk[i].d=1; if(wk[i].x>18.2f)wk[i].d=-1; if(rnd()<dt*.12f){ wk[i].w=2+rnd()*5; if(rnd()<.5f)wk[i].d=-wk[i].d; } }
 int w=0; for(int i=0;i<8;i++)w|=wave[i]>0; return et<2.6f||w||m0>0||m1>0||disc_>0||dump>8; }
static int pal(Pal*p){ float q=beam*.55f+(et<1.8f?(et<.12f?et*4:.5f*(1.8f-et)):0); if(disc_>0)q+=.25f; int k=(int)(q*12+.5f), ty=et<1.8f?ety:-1; static const u32 tint[7]={0x9dffa0,0xff9a86,0xffd890,0x90d8ff,0xffb0c0,0xffe08a,0xe29aff}; static const u32 g[6]={0x081a36,0x0e3a6e,0x1a66a8,0x3c9ad8,0x8fd6f8,0xf4fdff}, lo[6]={0x04080f,0x081424,0x0d2136,0x16344e,0x24506c,0x4a7c94};
 if(p){ float t=k/12.f; for(int i=0;i<6;i++){ u32 c=lerpc(lo[i],g[i],t>1?1:t); if(ty>=0&&i>1)c=lerpc(c,tint[ty],fminf(.75f,t*.5f)); p->gas[i]=c; } for(int i=0;i<10;i++)p->x[i]=0x101828; p->glow=.25f+t*.95f; } return k*8+ty+1; }

static void d_event(void){ if(et>2.6f||!ntk)return; float head=et*15, fade=et<1.5f?1:1-(et-1.5f)/1.1f; for(int i=0;i<ntk;i++){ Trk*t=&tk[i]; float L=fminf(t->len,head); int ox=0,oy=0; for(float r=t->on==1?1.3f:.1f;r<=L;r+=.09f){ int x,y; tpos(t,r,&x,&y); if(x==ox&&y==oy)continue; ox=x;oy=y; if(bayer4[y&3][x&3]>=16*fade)continue; if(t->on==2&&((int)(r*2.5f)&1))continue; int c=E(r>L-1.2f&&head<t->len+1?WH:t->c); px(x,y,c); if(t->w){ px(x+1,y,c); if(r>6)px(x,y+1,c); } }
  if(t->dep>0&&head>2.4f){ float e=t->dep*fminf(1,(head-2.4f)/4),r0=t->c==G4||t->c==B4?1.35f:2.4f; float a0=t->phi+t->bend*.65f*mag; for(float r=r0;r<r0+e&&r<4.1f;r+=.07f)for(int k=-3;k<=3;k++){ float a=a0+k*.028f; int x=PX(r*cosf(a),ZF),y=PY(r*sinf(a),ZF); if(bayer4[y&3][x&3]<16*fade)px(x,y,E(abs(k)<2?WH:t->c)); } }
  if(t->mu&&head>11)for(int k=0;k<3;k++){ int x,y; tpos(t,10.6f+k*.6f,&x,&y); if(fade>.4f)rect(x-2,y-2,x+2,y+2,E(k==1?WH:t->c)); } }
 if(et<.35f){ float r=et*150; for(int k=0;k<220;k++){ float a=k*.02856f; int x=CX+(int)(r*cosf(a)),y=PY(0,ZF)+(int)(r*sinf(a)); if(bayer4[y&3][x&3]>et*40)px(x,y,GAS(5)); } } }
static void d_waves(void){ for(int c=0;c<8;c++)if(wave[c]>0){ float a=c*.7854f+.3927f, h=(1.8f-wave[c])/1.8f*46, ca=cosf(a),sa=sinf(a); for(int k=0;k<26;k++){ float s=h-k*.42f; if(s<0||s>42)continue; float r,z; if(s<18){ r=5.2f; z=32-s; } else if(s<24){ r=5.2f+(s-18)*.75f; z=14.1f; } else { r=9.7f; z=14+(s-24); } int x=PX(r*ca,z),y=PY(r*sa,z),w=(int)(FO*.5f/z); for(int j=-w;j<=w;j++)for(int i=-w;i<=w;i++)if(i*i+j*j<=w*w&&bayer4[(y+j)&3][(x+i)&3]<15-k/2){ int g=gp(x+i,y+j); if(g>=40&&g<200){ px(x+i,y+j,k<3?E(WH):k<9?E(B4):k<17?E(B3):E(B2)); } } } } }
static void person(int x,int y,int hel,const u8*c,int up,int look,int lng){ int b=(int)(sinf(T*1.1f+x)*.5f+.5f),hem=lng?-22:-32; static const u8 tr[]={S1,S2,S3}; shadow(x,y+1,11,3);
 for(int s=-1;s<=1;s+=2){ limb(x+s*4,y-38,x+s*4,y-17,3,3,tr,0); limb(x+s*4,y-16,x+s*4,y-4,3,2,tr,0); rect(x+s*4-3,y-3,x+s*4+3,y,N(K)); hl(x+s*4-2,x+s*4+1,y-3,N(S3)); } y+=b-4;
 for(int j=-55;j<=hem;j++){ int w=j<-54?4:j<-53?7:j<-51?9:j<-40?7:j<-34?6:lng?7+(j+34)/7:7,o=j<-51||j>-24?K:c[0]; hl(x-w,x+w,y+j,N(c[1])); hl(x-w,x-w+2,y+j,N(c[2])); hl(x+w-2,x+w,y+j,N(c[0])); px(x-w-1,y+j,N(o)); px(x+w+1,y+j,N(o)); }
 hl(x-7,x+7,y+hem+1,N(K)); hl(x-7,x+7,y+hem,N(c[0])); if(lng){ hl(x-4,x+4,y-38,N(c[0])); vl(x,y-33,y+hem,N(c[0])); vl(x-1,y-33,y+hem-1,N(c[2])); } else { hl(x-6,x+6,y-47,N(c[0])); hl(x-7,x+7,y+hem-2,N(c[0])); vl(x,y-46,y+hem-3,N(c[0])); }
 for(int s=-1;s<=1;s+=2){ if(up){ limb(x+s*9,y-50,x+s*13,y-62,2,2,c,0); limb(x+s*13,y-63,x+s*12,y-75,2,2,c,0); disc(x+s*12,y-77,2.6f,N(K)); disc(x+s*12,y-77,1.7f,N(T2)); } else { limb(x+s*9,y-51,x+s*10,y-40,2,2,c,-s); limb(x+s*10,y-39,x+s*10,y-28,2,2,c,-s); hl(x+s*10-1,x+s*10+1,y-27,N(K)); rect(x+s*10-1,y-26,x+s*10+1,y-23,N(T2)); vl(x+s*10+1,y-26,y-23,N(C3)); vl(x+s*12,y-27,y-23,N(K)); vl(x+s*10-s*2,y-26,y-23,N(K)); hl(x+s*10-1,x+s*10+1,y-22,N(K)); } }
 rect(x-2,y-59,x+2,y-56,N(T2)); hl(x-4,x+4,y-55,N(c[2])); hl(x-3,x+3,y-54,N(c[0])); x+=look;
 ell(x,y-63,6,6.5f,N(K)); ell(x,y-63,5,5.5f,N(lng?C1:S1)); vl(x-5,y-63,y-61,N(T2)); vl(x+5,y-63,y-61,N(C3)); hl(x-2,x+2,y-58,N(C3)); vl(x-3,y-62,y-60,N(lng?C2:S2));
 for(int j=0;j<8;j++){ static const u8 hw[]={3,4,5,6,6,6,6,6}; int w=hw[j]; hl(x-w,x+w,y-73+j,N(hel)); hl(x+w-2,x+w,y-73+j,N(hel-1)); px(x-w-1,y-73+j,N(K)); px(x+w+1,y-73+j,N(K)); if(j>1&&j<6)hl(x-4,x-3,y-73+j,N(hel+1)); } px(x-4,y-71,N(WH)); px(x-4,y-70,N(WH)); vl(x,y-73,y-67,N(hel+1)); hl(x-3,x+3,y-74,N(K)); hl(x-7,x+7,y-65,N(hel-1)); hl(x-7,x+7,y-64,N(K)); }
static void d_screens(void){ int cx=EX+26,cy=SY+24; circ(cx,cy,20,E(S3)); circ(cx,cy,13,E(R2)); circ(cx,cy,8,E(Y1)); circ(cx,cy,4,E(B2)); for(int i=0;i<8;i++){ float a=i*.7854f+.3927f; line(cx+(int)(15*cosf(a)),cy-(int)(15*sinf(a)),cx+(int)(18*cosf(a)),cy-(int)(18*sinf(a)),E(S4)); }
 if(dump<=0)for(int i=0;i<ntk;i++){ Trk*t=&tk[i]; float L=fminf(t->len,et*15); for(float r=.2f;r<L;r+=.3f){ float a=t->phi+t->bend*fminf(r,1.3f)*.5f*mag, q=r<4.3f?r*3.2f:13.8f+(r-4.3f)*.95f; px(cx+(int)roundf(q*cosf(a)),cy-(int)roundf(q*sinf(a)),E(t->c)); } if(t->dep>0&&et>.25f){ float a=t->phi; int x=cx+(int)(11*cosf(a)),y=cy-(int)(11*sinf(a)); rect(x-1,y-1,x+1,y+1,E(WH)); } }
 text(EX+2,SY+2,"RUN",E(S5)); { char s[6]; int v=evno; for(int i=3;i>=0;i--){ s[i]=(char)('0'+v%10); v/=10; } s[4]=0; text(EX+48,SY+2,s,E(B4)); } { const char*s=ntk&&dump<=0?ename[ety]:"WAITING"; int w=(int)strlen(s)*4; rect(EX+62-w,SY+38,EX+63,SY+45,E(S1)); text(EX+63-w,SY+39,s,E(ety==E_NEW?P4:Y4)); }
 float mxv=16; for(int i=0;i<22;i++)if(bk[i]+sg[i]>mxv)mxv=bk[i]+sg[i]; for(int i=0;i<22;i++){ int b=(int)(bk[i]/mxv*30+.5f),s=(int)((bk[i]+sg[i])/mxv*30+.5f),x=HX+5+i*2+i/2; rect(x,SY+40-b,x+1,SY+40,E(B2)); if(s>b)rect(x,SY+40-s,x+1,SY+39-b,E(R4)); } hl(HX+3,HX+61,SY+41,E(S6)); vl(HX+3,SY+9,SY+41,E(S6)); text(HX+24,SY+42-0,"",0); { float s=sigma(); if(s>9.9f)s=9.9f; char q[12]={(char)('0'+(int)s),'.',(char)('0'+(int)(s*10)%10),' ','S','I','G','M','A',0}; text(HX+26,SY+2,q,E(s>=5?G4:s>=3?Y4:S6)); } if(run>0&&disc_<=0)for(int i=0;i<5;i++)rect(HX+38+i*5,SY+19,HX+40+i*5,SY+21,E(i<5-run?G4:S4)); text(HX+38,SY+10,"125",E(S5)); text(HX+51,SY+10,"GEV",E(S5));
 if(disc_>0&&(int)(T*1.5f)&1){ rect(HX+4,SY+20,HX+60,SY+30,E(R3)); text(HX+12,SY+23,"DISCOVERY!",E(WH)); }
 const char*st=dump>8?"BEAM DUMP":dump>5?"INJECTION":dump>0?"RAMP UP":"STABLE"; text(BX+3,SY+3,st,E(dump>8?R4:dump>0?Y4:G4)); { int v=(int)((dump>5?0:beam)*68+.5f)+(dump>5?4:0); if(dump<=0)v=68; char q[9]={(char)('0'+v/10),'.',(char)('0'+v%10),' ','T','E','V',0}; text(BX+3,SY+11,q,E(WH)); } for(int i=0;i<50;i++){ float u=dump>0?(i<50-(int)((9-dump)*5.5f)?1-i*.005f:dump>5?0:fmaxf(0,(i-22)/28.f)*beam):1-.38f*(i/50.f)-.02f*sinf(i*.9f); int y=SY+42-(int)(u*20); px(BX+3+i,y,E(G4)); px(BX+3+i,y+1,E(G2)); } hl(BX+3,BX+53,SY+44,E(S4)); }
static void draw(void){ mm=MM_CLIP;
 for(int i=0;i<3;i++){ float s=i==1?1.f:-1.f, z=wk[i].x; int x=PX(s*13.7f,z),lev=i==2?-1:0; float fy=-.87f+3.7f*lev; int y=PY(fy,z),h=(int)(FO*1.75f/z); if(x>VX0+4&&x<W-5){ int c=i==1?Y3:R3,hc=i==1?R3:Y4,st=wk[i].w>0?0:(int)(T*4+i)&1,f=wk[i].d*(s>0?-1:1),t=y-h; // helmet, face, vest, legs
   rect(x-2,y-9,x-1,y-st,N(B2)); rect(x+1,y-9,x+2,y-1+st,N(B1)); hl(x-3,x-1,y-st,N(K)); hl(x+1,x+3,y-1+st,N(K)); rect(x-3,t+9,x+3,y-10,N(c)); vl(x+3,t+9,y-10,N(c-1)); vl(x-4,t+10,y-12,N(c)); vl(x+4,t+10,y-12,N(c-1)); px(x-4,y-11,N(T3)); px(x+4,y-11,N(T3)); hl(x-3,x+3,t+14,N(hc)); vl(x-1,t+9,t+13,N(hc)); vl(x+1,t+9,t+13,N(hc));
   rect(x-2,t+4,x+2,t+7,N(T3)); hl(x-1,x+1,t+8,N(T2)); px(x+f,t+5,N(K)); hl(x-1,x+1,t,N(hc)); rect(x-2,t+1,x+2,t+2,N(hc)); hl(x-3+(f>0),x+3-(f<0),t+3,N(hc)); hl(x-3,x+3,PY(fy+1.02f,z*.96f),N(Y2)); } }
 if(beam>.3f)for(int k=0;k<3;k++){ float u=T*.55f+k/3.f; u-=floorf(u); float z=5+u*u*15; int y=PY(0,z); if(y<FLOOR&&z<ZF){ int w=(int)(FO*.1f/z); rect(CX-w,y-1,CX+w,y,E(B4)); px(CX,y,E(WH)); } }
 for(int i=0;i<22;i++)if((hash(i*7+(int)(T*5))&3)==0){ float a=i*2.4f,r=.25f+.8f*((i*37)%22)/22.f; px(PX(r*cosf(a),ZF),PY(r*sinf(a),ZF),GAS(beam>.3f?5:2)); }
 d_waves(); d_event(); mm=MM_OFF;
 for(int x=VX0+16;x<W;x+=80){ int o=amb>.4f; rect(x,0,x+56,2,N(S3)); hl(x+2,x+54,3,E(o?WH:R3)); hl(x+2,x+54,4,E(o?Y4:R1)); }
 d_screens(); int up=disc_>0; { static const u8 lc[]={S6,S7,WH}; person(246,344,Y3,lc,up||m0>1.9f,m0>0?1:0,1); }; person(294,346,B3,RD+1,up||m1>1.9f,m1>0?-1:0,0);
 static const char*const q[]={"SO MUCH DATA","NOBEL WHEN?","CHECK THE B-FIELD","NEED COFFEE","IT IS BEAUTIFUL","2 SIGMA AGAIN"}; if(up)say(262,245,(int)T&1?"5 SIGMA!!":"WE GOT IT!"); else if(m0>0)say(252,245,q[quip]); else if(m1>0)say(300,247,q[quip]); else if(ety==E_NEW&&et<2.6f)say(300,247,"WHAT WAS THAT?!");
 if(post>0){ int k=(int)((6-post)*3)%17; int x=92,a,b; if(k<16){ int i=k&3,j=k>>2; a=x+3+i*10+(i==3); b=51+j*13; for(int r=0;r<2;r++){ hl(a-r,a+8+r,b-r,E(Y4)); hl(a-r,a+8+r,b+11+r,E(Y4)); vl(a-r,b-r,b+11+r,E(Y4)); vl(a+8+r,b-r,b+11+r,E(Y4)); } } else { rect(x+45,64,x+52,88,E(Y4)); text(x+47,74,"H",E(K)); }
  static const char*const nm[17]={"UP","CHARM","TOP","GLUON","DOWN","STRANGE","BOTTOM","PHOTON","ELECTRON","MUON","TAU","Z BOSON","E NEUTRINO","MU NEUTRINO","TAU NEUTRINO","W BOSON","HIGGS!"}; say(152,60,nm[k]); } }
static const u8 app[4]={S3,S4,S5,S6}, file[4]={B1,B1,B2,B3};
const Scene s_lab={enter,paint,draw,act,step,hit,pal,hot,LEN(hot),app,file};
