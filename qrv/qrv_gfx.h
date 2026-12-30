#pragma once
// Capa gráfica mínima QRV: misma API en el equipo (qrv_gfx_dev.c) y en el simulador (sim/qrv_sim.c)
#include <stdint.h>
#ifdef QRV_SIM
typedef uint16_t qcolor_t;
#define QG_RGB(r,g,b) ((qcolor_t)((((r)&0xF8)<<8)|(((g)&0xFC)<<3)|((b)>>3)))
#else
#include "nanovna.h"
typedef pixel_t qcolor_t;
#define QG_RGB(r,g,b) RGB565(r,g,b)
#endif
#define QG_W 320
#define QG_H 240
void qg_fill(int x, int y, int w, int h, qcolor_t c);
void qg_bitmap(int x, int y, int w, int h, const uint8_t *bits, qcolor_t fg, qcolor_t bg);
int  qg_text(int x, int y, const char *s, int size, qcolor_t fg, qcolor_t bg);   // fuente 6x10 del firmware
int  qg_small(int x, int y, const char *s, qcolor_t fg, qcolor_t bg);            // fuente 5x7
int  qg_text_w(const char *s, int size);
void qg_rrect(int x, int y, int w, int h, int r, qcolor_t c, qcolor_t bg);       // rectángulo redondeado
// Entrada: 0 nada, 1 toque (x,y), 2 click ruedita, 3 arriba, 4 abajo
int  qg_input(int *x, int *y);
int  qg_vbat_mv(void);
int  qg_cal_ok(void);
