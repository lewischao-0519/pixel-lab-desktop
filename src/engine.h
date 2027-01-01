// Shared by every room: the cabinets, the cat, particles, hover labels, drawing helpers.
#pragma once
#include "gfx.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
#define LEN(a) ((int)(sizeof(a)/sizeof*(a)))
typedef struct { float cw,ch,ox,oy; int rows, acol, fcol, frow, fcols; } Grid; // icon grid in canvas px
extern Grid grid;
enum { H_CAT=100, H_LAMP, H_BUTTON };
typedef struct { short x0,y0,x1,y1; u8 id; const char*tag; } Hot;
typedef struct { u32 gas[6], x[10]; float glow; u8 n; struct { u8 i; u32 c; } over[10]; } Pal; // x = 10 scene colours, over = base colours replaced
typedef struct { void (*enter)(void), (*paint)(void), (*draw)(void), (*act)(int id); int (*step)(float dt); int (*hit)(int x,int y); int (*pal)(Pal*p); // pal(0) returns a key, pal(p) fills p
 const Hot*hot; int nhot; const u8*app,*file; } Scene;
extern const Scene s_lab, s_tele, s_super, s_nuke;
extern float T, amb, flash, shake, busy, catm, btn; extern int lights, hov, hold, mx, my; extern u32 frame;
enum { P_FOG,P_BUB,P_HEART,P_SPARK,P_STEAM,P_CONF,P_STAR };
typedef struct { float x,y,vx,vy,t,life; u8 k,c; } Part; extern Part pt[160]; extern int np;
void emit(int k,float x,float y,float vx,float vy,float life,int c);
void confetti(float x,float y);
extern const u8 ST[6],RD[4],CU[4],YL[4],GN[4],BL[4],DK[4],NV[4],PU[4],liq[5][3];
int rp(const u8*r,int n,float v); float prof(float f);
void vcyl(int x0,int y0,int x1,int y1,const u8*r,int n);
void hcyl(int x0,int y0,int x1,int y1,const u8*r,int n);
void trap(int y0,int y1,int a0,int a1,int b0,int b1,const u8*r,int n);
void cable(int x0,int y0,int x1,int y1,int sag,int c,int hi);
void hazard(int x0,int y0,int x1,int y1);
void shadow(int cx,int cy,int rx,int ry);
void bolt(float x0,float y0,float x1,float y1,float j,int core,int glow);
void bracket(int a,int b,int c,int d);
void pedestal(int x);                 // the big red button: static part
void d_button(int x);                 // moving part
void clock_str(char*s,int utc);       // "HH:MM" with a blinking colon
void relight(int (*f)(int x,int y,float b)); // f returns a light level 0..4, or -1 to leave the pixel alone
int  dith(int x,int y,float v);       // floor(v) with ordered dithering
int  shelf(int row);
#define NSCENE 4
extern int cur;
void scene_enter(int n);
int  scene_step(float dt,int x,int y,int on,int down,int click);
void scene_draw(void);
int  scene_palette(u32*out);
void scene_do(int id);
#define LV(l,c) ((l)*40+(c))
void seated(int x,const u8*hair,const u8*shirt,int typing,int look,int style); // someone at a desk, seen from behind
void limb(int x0,int y0,int x1,int y1,int w0,int w1,const u8*c,int in); // tapered sleeve or leg, c = shade, base, light
void say(int x,int y,const char*s);   // speech bubble
void window_frame(int x0,int y0,int x1,int y1,int nm,const int*mull);
void monitor(int x,int y,int w,int h,int foot);
u32 lerpc(u32 a,u32 b,float t);
