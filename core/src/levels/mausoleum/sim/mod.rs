//! Simulacion de Mausoleum I (MausoleumLevel.cs + MausoleumLevelGhostBase + MausoleumLevelSineGhost).
use super::consts::*;
use crate::levels::common::{MovingPlatform, Rider, rand_int};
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
    /// Giro del transform (rad): BasicProjectile apunta el sprite y su collider hacia la urna.
    pub angle: f32,
    pub kind: u8,
    /// MausoleumLevelRegularGhost.IsA: dos dibujos distintos para el mismo fantasma.
    pub variant: u8,
    pub flip_y: bool,
    pub active: bool,
}

impl Ghost {
    pub fn at((x, y): (f32, f32), kind: u8) -> Self {
        let angle = atan2f(URN_POS.1 - y, URN_POS.0 - x);
        let (ca, sa) = (cosf(angle), sinf(angle));
        let speed = if kind == KIND_SINE { SINE_SPEED } else { REG_SPEED };
        // CalculateSin() de MausoleumLevelSineGhost.cs
        let (hx, hy) = (ca * 0.5, sa * 0.5);
        let denom = hy - y;
        let (norm_x, norm_y) = if denom.abs() > 1e-4 {
            let slope = -(hx - x) / denom;
            let len = sqrtf(1.0 + slope * slope);
            (1.0 / len, slope / len)
        } else {
            (-sa, ca)
        };
        let mut g = Ghost {
            x,
            y,
            vx: ca * speed,
            vy: sa * speed,
            norm_x,
            norm_y,
            sine_angle: 0.0,
            anim_t: 0.0,
            angle,
            kind,
            variant: 0,
            flip_y: x > 0.0,
            active: true,
        };
        if kind == KIND_SINE {
            g.fly(1.0 / 60.0); // move_cr da su primer paso en Start.
        }
        g
    }

    pub fn fly(&mut self, dt: f32) {
        if self.kind == KIND_SINE {
            self.sine_angle += SINE_WAVE_SPEED * dt;
            let wave = sinf(self.sine_angle + SINE_WAVE_AMOUNT) * (SINE_WAVE_AMOUNT * 0.5);
            self.x += self.norm_x * wave;
            self.y += self.norm_y * wave;
        }
        self.x += self.vx * dt;
        self.y += self.vy * dt;
    }

    /// Circulo del parry contra el BoxCollider2D, que gira con el sprite.
    fn touches(&self, px: f32, py: f32, r: f32) -> bool {
        let (ox, oy, hw, hh) = if self.kind == KIND_SINE {
            (SINE_PARRY_OFF_X, SINE_PARRY_OFF_Y, SINE_PARRY_HW, SINE_PARRY_HH)
        } else {
            (REG_PARRY_OFF_X, REG_PARRY_OFF_Y, REG_PARRY_HW, REG_PARRY_HH)
        };
        let (c, s) = (cosf(self.angle), sinf(self.angle));
        let (dx, dy) = (px - self.x, py - self.y);
        crate::levels::common::circle_box(dx * c + dy * s, dy * c - dx * s, r, ox, oy, hw, hh)
    }
}

#[derive(Clone, Copy)]
pub struct MausoleumGame {
    pub rng: u32,
    pub sfx: u32,
    /// Sonidos pedidos fuera de update (parry, dialogo): salen en el cuadro siguiente.
    pub sfx_next: u32,
    pub wave: u8,
    pub spawn_counter: u8,
    pub delay_main_idx: u8,
    pub delay_idx: u8,
    pub spawn_main_idx: u8,
    pub spawn_idx: u8,
    pub type_main_idx: u8,
    pub type_idx: u8,
    /// Segundos hasta la proxima aparicion o, con todos fuera, hasta la proxima revision.
    pub next_t: f32,
    pub won: bool,
    pub urn_hit: bool,
    pub no_chalice: bool,
    pub chalice_state: u8,
    pub chalice_page: u8,
    pub chalice_t: f32,
    pub chalice_x: f32,
    pub chalice_y: f32,
    /// Sentido en que camina el jugador hacia el caliz (MoveToX_cr); 0 = ya llego.
    pub walk: i8,
    /// La burbuja esta en pantalla.
    pub talking: bool,
    /// Tiempo durante el que el boton no pasa de pagina.
    pub page_lock: f32,
    /// Animacion Power_Up del jugador (< 0: no corre).
    pub power_t: f32,
    pub urn_shake_t: f32,
    pub urn_shake_kind: u8,
    pub help_sign_t: f32,
    pub rider: Rider,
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
    let pos_num: usize = sp_str.split(',').nth(g.spawn_idx as usize).and_then(|s| s.trim().parse().ok()).unwrap_or(1);
    let idx = if pos_num < 6 { pos_num.saturating_sub(1) } else { pos_num.saturating_sub(2) }.min(7);
    let mut ghost = Ghost::at(SPAWN_POSITIONS[idx], kind);
    if kind == KIND_REGULAR {
        ghost.variant = rand_int(&mut g.rng, 0, 2) as u8;
    }
    if counts {
        g.spawn_counter = g.spawn_counter.saturating_add(1);
    }
    if let Some(slot) = g.ghosts.iter_mut().find(|s| !s.active) {
        *slot = ghost;
    }

