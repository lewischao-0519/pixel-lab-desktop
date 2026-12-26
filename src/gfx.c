#include "gfx.h"
#include <math.h>
#include <string.h>
u8 bg[W*H], *fr; u8 *cv=bg; int mm; static u8 mask[W*H/8];
const u8 bayer4[4][4]={{0,8,2,10},{12,4,14,6},{3,11,1,9},{15,7,13,5}};
const u32 base[NC]={0x0b0d17,
 0x151a2b,0x242c42,0x38445d,0x55657f,0x7d8fa6,0xadbcca,0xe3ecee,
 0x0f1626,0x162136,0x1f2f48,0x2d4560,
 0x3b1426,0x6c1f30,0xa6343b,0xdb634c,
 0x74381f,0xb8662a,0xe9a53e,0xfcdb78,
 0x14363a,0x1f6451,0x3ca56b,0xa0e482,
 0x1c2e68,0x2b56a4,0x4093d6,0x8fd8ef,
 0x381c59,0x6b349d,0xb35bd6,0xf1abf5,
 0x47282a,0x824730,0xc88552,
 0xf5e5c4,0xc6aa8a,0x85705f,0xffffff,0xff7ba3};
void px(int x,int y,int c){ if(mm==MM_RESET){ memset(mask,0,sizeof mask); return; } if((unsigned)x>=W||(unsigned)y>=H)return; int i=y*W+x;
 if(mm==MM_MARK)mask[i>>3]|=1<<(i&7); else if(mm==MM_CLIP&&(mask[i>>3]>>(i&7)&1))return; cv[i]=(u8)c; }
int gp(int x,int y){ return (unsigned)x>=W||(unsigned)y>=H?0:cv[y*W+x]; }
void hl(int a,int b,int y,int c){ for(;a<=b;a++)px(a,y,c); }
void vl(int x,int a,int b,int c){ for(;a<=b;a++)px(x,a,c); }
void rect(int a,int b,int x,int y,int c){ for(;b<=y;b++)hl(a,x,b,c); }
void box(int a,int b,int x,int y,int f,int e){ rect(a,b,x,y,f); hl(a,x,b,e);hl(a,x,y,e);vl(a,b,y,e);vl(x,b,y,e); }
void line(int x0,int y0,int x1,int y1,int c){ int dx=x1>x0?x1-x0:x0-x1,dy=y1>y0?y0-y1:y1-y0,sx=x0<x1?1:-1,sy=y0<y1?1:-1,e=dx+dy;
 for(;;){ px(x0,y0,c); if(x0==x1&&y0==y1)break; int f=2*e; if(f>=dy){e+=dy;x0+=sx;} if(f<=dx){e+=dx;y0+=sy;} } }
void ell(int cx,int cy,float rx,float ry,int c){ for(int y=-(int)ry;y<=(int)ry;y++){ float k=1-y*y/((ry+.3f)*(ry+.3f)); if(k<0)continue; int w=(int)(rx*sqrtf(k)+.5f); hl(cx-w,cx+w,cy+y,c);} }
void disc(int cx,int cy,float r,int c){ int R=(int)r+1; for(int y=-R;y<=R;y++)for(int x=-R;x<=R;x++)if(x*x+y*y<=r*r+r*.5f)px(cx+x,cy+y,c); }
void circ(int cx,int cy,float r,int c){ int x=(int)r,y=0,e=1-x; while(x>=y){ px(cx+x,cy+y,c);px(cx-x,cy+y,c);px(cx+x,cy-y,c);px(cx-x,cy-y,c);px(cx+y,cy+x,c);px(cx-y,cy+x,c);px(cx+y,cy-x,c);px(cx-y,cy-x,c); y++; if(e<0)e+=2*y+1; else{x--;e+=2*(y-x)+1;} } }
// 3x5 glyphs, 15 bits, top row first
static const unsigned short fD[10]={075557,026227,071747,071717,055711,074717,074757,071122,075757,075717};
static const unsigned short fA[26]={025755,065656,034443,065556,074647,074644,034553,055755,072227,011152,055655,044447,057755,057775,025552,065644,025563,065655,034216,072222,055557,055552,055775,055255,055222,071247};
int text(int x,int y,const char*s,int c){ for(;*s;s++){ unsigned g=0; int w=4;
  if(*s>='0'&&*s<='9')g=fD[*s-'0']; else if(*s>='A'&&*s<='Z')g=fA[*s-'A'];
  else if(*s=='.'){if((unsigned)c<256)px(x,y+4,c);w=2;} else if(*s==':'){px(x,y+1,c);px(x,y+3,c);w=2;} else if(*s=='-')g=000700; else if(*s=='/')g=011244; else if(*s=='!')g=022202; else if(*s=='+')g=002720; else if(*s=='?')g=061202; else if(*s=='>')g=042124; else w=3;
  for(int i=0;i<15;i++)if(g>>(14-i)&1)px(x+i%3,y+i/3,c); x+=w; } return x; }
