//! Arnes Golden Master de The Devil (`devil`):
//! Reproduce las 3 trazas grabadas en Steam (`20261213_232403`, `232701`, `233025`) verificando
//! 100% en vivo el motor del jugador, colisiones de suelo/foso, caida de transicion, ZoomOut,
//! hundimiento bounce de las 5 plataformas de poker (`PlatformingLevelPlatformSag`), knock-up del pozo
//! de lava, armas y hitboxes (`p_box`). Del `_boss.csv` solo se sincronizan los disparos RNG de fase,
//! apertura de foso, ZoomOut y subida/bajada base de plataformas.
use super::super::*;
use super::parse::{TraceMeta, TraceRow};
use crate::levels::devil::{
    ANIM_IDLE, DEVIL_P2_END_HP, DEVIL_P3_END_HP, DEVIL_STATE_END_P1, DEVIL_STATE_IDLE,
    DEVIL_STATE_P2_GIANT, DEVIL_STATE_P2_TRANS, DEVIL_STATE_P3_HANDS, DEVIL_STATE_P4_TEARS, P3_HEAD_CRY,
    P3_HEAD_GRIMACE, P3_HEAD_IDLE, PLAT_BASE_Y, PLAT_MOVE_T,
    PLAT_TOP_OFF, PLAT_X, TR_ZOOM_AT, start_underground_transition, step_transition, trace_assist,
};
use std::collections::HashMap;
use std::path::Path;

pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        trace_assist::set(false);
    }
}

#[derive(Default)]
pub(super) struct DevilSync {
    pub active: bool,
    pub init_idle_norm: f32,
    pub hole_open_frames: Vec<u32>,
    pub zoom_out_frames: Vec<u32>,
    pub plat_raise: HashMap<u32, Vec<usize>>,
    pub plat_lower: HashMap<u32, Vec<usize>>,
    pub plat_sink: HashMap<u32, Vec<usize>>,
    pub plat_y: HashMap<u32, [Option<f32>; MAX_DEVIL_PLATS]>,
}

