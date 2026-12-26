// offline preview: shot out.bmp scene [frames] [action] [dark] [mx my]
#include "../src/engine.h"
#include <stdio.h>
static u8 f_[W*H];
int main(int c,char**v){ int aft=getenv("AFT")?atoi(getenv("AFT")):14; fr=f_; int n=c>3?atoi(v[3]):60, act=c>4?atoi(v[4]):0; if(c>5&&atoi(v[5]))lights=0; int x=c>6?atoi(v[6]):-1,y=c>7?atoi(v[7]):-1; scene_enter(atoi(v[2])); if(getenv("TY"))for(int k=atoi(getenv("TY"));k>0;k--){ scene_do(act); scene_step(.033f,-1,-1,0,0,0); } for(int i=0;i<n;i++){ if(act&&i==n-aft)scene_do(act); scene_step(.033f,x,y,x>=0,0,0); } scene_draw(); u32 p[256]; scene_palette(p);
 int w=W*2,h=H*2; unsigned char hd[54]={'B','M'}; *(int*)(hd+2)=54+w*h*4;*(int*)(hd+10)=54;*(int*)(hd+14)=40;*(int*)(hd+18)=w;*(int*)(hd+22)=-h;*(short*)(hd+26)=1;*(short*)(hd+28)=32; FILE*o=fopen(v[1],"wb"); fwrite(hd,1,54,o); static u32 r[W*2]; for(int j=0;j<h;j++){ for(int i=0;i<w;i++)r[i]=p[fr[(j/2)*W+i/2]]; fwrite(r,4,w,o);} fclose(o); }