    if (g.spawn_idx as usize) + 1 < sp_str.split(',').count() {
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
        sfx_next: 0,
        wave: 0,
        spawn_counter: 0,
        delay_main_idx: 0,
        delay_idx: 0,
        spawn_main_idx: 0,
        spawn_idx: 0,
        type_main_idx: 0,
        type_idx: 0,
        next_t: 1.5 / 60.0, // main_pattern_cr: un `yield null` y sale el primero.
        won: false,
        urn_hit: false,
        no_chalice: false,
        chalice_state: CHALICE_STATE_NONE,
        chalice_page: 0,
        chalice_t: 0.0,
        chalice_x: CHALICE_POS.0,
        chalice_y: CHALICE_POS.1,
        walk: 0,
        talking: false,
        page_lock: 0.0,
        power_t: -1.0,
        urn_shake_t: 0.0,
        urn_shake_kind: 0,
        help_sign_t: 0.0,
        rider: Rider::NONE,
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

/// SpeechBubble.Update: el boton pasa de pagina si la burbuja ya termino de salir.
pub fn confirm_dialogue(state: &mut GameState) {
    let g = game(state);
    if !g.won || !g.talking || g.page_lock > 0.0 {
        return;
    }
    if g.chalice_page + 1 < CHALICE_PAGES {
        g.chalice_page += 1;
        g.page_lock = PAGE_LOCK;
        g.sfx_next |= MAUS_SFX_SPEECH;
        if g.chalice_page == CHALICE_GIFT_PAGE {
            // PowerUpGiven + Wait 2: el caliz lanza la magia con esta misma pagina en pantalla.
            g.page_lock = POWER_UP_LOCK;
            g.chalice_state = CHALICE_STATE_MAGIC_BURST;
            g.chalice_t = 0.0;
        }
    } else {
        g.talking = false;
        g.chalice_state = CHALICE_STATE_DONE;
        g.chalice_t = 0.0;
    }
}

/// Lo que el jugador puede hacer tras ganar: moverse sin disparar hasta que habla el caliz, caminar hacia el y escuchar.
pub fn player_input(state: &GameState, input: &InputState) -> InputState {
    let g = game_ref(state);
    let mut inp = *input;
    if !g.won {
        return inp;
    }
    inp.shoot_held = false;
    inp.ex_pressed = false;
    // El boton que cierra el dialogo no hace saltar (Steam 210114 f3999).
    if g.chalice_state == CHALICE_STATE_DONE && g.chalice_t == 0.0 {
        return NO_INPUT;
    }
    if !g.no_chalice && g.walk != WALK_NEXT && (g.walk != 0 || g.talking || g.chalice_state == CHALICE_STATE_DIALOGUE) {
        inp = InputState { move_x: g.walk, ..NO_INPUT };
    }
    inp
}

/// El jugador empieza a caminar en el cuadro siguiente.
const WALK_NEXT: i8 = 2;

const NO_INPUT: InputState = InputState {
    move_x: 0,
    jump_pressed: false,
    jump_held: false,
    dash_pressed: false,
    move_y: 0,
    lock_held: false,
    shoot_held: false,
    ex_pressed: false,
    dash_held: false,
};

pub fn camera_target(state: &GameState) -> f32 {
    (state.x / LEVEL_HALF_W).clamp(-1.0, 1.0) * CAM_SPAN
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
    let Some(gh) = g.ghosts.iter_mut().find(|gh| gh.active && gh.touches(px, player_cy, PARRY_RADIUS)) else {
        return false;
    };
    gh.active = false;
    let (cx, cy) = (gh.x, gh.y);
    if gh.kind == KIND_REGULAR {
        g.sfx_next |= MAUS_SFX_GHOST_DEATH;
    }
    // MausoleumLevelGhostBase: ParryMeterMultiplier = 0 (no suma barra de super ni SFX de poder)
    let saved_meter = state.super_meter;
    crate::levels::common::do_parry(state, cx, cy);
    state.super_meter = saved_meter;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    true
}

/// MiddlePlatform: un solo sentido y se atraviesa con abajo + salto (LevelPlatform.canFallThrough).
fn middle(_: usize) -> Option<MovingPlatform> {
    Some(MovingPlatform::new(MID_PLAT_X, MID_PLAT_Y, MID_PLAT_HW))
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut rider = game(state).rider;
    rider.before_player(state, 1, super::consts::GROUND_Y, middle);
    game(state).rider = rider;
}

pub(super) fn platforms_after_player(state: &mut GameState) {
    let mut rider = game(state).rider;
    rider.after_player(state, 1, super::consts::GROUND_Y, middle);
    game(state).rider = rider;
}

pub fn can_drop_through(state: &GameState) -> bool {
    game_ref(state).rider.can_drop_through(state, 1, middle)
}

pub fn drop_through(state: &mut GameState) {
    let mut rider = game(state).rider;
    rider.drop_through(state, 1, super::consts::GROUND_Y);
    game(state).rider = rider;
}
