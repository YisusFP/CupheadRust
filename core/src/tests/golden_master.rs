//! Arnes Golden Master: reproduce trazas CSV grabadas desde Unity/C# frame a frame
//! y reporta el primer frame exacto donde diverge la simulacion en Rust.
//! Lectura de trazas en golden_parse.rs, comparacion de cada fila en golden_check.rs y ayudas del
//! avion en golden_blimp.rs (Hilda Berg) y golden_super.rs (PlaneSuperBomb).
use super::*;
use std::path::Path;

#[path = "golden_blimp.rs"]
mod blimp_gm;
#[path = "golden_check.rs"]
mod check;
#[path = "golden_ev.rs"]
mod ev_gm;
#[path = "golden_parse.rs"]
mod parse;
#[path = "golden_super.rs"]
mod super_gm;
use parse::*;

fn replay_trace(name: &str, csv: &str) -> Result<usize, String> {
    replay_trace_ev(name, csv, &mut Vec::new(), None)
}

fn replay_trace_audit(name: &str, csv: &str, moon: &mut Vec<AuditSample>) -> Result<usize, String> {
    replay_trace_ev(name, csv, moon, None)
}

/// Reproduce la traza; en trazas de avion sin `super_meter` repite con la barra deducida (ver golden_blimp.rs).
/// Con `ev` (eventos reales de <traza>_ev.csv) el disparo del EX se toma del evento grabado (golden_ev.rs).
fn replay_trace_ev(
    name: &str,
    csv: &str,
    moon: &mut Vec<AuditSample>,
    ev: Option<&ev_gm::ExEvents>,
) -> Result<usize, String> {
    let mut fixes: Vec<blimp_gm::MeterFix> = Vec::new();
    loop {
        moon.clear();
        match replay_once(name, csv, moon, &fixes, ev) {
            Ok(n) => {
                if !fixes.is_empty() {
                    std::println!("  {name}: barra deducida en las pulsaciones EX {fixes:?} (traza sin super_meter)");
                }
                return Ok(n);
            }
            Err((_, Some(fix))) if !fixes.contains(&fix) && fixes.len() < 8 => fixes.push(fix),
            Err((msg, _)) => return Err(msg),
        }
    }
}

