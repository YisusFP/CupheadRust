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
#[path = "golden_parse.rs"]
mod parse;
#[path = "golden_super.rs"]
mod super_gm;
use parse::*;

fn replay_trace(name: &str, csv: &str) -> Result<usize, String> {
    replay_trace_audit(name, csv, &mut Vec::new())
}

/// Reproduce la traza; en trazas de avion sin `super_meter` repite con la barra deducida (ver golden_blimp.rs).
fn replay_trace_audit(name: &str, csv: &str, moon: &mut Vec<AuditSample>) -> Result<usize, String> {
    let mut fixes: Vec<blimp_gm::MeterFix> = Vec::new();
    loop {
        moon.clear();
        match replay_once(name, csv, moon, &fixes) {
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
) -> Result<usize, (String, Option<blimp_gm::MeterFix>)> {
    let (meta, rows) = parse_trace(csv).map_err(|e| (e, None))?;
    let meter_known = rows.iter().any(|r| r.super_meter.is_some());
    let mut ex_log = blimp_gm::ExLog::default();
    let blimp_sync = meta.level_id == LEVEL_BLIMP && !meta.check_boss;
    let mut prev_pbox: Option<PlayerBox> = None;
    let mut state = init_state_for_trace(&meta);
    let mut elapsed = 0.0f32;
    let mut prev_paused = false;
    let mut prev_shrunk = check::plane_shrunk(&meta, &state);
    let mut prev_meter: Option<f32> = meta.super_meter;

    for (i, row) in rows.iter().enumerate() {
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
            }
            if row.parry_hit && (row.paused || !prev_paused) {
                state.hitstop_timer = HITSTOP_TIME;
                state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
                if meta.level_id == LEVEL_BLIMP {
                    crate::levels::blimp::game(&mut state).plane.parry_hit();
                } else {
                    state.parry_ready = false;
                    state.parry_timer = 0.0;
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
        game_update(&mut state, &row.input, row.dt);
        ex_log.record(row, i, meter_before, state.super_meter);
        if blimp_sync {
            moon.push((row.frame, blimp_gm::moon_circle(&state), row.b_box, super_gm::boss_hits(&state)));
        }

        let errs = check::compare(&meta, &state, row, prev_shrunk);
        if !errs.is_empty() {
            let fix = if blimp_sync && !meter_known { blimp_gm::meter_fix_for(&state, row, i, &ex_log) } else { None };
            return Err((check::divergence(name, elapsed, &meta, &state, row, &errs), fix));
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
    Ok(rows.len())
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
        .collect();
    paths.sort();

    let mut failures = Vec::new();
    for path in &paths {
        let name = path.file_name().and_then(|s| s.to_str()).unwrap_or("trace.csv");
        let csv = std::fs::read_to_string(path).unwrap_or_else(|e| panic!("no pude leer {name}: {e}"));
        match replay_trace(name, &csv) {
            Ok(frames) => std::println!("  OK: {name} ({frames} frames)"),
            Err(msg) => failures.push(msg),
        }
    }
    if !failures.is_empty() {
        panic!("{}", failures.join("\n\n"));
    }
    std::println!("Golden Master: {} trazas verificadas.", paths.len());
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
