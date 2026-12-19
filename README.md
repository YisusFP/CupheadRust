# CupheadRust · PC y PSP

[Estudio de rendimiento en PSP-1000](PSP_RENDIMIENTO.md) · [Mediciones en CSV](PSP_MEDICIONES.csv)

Trabaja desde esta carpeta. Las dos plataformas compilan el mismo crate y usan las mismas declaraciones FFI. La carpeta superior solo contiene registros de la migración e instrucciones.

| Ruta | Responsabilidad |
|---|---|
| core/ | Simulación Rust, pruebas y trazas locales. La simulación avanza a 60 Hz. |
| shared/ | Cabeceras, FFI, atlas, dibujo, escenas y menús reutilizados. Algunos contratos aún exponen tipos SDL. |
| platforms/pc/ | Entrada, ventana SDL2, renderizador, audio y coordinación de escenas de Windows. |
| platforms/psp/ | GU, entrada, audio, adaptación de escenas y puentes de ABI de PSP. |
| assets/ | Fuente común de recursos locales. No redistribuir con el repositorio. |
| tools/ | Conversión de recursos, Golden Master y verificadores. |
| installer/ | Instalador de Windows para PSP. Requiere recursos preparados. |
| builds/ | Ejecutables y recursos generados. PC enlaza assets mediante una unión de directorio. PSP genera una carpeta independiente. |

## Compilar en Windows

Ejecuta los comandos desde esta carpeta. Usa Rust estable y Visual Studio 2022 Build Tools para PC. PSP requiere Rust nightly con rust-src, PSPSDK en WSL Ubuntu-24.04, Python con Pillow y NumPy y FFmpeg.

- `build.bat test` ejecuta las pruebas Rust y el informe Golden Master.
- `build.bat pc` compila Windows. Abre `jugar_pc.bat` para jugar.
- `build.bat psp` genera builds/psp/EBOOT.PBP y builds/psp/assets.
- `build.bat all` compila PC y PSP en orden.
- `python tools/verify_psp.py` verifica el paquete frente al manifiesto R14.
- `build.bat installer` empaqueta el instalador para el EBOOT de la revisión configurada.

Para una plataforma nueva crea su adaptador en platforms y añade el destino a build.bat. Comparte la lógica desde core y reutiliza los módulos compatibles de shared. El Makefile de PSP prepara algunas escenas en .isle para sustituir llamadas SDL. Edita los originales de shared y el adaptador stage_isle.py. Los archivos de .isle se regeneran.

El repositorio no distribuye assets, third_party, cachés ni trazas. Las herramientas históricas de extracción todavía usan recursos de Unity externos. El instalador no convierte una instalación limpia de Steam.
