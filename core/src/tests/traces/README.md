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

## Niveles cerrados y niveles en progreso

`replay_golden_master_traces` (en `golden_master.rs`) lee el nivel del nombre del archivo
(`trace_<nivel>_<fecha>_<hora>.csv`) y lo compara con `CLOSED_LEVELS`:

- **Nivel cerrado** (hoy `blimp` y `slime`): si una traza diverge, el test falla.
- **Nivel en progreso** (por ejemplo `veggies`): la traza se reproduce igual y la divergencia se
  imprime como `EN PROGRESO`, pero el test no falla. Así se puede grabar un nivel antes de pulirlo sin
  perder la protección de los niveles terminados.

Al terminar un nivel con Golden Master, agrega su nombre a `CLOSED_LEVELS`.

## `legacy/`

Trazas viejas que el replay del jugador no puede validar (no se reproducen en el Golden Master porque
`read_dir` no entra a subcarpetas). Hoy son las 4 de Goopy grabadas antes de `_ev.csv`
(`002618`, `002757`, `122534`, `122645`): fallan solo en un EX cuyo disparo cayó en E+16 (3.833 px), porque
les falta el evento `ex_fire` real. `slime_gate.rs` y `slime_gate_tomb.rs` siguen leyendo su columna
`b_box` como evidencia de Steam para el jefe.
