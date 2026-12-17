//! Forest Follies (platforming_level_1_1): alinea las plataformas moviles con Steam.
//! pingpong_cr arranca en Start(), entre 1.2 y 1.23 s antes de Level.Started segun la carga (Platform_Floating_001
//! en el cuadro 0: x de 3228.2 a 3233.7 en las seis trazas del 2026-12-03). Se busca cuantos cuadros de Update
//! adelantar para que los colliders de las plataformas coincidan con los de `_av.jsonl` en los primeros cuadros.
use super::*;
use std::path::Path;

fn json_u32(line: &str, key: &str) -> Option<u32> {
    let rest = &line[line.find(key)? + key.len()..];
    let end = rest.find(|c: char| !c.is_ascii_digit())?;
    rest[..end].parse().ok()
}

/// Cajas (x, y) de los objetos `Platform_Floating_*/Platform` de una linea del av.
fn floating_boxes(line: &str) -> Vec<(f32, f32)> {
    let mut out = Vec::new();
    let mut rest = line;
    while let Some(p) = rest.find("\"o\":\"Platform_Floating_") {
        rest = &rest[p + 5..];
        let name_end = rest.find('"').unwrap_or(0);
        if !rest[..name_end].ends_with("/Platform") {
            continue;
        }
        let Some(b) = rest.find("\"b\":[") else { break };
        let nums = &rest[b + 5..];
        let Some(e) = nums.find(']') else { break };
        let mut it = nums[..e].split(',').map(|v| v.trim().parse::<f32>());
        if let (Some(Ok(x)), Some(Ok(y))) = (it.next(), it.next()) {
            out.push((x, y));
        }
    }
    out
}

