//! Estado del nivel en `level_data`: init, cuadro del nivel (enemigos, salida, monedas, camara), LevelPit y
//! consultas que usan el resto del core.

use super::camera::{self, Cam};
use super::enemies::Enemies;
use super::geom::circle_hits_box;
use super::gravity::{self, Spawned};
use super::motor::{self, Ray, Rays};
use super::scene_gen::*;
use crate::math::sqrtf;
use crate::types::*;

/// PlatformingLevelExit activado: el jugador camina solo.
pub const EXIT_WALKING: u8 = 1;
/// OnWinCompleteEvent.
pub const EXIT_DONE: u8 = 2;
const PIT_KNOCK_UP: f32 = -1.5 * 1.3;
/// LevelPit.PLATFORMING_LEVEL_CAMERA_OFFSET_Y.
const PIT_DEPTH: f32 = 500.0;
const COIN_RANGE: f32 = 100.0;
/// Reloj de lo que aun no se ha tocado.
pub const IDLE: f32 = 1.0e6;
const WIN_SCREEN_T: f32 = 3.425;
/// CupheadLevelCamera.AUTOSCROLL_SPEED.
const AUTOSCROLL_SPEED: f32 = 200.0;

#[derive(Clone, Copy)]
pub struct Terrain {
    pub cam: Cam,
    pub rays: Rays,
    pub marks: Spawned,
    /// CupheadLevelCamera.autoScrolling (paredes grandes).
    pub autoscroll: bool,
    /// La corrutina de la pared ya vio el umbral: la camara da un ultimo paso antes de quedar fija.
    pub stop_scroll: bool,
    pub reversed: bool,
    pub flip_pending: bool,
    pub able_to_land: bool,
    /// bit (grupo - 1) = collider activo.
    pub groups_on: u8,
    pub ignore_col: i16,
    pub ignore_t: f32,
    /// Fuerza Ground de los MovingFloor tocados en el paso de fisica anterior (OnCollisionPlayer Stay).
    pub floor_v: f32,
    /// Grounded en el Move anterior: la fuerza Ground entra en el segundo paso tras aterrizar (Steam
    /// platforming_level_2_2 220056 f3527 y f3928-3929).
    pub was_grounded: bool,
    pub knock_t: f32,
    pub prev_x: f32,
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub exit_t: f32,
    pub pit_hits: u16,
    pub pacifist_run: bool,
    /// Segundos desde el ultimo parry de cada interruptor (IDLE si nunca): enfriamiento y animacion.
    pub switch_t: [f32; SWITCHES.len()],
    /// Lo mismo desde que se recogio cada moneda.
    pub coin_t: [f32; COINS.len()],
}

#[derive(Clone, Copy)]
pub struct Funhouse {
    pub terrain: Terrain,
    pub en: Enemies,
}

const _: () = assert!(core::mem::size_of::<Funhouse>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<Funhouse>() <= 8);
const _: () = assert!(COINS.len() <= 8);

impl core::ops::Deref for Funhouse {
    type Target = Terrain;
    fn deref(&self) -> &Terrain {
        &self.terrain
    }
}
impl core::ops::DerefMut for Funhouse {
    fn deref_mut(&mut self) -> &mut Terrain {
        &mut self.terrain
    }
}

pub fn game(state: &mut GameState) -> &mut Funhouse {
    // SAFETY: `level_data` es [u64; LEVEL_WORDS]; tamano y alineacion comprobados arriba.
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut Funhouse) }
}
pub fn game_ref(state: &GameState) -> &Funhouse {
    // SAFETY: igual que `game`.
    unsafe { &*(state.level_data.as_ptr() as *const Funhouse) }
}

pub fn init(state: &mut GameState) {
    let terrain = Terrain {
        cam: camera::init(),
        rays: Rays::NONE,
        marks: Spawned::default(),
        autoscroll: false,
        stop_scroll: false,
        reversed: false,
        flip_pending: false,
        able_to_land: false,
        // todo activo salvo los DeadBlockage (grupos 4 y 8)
        groups_on: 0b0111_0111,
        ignore_col: -1,
        ignore_t: 0.0,
        floor_v: 0.0,
        was_grounded: false,
        knock_t: -1.0,
        prev_x: SPAWN_P1.0,
        coins: 0,
        coin_events: 0,
        exit_state: 0,
        exit_t: 0.0,
        pit_hits: 0,
        pacifist_run: true,
        switch_t: [IDLE; SWITCHES.len()],
        coin_t: [IDLE; COINS.len()],
    };
    let g = Funhouse { terrain, en: super::enemies::init(state.rng) };
    // SAFETY: ver `game`.
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut Funhouse, g) };
    state.x = SPAWN_P1.0;
    state.y = SPAWN_P1.1;
    state.grounded = false;
    let r = motor::raycasts(game_ref(state), state.x, state.y);
    game(state).rays = r;
    if !r.down.able {
        state.grounded = true;
        state.y = r.down.pos;
    }
    state.ground_y = r.down.pos;
    state.cam_x = game_ref(state).cam.x;
    state.enemy.alive = false;
    state.enemy.hp = 0.0;
    state.enemy.max_hp = 1.0;
}

