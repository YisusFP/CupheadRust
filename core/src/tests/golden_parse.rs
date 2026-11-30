//! Arnes Golden Master: metadatos, filas y lectura de las trazas CSV, y estado inicial de cada traza.
use super::super::*;

/// Muestra por fila para auditorias: (frame, collider de la luna en Rust, b_box de Steam,
/// golpes del super de Rust a la jefa hasta esa fila).
pub(super) type AuditSample = (u32, Option<(f32, f32, f32)>, Option<BossBox>, u16);

#[derive(Clone, Copy)]
pub(super) struct TraceMeta {
    pub(super) level_id: u8,
    pub(super) seed: u32,
    pub(super) start_x: Option<f32>,
    pub(super) start_y: Option<f32>,
    pub(super) start_target_x: Option<f32>,
    pub(super) start_target_y: Option<f32>,
    pub(super) ground_y: Option<f32>,
    pub(super) start_hp: Option<i32>,
    pub(super) super_meter: Option<f32>,
    pub(super) eps: f32,
    pub(super) check_boss: bool,
    pub(super) check_facing: bool,
    pub(super) check_hitboxes: bool,
}

impl Default for TraceMeta {
    fn default() -> Self {
        Self {
            level_id: LEVEL_VEGGIES,
            seed: 0x1234_5678,
            start_x: None,
            start_y: None,
            start_target_x: None,
            start_target_y: None,
            ground_y: None,
            start_hp: None,
            super_meter: None,
            eps: 0.05,
            check_boss: false,
            check_facing: false,
            check_hitboxes: false,
        }
    }
}

#[derive(Clone, Copy)]
pub(super) struct PlayerBox {
    pub(super) enabled: bool,
    pub(super) cx: f32,
    pub(super) cy: f32,
    pub(super) hw: f32,
    pub(super) hh: f32,
}

pub(super) type BossBox = Option<(f32, f32, f32, f32)>;

pub(super) struct TraceRow {
    pub(super) frame: u32,
    pub(super) dt: f32,
    pub(super) input: InputState,
    pub(super) x: f32,
    pub(super) y: f32,
    pub(super) grounded: Option<bool>,
    pub(super) facing: Option<i8>,
    pub(super) hp: Option<i32>,
    pub(super) boss_hp: Option<f32>,
    pub(super) parry_hit: bool,
    pub(super) paused: bool,
    pub(super) shrunk: Option<bool>,
    pub(super) p_box: Option<PlayerBox>,
    pub(super) b_box: Option<BossBox>,
    pub(super) super_meter: Option<f32>,
}

fn parse_level_id(name: &str) -> Result<u8, String> {
    match name.trim().to_ascii_lowercase().as_str() {
        "veggies" => Ok(LEVEL_VEGGIES),
        "devil" => Ok(LEVEL_DEVIL),
        "slime" => Ok(LEVEL_SLIME),
        "frogs" => Ok(LEVEL_FROGS),
        "flower" => Ok(LEVEL_FLOWER),
        "blimp" | "flying_blimp" => Ok(LEVEL_BLIMP),
        other => Err(format!("nivel desconocido en metadata: '{other}'")),
    }
}

fn parse_u32_auto(raw: &str) -> Result<u32, String> {
    let s = raw.trim();
    if let Some(hex) = s.strip_prefix("0x").or_else(|| s.strip_prefix("0X")) {
        u32::from_str_radix(hex, 16).map_err(|e| format!("seed hex invalido '{s}': {e}"))
    } else {
        s.parse::<u32>().map_err(|e| format!("seed invalido '{s}': {e}"))
    }
}

fn parse_bool01(raw: &str) -> Result<bool, String> {
    match raw.trim() {
        "1" | "true" | "TRUE" => Ok(true),
        "0" | "false" | "FALSE" => Ok(false),
        other => Err(format!("booleano invalido '{other}'")),
    }
}

fn parse_opt<T, F>(raw: &str, f: F) -> Result<Option<T>, String>
where
    F: FnOnce(&str) -> Result<T, String>,
{
    let s = raw.trim();
    if s.is_empty() || s == "-" { Ok(None) } else { f(s).map(Some) }
}

