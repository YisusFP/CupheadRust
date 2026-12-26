# Instalador independiente de Windows para PSP

> [!WARNING]
> **Estado actual (desactualizado frente al build del 24 dic 2026):** `CupheadRust-Setup.exe` y los manifiestos `manifests/isla1-r12..r14-sha256.txt` corresponden todavía a la revisión histórica **`R14`** (`PSP\GAME\CupheadRustGU`) y aún no se han regenerado para los bancos `.bnd`, `devil_hd.bnd`, Beppi ni el nuevo `gu.idx` (`Cuphead Port` / `PSP\GAME\CupheadRustDev`). Además, **todavía no extrae ni convierte recursos directamente desde una copia limpia de Steam**. Consulta [../PROJECT_STATE.md](../PROJECT_STATE.md).

Abre CupheadRust-Setup.exe. Para instalar selecciona el ZIP completo del port o builds\psp con assets ya convertidos. Para actualizar basta con el ZIP de cambios si los demás archivos coinciden. Sin origen se puede actualizar el EBOOT si todos los recursos ya están en destino.

Elige la raíz de la tarjeta o una carpeta de salida vacía. Se añade PSP\GAME\CupheadRustGU. Espera la verificación antes de desconectar. Hace falta espacio libre para los archivos modificados. Tras un corte de energía conserva CupheadRust-temp-* hasta recuperar los archivos anteriores de old.

El EXE contiene EBOOT.PBP y el manifiesto SHA-256. No incluye la carpeta assets, no convierte Steam ni descarga actualizaciones. Solo soporta PSP. No publicar como instalación completa para usuarios de Steam.

## Compilar para otra revisión

En PowerShell con el compilador de .NET Framework 4.x ejecuta .\build.ps1 -Revision R14 desde esta carpeta. Sustituye R14 por la revisión nueva y proporciona -Manifest y -BuildDir si cambian las rutas. El manifiesto usa SHA-256 en minúsculas, dos espacios y la ruta relativa de cada archivo (EBOOT.PBP o assets/...). Si cambian recursos también hace falta su fuente local actualizada.
