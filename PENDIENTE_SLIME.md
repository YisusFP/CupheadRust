# Goopy Le Grande (`slime`): revisión del 2026-11-30

## Estado actual (2026-11-30, noche): parche del jefe aplicado

Capturas nuevas (grabador 1.1.0): `155128` (sin EX) y `155411` (16 EX con `_ev.csv`) pasan completas en el Golden Master. Para llegar ahí se corrigió en el jugador (Niveles 1 y 2):

- `Ducking` en vivo (`refresh_ducking`): al aterrizar y al terminar el dash con abajo mantenido la caja agachada llega en la fila siguiente (155411 f722, 155128 f943).
- `OnDamageTaken` ya no corta un salto en `Hold`: al acabar el aturdimiento `HandleJumping` aplica `jumpPower` una vez más (155128 f1132).
- EX aéreo: la segunda `EnableGravity()` de `exDelay_cr`/`exMove_cr` en el cuadro siguiente vuelve a poner `velocity.y = 0` (155411 f789).
- `HandleRaycasts` no corrige y al aterrizar: Steam marca `grounded` aún por debajo del suelo y el `Move()` siguiente la fija (155128 f1159; 7 casos en las 6 trazas).
- Reinicio del nivel dentro de una grabación: el arnés lo detecta (`boss_hp` sube) y reproduce el resto como intento nuevo (155411 f2935). El grabador 1.2.0 ya corta la traza al reiniciar.

Los eventos reales confirman la causa del EX: `ex_fire` cae fuera del paso físico (`in_fixed=0`) con `deltaTime` real variable (155411: `ex_start` 755, `ex_fire` 771 = +16).

El parche `pendiente_slime_gate.patch` está aplicado por fases y los 10 casos de `slime_gate.rs` están activos y pasan:

- Goopy chico: collider del cuerpo apagado entre 0.25 y 0.625 s del giro (122534 498–519, de vuelta en 520), giro completo, entrada, esperas, `Punch_End`, suelo y apertura.
- Goopy grande: recibe daño mientras muere, su cuerpo toca hasta `Explode()`, y el primer puñetazo con giro y parpadeo voltea y dura 1.25 s.
- Lápida: receptor apagado y ventana de daño del golpe, esperas del Animator, pasada final sin teletransporte y K.O. que limpia el golpe.

### Trazas viejas (sin `_ev.csv`)

Fallan solo en un EX cuyo disparo cayó en E+16. El dato que falta es el evento `ex_fire` real, que esas grabaciones no tienen:

| Traza | Pulsación | E | Cuadro | Esperado | Obtenido |
|---|---|---|---|---|---|
| 002618 | 1264 | 1265 | 1280 | x = 143.166 | 146.999 |
| 002757 | 1515 | 1516 | 1531 | x = −351.499 | −355.333 |
| 122534 | 1670 | 1671 | 1686 | x = 230.333 | 234.167 |
| 122645 | 1245 | 1246 | 1261 | x = −284.667 | −288.500 |

En todos los casos la diferencia es 3.833 px, un cuadro de retroceso de 230 px/s.

## Actualización (2026-11-30, tarde): gate del jugador

Corregido en `core/src/player.rs` y `core/src/types/consts.rs` (Niveles 1 y 2), con evidencia de Steam:

- Aterrizaje tras golpe: `HandleRaycasts` corre igual durante `damageStun` y aterriza a menos de 20 px cayendo; `Move()` fija y al suelo al cuadro siguiente. Steam 002618 f398, 122534 f538, 122645 f1090.
- Fin del aturdimiento: `HandleHit` sale con `timer > hitStunTime`, y ese cuadro todavía no aplica entrada ni empuje (122534: x quieto 538 → 539).
- Límites de la arena de slime: `scene_level_slime.unity` `bounds` 658 − 25 = ±633 (Steam: x mínimo −633 en las 4 trazas). El port usaba ±655, los de Veggies.
- EX en tierra: el WeaponManager cobra en el cuadro de la pulsación y el motor empieza el EX al siguiente (122534: ex=1 en 1031, la barra baja en la fila 1032). Dura `EX_DURATION` y el cuadro en que termina ya procesa la entrada (vuelve a caminar en E+33). Agachado conserva `Ducking` y su caja, sin retroceso (002757 f516–551).
- Dash aéreo: el cuadro `Start` aplica la velocidad y previa sin gravedad (122534 f1624) y el cuadro `DashComplete` ya cae un paso (f1642).