/// player.center en mundo.
pub fn player_center(state: &GameState) -> (f32, f32) {
    let (cy, _, _) = player_collider_box(state.y, state.p_collider);
    let cy = if game_ref(state).reversed { 2.0 * state.y - cy } else { cy };
    (state.x, cy)
}

pub fn gravity_reversed(state: &GameState) -> bool {
    game_ref(state).reversed
}

/// LevelPit.FixedUpdate: hijo de la camara (y -+ 500), revisa la y del cuadro anterior.
pub fn check_pit(state: &mut GameState) {
    if state.hp <= 0 || state.level_won {
        return;
    }
    // con la gravedad invertida el foso es el de arriba, a la misma distancia de la camara
    let g = game_ref(state);
    let bottom = camera::pit_y(&g.cam);
    let (y, inside) = if g.reversed {
        let y = bottom + 2.0 * PIT_DEPTH - PIT_EXTRA_OFFSET;
        (y, state.y >= y)
    } else {
        let y = bottom + PIT_EXTRA_OFFSET;
        (y, state.y <= y)
    };
    if !inside {
        return;
    }
    game(state).pit_hits += 1;
    if state.invuln_timer <= 0.0 {
        crate::combat::apply_player_hit(state, 0);
        if state.hp <= 0 {
            return;
        }
    }
    crate::weapons::loadout::ws(state).hard_exit_parry = true;
    state.y = y;
    state.hit_stun_timer = 0.0;
    state.dash_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.parry_timer = if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_PENDING {
        crate::combat::PARRY_HIT_CLEAR_ARMED
    } else {
        0.0
    };
    motor::leave_ground(state, false);
    state.y_norm = PIT_KNOCK_UP * PIT_FORCE_MULT;
    state.air_dash_used = false;
    state.parry_ready = true;
    game(state).knock_t = 0.0;
}

/// Parry de un interruptor de gravedad (ParrySwitch: sin meter ni parries_count).
pub fn try_switch(state: &mut GameState, cy: f32) -> bool {
    let x = state.x;
    let Some(i) = gravity::switch_at(&game_ref(state).switch_t, x, cy, PARRY_RADIUS) else { return false };
    let (meter, parries) = (state.super_meter, state.parries_count);
    let whetstone = crate::weapons::loadout::ws(state).whetstone_used;
    let (sx, sy) = (SWITCHES[i].0, SWITCHES[i].1);
    crate::levels::common::do_parry(state, sx, sy);
    state.super_meter = meter;
    state.parries_count = parries;
    crate::weapons::loadout::ws(state).whetstone_used = whetstone;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    let g = game(state);
    g.switch_t[i] = 0.0;
    g.flip_pending = true;
    true
}

fn update_exit(state: &mut GameState, dt: f32) {
    let cx = state.x;
    let alive = state.hp > 0;
    let g = game(state);
    let mut won = false;
    match g.exit_state {
        0 => {
            if alive && cx > EXIT_X {
                g.exit_state = EXIT_WALKING;
                g.exit_t = 0.0;
                g.cam.right_wall_extra = 100.0;
            }
        }
        EXIT_WALKING => {
            g.exit_t += dt;
            if cx > EXIT_X + EXIT_DISTANCE || g.exit_t >= EXIT_WAIT {
                g.exit_state = EXIT_DONE;
                won = true;
            }
        }
        _ => g.exit_t += dt,
    }
    if won {
        state.level_won = true;
        state.win_timer = WIN_SCREEN_T;
    }
}

fn update_coins(state: &mut GameState) {
    let (px, py) = player_center(state);
    let g = game(state);
    g.coin_events = 0;
    for (i, &(x, y)) in COINS.iter().enumerate() {
        let bit = 1u8 << i;
        if g.coins & bit == 0 && sqrtf((x - px) * (x - px) + (y - py) * (y - py)) < COIN_RANGE {
            g.coins |= bit;
            g.coin_events |= bit;
            g.coin_t[i] = 0.0;
        }
    }
}

