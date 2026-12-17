//! Treetop Trouble (platforming_level_1_2): alinea las plataformas con Steam usando las filas L de BossCapture
//! (`<traza>_boss.csv`, posicion de cada LevelPlatform en cada cuadro).
//! - "Sprite": PlatformingLevelPlatformSag hija de un PlatformingLevelMovingPlatform (pingpong_cr arranca en Start(),
//!   un tiempo de carga variable antes de Level.Started); su transform es el origen del mover + hundimiento.
//! - "Platform": LevelPlatform de un TreePlatformingLevelMosquito (delay_start_cr con UnityEngine.Random.Range(0, 3),
//!   irreproducible); si falta en el cuadro, el mosquito la apago (KillPlatform) o aun no volvio.
//! Las posiciones se aplican dentro del tick, despues de las corrutinas de Update y antes del arrastre del jugador
//! (levels::tree::enemies::MOVER_SYNC), asi el motor ve exactamente las cajas de Steam.
use super::*;
use std::collections::HashMap;
use std::path::Path;

pub(super) type TreeSync = HashMap<u32, Vec<(usize, f32, f32, bool)>>;

/// Camara de Steam por cuadro (filas K de BossCapture), para diagnostico.
pub(super) fn load_cam(trace_path: &Path, meta: &TraceMeta) -> HashMap<u32, (f32, f32)> {
    let mut out = HashMap::new();
    if meta.level_id != LEVEL_TREE {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_boss.csv"))) else {
        return out;
    };
    for line in text.lines() {
        let v: Vec<&str> = line.splitn(6, ',').collect();
        if v.len() >= 5 && v[1] == "K" {
            if let (Ok(f), Ok(x), Ok(y)) = (v[0].parse(), v[3].parse(), v[4].parse()) {
                out.insert(f, (x, y));
            }
        }
    }
    out
}

/// La fila K del cuadro f es la camara del LateUpdate de f-1: la que usa el FixedUpdate de f.
pub(super) fn sync_cam(cams: &HashMap<u32, (f32, f32)>, frame: u32, state: &mut GameState) {
    // Las paredes de la fila f usan la camara K f (144823 f8392) y LevelPit la K f-1 (151004 f1373: knock-up
    // a K(1372).y - 500 + 27). En un reinicio del nivel la camara salta: ahi se deja la del init.
    let (Some(&(_, y0)), Some(&(x1, y1))) = (cams.get(&frame.wrapping_sub(1)), cams.get(&frame)) else { return };
    if (y0 - y1).abs() < 300.0 {
        crate::levels::tree::set_camera(state, x1, y1, y0);
    }
}

/// Diagnostico (TREE_CAM=1): camara de Rust tras el tick f contra la fila K de f+1.
pub(super) fn check_cam(cams: &HashMap<u32, (f32, f32)>, frame: u32, state: &GameState) {
    if std::env::var("TREE_CAM").is_err() {
        return;
    }
    if let Some(&(x, y)) = cams.get(&(frame + 1)) {
        let (rx, ry) = crate::levels::tree::camera_pos(state);
        if (rx - x).abs() > 0.05 || (ry - y).abs() > 0.05 {
            eprintln!("CAM f{frame}: steam=({x:.3},{y:.3}) rust=({rx:.3},{ry:.3}) d=({:.3},{:.3})", rx - x, ry - y);
        }
    }
}

