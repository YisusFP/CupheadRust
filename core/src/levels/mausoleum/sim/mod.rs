//! Simulacion de Mausoleum I (MausoleumLevel.cs + MausoleumLevelGhostBase + MausoleumLevelSineGhost).
use super::consts::*;
use crate::levels::common::rand_int;
use crate::math::{atan2f, cosf, sinf, sqrtf};
use crate::types::*;
mod update;
pub use self::update::update;

pub const MAX_GHOSTS: usize = 24;

#[derive(Clone, Copy, Default)]
pub struct Ghost {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub norm_x: f32,
    pub norm_y: f32,
    pub sine_angle: f32,
    pub anim_t: f32,
    pub kind: u8,
    pub flip_y: bool,
    pub active: bool,
    #[allow(dead_code)]
    pub counts: bool,
}

#[derive(Clone, Copy)]
pub struct MausoleumGame {
    pub rng: u32,
    pub sfx: u32,
    pub wave: u8,
    pub spawn_counter: u8,
    pub delay_main_idx: u8,
    pub delay_idx: u8,
    pub spawn_main_idx: u8,
    pub spawn_idx: u8,
    pub type_main_idx: u8,
    pub type_idx: u8,
    pub repeat_rem: u8,
    pub repeat_kind: u8,
    pub repeat_counts: bool,
    pub repeat_t: f32,
    pub delay_t: f32,
    pub won: bool,
    pub urn_hit: bool,
    pub no_chalice: bool,
    pub chalice_state: u8,
    pub chalice_page: u8,
    pub chalice_t: f32,
    pub chalice_x: f32,
    pub chalice_y: f32,
    pub urn_shake_t: f32,
    pub urn_shake_kind: u8,
    pub help_sign_t: f32,
    pub ghosts: [Ghost; MAX_GHOSTS],
}

const _: () = assert!(core::mem::size_of::<MausoleumGame>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<MausoleumGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut MausoleumGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut MausoleumGame) }
}

pub fn game_ref(state: &GameState) -> &MausoleumGame {
    unsafe { &*(state.level_data.as_ptr() as *const MausoleumGame) }
}

fn pick_wave_indices(g: &mut MausoleumGame) {
    let (dn, sn, tn) = match g.wave {
        0 => (W1_DELAYS.len(), W1_SPAWNS.len(), W1_TYPES.len()),
        1 => (W2_DELAYS.len(), W2_SPAWNS.len(), W2_TYPES.len()),
        _ => (W3_DELAYS.len(), W3_SPAWNS.len(), W3_TYPES.len()),
    };
    g.delay_main_idx = rand_int(&mut g.rng, 0, dn as i32) as u8;
    g.spawn_main_idx = rand_int(&mut g.rng, 0, sn as i32) as u8;
    g.type_main_idx = rand_int(&mut g.rng, 0, tn as i32) as u8;
    let d_len = delay_list(g).split(',').count();
    let s_len = spawn_list(g).split(',').count();
    let t_len = type_list(g).split(',').count();
    g.delay_idx = rand_int(&mut g.rng, 0, d_len as i32) as u8;
    g.spawn_idx = rand_int(&mut g.rng, 0, s_len as i32) as u8;
    g.type_idx = rand_int(&mut g.rng, 0, t_len as i32) as u8;
}

fn delay_list(g: &MausoleumGame) -> &'static str {
    match g.wave {
        0 => W1_DELAYS[g.delay_main_idx as usize % W1_DELAYS.len()],
        1 => W2_DELAYS[g.delay_main_idx as usize % W2_DELAYS.len()],
        _ => W3_DELAYS[g.delay_main_idx as usize % W3_DELAYS.len()],
    }
}

fn spawn_list(g: &MausoleumGame) -> &'static str {
    match g.wave {
        0 => W1_SPAWNS[g.spawn_main_idx as usize % W1_SPAWNS.len()],
        1 => W2_SPAWNS[g.spawn_main_idx as usize % W2_SPAWNS.len()],
        _ => W3_SPAWNS[g.spawn_main_idx as usize % W3_SPAWNS.len()],
    }
}

fn type_list(g: &MausoleumGame) -> &'static str {
    match g.wave {
        0 => W1_TYPES[g.type_main_idx as usize % W1_TYPES.len()],
        1 => W2_TYPES[g.type_main_idx as usize % W2_TYPES.len()],
        _ => W3_TYPES[g.type_main_idx as usize % W3_TYPES.len()],
    }
}

fn parse_f32_simple(s: &str) -> f32 {
    s.trim().parse::<f32>().unwrap_or(1.2)
}