Tests actualizados: `tests/player.rs` (el EX empieza el cuadro siguiente; el EX agachado mantiene la caja y no retrocede).

### Bloqueo que queda (no determinista)

- **Archivo:** `core/src/tests/golden_master.rs`, el replay; la causa no está en el core.
- **Primer cuadro:** 002618 f1280, 002757 f1531, 122534 f1686, 122645 f1261.
- **Condición que falta:** el evento de disparo del EX (`anim_player_ex_*`, 0.25 s = 15.0 cuadros exactos) lo evalúa el Animator en `Update` con el `deltaTime` real. En Steam el retroceso empieza en E+15 en 12 EX y en E+16 en 9, sin relación con la entrada (002618 alterna 15, 16, 15, 16…). El fin, a 0.5417 s (32.5 cuadros), cae siempre en E+33. La simulación no puede saber cuál toca; la traza sí lo muestra (primer cuadro del retroceso).
- **Propuesta (no aplicada, requiere tu aprobación):** que el arnés deduzca ese cuadro de la traza, como ya hace con el súper y la barra de Hilda (`golden_super.rs`, `golden_blimp.rs`). Cuando la traza aún no muestra el retroceso en el cuadro en que el port dispararía, se adelanta 1e-5 s la fase del clip, y el fin sigue en E+33. No toca el core, las tolerancias ni las capturas. La otra opción es grabar trazas sin EX en tierra.

## Capturas pendientes (grabador 1.1.0)

`tools/GoldenMasterMod` ahora escribe `<traza>_ev.csv`: `tick` por cada fila del motor y los eventos reales `ex_start` (`LevelPlayerWeaponManager.StartEx`), `ex_fire` (`FireEx`, antes de `BeginEx`, lanzado por `_WeaponFireEx`), `motor_ex_fired` y `ex_end`, con `Time.frameCount`, `inFixedTimeStep`, tiempos y el estado del Animator. El encabezado del CSV agrega `# weapon=` y `# weapon2=`. Recompila con `dotnet build` en `tools/GoldenMasterMod` (copia la DLL a `BepInEx/plugins`); el log de BepInEx debe mostrar la versión 1.1.0.

1. **Movimiento (sin EX):** Goopy en Regular, Peashooter como arma principal, sin charm. No pulses EX ni súper en toda la captura. Incluye dash en el suelo, dash en el aire, recibir golpes (de pie y en el aire) y volver a aterrizar, y un parry (los signos de interrogación del morph o cualquier objeto rosa). Basta con llegar a Goopy grande; F9 detiene la grabación. `golden_movement.rs` dice qué falta si la captura no lo cubre.
2. **EX:** otra pelea igual pero usando EX en varias situaciones: de pie quieto, caminando, agachado, en el aire y apuntando arriba o abajo. Con su `_ev.csv`, `golden_master.rs` hace replay asistido y contrasta `ex_start`/`ex_end` con el port.

Las cuatro trazas antiguas no tienen `_ev.csv`: sus EX que caen en E+16 siguen sin poder reproducirse sin deducir el disparo, así que el Golden Master completo seguirá en rojo con ellas aunque las nuevas pasen. Decidir si se conservan como referencia de jefe sin entrar en el gate.

## Estado del Bottom-Up Gate

El gate está **bloqueado por el jugador**, no por el jefe. Por eso las correcciones del jefe **no se aplicaron**. Quedan como casos reproducibles (`core/src/tests/slime_gate.rs`, con `#[ignore]`) y como parche verificado (`pendiente_slime_gate.patch`). Tampoco se tocó `plataform_pc/` ni ningún asset.

Divergencias del Golden Master en las 4 trazas de slime. Todas son del jugador, y el jefe no influye porque el replay usa `check_boss=0`:

| Traza | Frame | Diferencia | Nivel |
|---|---|---|---|
| 002618 | 398 | aterrizaje tras golpe: Steam `grounded=1` con y=-243.006, el port aún en el aire | 1 |
| 122534 | 538 | mismo caso (golpe en 521) | 1 |
| 122645 | 1090 | mismo caso | 1 |
| 002757 | 516 | EX agachado (ex en 515): Steam conserva la caja agachada (25×17.5), el port se levanta (25×52.5) | 2 |

