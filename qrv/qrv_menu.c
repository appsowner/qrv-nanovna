/* QRV NanoVNA — menú principal a pantalla completa (estilo A, tarjetas). GPL v3 · QRV.cl · CA3GWO */
#include "qrv_gfx.h"
#include "qrv_icons.h"
#include "qrv_menu.h"

#define C_BG     QG_RGB(242,242,247)
#define C_CARD   QG_RGB(255,255,255)
#define C_TXT    QG_RGB( 28, 28, 30)
#define C_SUB    QG_RGB(142,142,147)
#define C_RED    QG_RGB(215, 25, 32)
#define C_RED2   QG_RGB(255,205,205)
#define C_GREEN  QG_RGB( 52,199, 89)
#define C_SEL    QG_RGB(  0,122,255)

typedef struct { const char *name; const uint8_t *icon; qcolor_t color; } tile_t;
static const tile_t tiles[6] = {
  {"Calibrar",   qrv_ic_cal,  QG_RGB(  0,122,255)},
  {"Pantalla",   qrv_ic_disp, QG_RGB( 52,199, 89)},
  {"Marcador",   qrv_ic_mark, QG_RGB(255,149,  0)},
  {"Frecuencia", qrv_ic_freq, QG_RGB( 88, 86,214)},
  {"Memorias",   qrv_ic_mem,  QG_RGB( 48,176,199)},
  {"Ajustes",    qrv_ic_cfg,  QG_RGB(142,142,147)},
};
#define TW 96
#define TH 64
#define TX(i) (8 + ((i) % 3) * (TW + 8))
#define TY(i) (100 + ((i) / 3) * (TH + 8))

static void draw_header(void) {
  qg_fill(0, 0, QG_W, 30, C_BG);
  qg_text(12, 6, "QRV", 2, C_RED, C_BG);
  qg_text(54, 12, "Menu", 1, C_TXT, C_BG);
  int cal = qg_cal_ok();
  qg_text(196, 12, cal ? "CAL OK" : "SIN CAL", 1, cal ? C_GREEN : C_RED, C_BG);
  int mv = qg_vbat_mv();
  if (mv > 0) {
    int p = (mv - 3200) * 100 / (4100 - 3200); if (p < 0) p = 0; if (p > 100) p = 100;
    qg_fill(256, 10, 26, 12, C_SUB); qg_fill(257, 11, 24, 10, C_BG); qg_fill(282, 13, 2, 6, C_SUB);
    qg_fill(258, 12, (22 * p) / 100, 8, p < 20 ? C_RED : C_GREEN);
    char b[5]; int n = 0; if (p >= 100) b[n++] = '1'; if (p >= 10) b[n++] = '0' + (p / 10) % 10; b[n++] = '0' + p % 10; b[n++] = '%'; b[n] = 0;
    qg_small(288, 13, b, C_SUB, C_BG);
  }
}

static void draw_check(int sel) {
  qg_rrect(8, 32, 304, 60, 14, C_RED, C_BG);
  if (sel) { qg_rrect(8, 32, 304, 4, 2, C_SEL, C_RED); }
  qg_bitmap(22, 48, QRV_ICON_S, QRV_ICON_S, qrv_ic_check, QG_RGB(255,255,255), C_RED);
  qg_text(50, 42, "QRV CHECK", 2, QG_RGB(255,255,255), C_RED);
  qg_small(50, 68, "Ajustar antena - semaforo ROE", C_RED2, C_RED);
  qg_text(290, 52, ">", 1, QG_RGB(255,255,255), C_RED);
}

static void draw_tile(int i, int sel) {
  const tile_t *t = &tiles[i];
  int x = TX(i), y = TY(i);
  if (sel) qg_rrect(x - 2, y - 2, TW + 4, TH + 4, 14, C_SEL, C_BG);
  else     qg_rrect(x - 2, y - 2, TW + 4, TH + 4, 14, C_BG, C_BG);
  qg_rrect(x, y, TW, TH, 12, C_CARD, C_BG);
  qg_rrect(x + 8, y + 8, 26, 26, 7, t->color, C_CARD);
  qg_bitmap(x + 14, y + 14, QRV_ICON_S, QRV_ICON_S, t->icon, QG_RGB(255,255,255), t->color);
  qg_text(x + 8, y + 44, t->name, 1, C_TXT, C_CARD);
}

void qrv_menu_draw(int sel) {
  qg_fill(0, 0, QG_W, QG_H, C_BG);
  draw_header();
  draw_check(sel == 0);
  for (int i = 0; i < 6; i++) draw_tile(i, sel == i + 1);
}

static int hit(int x, int y) {
  if (y >= 32 && y < 92) return 0;
  for (int i = 0; i < 6; i++)
    if (x >= TX(i) && x < TX(i) + TW && y >= TY(i) && y < TY(i) + TH) return i + 1;
  return -1;
}

static void placeholder(const char *title) {
  qg_fill(0, 0, QG_W, QG_H, C_BG);
  draw_header();
  qg_rrect(8, 40, 304, 150, 14, C_CARD, C_BG);
  qg_text(24, 60, title, 2, C_RED, C_CARD);
  qg_text(24, 100, "Proximamente en v0.2", 1, C_TXT, C_CARD);
  qg_small(24, 160, "Toca o presiona para volver", C_SUB, C_CARD);
}

#ifndef QRV_SIM
// Devuelve la opción elegida: 0 = QRV CHECK, 1..6 = tarjetas (por ahora vuelven al VNA)
int qrv_menu_run(void) {
  int sel = 0, x, y;
  qrv_menu_draw(sel);
  while (1) {
    int ev = qg_input(&x, &y);
    int pick = -1;
    if (ev == 1) pick = hit(x, y);
    else if (ev == 2) pick = sel;
    else if (ev == 3 || ev == 4) {
      int old = sel; sel = (sel + (ev == 4 ? 1 : 6)) % 7;
      if (old == 0) draw_check(0); else draw_tile(old - 1, 0);
      if (sel == 0) draw_check(1); else draw_tile(sel - 1, 1);
    }
    if (pick == 0) {
      placeholder("QRV CHECK");
      while (qg_input(&x, &y) == 0) ;
      qrv_menu_draw(sel);
    } else if (pick > 0) {
      return pick;
    }
  }
}
#endif
