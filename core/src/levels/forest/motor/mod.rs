//! LevelPlayerMotor en un nivel de plataformas: HandleRaycasts, OnGrounded, LeaveGround, OnHitCeiling,
//! la parte de Move() que frena contra paredes y ClampToBounds. El resto del motor (andar, saltar,
//! dash, EX) sigue en player.rs; aqui solo se cambia el suelo plano por la geometria del nivel.
use super::camera;
use super::game::{ForestGame, game, game_ref};
use super::geom::{CEIL, Col, Dir, GROUND, WALL, scene_cast};
use super::movers::{N_COLS, col_offset};
use super::scene_gen::{COLLIDERS, LEVEL_BOTTOM, LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;
mod after;
pub(crate) mod candidates;
pub use self::after::after_player;
use self::after::*;

/// LevelPlayerColliderManager.@default: centro (0, 62), tamano (50, 105).
pub const DEFAULT_CY: f32 = 62.0;
pub const DEFAULT_W: f32 = 50.0;
pub const DEFAULT_H: f32 = 105.0;
/// LevelPlayerMotor: RAY_DISTANCE (paredes y techo) y distancia del cast al suelo.
const RAY_DISTANCE: f32 = 2000.0;
const DOWN_DISTANCE: f32 = 1000.0;
/// MAX_GROUNDED_FALL_DISTANCE.
const MAX_GROUNDED_FALL: f32 = 30.0;
/// Properties.platformIgnoreTime.
pub const PLATFORM_IGNORE_TIME: f32 = 1.0;

/// Indices de colliders que no salen de la escena.
pub const COL_CAM_LEFT: i16 = N_COLS as i16;
pub const COL_CAM_RIGHT: i16 = N_COLS as i16 + 1;
pub const COL_LEVEL_GROUND: i16 = N_COLS as i16 + 2;

/// DirectionManager.Hit.
#[derive(Clone, Copy, Debug)]
pub struct Ray {
    pub able: bool,
    /// Coordenada del contacto en el eje del cast (x en paredes, y en suelo/techo).
    pub pos: f32,
    pub col: i16,
    pub distance: f32,
}

impl Ray {
    pub const NONE: Ray = Ray { able: true, pos: 0.0, col: -1, distance: -1.0 };
}

#[derive(Clone, Copy, Debug)]
pub struct Rays {
    pub left: Ray,
    pub right: Ray,
    pub up: Ray,
    pub down: Ray,
}

impl Rays {
    pub const NONE: Rays = Rays { left: Ray::NONE, right: Ray::NONE, up: Ray::NONE, down: Ray::NONE };
}

/// Level_Ground de Level.CreateColliders (10000x400 girado 180, en (centro x, -bottom - 200)).
fn level_ground() -> Col {
    Col {
        kind: GROUND,
        platform: false,
        fall_through: false,
        cx: (LEVEL_LEFT + LEVEL_RIGHT) * 0.5,
        cy: LEVEL_BOTTOM - 200.0,
        hw: 5000.0,
        hh: 200.0,
        rot: 180.0,
        sx: 1.0,
        mover: -1,
        sag: 0.0,
    }
}

/// Collider `i` (incluidos los de camara y nivel) y su desplazamiento actual.
pub fn collider(g: &super::game::Terrain, i: i16) -> (Col, f32, f32) {
    if i == COL_CAM_LEFT || i == COL_CAM_RIGHT {
        let w = camera::walls(&g.cam);
        return (w[(i - COL_CAM_LEFT) as usize], 0.0, 0.0);
    }
    if i == COL_LEVEL_GROUND {
        return (level_ground(), 0.0, 0.0);
    }
    let c = COLLIDERS[i as usize];
    let sag = if c.sag != 0.0 { g.sag_y(i) } else { 0.0 };
    let (dx, dy) = col_offset(&c, &g.movers, sag);
    (c, dx, dy)
}

/// Primer contacto de un BoxCast contra la capa `kind`.
fn first_hit(g: &ForestGame, kind: u8, d: Dir, o: (f32, f32), half_lat: f32) -> Option<(f32, f32, i16)> {
    let mut best: Option<(f32, f32, i16)> = None;
    let mut nearest = f32::INFINITY.to_bits();
    for i in candidates::cast(kind, d, o.0, half_lat, RAY_DISTANCE) {
        let (c, dx, dy) = collider(g, i);
        if c.kind != kind || !g.col_enabled(i) {
            continue;
        }
        if let Some(h) = scene_cast(i, &c, dx, dy, d, o, half_lat, 0.5, RAY_DISTANCE) {
            if super::geom::nearer(h.distance, &mut nearest) {
                best = Some((h.point, h.distance, i));
            }
        }
    }
    best
}

/// HandleRaycasts(): rellena el DirectionManager con la posicion actual del transform (`x`, `y` = pies).
pub fn raycasts(g: &ForestGame, x: f32, y: f32) -> Rays {
    let mut r = Rays::NONE;
    let center = (x, y + DEFAULT_CY);
    // RaycastObstacle(left/right, BoxCast(1 x DefaultHeight)) y (up, BoxCast(DefaultWidth x 1))
    if let Some((p, _, i)) = first_hit(g, WALL, Dir::Left, center, DEFAULT_H * 0.5) {
        let dist = (center.0 - p).abs();
        r.left = Ray { able: dist >= DEFAULT_W * 0.5, pos: p, col: i, distance: dist };
    }
    if let Some((p, _, i)) = first_hit(g, WALL, Dir::Right, center, DEFAULT_H * 0.5) {
        let dist = (center.0 - p).abs();
        r.right = Ray { able: dist >= DEFAULT_W * 0.5, pos: p, col: i, distance: dist };
    }
    if let Some((p, _, i)) = first_hit(g, CEIL, Dir::Up, center, DEFAULT_W * 0.5) {
        let dist = (center.1 - p).abs();
        r.up = Ray { able: dist >= DEFAULT_H * 0.5, pos: p, col: i, distance: dist };
    }
    // BoxCastNonAlloc hacia abajo desde DefaultCenter + (0, DefaultHeight); resultados por distancia.
    let origin = (x, center.1 + DEFAULT_H);
    let mut hits: [(f32, f32, i16); 24] = [(0.0, 0.0, -1); 24];
    let mut n = 0usize;
    for i in candidates::cast(GROUND, Dir::Down, x, DEFAULT_W * 0.5, DOWN_DISTANCE) {
        let (c, dx, dy) = collider(g, i);
        if c.kind != GROUND || !g.col_enabled(i) {
            continue;
        }
        if let Some(h) = scene_cast(i, &c, dx, dy, Dir::Down, origin, DEFAULT_W * 0.5, 0.5, DOWN_DISTANCE) {
            if n < hits.len() {
                hits[n] = (h.point, h.distance, i);
                n += 1;
            }
        }
    }
    // Insercion estable sin heap. Los empates conservan el orden de los colliders.
    for i in 1..n {
        let mut j = i;
        while j > 0 && hits[j - 1].1 > hits[j].1 {
            hits.swap(j - 1, j);
            j -= 1;
        }
    }
    r.down.pos = -10000.0;
    for &(p, _, i) in hits.iter().take(n) {
        if p > r.down.pos && p <= 20.0 + y {
            let dist = (y - p).abs();
            r.down.pos = p;
            r.down.col = i;
            r.down.distance = dist;
            if dist < 20.0 {
                r.down.able = false;
            }
        }
    }
    r
}

/// El collider tiene LevelPlatform (el jugador queda como hijo y la plataforma lo arrastra).
pub fn is_platform(i: i16) -> bool {
    i >= 0 && (i as usize) < N_COLS && COLLIDERS[i as usize].platform
}

/// Antes de player.rs: suelo para el snap de Move(), entradas de la caida por plataforma y del knock-up.
pub fn before_player(state: &mut GameState, input: &InputState, dt: f32) -> InputState {
    let g = game(state);
    g.sx_world = g.sx_pending;
    g.look_x = input.move_x;
    if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_ARMED && state.hit_stun_timer <= 0.0 {
        // segundo velocityManager.Clear() de parryHit_cr tras el knock-up del pozo (ver game::check_pit)
        state.y_norm = 0.0;
        state.parry_timer = 0.0;
    }
    // Update del cuadro anterior: corrutinas de plataformas y arrastre del hijo (ver game::step_platforms).
    super::game::step_platforms(state, dt);
    // AbstractCupheadGameCamera.Move(): transform = _position + _shakeAdd (LateUpdate del cuadro anterior). LevelPit
    // y las paredes son hijos de la camara: tiemblan con ella.
    let (sx, sy) = (state.shake_x, state.shake_y);
    game(state).cam.shake = (sx, sy);
    super::game::check_pit_before_player(state);
    let mut inp = *input;
    let x0 = state.x;
    let g = game(state);
    g.prev_x = x0;
    if g.ignore_t > 0.0 {
        g.ignore_t -= dt;
        if g.ignore_t <= 0.0 {
            g.ignore_col = -1;
        }
    }
    // HandlePitKnockUp: sin HandleParry/HandleJumping/HandleLocked mientras dura knockUpStunTime (0.2 s).
    if g.knock_t >= 0.0 {
        if g.knock_t > 0.2 {
            g.knock_t = -1.0;
        } else {
            g.knock_t += dt;
            inp.jump_pressed = false;
            inp.jump_held = false;
            inp.lock_held = false;
        }
    }
    // platformingExit_cr: if (Dashing) DashComplete(); sin entrada, camina a la derecha. La corrutina arranca en el
    // FixedUpdate de PlatformingLevelExit (despues del motor): el motor del cuadro siguiente ya no esta en dash
    // (Steam 134605 f3622-3623: dash a 18.33 px/cuadro y luego 8.166 al caminar).
    if g.exit_state > 0 && state.dash_timer > 0.0 {
        state.dash_timer = 0.0;
        if state.grounded {
            state.dash_cooldown = DASH_COOLDOWN;
        }
    }
    let g = game(state);
    if g.exit_state > 0 {
        inp = InputState {
            move_x: 1,
            move_y: 0,
            jump_pressed: false,
            jump_held: false,
            dash_pressed: false,
            lock_held: false,
            shoot_held: false,
            ex_pressed: false,
            dash_held: false,
        };
    }
    // HandleJumping: abajo + salto sobre una LevelPlatform canFallThrough -> Ignore(parent) y LeaveGround.
    let parent = g.parent;
    let buffered = state.buffered_input == 1 && state.buffer_timer < INPUT_BUFFER_TIME;
    if state.grounded
        && inp.move_y < 0
        && (inp.jump_pressed || buffered)
        && is_platform(parent)
        && COLLIDERS[parent as usize].fall_through
        && state.dash_timer <= 0.0
        && state.ex_timer <= 0.0
        && state.hit_stun_timer <= 0.0
    {
        // LevelPlayerColliderManager.FixedUpdate (-80) ya eligio la caja (agachado) antes del motor (-20): la
        // caida no la cambia hasta el cuadro siguiente (134733 f616: 25x17.5 el cuadro del salto hacia abajo).
        let ducking_live = state.ducking || (!state.locked && state.aim_y < 0);
        let col = player_collider_state(true, ducking_live, state.dash_timer > 0.0);
        let g = game(state);
        g.fall_col = col;
        g.ignore_col = parent;
        g.ignore_t = PLATFORM_IGNORE_TIME;
        // HandleJumping: hardExitParry = false antes del LeaveGround de la caida por plataforma
        crate::weapons::loadout::ws(state).hard_exit_parry = false;
        leave_ground(state, false);
        state.buffered_input = 0;
        state.buffer_timer = INPUT_BUFFER_TIME;
        inp.jump_pressed = false;
    }
    // Move(): con Grounded, y = directionManager.down.pos.y (raycast del cuadro anterior).
    state.ground_y = if state.grounded { game_ref(state).rays.down.pos } else { -1.0e9 };
    inp
}

/// LeaveGround(allowLateJump).
pub fn leave_ground(state: &mut GameState, allow_late_jump: bool) {
    if state.grounded {
        state.grounded = false;
        game(state).able_to_land = false; // LeaveGround: jumpManager.ableToLand = false
    }
    // LeaveGround: P. Sugar fuerza el parry si no hay dash
    crate::player::charm_leave_ground(state);
    state.y_norm = 0.0;
    state.jump_holding = false;
    // jumpManager sigue en Ready solo con allowLateJump (coyote: timeInAir <= 0.0834)
    state.jump_timer = if allow_late_jump { -crate::player::COYOTE_TIME } else { 0.0 };
    clear_parent(state);
}
