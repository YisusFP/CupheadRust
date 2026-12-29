//! Simulacion de los mausoleos (MausoleumLevel.cs, MausoleumLevelGhostBase y sus fantasmas).
use super::consts::*;
use super::props::{ISLE1, ISLE2, ISLE3, Props, Wave};
use crate::levels::common::{MovingPlatform, Rider, rand_int};
use crate::math::cosf;
use crate::types::*;
mod ghosts;
mod update;
pub use self::ghosts::{Ghost, Hat, MAX_GHOSTS, MAX_HATS};
use self::ghosts::{drop_hat, split_big};
pub use self::update::{timeline, update};

#[derive(Clone, Copy)]
pub struct MausoleumGame {
    pub rng: u32,
    pub sfx: u32,
    /// Sonidos pedidos fuera de update (parry, dialogo): salen en el cuadro siguiente.
    pub sfx_next: u32,
    /// Isla del mausoleo (1 a 3): elige sus `Props`.
    pub isle: u8,
    pub wave: u8,
    pub spawn_counter: u8,
    pub delay_main_idx: u8,
    pub delay_idx: u8,
    pub spawn_main_idx: u8,
    pub spawn_idx: u8,
    pub type_main_idx: u8,
    pub type_idx: u8,
    /// Cuantos han salido ya de un `R2` a medias; 0 si no hay ninguno.
    pub repeat: u8,
    /// Grupos que ya salieron en total: es lo que avanza la barra de la tarjeta de derrota (timeline.DealDamage).
    pub groups: u8,
    /// Segundos hasta la proxima aparicion o, con todos fuera, hasta la proxima revision.
    pub next_t: f32,
    pub won: bool,
    pub urn_hit: bool,
    pub no_chalice: bool,
    /// Charla del caliz: mausoleos ganados antes de este (CHALICE_TALKS).
    pub talk: u8,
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
    /// Lo que la plataforma acaba de bajar los pies del jugador para dejarlos en su borde.
    pub settled: f32,
    pub ghosts: [Ghost; MAX_GHOSTS],
    pub hats: [Hat; MAX_HATS],
}

impl MausoleumGame {
    pub fn props(&self) -> &'static Props {
        props_of(self.isle)
    }

    fn list(&self) -> &'static Wave {
        &self.props().waves[(self.wave as usize).min(2)]
    }
}

fn props_of(isle: u8) -> &'static Props {
    match isle {
        2 => &ISLE2,
        3 => &ISLE3,
        _ => &ISLE1,
    }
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
    let w = g.list();
    g.delay_main_idx = rand_int(&mut g.rng, 0, w.delays.len() as i32) as u8;
    g.spawn_main_idx = rand_int(&mut g.rng, 0, w.spawns.len() as i32) as u8;
    g.type_main_idx = rand_int(&mut g.rng, 0, w.types.len() as i32) as u8;
    let d_len = delay_list(g).split(',').count();
    let (route, times) = spawn_list(g);
    let s_len = route.split(',').count() * times as usize;
    let t_len = type_list(g).split(',').count();
    g.delay_idx = rand_int(&mut g.rng, 0, d_len as i32) as u8;
    g.spawn_idx = rand_int(&mut g.rng, 0, s_len as i32) as u8;
    g.type_idx = rand_int(&mut g.rng, 0, t_len as i32) as u8;
}

fn delay_list(g: &MausoleumGame) -> &'static str {
    let l = g.list().delays;
    l[g.delay_main_idx as usize % l.len()]
}

fn spawn_list(g: &MausoleumGame) -> (&'static str, u8) {
    let l = g.list().spawns;
    l[g.spawn_main_idx as usize % l.len()]
}

fn type_list(g: &MausoleumGame) -> &'static str {
    let l = g.list().types;
    l[g.type_main_idx as usize % l.len()]
}

fn parse_f32_simple(s: &str) -> f32 {
    s.trim().parse::<f32>().unwrap_or(1.2)
}

fn spawn_ghost(g: &mut MausoleumGame, kind: u8, counts: bool) {
    let route = spawn_list(g).0;
    let at = g.spawn_idx as usize % route.split(',').count();
    let pos_num: usize = route.split(',').nth(at).and_then(|s| s.trim().parse().ok()).unwrap_or(1);
    // Los sitios 2 y 8 son solo del fantasma con retardo, que ninguna lista usa.
    let idx = if pos_num < 6 { pos_num.saturating_sub(1) } else { pos_num.saturating_sub(2) }.min(7);
    let ccw = kind == KIND_CIRCLE && rand_int(&mut g.rng, 0, 2) == 1;
    let mut ghost = Ghost::at(SPAWN_POSITIONS[idx], kind, g.props(), ccw);
    if kind == KIND_REGULAR {
        ghost.variant = rand_int(&mut g.rng, 0, 2) as u8;
    }
    if counts {
        g.spawn_counter = g.spawn_counter.saturating_add(1);
    }
    if let Some(slot) = g.ghosts.iter_mut().find(|s| !s.active) {
        *slot = ghost;
    }
}