fn replay_once(
    name: &str,
    csv: &str,
    moon: &mut Vec<AuditSample>,
    fixes: &[blimp_gm::MeterFix],
    ev: Option<&ev_gm::ExEvents>,
) -> Result<usize, (String, Option<blimp_gm::MeterFix>)> {
    let (meta, rows) = parse_trace(csv).map_err(|e| (e, None))?;
    let _assist = ev_gm::Reset;
    let mut ev_notes: Vec<String> = Vec::new();
    let meter_known = rows.iter().any(|r| r.super_meter.is_some());
    let mut ex_log = blimp_gm::ExLog::default();
    let blimp_sync = meta.level_id == LEVEL_BLIMP && !meta.check_boss;
    let mut prev_pbox: Option<PlayerBox> = None;
    let mut state = init_state_for_trace(&meta);
    let mut elapsed = 0.0f32;
    let mut prev_paused = false;
    let mut prev_shrunk = check::plane_shrunk(&meta, &state);
    let mut prev_meter: Option<f32> = meta.super_meter;

    let mut restarts: Vec<u32> = Vec::new();
    for (i, row) in rows.iter().enumerate() {
        // Retry dentro de la misma grabacion (el grabador 1.1.0 seguia escribiendo): la vida del jefe solo baja
        // durante una pelea, asi que si sube la fila empieza un intento nuevo y se reproduce como tramo propio
        // desde su posicion (155411 f2935: boss_hp 361.99 -> 1200, hp 1 -> 3, frame_count 15026 -> 15380).
        if i > 0
            && let (Some(b), Some(pb)) = (row.boss_hp, rows[i - 1].boss_hp)
            && b > pb + 1.0
        {
            let seg = TraceMeta {
                start_x: Some(row.x),
                start_y: Some(row.y),
                start_hp: row.hp,
                super_meter: row.super_meter.or(Some(0.0)),
                ..meta
            };
            state = init_state_for_trace(&seg);
            prev_paused = false;
            prev_shrunk = check::plane_shrunk(&meta, &state);
            prev_pbox = None;
            prev_meter = row.super_meter;
            restarts.push(row.frame);
        }
        elapsed += row.dt;
        // LevelEnd.win_cr: PauseManager.Pause() mientras corre la tarjeta KNOCKOUT (WIN_KO_LEN). El grabador
        // no escribe filas con CupheadTime.FixedDelta == 0, asi que esos frames no estan en la traza.
        while state.level_won && state.win_timer < WIN_KO_LEN {
            game_update(&mut state, &super::empty_input(), row.dt);
        }
        if meta.level_id == LEVEL_BLIMP {
            super_gm::run_explosion(&mut state, row);
        }
        if blimp_sync {
            // El grabador escribe la fila en el postfix de PlanePlayerMotor.FixedUpdate, antes de las colisiones
            // del frame: boss_hp es la vida al empezar el frame. Rust aplica despues sus propios impactos.
            blimp_gm::sync_boss_hp(&mut state, row.boss_hp);
        }
        // En trazas puras de fisica del jugador (check_boss=0), evita falsos impactos/parry de balas del jefe si Steam no recibio dano.
        if !meta.check_boss {
            if row.hp == Some(state.hp) {
                state.invuln_timer = 1.0;
                if meta.level_id == LEVEL_BLIMP {
                    let cur_hp = state.hp;
                    let g = crate::levels::blimp::game(&mut state);
                    g.plane.status.revive(cur_hp);
                    for sh in &mut g.shots {
                        sh.active = false;
                    }
                }
            } else if meta.level_id != LEVEL_BLIMP && state.hp > 0 && row.hp == Some(state.hp - 1) {
                // El golpe registrado ya afecto al motor de esta fila. Reproduce el evento,
                // dejando que la simulacion calcule el desplazamiento y la caja.
                let hit_dir = -state.facing;
                crate::combat::apply_player_hit(&mut state, hit_dir);
            }
            if row.parry_hit && (row.paused || !prev_paused) {
                if meta.level_id == LEVEL_BLIMP {
                    state.hitstop_timer = HITSTOP_TIME;
                    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
                    crate::levels::blimp::game(&mut state).plane.parry_hit();
                } else {
                    let (x, y) = (state.x, state.y);
                    crate::levels::common::do_parry(&mut state, x, y);
                }
            } else if row.paused {
                if state.hitstop_timer <= 0.0 {
                    state.hitstop_timer = row.dt;
                }
            } else {
                state.hitstop_timer = 0.0;
            }
            if let Some(sm) = row.super_meter {
                state.super_meter = sm;
            }
        }
        // Golpe real recibido en Steam (hp baja en la traza): se reproduce antes de game_update para
        // reproducir el mismo frame donde PlayerDamageReceiver ya activo damageStun antes del motor.
        if !meta.check_boss
            && meta.level_id == LEVEL_BLIMP
            && let Some(exp_hp) = row.hp
            && exp_hp < state.hp
        {
            let g = crate::levels::blimp::game(&mut state);
            g.plane.status.clear_invulnerable();
            g.plane.hit();
            state.hp = g.plane.status.health;
            blimp_gm::set_stun_frames(&mut state, blimp_gm::stun_frames(&rows, i), row.dt);
        }
        if blimp_sync && blimp_gm::ending_hit(&mut state, prev_pbox.as_ref(), row) {
            blimp_gm::set_stun_frames(&mut state, blimp_gm::stun_frames(&rows, i), row.dt);
        }
        if blimp_sync && !meter_known {
            blimp_gm::apply_meter_fixes(&mut state, fixes, i);
        }
        if meta.level_id == LEVEL_BLIMP && super_gm::super_pressed(prev_meter, row) {
            super_gm::press_super(&mut state, row, prev_meter.unwrap_or(SUPER_METER_MAX));
        }
        if blimp_sync {
            super_gm::sync_shake(&mut state, row);
        }
        let meter_before = state.super_meter;
        let was_in_ex = state.ex_timer > 0.0;
        ev_gm::set_fire(ev, row.frame);
        game_update(&mut state, &row.input, row.dt);
        if let Some(e) = ev {
            ev_gm::audit(e, row.frame, was_in_ex, &state, &mut ev_notes);
        }
        ex_log.record(row, i, meter_before, state.super_meter);
        if blimp_sync {
            moon.push((row.frame, blimp_gm::moon_circle(&state), row.b_box, super_gm::boss_hits(&state)));
        }

        let errs = check::compare(&meta, &state, row, prev_shrunk);
        if !errs.is_empty() {
            let fix = if blimp_sync && !meter_known { blimp_gm::meter_fix_for(&state, row, i, &ex_log) } else { None };
            let mut msg = check::divergence(name, elapsed, &meta, &state, row, &errs);
            for n in &ev_notes {
                msg.push_str(&format!("\n  eventos: {n}"));
            }
            return Err((msg, fix));
        }
        prev_paused = row.paused;
        prev_shrunk = check::plane_shrunk(&meta, &state);
        prev_pbox = row.p_box;
        prev_meter = row.super_meter.or(prev_meter);
        if blimp_sync {
            // Golpe de Steam durante la cuenta del super (despues del motor de esta fila).
            super_gm::super_hit(&mut state, &rows, i);
        }
    }
    for n in &ev_notes {
        std::println!("  {name}: eventos: {n}");
    }
    for f in &restarts {
        std::println!("  {name}: reinicio del nivel en la fila {f}; el resto se reproduce como intento nuevo");
    }
    Ok(rows.len())
}