/// CupheadLevelCamera.Update: sigue al jugador por el path o avanza sola (autoScrolling).
fn update_camera(state: &mut GameState, dt: f32) {
    let c = player_center(state);
    let g = game(state);
    if g.autoscroll {
        let to = camera::closest_point((g.cam.x, g.cam.y), (g.cam.x + 500.0, g.cam.y), true, false);
        let (dx, dy) = (to.0 - g.cam.x, to.1 - g.cam.y);
        let d = sqrtf(dx * dx + dy * dy);
        let step = AUTOSCROLL_SPEED * dt;
        let k = if d <= step { 1.0 } else { step / d };
        g.cam.pit_cam_y = g.cam.y;
        g.cam.x += dx * k;
        g.cam.y += dy * k;
        if g.stop_scroll {
            (g.stop_scroll, g.autoscroll, g.cam.locked) = (false, false, true);
        }
    } else {
        camera::update(&mut g.cam, c, dt);
    }
    state.cam_x = game_ref(state).cam.x;
}

/// Cuadro del nivel (despues del jugador).
pub fn update(state: &mut GameState, dt: f32) {
    let g = game(state);
    for t in g.terrain.switch_t.iter_mut().chain(g.terrain.coin_t.iter_mut()) {
        *t = (*t + dt).min(IDLE);
    }
    super::enemies::update(state, dt);
    update_exit(state, dt);
    update_coins(state);
    update_camera(state, dt);
}

pub fn camera_pos(state: &GameState) -> (f32, f32) {
    let c = &game_ref(state).cam;
    (c.x, c.y)
}

pub fn camera_target(state: &GameState) -> f32 {
    camera_pos(state).0
}

pub fn exit_elapsed(state: &GameState) -> f32 {
    let g = game_ref(state);
    if g.exit_state >= EXIT_WALKING { g.exit_t } else { -1.0 }
}

pub fn exit_state(state: &GameState) -> u8 {
    game_ref(state).exit_state
}

pub fn set_saved_coins(state: &mut GameState, bits: u8) {
    game(state).coins = bits;
}

pub fn coins(state: &GameState) -> (u8, u8) {
    let g = game_ref(state);
    (g.coins, g.coin_events)
}

pub fn is_pacifist(state: &GameState) -> bool {
    game_ref(state).pacifist_run
}

pub fn clear_sfx(state: &mut GameState) {
    game(state).en.sfx = 0;
}

pub fn parent_scale(_: &GameState) -> (f32, f32) {
    (1.0, 1.0)
}

pub fn projectile_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    let c = &game_ref(state).cam;
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (camera::HALF_W, camera::ORTHO);
    x >= cx - hw - pad.0 && x < cx + hw + pad.0 && y >= cy - hh - pad.1 && y < cy + hh + pad.2
}

/// Walls, Ceiling y Ground; las LevelPlatform de un sentido no cuentan.
pub fn projectile_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    (0..motor::COL_END).any(|i| {
        let c = motor::world_col(g, i);
        !c.platform && motor::enabled(g, i) && circle_hits_box(&c, 0.0, 0.0, x, y, r)
    })
}

/// Level.timeline: avance del jugador proyectado sobre CAMERA_PATH (como forest/game).
pub fn death_progress(state: &GameState) -> f32 {
    let p = player_center(state);
    let mut total = 0.0f32;
    let mut cum = [0.0f32; CAMERA_PATH.len()];
    for i in 1..CAMERA_PATH.len() {
        let (a, b) = (CAMERA_PATH[i - 1], CAMERA_PATH[i]);
        total += crate::math::sqrtf((b.0 - a.0) * (b.0 - a.0) + (b.1 - a.1) * (b.1 - a.1));
        cum[i] = total;
    }
    let mut best = f32::MAX;
    let mut out = 0.0f32;
    for i in 0..CAMERA_PATH.len() - 1 {
        let (a, b) = (CAMERA_PATH[i], CAMERA_PATH[i + 1]);
        let seg = (b.0 - a.0, b.1 - a.1);
        let len = cum[i + 1] - cum[i];
        // VectorPath.GetClosestNormalizedPoint: no evaluar divisiones por cero en
        // la FPU de PSP. El filtro de no finitos ya descartaba esos candidatos.
        for (delta, span) in [(p.0 - a.0, seg.0), (p.1 - a.1, seg.1)] {
            if span == 0.0 {
                continue;
            }
            let t = delta / span;
            if !t.is_finite() {
                continue;
            }
            let tc = t.clamp(0.0, 1.0);
            let z = (a.0 + seg.0 * tc, a.1 + seg.1 * tc);
            let d = crate::math::sqrtf((p.0 - z.0) * (p.0 - z.0) + (p.1 - z.1) * (p.1 - z.1));
            if d <= best {
                best = d;
                out = (cum[i] + len * tc) / total;
            }
        }
    }
    out.clamp(0.0, 1.0)
}

/// Reinicia los rayos (arnes y pruebas que recolocan al jugador).
pub fn reset_rays(state: &mut GameState) {
    let g = game(state);
    g.rays = Rays { left: Ray::NONE, right: Ray::NONE, up: Ray::NONE, down: Ray::NONE };
}