/// Pasa al siguiente sitio del recorrido.
fn next_spawn_pos(g: &mut MausoleumGame) {
    let (route, times) = spawn_list(g);
    if (g.spawn_idx as usize) + 1 < route.split(',').count() * times as usize {
        g.spawn_idx += 1;
    } else {
        g.spawn_main_idx = ((g.spawn_main_idx as usize + 1) % g.list().spawns.len()) as u8;
        g.spawn_idx = 0;
    }
}

pub fn init(state: &mut GameState) {
    let isle = match state.level_id {
        LEVEL_MAUSOLEUM_2 => 2,
        LEVEL_MAUSOLEUM_3 => 3,
        _ => 1,
    };
    let chalice = props_of(isle).chalice;
    let mut g = MausoleumGame {
        rng: if (state.rng ^ 0x4D41_5553) != 0 { state.rng ^ 0x4D41_5553 } else { 0x4D41_5553 },
        sfx: 0,
        sfx_next: 0,
        isle,
        wave: 0,
        spawn_counter: 0,
        delay_main_idx: 0,
        delay_idx: 0,
        spawn_main_idx: 0,
        spawn_idx: 0,
        type_main_idx: 0,
        type_idx: 0,
        repeat: 0,
        groups: 0,
        next_t: 1.5 / 60.0, // main_pattern_cr: un `yield null` y sale el primero.
        won: false,
        urn_hit: false,
        no_chalice: false,
        talk: 0,
        chalice_state: CHALICE_STATE_NONE,
        chalice_page: 0,
        chalice_t: 0.0,
        chalice_x: chalice.0,
        chalice_y: chalice.1,
        walk: 0,
        talking: false,
        page_lock: 0.0,
        power_t: -1.0,
        urn_shake_t: 0.0,
        urn_shake_kind: 0,
        help_sign_t: 0.0,
        rider: Rider::NONE,
        settled: 0.0,
        ghosts: [Ghost::default(); MAX_GHOSTS],
        hats: [Hat::default(); MAX_HATS],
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
    let (pages, gift) = CHALICE_TALKS[(g.talk as usize).min(2)];
    if g.chalice_page + 1 < pages {
        g.chalice_page += 1;
        g.page_lock = PAGE_LOCK;
        g.sfx_next |= MAUS_SFX_SPEECH;
        if g.chalice_page == gift {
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
    // AbstractParryEffect.hit_cr: si un parry toca a varios saltan chispas en todos, pero solo muere el primero. En las
    // cuatro veces que pasa en Steam es el de mas abajo (114639 f3644; 114752 f1556, f2156 y f3095).
    let mut sparks = [None; MAX_GHOSTS];
    let mut lowest: Option<usize> = None;
    for (i, gh) in g.ghosts.iter().enumerate().filter(|(_, gh)| gh.active) {
        let at = gh.at_physics();
        if at.touches(px, player_cy, PARRY_RADIUS) {
            sparks[i] = Some((at.x, at.y));
            if lowest.is_none_or(|k| gh.y < g.ghosts[k].y) {
                lowest = Some(i);
            }
        }
    }
    let Some(first) = lowest else {
        return false;
    };
    let gh = &mut g.ghosts[first];
    *gh = gh.at_physics();
    gh.active = false;
    let ghost = *gh;
    let (cx, cy) = (ghost.x, ghost.y);
    match ghost.kind {
        KIND_REGULAR | KIND_SMALL => g.sfx_next |= MAUS_SFX_GHOST_DEATH,
        KIND_CIRCLE => g.sfx_next |= MAUS_SFX_CIRCLE_DEATH,
        KIND_BIG => split_big(g, &ghost),
        _ => drop_hat(g, cx, cy),
    }
    // MausoleumLevelGhostBase: ParryMeterMultiplier = 0 (no suma barra de super ni SFX de poder)
    let saved_meter = state.super_meter;
    crate::levels::common::do_parry(state, cx, cy);
    for (x, y) in sparks.iter().enumerate().filter(|(i, _)| *i != first).filter_map(|(_, s)| *s) {
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
    }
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
    let (standing, y) = (state.grounded, state.y);
    rider.before_player(state, 1, super::consts::GROUND_Y, middle);
    let settled = y - state.y;
    let g = game(state);
    g.rider = rider;
    if standing {
        g.settled = settled;
    }
}

pub(super) fn platforms_after_player(state: &mut GameState) {
    let settled = core::mem::take(&mut game(state).settled);
    if !state.grounded {
        // Salto en el cuadro siguiente a caer: LeaveGround corre antes de que Move() baje los pies al borde, asi que
        // sale desde donde aterrizo (Steam 221426 f997).
        state.y += settled;
    }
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