fn seg_dist(p: (f32, f32), a: (f32, f32), b: (f32, f32)) -> f32 {
    let (dx, dy) = (b.0 - a.0, b.1 - a.1);
    let l2 = dx * dx + dy * dy;
    let t = if l2 > 0.0 { (((p.0 - a.0) * dx + (p.1 - a.1) * dy) / l2).clamp(0.0, 1.0) } else { 0.0 };
    let (qx, qy) = (a.0 + dx * t - p.0, a.1 + dy * t - p.1);
    (qx * qx + qy * qy).sqrt()
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) -> TreeSync {
    let mut out = TreeSync::new();
    if meta.level_id != LEVEL_TREE {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_boss.csv"))) else {
        return out;
    };
    let movers = crate::levels::tree::scene_movers();
    let mosqs = crate::levels::tree::scene_mosq_platforms();
    let mut seen_frame = 0u32;
    let mut cur: Vec<(usize, f32, f32, bool)> = Vec::new();
    let mut have_mosq = vec![false; mosqs.len()];
    let flush = |out: &mut TreeSync, f: u32, cur: &mut Vec<(usize, f32, f32, bool)>, have: &mut Vec<bool>| {
        for (k, h) in have.iter_mut().enumerate() {
            if !*h {
                cur.push((crate::levels::tree::N_PINGPONG + k, mosqs[k].0, mosqs[k].1, false));
            }
            *h = false;
        }
        if !cur.is_empty() {
            out.insert(f, core::mem::take(cur));
        }
    };
    for line in text.lines() {
        let mut it = line.split(',');
        let (Some(fr), Some(kind), Some(name)) = (it.next(), it.next(), it.next()) else { continue };
        if kind != "L" || (name != "Sprite" && name != "Platform") {
            continue;
        }
        let Ok(f) = fr.parse::<u32>() else { continue };
        let (Some(Ok(x)), Some(Ok(y))) = (it.next().map(str::parse::<f32>), it.next().map(str::parse::<f32>)) else {
            continue;
        };
        if f != seen_frame {
            flush(&mut out, seen_frame, &mut cur, &mut have_mosq);
            seen_frame = f;
        }
        if name == "Sprite" {
            let best = movers
                .iter()
                .enumerate()
                .map(|(i, m)| (i, seg_dist((x, y), m.0, m.1)))
                .min_by(|a, b| a.1.partial_cmp(&b.1).unwrap());
            if let Some((i, d)) = best
                && d < 40.0
            {
                cur.push((i, x, y, true));
            }
        } else if let Some((k, _)) =
            mosqs.iter().enumerate().map(|(k, p)| (k, (p.0 - x).abs())).min_by(|a, b| a.1.partial_cmp(&b.1).unwrap())
        {
            have_mosq[k] = true;
            cur.push((crate::levels::tree::N_PINGPONG + k, x, y, true));
        }
    }
    flush(&mut out, seen_frame, &mut cur, &mut have_mosq);
    out
}

/// Programa las posiciones de Steam de la fila `frame` para el tick que viene.
pub(super) fn set_frame(sync: &TreeSync, frame: u32, state: &GameState) {
    let v = sync.get(&frame).cloned().unwrap_or_default();
    // la plataforma de Sag que Rust lleva hundida: el transform de Steam ya incluye el hundimiento
    let v: Vec<_> = v
        .into_iter()
        .map(|(i, x, y, on)| {
            if i < crate::levels::tree::N_PINGPONG {
                (i, x, y - crate::levels::tree::mover_sag(state, i), on)
            } else {
                (i, x, y, on)
            }
        })
        .collect();
    crate::levels::tree::enemies::MOVER_SYNC.with(|c| *c.borrow_mut() = v);
}

pub(super) fn clear() {
    crate::levels::tree::enemies::MOVER_SYNC.with(|c| c.borrow_mut().clear());
}

/// Diagnostico: TREE_DBG=a-b imprime el estado del jugador tras el tick de esas filas.
pub(super) fn debug(frame: u32, state: &GameState) {
    let Ok(r) = std::env::var("TREE_DBG") else { return };
    let mut it = r.split('-').map(|v| v.parse::<u32>().unwrap_or(0));
    let (a, b) = (it.next().unwrap_or(0), it.next().unwrap_or(0));
    if frame >= a && frame <= b && state.level_id == LEVEL_TREE && state.hp >= 0 {
        eprintln!(
            "DBG f{frame} x={:.3} y={:.3} yn={:.4} g={} hit={:.3} inv={:.3} parry={:.3} ready={} hold={} hp={} dash={:.3} parent={} lk={} dk={} cs={} {} pc={}",
            state.x,
            state.y,
            state.y_norm,
            state.grounded,
            state.hit_stun_timer,
            state.invuln_timer,
            state.parry_timer,
            state.parry_ready,
            state.jump_holding,
            state.hp,
            state.dash_timer,
            crate::levels::tree::parent_index(state),
            state.locked,
            state.ducking,
            state.intro_state,
            crate::levels::tree::rays_dbg(state),
            state.p_collider
        );
    }
}