Condición pendiente: corregir esos dos casos del jugador (`player.rs`: aterrizaje con `y_norm`/umbral de 20 px tras `apply_player_hit`, y EX desde agachado). Con eso en verde se aplica el parche y se quita el `#[ignore]`.

Trazas: 002618, 002757 y 122534 están completas. La **122645 se terminó de guardar** a las 19:40 UTC: antes medía 253952 bytes (múltiplo de 4096) y su última fila estaba cortada en el `p_box`. Ahora tiene 1907 filas, termina en salto de línea, el JSONL parsea completo (476 líneas) y no cambió durante 60 s. Llega a Goopy grande (boss_hp 723).

Límites del arnés: el replay del jefe se desincroniza desde el inicio, porque el RNG de Unity no se reproduce (122534 f480: Goopy en x=-454 en Steam y x=+496 en el port). Por eso cada caso aísla al jefe en Rust y mide las duraciones directamente en la columna `b_box` de los CSV. `b_box` es el collider del `DamageReceiver` enemigo más grande, y `off` significa collider o receptor apagado (`GoldenMasterPlugin.ReadBossBox`). Las ventanas `off` del morph (1509–1519, 1543–1553, 1593–1603 en 122534) son pausas de parry (`paused=1`), no del jefe.

## Defectos y casos

Formato de cada caso: test en `slime_gate.rs` → **antes** (código actual) / **después** (con el parche). Las cifras de Steam las calculan los propios tests a partir de los CSV.

### Puñetazo con giro de Goopy chico (prioridad del encargo)

- **S1. El collider del cuerpo no se apaga en `Punch_Start_Turn`.**
  - Test: `slime_gate_small_turn_punch_body_collider_off`.
  - Causa: `anim_level_slime_small_slime_punch_start_turn.anim` anima `CircleCollider2D.m_Enabled` (1 en 0 s, 0 en 0.25 s, 1 en 0.625 s). `tools/gen_slime_colliders.py` ignora `m_Enabled`, así que `anim_cols.rs` siempre expone el círculo.
  - Steam: `off` 22–23 cuadros en los 7 giros de las 4 trazas (122534: 498–519, 1077–1099). El golpe del frame 521 lo da el círculo reactivado en 520, `(-564,-227,r120)` = fila de `Pre_Hold`.
  - Antes: 0 cuadros sin cuerpo; durante ese tramo hay contacto e impactos de disparos. Después: 22 cuadros, empezando 15 después del inicio del giro.
  - **ArmCollider:** sin curva `m_Enabled`. En Steam se queda en su valor de escena 1×1 durante giro y preparación (JSONL 486–558); el port lo trata como `None` (w ≤ 2). Coincide, y sigue sin hacer daño (`DamageReceiverChild`).
- **S2. El giro se corta en `PunchTurn`.**
  - Causa: `Punch_Start_Turn → Punch_Pre_Hold` tiene exitTime 1 y espera el clip completo de 0.625 s aunque `Continue` llegue en 0.25 s. El port calculaba la duración con `punch_turn`, que se ponía en false al disparar el evento.
  - Antes: `Pre_Hold` empezaba 16 cuadros después del giro (Steam: 37). Después: 38.

### Fase 1: Goopy chico

- **S3. Entrada al puñetazo.**
  - Test: `slime_gate_small_punch_phases_match_steam`.
  - Causa: tras `Land` corren `Jump_Squish_Start`, un ciclo de `Jump_Squish_Loop` (exitTime) y `Jump_Squish_End`.
  - Steam: 23 cuadros de aterrizaje a giro (todas las trazas). Antes: 10. Después: 23.
- **S4. Latencia de corrutina.**
  - Causa: `WaitForAnimationToStart` + `WaitForSeconds` + `Continue` añaden 2 cuadros a cada espera de `punch_cr`.
  - Steam: `Pre_Hold` 41 (40 en 1 de 8) y `Punch_Hold` 26 (todas). Antes: 39 / 24. Después: 41 / 26.
