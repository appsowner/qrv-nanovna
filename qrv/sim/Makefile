# Simulador QRV (Mac/Linux): make -C qrv/sim && ./qrv/sim/qrv_sim 0 menu.ppm
qrv_sim: qrv_sim.c ../qrv_menu.c ../qrv_gfx_common.c
	cc -DQRV_SIM -O2 -o $@ qrv_sim.c ../qrv_menu.c ../qrv_gfx_common.c