pub(super) fn preroll_from_av(trace_path: &Path, meta: &TraceMeta, state: &mut GameState) {
    if meta.level_id != LEVEL_FOREST {
        return;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else {
        return;
    };
    let mut samples: Vec<(u32, Vec<(f32, f32)>)> = Vec::new();
    for line in text.lines() {
        let Some(f) = json_u32(line, "\"f\":") else { continue };
        if f > 30 {
            break;
        }
        let b = floating_boxes(line);
        if !b.is_empty() {
            samples.push((f, b));
        }
    }
    if samples.is_empty() {
        return;
    }
    let dt = 0.016_666_669_f32;
    let max_f = samples.iter().map(|s| s.0).max().unwrap_or(0);
    // GameState es POD (repr(C), sin Drop): copia bit a bit para probar cada adelanto.
    let copy = |s: &GameState| unsafe { core::ptr::read(s) };
    // Start() cae a mitad de un cuadro de la carga: el adelanto es n cuadros + una fraccion (primer paso corto).
    // Cada pingpong_cr se ajusta por separado: en los extremos el modelo de giro (yield del final del tween)
    // podria diferir y no debe arrastrar a las demas plataformas.
    let preroll = |s: &mut GameState, i: usize, n: u32, frac: f32| {
        if frac > 0.0 {
            crate::levels::forest::preroll_mover(s, i, 1, dt * frac);
        }
        crate::levels::forest::preroll_mover(s, i, n, dt);
    };
    for i in 0..crate::levels::forest::N_MOVERS {
        let mut best = (f32::MAX, 0u32, 0.0f32);
        for n in 0..300u32 {
            for k in 0..20u32 {
                let frac = k as f32 / 20.0;
                let mut s = copy(state);
                preroll(&mut s, i, n, frac);
                let mut err = 0.0f32;
                for f in 0..=max_f {
                    if let Some((_, boxes)) = samples.iter().find(|x| x.0 == f) {
                        let (cx, cy) = crate::levels::forest::mover_centers(&s)[i];
                        let d = boxes.iter().map(|b| (b.0 - cx).abs().max((b.1 - cy).abs())).fold(f32::MAX, f32::min);
                        err = err.max(d);
                    }
                    crate::levels::forest::preroll_mover(&mut s, i, 1, dt);
                }
                if err < best.0 {
                    best = (err, n, frac);
                }
            }
        }
        // `best` deja la plataforma como la ve el FixedUpdate de la fila 0; el primer tick corre antes su paso de
        // Update (game::step_platforms en before_player), asi que se adelanta uno menos.
        if best.1 > 0 {
            preroll(state, i, best.1 - 1, best.2);
        }
    }
}

/// Jitter maximo por cuadro del arrastre de una plataforma: 200 px/s con deltaTime de render entre ~0.0163 y
/// ~0.0172 s (134733 f515-f520: 3.298 a 3.376 px contra 3.333 del paso fijo; al saltar, 0.25 px).
const DRAG_JITTER_MAX: f32 = 0.5;

/// Si el jugador era hijo de una plataforma movil al empezar el cuadro (el arrastre corre en el Update previo,
/// game::step_platforms), su posicion se alinea con Steam y la plataforma se corre lo mismo (misma fase).
pub(super) fn absorb_drag_jitter(state: &mut GameState, row: &TraceRow, parent: Option<usize>) {
    let Some(i) = parent else { return };
    let dx = row.x - state.x;
    let mut dy = row.y - state.y;
    if dx.abs() > DRAG_JITTER_MAX {
        return;
    }
    // PlatformingLevelPlatformSag: el easeOutBounce del hundimiento es mucho mas empinado que el pingpong (50 px/s):
    // el jitter de su Time.deltaTime pasa de 0.5 px (135433 f5715-5719, Platform_Floating con sag 10). Ese jitter
    // se le da al tween del hundimiento; el resto, a la plataforma.
    if let Some(rest) = crate::levels::forest::nudge_sag(state, dy, DRAG_JITTER_MAX) {
        dy = rest;
    } else if dy.abs() > DRAG_JITTER_MAX {
        return;
    }
    state.x = row.x;
    state.y = row.y;
    crate::levels::forest::nudge_mover(state, i, dx, dy);
}

/// LevelPit cuelga de la camara y tiembla con `_shakeAdd` (UnityEngine.Random, irreproducible): el cuadro del
/// knock-up arranca desde la altura del pozo de Steam (135433 f4571: golpe en 4544, temblor de 20 px; el pozo
/// estaba 0.46 px mas abajo que en Rust). Solo se absorbe la diferencia de ese cuadro, hasta la mitad del temblor.
pub(super) fn absorb_pit_shake(state: &mut GameState, row: &TraceRow, pits_before: u16) {
    if crate::levels::forest::pit_hits(state) == pits_before {
        return;
    }
    let dy = row.y - state.y;
    if dy.abs() <= state.shake_amount * 0.5 + 0.01 && (row.x - state.x).abs() < 0.05 {
        state.y = row.y;
    }
}

pub(super) fn parent_before(state: &GameState) -> Option<usize> {
    if state.level_id == LEVEL_FOREST { crate::levels::forest::parent_mover(state) } else { None }
}

/// Cajas de `Platform_Floating_*/Platform` por cuadro del av (cada 6 cuadros aprox.).
pub(super) type AvMovers = std::collections::HashMap<u32, Vec<(f32, f32)>>;

pub(super) fn load_av_movers(trace_path: &Path, meta: &TraceMeta) -> AvMovers {
    let mut out = AvMovers::new();
    if meta.level_id != LEVEL_FOREST {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else {
        return out;
    };
    for line in text.lines() {
        let Some(f) = json_u32(line, "\"f\":") else { continue };
        let b = floating_boxes(line);
        if !b.is_empty() {
            out.insert(f, b);
        }
    }
    out
}

/// Desfase maximo que se corrige de una vez (en 33 s Platform_Floating_002 se corre ~6 px: 134914 f1983).
const DRIFT_MAX: f32 = 12.0;

/// pingpong_cr avanza con el deltaTime de render: en tramos largos la fase se corre. Despues del tick de la fila f
/// las plataformas de Rust estan como las graba el av en f (Update f-1); donde hay caja grabada y la plataforma
/// va libre (sin el jugador encima), se alinea con Steam.
pub(super) fn absorb_mover_drift(av: &AvMovers, state: &mut GameState, row: &TraceRow) {
    let Some(boxes) = av.get(&row.frame) else { return };
    let parent = crate::levels::forest::parent_mover(state);
    let centers = crate::levels::forest::mover_centers(state);
    for (i, &(cx, cy)) in centers.iter().enumerate() {
        if Some(i) == parent || cx.is_nan() {
            continue;
        }
        let near = boxes
            .iter()
            .map(|b| (b.0 - cx, b.1 - cy))
            .min_by(|a, b| a.0.abs().max(a.1.abs()).partial_cmp(&b.0.abs().max(b.1.abs())).unwrap());
        if let Some((dx, dy)) = near
            && dx.abs().max(dy.abs()) <= DRIFT_MAX
        {
            crate::levels::forest::nudge_mover(state, i, dx, dy);
        }
    }
}