- **S5. `Punch_End` nunca se reproducía (chico y grande).**
  - Causa: ningún código asignaba `A_*_PUNCH_END`.
  - Steam: 593–605 en 122534 (13 cuadros, filas r140→80); el sfx `slime_small_land` en 606. En el grande, 2067–2093 (27 cuadros).
  - Antes: 0 cuadros. Después: 12 (chico) / 27 (grande).
- **S6. Tiempo en el suelo por salto.**
  - Test: `slime_gate_jump_ground_time_matches_steam`.
  - Causa: igual que S4, más la salida del bucle en el borde de ciclo y la detección de `Up`.
  - Steam (moda): 34 cuadros el chico y 37–38 el grande; 54 con `D.5`.
  - Antes: 31 / 35. Después: 34 / 37.
- **O1. Apertura desde el inicio normal del nivel.**
  - Test: `slime_gate_opening_first_jump_after_level_started`.
  - Causa: el Animator arranca con la escena, 3.4667 s antes de `Level.Started` (`LADY_LEAD` medido para blimp), pero el port empezaba la `Intro` con las tarjetas (2.8167 s). Además, `Intro_Loop → Jump_Squish_Start` tiene exitTime de 0.4167 s.
  - Steam: `Intro_Loop` en el frame 0, `Jump_Squish_Start` entre los frames 6 y 9, despegue entre 40 y 42.
  - Antes: `Intro` todavía activa en `Started`, squish +23, despegue +53. Después: `Intro_Loop` en `Started`, squish +9, despegue +43.
- Giros en el aire: sin cambios. `Up_Turn` y `Down_Turn` coinciden con los sprites del JSONL.

### Fase 2: Goopy grande

- Transformación: correcta. `TurnBig` a 6.5 s; el retraso de 33 cuadros en 122534 (1255→1678) son tres pausas de parry de 11 cuadros. Los colliders del grande aparecen con `TurnBig` (JSONL 1680), sin ninguno antes.
- Alcance del golpe: correcto. `Hold`: círculo (-50,-67,r110), caja raíz (215.1,-72.1, semiejes 164.7×21.0) y círculo r160 fijo. Igual a Steam (122534 2046–2064, 002618 1770–1788).
- **B1. Goopy grande muriendo seguía recibiendo daño en Steam.**
  - Test: `slime_gate_big_dying_still_takes_damage`.
  - Causa: su `DamageReceiver` sigue activo hasta `Explode()`. El port devolvía `vulnerable() = false` en `SUB_DYING`.
  - Steam: 122534 371.3 → 267.3 (2544–2788); también pasa en 002618 y 002757. La lápida empezaba en el port con unos 104 HP de más.
- **B2. Los colliders del grande desaparecían al soltar la lápida.**
  - Test: `slime_gate_big_body_touches_until_explode`.
  - Causa: en Steam siguen activos (r80, r160 y caja) hasta `crush_slime_cr` (y ≤ 70, unos 9 cuadros).
  - Steam: JSONL 2646/2790/2910 con colliders, 2652/2802/2922 sin ellos.
- **B3. Primer puñetazo grande con giro (`Punch_Blink_Start_Turn`).**
  - Test: `slime_gate_big_blink_turn_plays_full_clip`.
  - Causa: `turn_event` es igual a la duración del clip (0.25 = 0.25), así que `PunchTurn` **nunca se disparaba**.
  - Antes: Goopy grande no voltea (`facing=1`, `punch_dir=-1`) y golpea de espaldas al jugador; además corta el clip en 0.25 s y no aplica la preparación.
  - Steam 002618: aterriza en 1622, el giro empieza en 1635 y `Pre_Hold` en 1710 (clip de 1.25 s); `BigPunchAudio` en 1700 (1.0833 s) y ningún `BlinkAudio`.
  - Después: giro a 13 cuadros del aterrizaje, `Pre_Hold` 75 cuadros después, voltea y el audio cae en 1.0833 s.

### Fase 3: Lápida y K.O.

- Caída: correcta (0.2 s lineal, de 550 a -80; Steam 12 cuadros).
- **T1. La lápida era vulnerable durante todo el golpe.**
  - Test: `slime_gate_tomb_smash_receiver_and_damage_windows`.
  - Causa: `vulnerable()` miraba `sub == TOMB_SMASH`, pero el clip `Smash` corre ya en `TOMB_MOVE`.
  - Steam: `DisableDamageReceiver` 22–23 cuadros por golpe (10 golpes). Antes: 0. Después: 22.
