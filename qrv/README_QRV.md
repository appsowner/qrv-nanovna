# QRV NanoVNA — firmware para NanoVNA-H (2,8")

Derivado de [NanoVNA-D](https://github.com/DiSlord/NanoVNA-D) de DiSlord (base: edy555). Licencia GPL v3.
Mantenido por QRV.cl · CA3GWO.

## Objetivo
Modo simple **QRV CHECK** para ajustar antenas: semáforo de ROE, consejo (cm / vueltas),
Smith fácil y perfiles cargables por USB/web, manteniendo el VNA completo de DiSlord.

## Estructura
- `qrv/` — todo el código QRV (menú, perfiles, semáforo, Smith fácil).
- Resto — código original NanoVNA-D (se actualiza desde `upstream`).

## Compilar (Mac)
```
brew install --cask gcc-arm-embedded
brew install dfu-util make
git clone --recursive https://github.com/appsowner/qrv-nanovna && cd qrv-nanovna
make            # NanoVNA-H (F072) -> build/H.bin
```

## Flashear (modo DFU: apagar, mantener selector, encender)
```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:upload respaldo_$(date +%F).bin   # RESPALDO
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D build/H.bin
```

## Estado
- Base NanoVNA-D compila: text 94.312 B de 96 KB de flash de programa (≈1,3 KB libres).
  La capa QRV requiere desactivar módulos poco usados (ver `qrv/ESPACIO.md`).

## Probar sin grabar (simulador)
```
make -C qrv/sim && ./qrv/sim/qrv_sim 0 menu.ppm   # 0..6 = opción seleccionada
```
Genera la pantalla tal como se dibuja en el equipo (mismas fuentes y colores).

## Grabar (método que funciona)
Android + Chrome + OTG → https://devanlai.github.io/webdfu/dfu-util/
Internal Flash (alt=0) · DfuSe Start Address 0x08000000 · Transfer 2048 · elegir .bin → Download.
El error "GETSTATUS failed" al final es normal.
