# Trazas Golden Master

Coloca aquí archivos `.csv` grabados desde el proyecto original en Unity usando
`tools/GoldenMasterRecorder.cs` (por ejemplo `player_ground_01.csv` o `blimp_01.csv`).

Cada archivo `.csv` en esta carpeta se ejecuta automáticamente al correr:

```powershell
cd CupheadRustByYisusFP\core
cargo test --release golden_master
```

Si algún frame diverge respecto al original de Unity, el test falla indicando el
número de frame exacto, el input de ese frame y la diferencia entre el valor
esperado (C#) y el calculado (Rust).