void big(int x,int y,const char*s,int c,int off){ static const u8 seg[10]={0x77,0x24,0x5d,0x6d,0x2e,0x6b,0x7b,0x25,0x7f,0x6f};
 for(;*s;s++){ if(*s==':'){ rect(x+1,y+3,x+2,y+4,c); rect(x+1,y+8,x+2,y+9,c); x+=5; continue; } if(*s==' '){ rect(x+1,y+3,x+2,y+4,off); rect(x+1,y+8,x+2,y+9,off); x+=5; continue; }
  int g=seg[*s-'0'];
  #define Q(b) (g>>b&1?c:off)
  hl(x+2,x+5,y,Q(0));hl(x+2,x+5,y+1,Q(0)); vl(x,y+1,y+5,Q(1));vl(x+1,y+2,y+5,Q(1)); vl(x+7,y+1,y+5,Q(2));vl(x+6,y+2,y+5,Q(2));
  hl(x+2,x+5,y+6,Q(3)); vl(x,y+7,y+11,Q(4));vl(x+1,y+7,y+10,Q(4)); vl(x+7,y+7,y+11,Q(5));vl(x+6,y+7,y+10,Q(5)); hl(x+2,x+5,y+11,Q(6));hl(x+2,x+5,y+12,Q(6)); x+=10; } }
void spr(int x,int y,const char*const*r,int n,int flip){ static const char key[]="okabdwpgyrsetvcn"; static const u8 col[]={K,K,Y2,Y3,Y1,T1,PK,S4,Y4,R3,S6,B3,T2,S2,C1,W4};
 for(int j=0;j<n;j++){ int w=(int)strlen(r[j]); for(int i=0;i<w;i++){ const char*p=strchr(key,r[j][i]); if(p&&r[j][i]!='.')px(x+(flip?w-1-i:i),y+j,N(col[p-key])); } } }
static u32 rs=2463534242u; float rnd(void){ rs^=rs<<13; rs^=rs>>17; rs^=rs<<5; return (rs>>8)/16777216.f; }
u32 hash(u32 v){ v^=v>>16; v*=0x7feb352du; v^=v>>15; v*=0x846ca68bu; v^=v>>16; return v; }
static u32 mix(u32 c,float r,float g,float b,u32 add,float k){ float R=(c>>16)*r+(add>>16)*k,G=(c>>8&255)*g+(add>>8&255)*k,B=(c&255)*b+(add&255)*k;
 return (u32)(R>255?255:R)<<16|(u32)(G>255?255:G)<<8|(u32)(B>255?255:B); }
void palette(u32*o,const u32*b0,float a,const u32*gas,const u32*xc,float glow,float fl){ static const float lv[5]={.44f,.70f,1.f,.80f,.98f}, gk[5]={.0f,.0f,.0f,.14f,.27f};
 float ar=.20f+.80f*a, ag=.24f+.76f*a, ab=.36f+.64f*a;
 for(int l=0;l<5;l++)for(int i=0;i<NC;i++){ float v=lv[l], cool=l<2?1.10f:1.f; u32 add=gas[3]; float k=gk[l]*glow*(1.25f-.35f*a)*(.35f+.65f*((b0[i]>>8&255)/255.f+.25f));
   u32 c=mix(b0[i],v*ar*(l<2?.94f:1),v*ag,v*ab*cool,add,k); o[l*NC+i]=fl>0?mix(c,1,1,1,0x9fb4ff,fl*(.25f+.5f*(b0[i]>>8&255)/255.f)):c; }
 for(int i=0;i<NC;i++)o[200+i]=b0[i];
 for(int i=0;i<6;i++)o[240+i]=gas[i];
 for(int i=246;i<256;i++)o[i]=xc[i-246]; }