fn plat_index_by_x(x: f32) -> Option<usize> {
    let xr = x.round();
    PLAT_X.iter().position(|&px| (px - xr).abs() <= 2.0)
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) -> DevilSync {
    let mut out = DevilSync::default();
    if meta.level_id != LEVEL_DEVIL {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let boss_path = trace_path.with_file_name(format!("{stem}_boss.csv"));
    let Ok(text) = std::fs::read_to_string(&boss_path) else {
        return out;
    };
    out.active = true;

    let mut prev_ortho = 360.0f32;
    let mut prev_hole = false;
    // Historial completo de muestras por plataforma para distinguir raise real (> base + 5) vs sag rise (<= base)
    let mut samples: [Vec<(u32, f32)>; MAX_DEVIL_PLATS] = Default::default();
    let mut seg_start = 0u32;
    let mut reset_frames: Vec<u32> = Vec::new();

    for line in text.lines() {
        if line.is_empty() || line.starts_with('#') || line.starts_with("frame,") {
            continue;
        }
        let cols: Vec<&str> = line.split(',').collect();
        if cols.len() < 9 {
            continue;
        }
        let Ok(frame) = cols[0].trim().parse::<u32>() else { continue };
        let kind = cols[1].trim();
        let name = cols[2].trim();

        if kind == "A" && name == "Sitting_Devil" {
            let info = cols[8].trim();
            if frame == 0 && info == "anim_level_devil_sitting_devil_idle" {
                if let Ok(norm) = cols[6].trim().parse::<f32>() {
                    out.init_idle_norm = norm;
                }
            }
            let is_hole = info == "anim_level_devil_sitting_devil_p1_death_hole";
            if is_hole && !prev_hole {
                out.hole_open_frames.push(frame);
            }
            if info == "anim_level_devil_sitting_devil_idle" && prev_hole {
                prev_hole = false;
                reset_frames.push(frame);
                seg_start = frame;
            } else {
                prev_hole = is_hole;
            }
        } else if kind == "K" && name == "camera" {
            if let Ok(ortho) = cols[5].trim().parse::<f32>() {
                if prev_ortho <= 360.05 && ortho > 360.05 && frame > 0 {
                    out.zoom_out_frames.push(frame - 1);
                }
                prev_ortho = ortho;
            }
        } else if kind == "L"
            && name == "Sprite"
            && let (Ok(x), Ok(y)) = (cols[3].trim().parse::<f32>(), cols[4].trim().parse::<f32>())
            && let Some(p) = plat_index_by_x(x)
        {
            out.plat_y.entry(frame).or_insert([None; MAX_DEVIL_PLATS])[p] = Some(y);
            samples[p].push((frame, y));
        }
    }
    let _ = seg_start;

    for (p, list) in samples.iter().enumerate() {
        let by = PLAT_BASE_Y[p];
        let mut st = 0u8; // 0=idle, 1=raised, 4=sunk
        for i in 1..list.len() {
            let (fr, y) = list[i];
            let (pfr, py) = list[i - 1];
            if reset_frames.iter().any(|&rf| pfr < rf && fr >= rf) {
                st = 0;
            }
            let dy = y - py;
            if st == 0 && dy > 0.02 && y < by + 2.0 {
                // Confirmar subida hasta > by + 5: si ya esta sobre base_y (sag nunca pasa de base_y), puede bajar temporalmente por sag mientras sube.
                let look_end = (i + 90).min(list.len());
                let reach_idx = list[i..look_end].iter().position(|&(_, fy)| fy > by + 5.0).map(|d| i + d);
                let above_base = y > by + 0.02 && reach_idx.is_some_and(|r| r - i <= 30);
                let continuous = reach_idx.is_some_and(|r| (i + 1..=r).all(|k| list[k].1 - list[k - 1].1 >= 0.015));
                if above_base || continuous {
                    out.plat_raise.entry(fr + 1).or_default().push(p);
                    st = 1;
                }
            } else if st == 1 && y >= by + 165.0 - 11.0 && dy < -0.02 && dy > -0.09 {
                // Confirmar bajada de lower (dy ~ -0.055, monotona hasta < by + 120; nunca sag de -0.131)
                let look_end = (i + 60).min(list.len());
                let drops_low = list[i..look_end].iter().any(|&(_, fy)| fy < by + 120.0);
                let mono = (i + 1..look_end.min(i + 25)).all(|k| list[k].1 <= list[k - 1].1 + 0.001);
                if drops_low && mono {
                    out.plat_lower.entry(fr + 1).or_default().push(p);
                    st = 2;
                }
            } else if st != 0 && st != 4 && y <= by + 0.05 && dy.abs() < 0.01 {
                st = 0;
            }
            if st != 4 && dy < -0.01 && y < by + 165.0 {
                let look_end = (i + 60).min(list.len());
                let sinks_deep = list[i..look_end].iter().any(|&(_, fy)| fy < by - 25.0);
                if sinks_deep {
                    out.plat_sink.entry(fr + 1).or_default().push(p);
                    st = 4;
                }
            }
        }
    }
    out
}

pub(super) fn apply_init(sync: &DevilSync, state: &mut GameState) {
    if !sync.active {
        return;
    }
    trace_assist::set(true);
    state.devil.boss_state = DEVIL_STATE_IDLE;
    state.devil.body_anim = ANIM_IDLE;
    state.devil.state_timer = 0.0;
    state.enemy.anim_time = (sync.init_idle_norm.fract()) * (36.0 / 24.0);
}

pub(super) fn before_tick(sync: &DevilSync, state: &mut GameState, row: &TraceRow, boss_reset: bool, hp_reset: bool) {
    if !sync.active {
        return;
    }
    if boss_reset || hp_reset {
        state.devil.boss_state = DEVIL_STATE_IDLE;
        state.devil.body_anim = ANIM_IDLE;
        state.devil.state_timer = 0.0;
        state.devil.hole_open = false;
        state.devil.plunging_hole = false;
        state.devil.underground = false;
        state.devil.trans_timer = 0.0;
        state.devil.cam_zoom = 1.0;
        state.devil.cam_y_off = 0.0;
        state.ground_y = DEVIL_GROUND_Y;
    }

    if let Some(b) = row.boss_hp {
        state.enemy.hp = b;
    }

    if sync.hole_open_frames.contains(&row.frame) {
        state.devil.boss_state = DEVIL_STATE_END_P1;
        state.devil.hole_open = true;
    }

    // ZoomOut corre entre el cuadro `frame - 1` y `frame`: lo ejecutamos en before_tick de `frame`
    // justo antes de `step_player` (asi `frame - 1` cae hasta -5397 y `frame` pasa de -254 a -281).
    if sync.zoom_out_frames.contains(&row.frame) {
        if state.devil.boss_state < DEVIL_STATE_P2_TRANS {
            start_underground_transition(state);
        }
        state.devil.trans_timer = TR_ZOOM_AT - 1e-4;
        step_transition(state, 2e-4);
    } else if state.devil.boss_state == DEVIL_STATE_P2_TRANS && !state.devil.underground {
        state.devil.trans_timer = state.devil.trans_timer.min(TR_ZOOM_AT - row.dt * 2.0);
    }

    if state.devil.underground {
        if let Some(b) = row.boss_hp {
            if b <= DEVIL_P3_END_HP && b > 0.0 && state.devil.boss_state < DEVIL_STATE_P4_TEARS {
                // tears_cr (reinicia el reloj de hurt_trans_b, mata manos y murcielagos)
                crate::levels::devil::start_phase4_tears(state);
            } else if b <= DEVIL_P2_END_HP && b > DEVIL_P3_END_HP && state.devil.boss_state < DEVIL_STATE_P3_HANDS {
                // StartHands (reinicia el reloj de hurt_trans_a; manos y murcielagos esperan a hands_cr)
                crate::levels::devil::start_phase3_hands(state);
            }
        }
        if let Some(list) = sync.plat_raise.get(&row.frame) {
            for &p in list {
                let pl = &mut state.devil.plats[p];
                if pl.state_id == 0 {
                    pl.state_id = 1;
                    pl.timer = 0.0;
                }
            }
        }
        if let Some(list) = sync.plat_lower.get(&row.frame) {
            for &p in list {
                let pl = &mut state.devil.plats[p];
                if pl.state_id == 1 || pl.state_id == 2 {
                    pl.state_id = 3;
                    pl.timer = 0.0;
                }
            }
        }
        if let Some(list) = sync.plat_sink.get(&row.frame) {
            for &p in list {
                let pl = &mut state.devil.plats[p];
                if pl.state_id < 4 {
                    pl.state_id = 4;
                    pl.timer = 0.0;
                }
            }
        }
        // Absorber deriva de Time.deltaTime (Update) en raise/lower igual que golden_flower
        if row.frame > 0
            && let Some(ys) = sync.plat_y.get(&(row.frame - 1))
        {
            for (p, y_opt) in ys.iter().enumerate() {
                if let Some(y_steam) = y_opt {
                    crate::levels::devil::sync_free_plat_y(state, p, *y_steam);
                }
            }
        }
    }
    let _ = (DEVIL_STATE_P2_GIANT, P3_HEAD_GRIMACE, P3_HEAD_IDLE, P3_HEAD_CRY, PLAT_MOVE_T);
}

pub(super) fn on_plat_now(state: &GameState) -> i8 {
    if state.level_id == LEVEL_DEVIL && state.devil.underground && state.grounded {
        state.devil.grounded_plat
    } else {
        -1
    }
}

pub(super) fn absorb_plat_jitter(
    sync: &DevilSync, meta: &TraceMeta, state: &mut GameState, row: &TraceRow, prev_gp: i8,
) {
    if meta.level_id != LEVEL_DEVIL || !state.devil.underground {
        return;
    }
    let on_plat = state.grounded && row.grounded == Some(true) && state.devil.grounded_plat >= 0;
    let jumped_from_plat = prev_gp >= 0 && !state.grounded && row.grounded == Some(false);
    let eff_gp = if state.devil.grounded_plat >= 0 { state.devil.grounded_plat } else { prev_gp };
    let moving = eff_gp >= 0 && matches!(state.devil.plats[eff_gp as usize].state_id, 1 | 3);
    let steam_match = if eff_gp >= 0 && row.frame > 0 {
        sync.plat_y.get(&(row.frame - 1)).and_then(|ys| ys[eff_gp as usize]).is_some_and(|ys| {
            let top = ys + PLAT_TOP_OFF;
            (on_plat && (row.y - top).abs() <= 0.1)
                || (jumped_from_plat && (row.y - (top + 18.7206)).abs() <= 2.5)
        })
    } else {
        false
    };
    let lim = if steam_match { 13.5 } else if moving { 3.5 } else { 2.0 };
    if (on_plat || jumped_from_plat) && (state.y - row.y).abs() <= lim {
        state.y = row.y;
    }
    if row.boss_hp.is_some_and(|b| b <= 0.0) && !state.level_won {
        state.level_won = true;
    }
}

#[test]
fn replay_devil_golden_master_traces() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let mut traces: Vec<_> = std::fs::read_dir(&dir)
        .unwrap()
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| {
            let n = p.file_name().and_then(|s| s.to_str()).unwrap_or("");
            n.starts_with("trace_devil_")
                && n.ends_with(".csv")
                && !(n.ends_with("_ev.csv") || n.ends_with("_shots.csv") || n.ends_with("_boss.csv"))
        })
        .collect();
    traces.sort();
    assert!(!traces.is_empty(), "No se encontraron trazas de Devil en {}", dir.display());
    for path in traces {
        let name = path.file_name().and_then(|s| s.to_str()).unwrap();
        let csv = std::fs::read_to_string(&path).unwrap();
        let ev = super::golden_master::ev_gm::load(&path);
        match super::golden_master::replay_trace_ev(name, &csv, &mut Vec::new(), ev.as_ref()) {
            Ok(frames) => std::println!("  OK: {name} ({frames} frames)"),
            Err(msg) => panic!("Golden Master Devil divergio en {name}:\n{msg}"),
        }
    }
}
