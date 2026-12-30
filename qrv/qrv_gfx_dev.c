#include "ch.h"
#include "hal.h"
#include "qrv_gfx.h"
#include "hardware.h"
int lcd_draw_smallchar(uint8_t ch, int x, int y);
void qg_fill(int x, int y, int w, int h, qcolor_t c) { if (w <= 0 || h <= 0) return; background_color = c; lcd_fill(x, y, w, h); }
void qg_bitmap(int x, int y, int w, int h, const uint8_t *b, qcolor_t fg, qcolor_t bg) { foreground_color = fg; background_color = bg; lcd_blitBitmap(x, y, w, h, b); }
int  qg_text(int x, int y, const char *s, int size, qcolor_t fg, qcolor_t bg) { foreground_color = fg; background_color = bg; return lcd_drawstring_size(s, x, y, size); }
int  qg_small(int x, int y, const char *s, qcolor_t fg, qcolor_t bg) {
  foreground_color = fg; background_color = bg;
  while (*s) x += lcd_draw_smallchar(*s++, x, y);
  return x;
}
int  qg_vbat_mv(void) { return adc_vbat_read(); }
int  qg_cal_ok(void) { return (cal_status & CALSTAT_APPLY) != 0; }
