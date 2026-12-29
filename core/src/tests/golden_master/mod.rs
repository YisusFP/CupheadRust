//! Arnes Golden Master: reproduce trazas CSV grabadas desde Unity/C# frame a frame
//! y reporta el primer frame exacto donde diverge la simulacion en Rust.
//! Lectura de trazas en golden_parse.rs, comparacion de cada fila en golden_check.rs y ayudas del
//! avion en golden_blimp.rs (Hilda Berg) y golden_super.rs (PlaneSuperBomb).
use super::*;
use std::path::Path;

#[path = "../golden_blimp.rs"]
mod blimp_gm;
#[path = "../golden_check.rs"]
mod check;
#[path = "../golden_devil.rs"]
mod devil_gm;
#[path = "../golden_ev.rs"]
pub(super) mod ev_gm;
#[path = "../golden_blimp_sync.rs"]
mod blimp_sync_gm;
#[path = "../golden_flower.rs"]
mod flower_gm;
#[path = "../golden_forest_enemies.rs"]
mod forest_en;
#[path = "../golden_forest.rs"]
mod forest_gm;
#[path = "../golden_frogs.rs"]
mod frogs_gm;
#[path = "../golden_frogs_sync.rs"]
mod frogs_sync_gm;
#[path = "../golden_tree_logs.rs"]
mod golden_tree_logs;
#[path = "../golden_house.rs"]
mod house_gm;
#[path = "../golden_mausoleum.rs"]
mod mausoleum_gm;
#[path = "../golden_mountain.rs"]
mod mountain_gm;
#[path = "../golden_shots_live.rs"]
mod live_gm;
#[path = "../golden_parse.rs"]
mod parse;
#[path = "../golden_pose.rs"]
mod pose_gm;
#[path = "../golden_sfx.rs"]
mod sfx_gm;
#[path = "../golden_boss_audit.rs"]
mod boss_audit_gm;
#[path = "../golden_devil_sync.rs"]
mod devil_sync_gm;
#[path = "../golden_flower_sync.rs"]
mod flower_sync_gm;
#[path = "../golden_slime.rs"]
mod slime_gm;
#[path = "../golden_super.rs"]
mod super_gm;
#[path = "../golden_supers.rs"]
mod supers_gm;
#[path = "../golden_tree_enemies.rs"]
mod tree_en;
#[path = "../golden_tree.rs"]
mod tree_gm;
use parse::*;
mod replay;
use self::replay::*;

fn replay_trace(name: &str, csv: &str) -> Result<usize, String> {
    replay_trace_ev(name, csv, &mut Vec::new(), None)
}

fn replay_trace_audit(name: &str, csv: &str, moon: &mut Vec<AuditSample>) -> Result<usize, String> {
    replay_trace_ev(name, csv, moon, None)
}

/// Niveles cerrados con Golden Master: si una de sus trazas diverge, el test falla. Las trazas de los demas
/// niveles (en progreso o de la forma anterior) se reproducen igual y solo se reportan, para seguir su avance
/// sin perder la proteccion de lo que ya esta terminado. Al cerrar un nivel, agregalo aqui.
const CLOSED_LEVELS: &[&str] =
    &["blimp", "devil", "flower", "frogs", "house", "mausoleum", "pirate", "slime", "veggies", "platforming_level_1_1", "platforming_level_1_2", "platforming_level_3_2"];

/// `trace_<nivel>_<fecha>_<hora>.csv` -> `<nivel>` (el nivel puede llevar '_': platforming_level_1_2).
fn trace_level(name: &str) -> &str {
    let Some(r) = name.strip_prefix("trace_") else { return "" };
    let mut it = r.rsplitn(3, '_');
    match (it.next(), it.next(), it.next()) {
        (Some(_), Some(_), Some(level)) => level,
        _ => "",
    }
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
        .filter(|p| {
            let n = p.to_string_lossy();
            // auxiliares del GoldenMasterMod: eventos, disparos y jefe (no son trazas principales)
            !(n.ends_with("_ev.csv") || n.ends_with("_shots.csv") || n.ends_with("_boss.csv"))
        })
        .collect();
    paths.sort();

    let mut failures = Vec::new();
    let mut pending = Vec::new();
    let mut unavailable = 0;
    let mut passed = 0;
    for path in &paths {
        let name = path.file_name().and_then(|s| s.to_str()).unwrap_or("trace.csv");
        let csv = std::fs::read_to_string(path).unwrap_or_else(|e| panic!("no pude leer {name}: {e}"));
        let level = trace_level(name);
        if let Some(frames) = audit_unported(level, &csv).unwrap_or_else(|err| panic!("{name}: {err}")) {
            assert!(!CLOSED_LEVELS.contains(&level), "{name}: nivel cerrado sin simulación");
            unavailable += 1;
            std::println!("  SIN SIMULACIÓN: {name} ({frames} filas leídas, sin comparar)");
            continue;
        }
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
            Ok(frames) => {
                passed += 1;
                std::println!("  OK: {name} ({frames} frames)");
            }
            Err(msg) if CLOSED_LEVELS.contains(&trace_level(name)) => failures.push(msg),
            Err(msg) => pending.push(format!("{name}: {msg}")),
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
        "Golden Master: {} trazas, {passed} coincidencias ({closed} de niveles cerrados), {} errores de replay, {unavailable} sin simulación.",
        paths.len(),
        pending.len()
    );
}

#[test]
fn trace_level_reads_the_level_from_the_file_name() {
    assert_eq!(trace_level("trace_slime_20261130_155128.csv"), "slime");
    assert_eq!(trace_level("trace_veggies_20261130_203456.csv"), "veggies");
    assert_eq!(trace_level("trace_platforming_level_1_2_20261210_144823.csv"), "platforming_level_1_2");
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
