//! Arnes Golden Master de Cagney Carnation (`flower`):
//! - Sincroniza el reloj inicial de las plataformas (`Time.deltaTime` durante el fade de carga)
//!   leyendo `Platforms/Flower_Platform_C` del frame 0 de `<traza>_av.jsonl`.
use super::super::*;
use super::parse::{TraceMeta, TraceRow};
use std::path::Path;

/// Lee la altura real de las 3 plataformas (`Flower_Platform_{B,C,A}/Propeller`) en los primeros
/// cuadros de `<traza>_av.jsonl` y busca cuantos cuadros pasaron desde `Start()` (FlowerLevelPlatform)
/// hasta el cuadro 0 de la traza, usando el mismo modelo de coroutines que el juego.
/// `start`: fila donde empieza el tramo (0, o la fila de un reintento dentro de la misma grabacion).
pub(super) fn preroll_from_av(trace_path: &Path, meta: &TraceMeta, state: &mut GameState, start: u32) {
    if meta.level_id != LEVEL_FLOWER {
        return;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let av_path = trace_path.with_file_name(format!("{stem}_av.jsonl"));
    let Ok(text) = std::fs::read_to_string(&av_path) else {
        return;
    };
    const NAMES: [&str; 3] =
        ["Flower_Platform_B/Propeller", "Flower_Platform_C/Propeller", "Flower_Platform_A/Propeller"];
    // (cuadro, plataforma, y) de los primeros cuadros, antes de que el jugador pueda pisar una
    let mut samples: Vec<(u32, usize, f32)> = Vec::new();
    for line in text.lines() {
        let Some(f) = json_u32(line, "\"f\":") else { continue };
        if f < start {
            continue;
        }
        if f > start + 20 {
            break;
        }
        for (k, name) in NAMES.iter().enumerate() {
            if let Some(y) = sprite_y(line, name) {
                samples.push((f - start, k, y));
            }
        }
    }
    if samples.is_empty() {
        // Sin sprites grabados tras el reintento: cada intento arranca el mismo tiempo despues de Start()
        // (~210 cuadros en todas las grabaciones), asi que se usa el ajuste del inicio de la grabacion.
        if start > 0 {
            preroll_from_av(trace_path, meta, state, 0);
        }
        return;
    }
    let dt = 0.016_666_669_f32; // Time.deltaTime grabado (0.0166666694)
    let max_f = samples.iter().map(|s| s.0).max().unwrap_or(0);
    let mut best = (f32::MAX, 0u32);
    for n in 0..1200u32 {
        let mut p = crate::levels::flower::plats_init();
        for _ in 0..n {
            crate::levels::flower::plats_step(&mut p, -1, dt);
        }
        let mut err = 0.0f32;
        for f in 0..=max_f {
            for s in samples.iter().filter(|s| s.0 == f) {
                err = err.max((p[s.1].y - s.2).abs());
            }
            crate::levels::flower::plats_step(&mut p, -1, dt);
        }
        if err < best.0 {
            best = (err, n);
        }
    }
    crate::levels::flower::preroll_plats(state, best.1, dt);
}

/// Alturas reales de las plataformas por cuadro (`Flower_Platform_{B,C,A}/Propeller` en `_av.jsonl`).
pub(super) type AvPlats = std::collections::HashMap<u32, [Option<f32>; 3]>;

pub(super) fn load_av_plats(trace_path: &Path, meta: &TraceMeta) -> AvPlats {
    let mut out = AvPlats::new();
    if meta.level_id != LEVEL_FLOWER {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else {
        return out;
    };
    const NAMES: [&str; 3] =
        ["Flower_Platform_B/Propeller", "Flower_Platform_C/Propeller", "Flower_Platform_A/Propeller"];
    for line in text.lines() {
        let Some(f) = json_u32(line, "\"f\":") else { continue };
        let ys = NAMES.map(|n| sprite_y(line, n));
        if ys.iter().any(Option::is_some) {
            out.insert(f, ys);
        }
    }
    out
}

/// goTo_cr avanza con el deltaTime de Update (render), no con el paso fijo: en tramos largos la fase se corre
/// ~1 px cada 1000 cuadros (220716: B -13.69 contra -13.17 en 3600). Donde hay altura grabada y la plataforma
/// va libre (sin el jugador), se alinea su fase con la de Steam.
pub(super) fn absorb_plat_drift(av: &AvPlats, state: &mut GameState, row: &TraceRow) {
    if let Some(ys) = av.get(&row.frame) {
        for (i, y) in ys.iter().enumerate() {
            if let Some(y) = y {
                crate::levels::flower::sync_plat_y(state, i, *y, row.dt);
            }
        }
    }
}

fn json_u32(line: &str, key: &str) -> Option<u32> {
    let rest = &line[line.find(key)? + key.len()..];
    let end = rest.find(|c: char| !c.is_ascii_digit())?;
    rest[..end].parse().ok()
}

fn sprite_y(line: &str, name: &str) -> Option<f32> {
    let key = format!("\"o\":\"{name}\"");
    let rest = &line[line.find(&key)?..];
    let nums = &rest[rest.find("\"b\":[")? + 5..];
    let mut parts = nums[..nums.find(']')?].split(',');
    parts.next()?;
    parts.next()?.trim().parse().ok()
}

/// Con check_boss=0 la vida del jefe no se compara: se sincroniza con Steam para que el final de la pelea
/// (KO, fase 2, cambios de estado por vida) caiga en el mismo cuadro y el jugador se pueda validar hasta el final.
pub(super) fn sync_boss_hp(meta: &TraceMeta, state: &mut GameState, row: &TraceRow) {
    if meta.level_id != LEVEL_FLOWER || meta.check_boss {
        return;
    }
    if let Some(b) = row.boss_hp {
        crate::levels::flower::set_boss_hp(state, b);
    }
}

/// Absorbe el jitter de `Time.deltaTime` (~1 px) mientras Cuphead esta parado sobre una plataforma
/// o en el cuadro exacto en que salta desde ella (platforms_before_player fija y al inicio del cuadro).
/// Primer paso maximo de fall_cr (easeOutSine hasta YFall con la duracion acortada).
const PLAT_FALL_STEP_MAX: f32 = 10.5;

pub(super) fn absorb_plat_jitter(meta: &TraceMeta, state: &mut GameState, row: &TraceRow, was_on_plat: bool) {
    if meta.level_id != LEVEL_FLOWER {
        return;
    }
    let on_plat =
        state.grounded && row.grounded == Some(true) && state.ground_y > crate::levels::flower::GROUND_Y + 1.0;
    let jumped_from_plat = was_on_plat && !state.grounded && row.grounded == Some(false);
    // Al saltar desde una plataforma que empieza a hundirse, el primer paso de fall_cr (que corre en Update y
    // arrastra al jugador hijo antes del FixedUpdate del salto) llega a ~10 px cuando la plataforma esta a media
    // bajada: duracion (1 - y/YDown)*0.13 s y recorrido hasta YFall (220716 f6363: 8.25 px).
    let lim = if jumped_from_plat { PLAT_FALL_STEP_MAX } else { 8.0 };
    if (on_plat || jumped_from_plat) && (state.y - row.y).abs() <= lim {
        state.y = row.y;
    }
}

pub(super) fn on_plat_now(state: &GameState) -> bool {
    state.level_id == LEVEL_FLOWER && state.grounded && state.ground_y > crate::levels::flower::GROUND_Y + 1.0
}