- **T2. La lápida nunca dañaba al jugador.**
  - Causa: `contact_hits_player` exigía `sub == TOMB_SMASH`, pero `tomb_damage` solo es true en `TOMB_MOVE`.
  - Steam 002618: hp 2 → 1 en 2975, 3 cuadros después de apagarse el receptor (2972).
  - Después: ventana de daño de 18 cuadros (0.1667–0.4583 s del clip).
- **T4/T5. La lápida se movía cuando el Animator todavía no estaba en `Move_*`.**
  - Test: `slime_gate_tomb_waits_for_its_animator`.
  - Causa: `move_cr` espera `WaitForAnimationToStart("Move_*")`.
  - Steam 122534: quieta 124 cuadros tras aterrizar (`Land` 1.9167 s + `Move_Start`), 18 en cada giro y 84 desde el centrado (32 de preparación + 52 de `Smash` y `Move_Start`; 3058–3141).
  - Antes: se movía al instante (12/30/30). Después: ~123 / 17 / 84; preparación del golpe en 32.
- **T6. Teletransporte en la pasada final.**
  - Causa: `TOMB_CENTER` no volteaba la dirección, así que la pasada duraba 0.0001 s.
  - Antes: salta 800–870 px en un cuadro (500 → -300). Después: gira y se desliza (máx. < 30 px por cuadro, como Steam 3312–3330).
- **K1. K.O. durante el golpe.**
  - Test: `slime_gate_knockout_during_smash_stops_the_clip`.
  - Causa: `on_knockout` no limpiaba `tomb_smash_timer`. Como `update()` ya no avanza, el clip `Smash` quedaba congelado; `anim_cols.rs` y `render_slime.cpp:265` lo priorizan sobre `Death`. Sin traza: ningún K.O. grabado cae dentro de un golpe.
- K.O. en Steam (002618 en 4310, 002757 en 4296): solo quedan la lápida (`Death`), Dust y Dirt, con el collider habilitado pero sin daño. No queda nada de Slime, BigSlime ni signos de interrogación. El port coincide (`level_won` bloquea contacto y daño).

## Pendientes después del gate

- Diferencias de ±1 cuadro (redondeo del exitTime): clip `Punch` chico 5 contra 6, `Punch_End` 12 contra 13, giro de la lápida 17 contra 18, despegue de apertura +43 contra 40–42.
- El jefe usa `state.ground_y`, el suelo del jugador. En el juego vale -247 para ambos, pero el replay usa -250 (Goopy 3 px más abajo que Steam, que está en -247), y el jugador de Steam pisa en -249.997. Separarlo afecta al jugador.
- Actualizar `tools/gen_slime_colliders.py` para que lea `m_Enabled`. El parche lo resuelve a mano en `anim_cols.rs`.
- Render PC, cuando toque: `Punch_End` se verá solo porque el render usa `sl.anim`. Falta el clip de caída de la lápida (`slime_tomb_fall`): el port muestra `Land` durante la caída.
- Golden Master con `check_boss=1` para slime: el replay necesitaría sincronizar el RNG del jefe o forzar el patrón desde la traza.

## Aplicar el parche (cuando el gate esté en verde)

```
cd CupheadRust
git apply CupheadRustByYisusFP/pendiente_slime_gate.patch
cd CupheadRustByYisusFP/core
cargo test --release
```

Referencias consultadas: `SlimeLevelSlime.cs` (`jump_cr`, `Punch`, `punch_cr`, `PunchTurn`, `TurnBig`, `DeathTransform`, `Die`), `SlimeLevelTombstone.cs` (`intro_cr`, `crush_slime_cr`, `move_cr`, `smash_cr`, eventos de daño), `AnimatorExtensions.waitForAnimStart_cr`, `CupheadTime.waitForSeconds_cr`, `animator_level_slime_{small_slime,big_slime,tombstone}.controller` (transiciones, exitTime y duraciones), los clips `anim_level_slime_*` (duraciones, curvas y eventos) y `GoldenMasterPlugin.ReadBossBox`.
