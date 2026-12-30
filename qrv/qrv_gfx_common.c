#include "qrv_gfx.h"
// Rectángulo redondeado por líneas horizontales (sin flotantes)
void qg_rrect(int x, int y, int w, int h, int r, qcolor_t c, qcolor_t bg) {
  (void)bg;
  if (r * 2 > h) r = h / 2;
  if (r * 2 > w) r = w / 2;
  for (int i = 0; i < r; i++) {
    int dy = r - i;                       // distancia al centro del arco
    int dx = 0; while ((dx + 1) * (dx + 1) + dy * dy <= r * r) dx++;
    int inset = r - dx;
    qg_fill(x + inset, y + i, w - 2 * inset, 1, c);
    qg_fill(x + inset, y + h - 1 - i, w - 2 * inset, 1, c);
  }
  qg_fill(x, y + r, w, h - 2 * r, c);
}
