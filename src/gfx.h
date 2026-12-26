// 8-bit indexed pixel canvas. index = light_level*40 + colour, so relighting is a palette change.
#pragma once
typedef unsigned char u8; typedef unsigned int u32;
#define W 640
#define H 400
#define NC 40
enum { K, S1,S2,S3,S4,S5,S6,S7, W1,W2,W3,W4, R1,R2,R3,R4, Y1,Y2,Y3,Y4, G1,G2,G3,G4,
       B1,B2,B3,B4, P1,P2,P3,P4, C1,C2,C3, T1,T2,T3, WH, PK };
#define DD(c) (c)          // deep shade
#define D(c)  (40+(c))     // shade
#define N(c)  (80+(c))     // normal room light
#define E(c)  (200+(c))    // emissive: ignores the room lights
#define GAS(i) (240+(i))   // six glow colours, set per scene
#define X(i)   (246+(i))   // ten more scene colours, ignore the room lights
enum { MM_OFF, MM_MARK, MM_CLIP, MM_RESET };      // foreground mask: record it, or draw behind it
extern u8 *cv, bg[W*H], *fr; extern const u32 base[NC]; extern int mm;
extern const u8 bayer4[4][4];
void px(int x,int y,int c);
int  gp(int x,int y);
void hl(int x0,int x1,int y,int c);
void vl(int x,int y0,int y1,int c);
void rect(int x0,int y0,int x1,int y1,int c);     // inclusive
void box(int x0,int y0,int x1,int y1,int fill,int edge);
void line(int x0,int y0,int x1,int y1,int c);
void disc(int cx,int cy,float r,int c);
void ell(int cx,int cy,float rx,float ry,int c);
void circ(int cx,int cy,float r,int c);
int  text(int x,int y,const char*s,int c);        // 3x5 font
void big(int x,int y,const char*s,int c,int off); // 6x11 seven-seg
void spr(int x,int y,const char*const*rows,int n,int flip);
float rnd(void); u32 hash(u32 v);
void palette(u32*out,const u32*b,float amb,const u32*gas,const u32*x,float glow,float flash);