fn parse_player_box(raw: &str) -> Result<PlayerBox, String> {
    let p: Vec<&str> = raw.trim().split(';').collect();
    if p.len() != 5 {
        return Err(format!("p_box invalido '{raw}'"));
    }
    let pf = |i: usize| p[i].trim().parse::<f32>().map_err(|e| format!("p_box[{i}]: {e}"));
    Ok(PlayerBox { enabled: parse_bool01(p[0])?, cx: pf(1)?, cy: pf(2)?, hw: pf(3)?, hh: pf(4)? })
}

fn parse_boss_box(raw: &str) -> Result<BossBox, String> {
    let s = raw.trim();
    if s == "off" {
        return Ok(None);
    }
    let p: Vec<&str> = s.split(';').collect();
    if p.len() != 4 {
        return Err(format!("b_box invalido '{raw}'"));
    }
    let pf = |i: usize| p[i].trim().parse::<f32>().map_err(|e| format!("b_box[{i}]: {e}"));
    Ok(Some((pf(0)?, pf(1)?, pf(2)?, pf(3)?)))
}

pub(super) fn parse_trace(csv: &str) -> Result<(TraceMeta, Vec<TraceRow>), String> {
    let mut meta = TraceMeta::default();
    let mut rows = Vec::new();
    let mut saw_header = false;

    for (line_idx, raw_line) in csv.lines().enumerate() {
        let line = raw_line.trim();
        if line.is_empty() {
            continue;
        }
        if let Some(comment) = line.strip_prefix('#') {
            if let Some((k, v)) = comment.split_once('=') {
                let key = k.trim();
                let val = v.trim();
                match key {
                    "level" => meta.level_id = parse_level_id(val)?,
                    "seed" => meta.seed = parse_u32_auto(val)?,
                    "start_x" => meta.start_x = Some(val.parse::<f32>().map_err(|e| e.to_string())?),
                    "start_y" => meta.start_y = Some(val.parse::<f32>().map_err(|e| e.to_string())?),
                    "start_target_x" => meta.start_target_x = Some(val.parse::<f32>().map_err(|e| e.to_string())?),
                    "start_target_y" => meta.start_target_y = Some(val.parse::<f32>().map_err(|e| e.to_string())?),
                    "ground_y" => meta.ground_y = Some(val.parse::<f32>().map_err(|e| e.to_string())?),
                    "start_hp" => meta.start_hp = Some(val.parse::<i32>().map_err(|e| e.to_string())?),
                    "super_meter" => meta.super_meter = Some(val.parse::<f32>().map_err(|e| e.to_string())?),
                    "eps" => meta.eps = val.parse::<f32>().map_err(|e| e.to_string())?,
                    "check_boss" => meta.check_boss = parse_bool01(val)?,
                    "facing_source" => meta.check_facing = val == "motor",
                    "check_hitboxes" => meta.check_hitboxes = parse_bool01(val)?,
                    _ => {}
                }
            }
            continue;
        }
        if !saw_header {
            if line.starts_with("frame,") {
                saw_header = true;
                continue;
            }
            return Err(format!("linea {}: esperaba encabezado CSV 'frame,...'", line_idx + 1));
        }

        let cols: Vec<&str> = line.split(',').collect();
        if cols.len() < 17 {
            return Err(format!("linea {}: esperaba 17 columnas, obtuvo {}", line_idx + 1, cols.len()));
        }
        let parse_f = |i: usize| cols[i].trim().parse::<f32>().map_err(|e| format!("col {i}: {e}"));
        let parse_i8 = |i: usize| cols[i].trim().parse::<i8>().map_err(|e| format!("col {i}: {e}"));

        rows.push(TraceRow {
            frame: cols[0].trim().parse::<u32>().map_err(|e| format!("col 0: {e}"))?,
            dt: parse_f(1)?,
            input: InputState {
                move_x: parse_i8(2)?,
                move_y: parse_i8(3)?,
                jump_pressed: parse_bool01(cols[4])?,
                jump_held: parse_bool01(cols[5])?,
                dash_pressed: parse_bool01(cols[6])?,
                dash_held: parse_bool01(cols[7])?,
                lock_held: parse_bool01(cols[8])?,
                shoot_held: parse_bool01(cols[9])?,
                ex_pressed: parse_bool01(cols[10])?,
            },
            x: parse_f(11)?,
            y: parse_f(12)?,
            grounded: parse_opt(cols[13], parse_bool01)?,
            facing: parse_opt(cols[14], |s| s.parse::<i8>().map_err(|e| e.to_string()))?,
            hp: parse_opt(cols[15], |s| s.parse::<i32>().map_err(|e| e.to_string()))?,
            boss_hp: parse_opt(cols[16], |s| s.parse::<f32>().map_err(|e| e.to_string()))?,
            parry_hit: if cols.len() >= 18 { parse_bool01(cols[17])? } else { false },
            paused: if cols.len() >= 19 { parse_bool01(cols[18])? } else { false },
            shrunk: if cols.len() >= 20 { parse_opt(cols[19], parse_bool01)? } else { None },
            p_box: if cols.len() >= 21 { parse_opt(cols[20], parse_player_box)? } else { None },
            b_box: if cols.len() >= 22 { parse_opt(cols[21], parse_boss_box)? } else { None },
            super_meter: if cols.len() >= 23 {
                parse_opt(cols[22], |s| s.parse::<f32>().map_err(|e| e.to_string()))?
            } else {
                None
            },
        });
    }

    if rows.is_empty() {
        return Err("traza sin filas de frames".to_string());
    }
    Ok((meta, rows))
}