/// Niveles cerrados con Golden Master: si una de sus trazas diverge, el test falla. Las trazas de los demas
/// niveles (en progreso o de la forma anterior) se reproducen igual y solo se reportan, para seguir su avance
/// sin perder la proteccion de lo que ya esta terminado. Al cerrar un nivel, agregalo aqui.
const CLOSED_LEVELS: &[&str] = &["blimp", "slime"];

/// `trace_<nivel>_<fecha>_<hora>.csv` -> `<nivel>`.
fn trace_level(name: &str) -> &str {
    name.strip_prefix("trace_").and_then(|r| r.split('_').next()).unwrap_or("")
}

#[test]
fn replay_golden_master_traces() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let Ok(entries) = std::fs::read_dir(&dir) else {
        return;
    };
    let mut paths: Vec<_> = entries
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| p.extension().and_then(|s| s.to_str()) == Some("csv"))
        .filter(|p| !p.to_string_lossy().ends_with("_ev.csv"))
        .collect();
    paths.sort();

    let mut failures = Vec::new();
    let mut pending = Vec::new();
    for path in &paths {
        let name = path.file_name().and_then(|s| s.to_str()).unwrap_or("trace.csv");
        let csv = std::fs::read_to_string(path).unwrap_or_else(|e| panic!("no pude leer {name}: {e}"));
        let ev = ev_gm::load(path);
        if let Some(e) = &ev {
            std::println!(
                "  {name}: replay asistido con {} eventos ex_fire reales ({} ex_start, {} ex_end) de {}_ev.csv",
                e.fire.len(),
                e.start.len(),
                e.end.len(),
                path.file_stem().and_then(|s| s.to_str()).unwrap_or("")
            );
        }
        match replay_trace_ev(name, &csv, &mut Vec::new(), ev.as_ref()) {
            Ok(frames) => std::println!("  OK: {name} ({frames} frames)"),
            Err(msg) if CLOSED_LEVELS.contains(&trace_level(name)) => failures.push(msg),
            Err(msg) => pending.push(msg),
        }
    }
    for msg in &pending {
        std::println!("  EN PROGRESO (no falla, el nivel no esta en CLOSED_LEVELS):\n{msg}\n");
    }
    if !failures.is_empty() {
        panic!("{}", failures.join("\n\n"));
    }
    let closed = paths
        .iter()
        .filter(|p| CLOSED_LEVELS.contains(&trace_level(p.file_name().and_then(|s| s.to_str()).unwrap_or(""))))
        .count();
    std::println!(
        "Golden Master: {} trazas; las {closed} de niveles cerrados ({}) en verde; {} de niveles en progreso divergen.",
        paths.len(),
        CLOSED_LEVELS.join(", "),
        pending.len()
    );
}

