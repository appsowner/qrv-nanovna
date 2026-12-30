# Espacio en flash (NanoVNA-H, STM32F072)
Flash de programa: 96 KB (0x08000000, 96k) · resto 32 KB = calibraciones/config.
Base NanoVNA-D sin cambios: 94.312 B texto + 436 B datos ≈ 94,7 KB → ~1,3 KB libres.

Candidatos a desactivar en `nanovna.h` (medir ahorro uno por uno):
- __USE_LC_MATCHING__ (adaptador LC)
- __S21_MEASURE__ (mediciones S21)
- __S11_CABLE_MEASURE__ (cable)
- __REMOTE_DESKTOP__ / __CAPTURE_RLE8__
- __USE_GRID_VALUES__
Mantener: __S11_RESONANCE_MEASURE__ (útil para "Buscar resonancia"), consola USB (perfiles).
