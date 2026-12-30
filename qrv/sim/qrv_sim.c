// Simulador de escritorio de la capa QRV: dibuja en memoria y guarda PPM. Compilar: make -C qrv/sim
#include <stdio.h>
#include <string.h>
#include "../qrv_gfx.h"
#include "../qrv_menu.h"
#define FONT_START_CHAR 0x16
#define CW_01 7
#define CW_02 6
#define CW_03 5
#define CW_04 4
#define CW_05 3
#define CW_06 2
#define CW_07 1
#define CW_08 0
#include "x6x10_bits.inc"
#include "x5x7_bits.inc"
static qcolor_t fb[QG_H][QG_W];
static void px(int x,int y,qcolor_t c){ if(x>=0&&y>=0&&x<QG_W&&y<QG_H) fb[y][x]=c; }
void qg_fill(int x,int y,int w,int h,qcolor_t c){ for(int j=0;j<h;j++)for(int i=0;i<w;i++)px(x+i,y+j,c); }
void qg_bitmap(int x,int y,int w,int h,const uint8_t*b,qcolor_t fg,qcolor_t bg){
  int wb=(w+7)/8; for(int j=0;j<h;j++)for(int i=0;i<w;i++) px(x+i,y+j,(b[j*wb+i/8]&(0x80>>(i&7)))?fg:bg); }
static int ch_w(const uint8_t*f,int hgt,char c){ return 8-(f[(c-FONT_START_CHAR)*hgt]&7); }
static int draw(const uint8_t*f,int hgt,int x,int y,const char*s,int size,qcolor_t fg,qcolor_t bg){
  for(;*s;s++){ const uint8_t*d=&f[(*s-FONT_START_CHAR)*hgt]; int w=ch_w(f,hgt,*s);
    for(int r=0;r<hgt;r++){ uint8_t bits=d[r]; for(int c=0;c<w;c++,bits<<=1) for(int a=0;a<size;a++)for(int b=0;b<size;b++) px(x+c*size+b,y+r*size+a,(bits&0x80)?fg:bg);} x+=w*size; }
  return x; }
int qg_text(int x,int y,const char*s,int size,qcolor_t fg,qcolor_t bg){ return draw(x6x10_bits,10,x,y,s,size,fg,bg); }
int qg_small(int x,int y,const char*s,qcolor_t fg,qcolor_t bg){ return draw(x5x7_bits,7,x,y,s,1,fg,bg); }
int qg_input(int*x,int*y){(void)x;(void)y;return 0;}
int qg_vbat_mv(void){return 3950;}
int qg_cal_ok(void){return 1;}
static void save(const char*fn){ FILE*f=fopen(fn,"wb"); fprintf(f,"P6 %d %d 255\n",QG_W,QG_H);
  for(int y=0;y<QG_H;y++)for(int x=0;x<QG_W;x++){ qcolor_t c=fb[y][x]; unsigned char p[3]={(c>>8)&0xF8,(c>>3)&0xFC,(c<<3)&0xF8}; fwrite(p,1,3,f);} fclose(f); }
int main(int argc,char**argv){ int sel=argc>1?argv[1][0]-'0':0; qrv_menu_draw(sel); save(argc>2?argv[2]:"menu.ppm"); return 0; }
