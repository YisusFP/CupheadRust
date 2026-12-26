# CupheadRust · PC y PSP

[Estado del proyecto](PROJECT_STATE.md) · [Estudio de rendimiento en PSP-1000](PSP_RENDIMIENTO.md) · [Mediciones en CSV](PSP_MEDICIONES.csv) · [Herramientas de desarrollo](HERRAMIENTAS.md) · [Bitácora IA](BITACORA_IA.md)

> **Nota sobre documentos y pruebas:** varios reportes, mediciones de rendimiento (`PSP_RENDIMIENTO.md`, `PSP_MEDICIONES.csv`, `tools/psp_live.md`), scripts y experimentos fueron hechos en distintas etapas del port para probar y aplicar mejoras de rendimiento (muchas ya integradas en `CUPHEAD_PSP_OPT`). Algunos documentos, manifiestos (como `R14`) y pruebas pueden no reflejar el estado más reciente del proyecto; para el avance al día, revisa las entradas más recientes de [BITACORA_IA.md](BITACORA_IA.md) y el historial de commits.

Trabaja desde esta carpeta. Las plataformas compilan el mismo crate Rust y comparten las declaraciones FFI. La carpeta superior solo contiene registros de la migración e instrucciones.

| Ruta | Responsabilidad |
|---|---|
| core/ | Simulación Rust, pruebas y trazas locales. La simulación avanza a 60 Hz. |
| shared/ | Cabeceras, FFI, atlas, dibujo, escenas y menús reutilizados. Algunos contratos aún exponen tipos SDL. |
| platforms/pc/ | Entrada, ventana SDL2, renderizador, audio y coordinación de escenas de Windows. |
| platforms/psp/ | GU, entrada, audio, adaptación de escenas y puentes de ABI de PSP. |
| platforms/android/ | Adaptador Android ARM64 (copia independiente de los `.cpp` de PC al crearse). |
| assets/ | Fuente común de recursos locales. No redistribuir con el repositorio. |
| tools/ | Conversión de recursos, Golden Master, panel PSP Live, laboratorio ME y verificadores. |
| installer/ | Instalador de Windows para PSP. Requiere recursos preparados. |
| builds/ | Ejecutables y recursos generados (`builds/psp` casual, `builds/psp-dev` técnica). |

## Compilar en Windows

Ejecuta los comandos desde esta carpeta. Usa Rust estable y Visual Studio 2022 Build Tools para PC. PSP requiere Rust nightly con rust-src, PSPSDK en WSL Ubuntu-24.04, Python con Pillow y NumPy y FFmpeg.

- `build.bat test` ejecuta las pruebas Rust y el informe Golden Master.
- `build.bat pc` compila Windows. Abre `jugar_pc.bat` para jugar.
- `build.bat psp` (o `build_psp.bat casual`) compila la **edición Casual** (`builds/psp/EBOOT.PBP` y `builds/psp/assets`): incluye todas las optimizaciones `CUPHEAD_PSP_OPT`, 60 FPS por defecto, 333 MHz fijos, sin menú dev ni `SELECT` ni `255` monedas.
- `build.bat psp-dev` (o `build_psp.bat dev`) compila la **edición Técnica / "Cómo se hizo"** (`builds/psp-dev/EBOOT.PBP`, comparte `builds/psp/assets`): mismas optimizaciones + selector de práctica, menú `L + R + START`, perfiles CPU/batería, panel de rendimiento y CSV locales, 100% desde `ms0:/`.
- `build.bat psp-both` (o `build_psp.bat both`) compila ambas ediciones PSP (`casual` y `dev`).
- **CupheadLive (USB/PSPLink):** `make -j4 LIVE=1 CupheadLive.prx` en `platforms/psp` (ver [tools/psp_live.md](tools/psp_live.md)). Añade `LIVE_ME=1` solo para el experimento de Media Engine.
- `build.bat all` compila PC y PSP casual en orden.
- `python tools/verify_psp.py` verifica el paquete frente al manifiesto R14 (regenerar manifiesto al congelar una nueva beta).
- `build.bat installer` empaqueta el instalador para el EBOOT de la revisión configurada.

Para una plataforma nueva crea su adaptador en platforms y añade el destino a build.bat. Comparte la lógica desde core y reutiliza los módulos compatibles de shared. El Makefile de PSP prepara algunas escenas en .isle para sustituir llamadas SDL. Edita los originales de shared y el adaptador stage_isle.py. Los archivos de .isle se regeneran.

El repositorio no distribuye assets, third_party, cachés ni trazas. Las herramientas históricas de extracción todavía usan recursos de Unity externos. El instalador no convierte una instalación limpia de Steam.
