# Consola de desarrollo de PSP

En Ubuntu con PSPSDK y el core PSP compilado, ejecutar desde platforms/psp

    make -j4 LIVE=1 CupheadLive.prx

Copiar CupheadLive.prx junto a EBOOT.PBP en ms0:/PSP/GAME/CupheadRustGU/.
El juego normal no inicia el monitor. Las dos versiones comparten recursos,
configuración y guardados. Usar la misma revisión de los recursos.

Instalar PSPLink USB v3.2.1 como aplicación aparte desde
https://github.com/pspdev/psplinkusb/releases/tag/v3.2.1
En Windows seguir https://pspdev.github.io/psplink/windows.html para
PSP Type B (054C:01C9). Mantener la captura USB desactivada.
Extraer pspsh-windows.zip en la ruta del monitor, bajo pspsh-windows/.
El ejecutable debe quedar en pspsh-windows/psplinkusb-windows/usbhostfs_pc.exe.

    python -u tools/psp_live.py D:/CupheadProyecto/ConsolaPSP

Abrir PSPLink en la PSP con el cable conectado y sin activar almacenamiento.
El monitor arranca usbhostfs_pc en localhost (base 17300), cambia al directorio
del juego y solicita una sola carga del PRX. Usar solo con la consola propia.
Para otra sesión salir del juego, cerrar el monitor con Ctrl+C y volver a abrir ambos.
Los registros locales .log y .csv se crean en registros/ del monitor.

Cada ventana dura al menos medio segundo. El nivel indica la escena al cierre
(999 fuera de partida). Pico incluye las pausas de carga. Log, GE e IO son
promedios en ms por cuadro de lógica, espera de sincronización gráfica y E/S.
GE no mide la ocupación total de GPU. Los tiempos crudos del CSV son sumas
en microsegundos salvo max_us. RAM libre es memoria del sistema en KiB.
PSPLink y la salida USB consumen recursos. No comparar sin tenerlo en cuenta.
Los mensajes se guardan al recibirlos, un apagado puede perder la última ventana.