fn spawn_ghost(g: &mut MausoleumGame, kind: u8, counts: bool) {
    let sp_str = spawn_list(g);
    let mut sp_parts = sp_str.split(',');
    let pos_num: usize = sp_parts.nth(g.spawn_idx as usize).and_then(|s| s.trim().parse().ok()).unwrap_or(1);
    let idx = if pos_num < 6 { pos_num.saturating_sub(1) } else { pos_num.saturating_sub(2) }.min(7);
    let (sx, sy) = SPAWN_POSITIONS[idx];

    let dx = URN_POS.0 - sx;
    let dy = URN_POS.1 - sy;
    let angle = atan2f(dy, dx);
    let (ca, sa) = (cosf(angle), sinf(angle));
    let speed = if kind == KIND_SINE { SINE_SPEED } else { REG_SPEED };

    // CalculateSin() de MausoleumLevelSineGhost.cs
    let dir_half_x = ca * 0.5;
    let dir_half_y = sa * 0.5;
    let denom = dir_half_y - sy;
    let (nx, ny) = if denom.abs() > 1e-4 {
        let slope = -(dir_half_x - sx) / denom;
        let p2x = dir_half_x + 1.0;
        let p2y = slope * p2x + (dir_half_y - slope * dir_half_x);
        let vx = p2x - dir_half_x;
        let vy = p2y - dir_half_y;
        let len = sqrtf(vx * vx + vy * vy).max(1e-4);
        (vx / len, vy / len)
    } else {
        (-sa, ca)
    };

    if counts {
        g.spawn_counter = g.spawn_counter.saturating_add(1);
    }
    for slot in &mut g.ghosts {
        if !slot.active {
            *slot = Ghost {
                x: sx,
                y: sy,
                vx: ca * speed,
                vy: sa * speed,
                norm_x: nx,
                norm_y: ny,
                sine_angle: 0.0,
                anim_t: 0.0,
                kind,
                flip_y: sx > 0.0,
                active: true,
                counts,
            };
            break;
        }
    }

    let s_len = sp_str.split(',').count();
    if (g.spawn_idx as usize) + 1 < s_len {
        g.spawn_idx += 1;
    } else {
        let sn = match g.wave {
            0 => W1_SPAWNS.len(),
            1 => W2_SPAWNS.len(),
            _ => W3_SPAWNS.len(),
        };
        g.spawn_main_idx = ((g.spawn_main_idx as usize + 1) % sn) as u8;
        g.spawn_idx = 0;
    }
}

pub fn init(state: &mut GameState) {
    let mut g = MausoleumGame {
        rng: if (state.rng ^ 0x4D41_5553) != 0 { state.rng ^ 0x4D41_5553 } else { 0x4D41_5553 },
        sfx: 0,
        wave: 0,
        spawn_counter: 0,
        delay_main_idx: 0,
        delay_idx: 0,
        spawn_main_idx: 0,
        spawn_idx: 0,
        type_main_idx: 0,
        type_idx: 0,
        repeat_rem: 0,
        repeat_kind: KIND_REGULAR,
        repeat_counts: true,
        repeat_t: 0.0,
        delay_t: 0.0,
        won: false,
        urn_hit: false,
        no_chalice: false,
        chalice_state: CHALICE_STATE_NONE,
        chalice_page: 0,
        chalice_t: 0.0,
        chalice_x: URN_POS.0,
        chalice_y: URN_POS.1,
        urn_shake_t: 0.0,
        urn_shake_kind: 0,
        help_sign_t: 0.0,
        ghosts: [Ghost::default(); MAX_GHOSTS],
    };
    pick_wave_indices(&mut g);
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut MausoleumGame, g) };
    state.ground_y = super::consts::GROUND_Y;
    state.x = SPAWN_P1.0;
    state.y = SPAWN_P1.1;
    state.grounded = true;
    state.cam_x = 0.0;
}

fn ease_in_out_sine(t: f32) -> f32 {
    -0.5 * (cosf(core::f32::consts::PI * t.clamp(0.0, 1.0)) - 1.0)
}

pub fn confirm_dialogue(state: &mut GameState) {
    let g = game(state);
    if !g.won || g.chalice_state != CHALICE_STATE_DIALOGUE {
        return;
    }
    if g.chalice_page < 4 {
        g.chalice_page += 1;
    } else if g.chalice_page == 4 {
        g.chalice_state = CHALICE_STATE_MAGIC_BURST;
        g.chalice_t = 0.0;
        g.sfx |= MAUS_SFX_POWER_UP;
    } else {
        g.chalice_state = CHALICE_STATE_DONE;
        state.level_won = true;
        state.sfx_flags |= SFX_KNOCKOUT;
    }
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    let px = state.x;
    let g = game(state);
    if g.won || g.urn_hit {
        return false;
    }
    let mut hit_pos = None;
    for gh in &mut g.ghosts {
        if !gh.active {
            continue;
        }
        let (ox, oy, hw, hh) = if gh.kind == KIND_SINE {
            (SINE_PARRY_OFF_X, SINE_PARRY_OFF_Y, SINE_PARRY_HW, SINE_PARRY_HH)
        } else {
            (REG_PARRY_OFF_X, REG_PARRY_OFF_Y, REG_PARRY_HW, REG_PARRY_HH)
        };
        if crate::levels::common::circle_box(px, player_cy, PARRY_RADIUS, gh.x + ox, gh.y + oy, hw, hh) {
            gh.active = false;
            hit_pos = Some((gh.x, gh.y));
            break;
        }
    }
    let Some((cx, cy)) = hit_pos else {
        return false;
    };
    // MausoleumLevelGhostBase: ParryMeterMultiplier = 0 (no suma barra de super ni SFX de poder)
    let saved_meter = state.super_meter;
    crate::levels::common::do_parry(state, cx, cy);
    state.super_meter = saved_meter;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    true
}

pub fn platforms_before_player(state: &mut GameState) {
    let falling = state.y_norm >= 0.0 && !state.grounded;
    let on_mid = state.grounded && state.ground_y > MID_PLAT_Y - 1.0;
    if (falling
        && (state.x - MID_PLAT_X).abs() <= MID_PLAT_HW
        && state.y >= MID_PLAT_Y - 20.0
        && state.y <= MID_PLAT_Y + 28.0)
        || (on_mid && (state.x - MID_PLAT_X).abs() <= MID_PLAT_HW)
    {
        state.ground_y = MID_PLAT_Y;
    } else {
        state.ground_y = super::consts::GROUND_Y;
        if on_mid {
            state.grounded = false;
        }
    }
}