pub(super) fn init_state_for_trace(meta: &TraceMeta) -> GameState {
    let mut state = MaybeUninit::<GameState>::uninit();
    match meta.level_id {
        LEVEL_DEVIL => crate::game_init_devil(state.as_mut_ptr(), meta.seed),
        LEVEL_SLIME => crate::game_init_slime(state.as_mut_ptr(), meta.seed),
        LEVEL_FROGS => crate::game_init_frogs(state.as_mut_ptr(), meta.seed),
        LEVEL_FLOWER => crate::game_init_flower(state.as_mut_ptr(), meta.seed),
        LEVEL_BLIMP => crate::game_init_blimp(state.as_mut_ptr(), meta.seed),
        _ => crate::game_init(state.as_mut_ptr(), meta.seed),
    }
    let mut state = unsafe { state.assume_init() };
    state.intro_state = INTRO_STATE_FIGHT;
    state.intro_timer = 0.0;

    if let Some(gy) = meta.ground_y {
        state.ground_y = gy;
    }
    if let Some(hp) = meta.start_hp {
        state.hp = hp;
        if meta.level_id == LEVEL_BLIMP {
            crate::levels::blimp::game(&mut state).plane.status.health = hp;
        }
    }
    if let Some(sm) = meta.super_meter {
        state.super_meter = sm;
    }
    if let Some(sx) = meta.start_x {
        state.x = sx;
    }
    if let Some(sy) = meta.start_y {
        state.y = sy;
    }
    if meta.level_id == LEVEL_BLIMP {
        // Las trazas de Steam empiezan en Level.Started; blimpLady.LevelInit (intro_cr) corrio desde
        // FlyingBlimpLevel.Start, LADY_LEAD s antes.
        let lead = (crate::levels::blimp::LADY_LEAD * 60.0).round() as u32;
        crate::levels::blimp::preroll_lady(&mut state, lead);
        let g = crate::levels::blimp::game(&mut state);
        if let Some(sx) = meta.start_x {
            g.plane.motor.x = sx;
            g.plane.motor.target_x = sx;
        }
        if let Some(sy) = meta.start_y {
            g.plane.motor.y = sy;
            g.plane.motor.target_y = sy;
        }
        if let Some(tx) = meta.start_target_x {
            g.plane.motor.target_x = tx;
        }
        if let Some(ty) = meta.start_target_y {
            g.plane.motor.target_y = ty;
        }
    }
    state
}