#[test]
fn trace_level_reads_the_level_from_the_file_name() {
    assert_eq!(trace_level("trace_slime_20261130_155128.csv"), "slime");
    assert_eq!(trace_level("trace_veggies_20261130_203456.csv"), "veggies");
    assert_eq!(trace_level("otra.csv"), "");
}

#[test]
fn ground_trace_replays_recorded_parry_bounce() {
    // Steam 002618: parry en el cuadro 1132 y dos cuadros de motor al salir de la pausa.
    let csv = r"# level=slime
# start_x=-314.167236
# start_y=-72.7770081
# start_hp=2
frame,dt,move_x,move_y,jump_pressed,jump_held,dash_pressed,dash_held,lock_held,shoot_held,ex_pressed,x,y,grounded,facing,hp,boss_hp,parry_hit,paused
1132,0.0166666694,1,0,0,1,0,0,0,1,0,-314.167236,-72.7770081,0,1,2,794.998047,1,1
1143,0.0166666694,1,0,0,0,0,0,0,1,0,-306.00058,-47.4413872,0,1,2,794.998047,0,0
1144,0.0166666694,1,0,0,0,0,0,0,1,0,-297.833923,-23.7701511,0,1,2,794.998047,0,0
";
    assert_eq!(replay_trace("slime_parry", csv), Ok(3));
}

#[test]
fn golden_master_harness_reports_exact_diverging_frame() {
    let dt = 1.0f32 / 60.0f32;
    let dx = MOVE_SPEED * dt;
    let csv = format!(
        "# level=veggies\n# start_x=0\n# start_y=-250\n# ground_y=-250\n# eps=0.001\n\
         frame,dt,move_x,move_y,jump_pressed,jump_held,dash_pressed,dash_held,lock_held,shoot_held,ex_pressed,x,y,grounded,facing,hp,boss_hp\n\
         0,{dt},1,0,0,0,0,0,0,0,0,{x0},-250,1,1,3,-\n\
         1,{dt},1,0,0,0,0,0,0,0,0,{x1},-250,1,1,3,-\n\
         2,{dt},1,0,0,0,0,0,0,0,0,{x2},-245,1,1,3,-\n",
        x0 = dx,
        x1 = dx * 2.0,
        x2 = dx * 3.0,
    );
    let err = replay_trace("selftest.csv", &csv).unwrap_err();
    assert!(err.contains("frame 2"), "mensaje inesperado: {err}");
    assert!(err.contains("y: esperado=-245 actual=-250"), "mensaje inesperado: {err}");
}

#[test]
fn golden_master_harness_checks_player_hitbox() {
    let dt = 1.0f32 / 60.0f32;
    let dx = MOVE_SPEED * dt;
    let ok_csv = format!(
        "# level=veggies\n# start_x=0\n# start_y=-250\n# ground_y=-250\n# eps=0.001\n# check_hitboxes=1\n\
         frame,dt,move_x,move_y,jump_pressed,jump_held,dash_pressed,dash_held,lock_held,shoot_held,ex_pressed,x,y,grounded,facing,hp,boss_hp,parry_hit,paused,shrunk,p_box,b_box\n\
         0,{dt},1,0,0,0,0,0,0,0,0,{x0},-250,1,1,3,-,0,0,-,1;{x0};-188;25;52.5,off\n",
        x0 = dx,
    );
    replay_trace("hitbox_ok.csv", &ok_csv).unwrap();

    let bad_csv = format!(
        "# level=veggies\n# start_x=0\n# start_y=-250\n# ground_y=-250\n# eps=0.001\n# check_hitboxes=1\n\
         frame,dt,move_x,move_y,jump_pressed,jump_held,dash_pressed,dash_held,lock_held,shoot_held,ex_pressed,x,y,grounded,facing,hp,boss_hp,parry_hit,paused,shrunk,p_box,b_box\n\
         0,{dt},1,0,0,0,0,0,0,0,0,{x0},-250,1,1,3,-,0,0,-,1;{x0};-188;25;40,off\n",
        x0 = dx,
    );
    let err = replay_trace("hitbox_bad.csv", &bad_csv).unwrap_err();
    assert!(err.contains("p_box:"), "mensaje inesperado: {err}");
}
