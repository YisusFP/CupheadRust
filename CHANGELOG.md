# Registro de versiones — CupheadRust

Cada versión etiquetada (`vX.Y.Z`) en `main` es una **base inmutable y verificada** sobre la cual se construye la siguiente versión.
Ningún parche de lanzamiento (rendimiento, idioma, opciones Dev/Casual) puede vivir fuera de `main`.

## Cómo cortar una nueva versión
1. Asegúrate de tener `main` limpio y todos los cambios integrados.
2. Compila PC (`build_pc.bat`) y PSP (`build_psp.bat both`).
3. Ejecuta el candado anti-regresiones: `python tools/release_check.py --test`.
4. Si pasa en verde (incluyendo presupuesto de RAM PSP-1000 y pruebas Rust), actualiza esta lista y ejecuta:
   `python tools/release_cut.py X.Y.Z`
5. Sube rama y etiqueta (`git push origin main --tags`) y despliega a consola con `python tools/deploy_psp.py`.

---

## [0.2.0-dev] — En desarrollo (base sobre v0.1.0 / `main`)
**Estado:** NO lista para etiquetar como `v0.2.0` hasta cumplir presupuesto de RAM PSP-1000 y pulido de Isla 1.

### Agregado
- Sistema formal de versiones (`VERSION`, `CHANGELOG.md`, `shared/version.h`, `tools/release_check.py`, `tools/release_cut.py`, `tools/deploy_psp.py`) con sello visible en XMB (`PARAM.SFO`), `00_LOGS/arranque.log`, créditos del port y ventana de PC.
- Mapas de **Inkwell Isle Two** e **Inkwell Isle Three**, Die House 2 y guardado v12 con migración automática desde v1..v11.
- 12 NPCs de Islas 2 y 3 con recompensas, música de piano (4 pistas: Casa e Islas 1–3) y bloqueo global de filtros visuales (`Two-Strip` / `B&W`).
- Jefes y Run & Gun integrados en `main`: **Sally Stageplay** (PC + PSP), **Phantom Express** (PC + PSP), **Funfair Fever** (PC + PSP), **Rugged Ridge** (PC + PSP), **Funhouse Frazzle** (PC) y **Perilous Piers** (PC).
- Auditorías y arreglos de fidelidad en Isla 1 y audio de Islas 2 y 3.
- **Dieta de RAM PSP-1000 (`1c3a49f`):** `opt-level="s"` en Rust, `-Os` en escenas/dibujadores, deduplicación `CH_RODATA` de tablas de atlas y eliminación de copias `GameState` en `.bss`, recuperando **> 2,050 KB libres** en Casual (`EBOOT < 4 MB`) y **> 1,900 KB** en Dev (restaurando `film_splash`, `film_book`, `djimmi_dunes.bin` + Súper del Genio y `cache_expand()`).
- **Isla 1 100% nativa `3/8` en PSP:**
  - Los 5 jefes (**Goopy Le Grande**, **The Root Pack**, **Cagney Carnation**, **Ribby & Croaks** y **Hilda Berg** + soporte nativo de Mugman) y **todos sus fondos** (`veggies_bg`, `slime_bg`, `frogs_bg`, `flower_bg`, `blimp_bg`) a escala `3/8` pura (`0.375x`, 1 texel = 1 pixel en `480×272`) con cortes automáticos sin costuras (`> 504` texeles alineados a 3 texeles / 8 px lógicos) y tablas `.tab` externas, eliminando los bancos dobles `isle_detail_0..5`.
  - **Mapa completo de Isla 1** (`map_w1_nat_base/top_0..5.gu` `3×2` sin costuras con dithering Floyd-Steinberg, `w1_ent/obs/wat_nat` con agua en celdas `224×224`, bajando de 28 → 24 hojas en caché).
  - **Las 5 salas de Isla 1** (`tutorial`, `shop`, `mausoleum`, `dice_gate`, `shmup_tut`) a `3/8` puro con cortes sin costuras y tablas `.tab` externas.
  - **Los 2 Run & Gun de Isla 1** (**Forest Follies** y **Treetop Trouble**, decorado + enemigos) a `3/8` puro con streaming por 32 zonas en `sheet_store.h` (`forest.bnd` 6.32 MB, `tree.bnd` 6.04 MB, eliminando `isle_detail_6/7`), liberando ~42 KB adicionales de RAM en el EBOOT.

### Pendientes para cerrar `v0.2.0`
- Integrar generación de textos en español (`text_es_*.bin` y carteles traducidos) dentro del flujo oficial de `main` / `pack.py` (hoy solo existen en `InstaladorPSP`).
- Decidir qué ajustes de `ajustes-dev.patch` (`psp_sync = true`, `100 MHz`, `bands-gu.csv`) entran permanentemente a `main`.
- Integrar `feat/mermaid` (`8d962c6`: cámara vertical de Cala Maria, coral dañino y tiempos contra Steam).
- Pulido final de Isla 1 según pruebas reales en PSP-1000.

---

## [0.1.0] — 2026-12-24 (Lanzamiento público inicial — Isla 1 en PSP)
**Base histórica:** `Lanzamiento PSP` (Fluidez 8 + créditos nuevos + textos en español vía `InstaladorPSP`).
- Isla 1 completa en PSP-1000 (5 jefes, 2 Run & Gun, Casa, Tutoriales, Tienda, Mausoleo I, Die House, Mapa, Mugman y El Diablo).
- EBOOT ~3.27 MB con ~2.6 MB libres en partición de usuario PSP-1000.
