/*
 * QRV NanoVNA — capa QRV sobre NanoVNA-D (DiSlord). GPL v3.
 * QRV.cl · desarrollado por CA3GWO
 */
#include "ch.h"
#include "hal.h"
#include "nanovna.h"
#include "qrv.h"
#include "qrv_logo.h"

#define QRV_WHITE  RGB565(255,255,255)
#define QRV_BLACK  RGB565( 20, 20, 20)
#define QRV_RED    RGB565(215, 25, 32)
#define QRV_GREY   RGB565(110,110,110)

// Dibuja 1 o 2 máscaras de 1 bit (negro y rojo) sobre fondo blanco, por franjas que caben en spi_buffer.
// red puede ser NULL; si no, se dibuja en (rx,ry) relativo, tamaño rw x rh.
static void qrv_blit(int x, int y, int w, int h, const uint8_t *blk,
                     const uint8_t *red, int rx, int ry, int rw, int rh) {
  int wb = (w + 7) / 8, rwb = (rw + 7) / 8;
  int rows = SPI_BUFFER_SIZE / w;
  for (int y0 = 0; y0 < h; y0 += rows) {
    int n = (h - y0 < rows) ? h - y0 : rows;
    pixel_t *p = spi_buffer;
    for (int r = y0; r < y0 + n; r++) {
      for (int c = 0; c < w; c++) {
        pixel_t col = QRV_WHITE;
        if (blk[r * wb + (c >> 3)] & (0x80 >> (c & 7))) col = QRV_BLACK;
        if (red) {
          int rr = r - ry, rc = c - rx;
          if (rr >= 0 && rr < rh && rc >= 0 && rc < rw &&
              (red[rr * rwb + (rc >> 3)] & (0x80 >> (rc & 7)))) col = QRV_RED;
        }
        *p++ = col;
      }
    }
    lcd_bulk(x, y + y0, w, n);
  }
}

void qrv_splash(void) {
  background_color = QRV_WHITE;
  lcd_fill(0, 0, LCD_WIDTH, LCD_HEIGHT);
  // Ícono QRV (negro + rayo rojo)
  qrv_blit(14, 52, QRV_ICON_W, QRV_ICON_H, qrv_icon_blk,
           qrv_icon_red, QRV_RAYO_X, QRV_RAYO_Y, QRV_RAYO_W, QRV_RAYO_H);
  // "QRV.cl®" (QRV negro, .cl rojo)
  qrv_blit(140, 72, QRV_TXT_W, QRV_TXT_H, qrv_txt_blk,
           qrv_txt_red, 0, 0, QRV_TXT_W, QRV_TXT_H);
  // Textos con la fuente del firmware
  background_color = QRV_WHITE;
  foreground_color = QRV_BLACK;
  lcd_drawstring_size("READY ON AIR", 142, 116, 1);
  foreground_color = QRV_RED;
  background_color = QRV_RED;
  lcd_fill(142, 134, 150, 2);
  background_color = QRV_WHITE;
  foreground_color = QRV_GREY;
  lcd_drawstring(142, 142, "Firmware " QRV_VERSION_STR);
  lcd_drawstring(14, 222, "Base NanoVNA-D - DiSlord - GPL v3");
  foreground_color = QRV_RED;
  lcd_drawstring(250, 222, "cargando...");
  chThdSleepMilliseconds(QRV_SPLASH_MS);
}
