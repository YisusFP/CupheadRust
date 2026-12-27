//! LevelPlayerMotor de Funhouse Frazzle: HandleRaycasts, OnGrounded, LeaveGround, OnHitCeiling, frenado contra
//! paredes y ClampToBounds, todo en el marco de la gravedad (ver `gravity`). Invertida: el "suelo" son los
//! colliders de la capa ceilingMask y el "techo" los de groundMask (suelos y LevelPlatform).

use super::camera;
use super::game::{Terrain, check_pit, game, game_ref};
use super::geom::{CEIL, Col, Dir, GROUND, WALL, scene_cast};
use super::gravity;
use super::scene_gen::{COLLIDERS, GROUPS, LEVEL_BOTTOM, LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;

/// LevelPlayerColliderManager.@default: centro (0, 62), tamano (50, 105).
pub const DEFAULT_CY: f32 = 62.0;
pub const DEFAULT_W: f32 = 50.0;
pub const DEFAULT_H: f32 = 105.0;
const RAY_DISTANCE: f32 = 2000.0;
const DOWN_DISTANCE: f32 = 1000.0;
const MAX_GROUNDED_FALL: f32 = 30.0;
const PLATFORM_IGNORE_TIME: f32 = 1.0;
const N: usize = COLLIDERS.len();
pub const COL_CAM_LEFT: usize = N;
pub const COL_LEVEL_GROUND: usize = N + 2;
pub const COL_END: usize = N + 3;

/// DirectionManager.Hit.
#[derive(Clone, Copy, Debug)]
pub struct Ray {
    pub able: bool,
    pub pos: f32,
    pub col: i16,
}

impl Ray {
    pub const NONE: Ray = Ray { able: true, pos: -10000.0, col: -1 };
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

/// Collider `i` en mundo (incluidos las paredes de la camara y el Level_Ground).
pub fn world_col(g: &Terrain, i: usize) -> Col {
    if i < N {
        return COLLIDERS[i];
    }
    if i < COL_LEVEL_GROUND {
        return camera::walls(&g.cam)[i - COL_CAM_LEFT];
    }
    Col {
        kind: GROUND,
        platform: false,
        fall_through: false,
        cx: (LEVEL_LEFT + LEVEL_RIGHT) * 0.5,
        cy: LEVEL_BOTTOM - 200.0,
        hw: (LEVEL_RIGHT - LEVEL_LEFT) * 0.5,
        hh: 200.0,
        rot: 180.0,
        sx: 1.0,
        mover: -1,
        sag: 0.0,
    }
}

/// GameObject activo del bloqueo de boca / pared muerta.
pub fn enabled(g: &Terrain, i: usize) -> bool {
    i >= N || GROUPS[i] == 0 || g.groups_on & (1 << (GROUPS[i] - 1)) != 0
}

/// Collider en el marco de la gravedad, si esta activo y es de la capa `kind` en ese marco.
fn frame_col(g: &Terrain, i: usize, kind: u8, x: f32, reach: f32) -> Option<Col> {
    let mut c = world_col(g, i);
    if (c.cx - x).abs() > c.hw + c.hh + reach || !enabled(g, i) {
        return None;
    }
    if g.reversed {
        c.cy = -c.cy;
        c.rot = -c.rot;
        c.kind = match c.kind {
            GROUND => CEIL,
            CEIL => GROUND,
            k => k,
        };
    }
    (c.kind == kind).then_some(c)
}

fn first_hit(g: &Terrain, kind: u8, d: Dir, o: (f32, f32), half_lat: f32) -> Option<(f32, usize)> {
    let reach = if kind == WALL { RAY_DISTANCE } else { half_lat + 1.0 };
    let mut best = None;
    let mut nearest = f32::INFINITY.to_bits();
    for i in 0..COL_END {
        let Some(c) = frame_col(g, i, kind, o.0, reach) else { continue };
        if let Some(h) = scene_cast(i as i16, &c, 0.0, 0.0, d, o, half_lat, 0.5, RAY_DISTANCE)
            && super::geom::nearer(h.distance, &mut nearest)
        {
            best = Some((h.point, i));
        }
    }
    best
}

/// HandleRaycasts() desde los pies (`x`, `y`) en el marco de la gravedad.
pub fn raycasts(g: &Terrain, x: f32, y: f32) -> Rays {
    let mut r = Rays::NONE;
    let center = (x, y + DEFAULT_CY);
    let side = |d| {
        first_hit(g, WALL, d, center, DEFAULT_H * 0.5).map_or(Ray::NONE, |(p, i)| Ray {
            able: (center.0 - p).abs() >= DEFAULT_W * 0.5,
            pos: p,
            col: i as i16,
        })
    };
    r.left = side(Dir::Left);
    r.right = side(Dir::Right);
    if let Some((p, i)) = first_hit(g, CEIL, Dir::Up, center, DEFAULT_W * 0.5) {
        r.up = Ray { able: (center.1 - p).abs() >= DEFAULT_H * 0.5, pos: p, col: i as i16 };
    }
    // BoxCast hacia abajo desde DefaultCenter + (0, DefaultHeight): el contacto mas cercano que quede bajo y + 20.
    let origin = (x, center.1 + DEFAULT_H);
    let mut best_d = f32::MAX;
    for i in 0..COL_END {
        let Some(c) = frame_col(g, i, GROUND, x, DEFAULT_W) else { continue };
        if let Some(h) = scene_cast(i as i16, &c, 0.0, 0.0, Dir::Down, origin, DEFAULT_W * 0.5, 0.5, DOWN_DISTANCE)
            && h.point <= 20.0 + y
            && h.distance < best_d
        {
            best_d = h.distance;
            r.down = Ray { able: (y - h.point).abs() >= 20.0, pos: h.point, col: i as i16 };
        }
    }
    r
}

fn is_platform(i: i16) -> bool {
    i >= 0 && (i as usize) < N && COLLIDERS[i as usize].platform
}

/// LeaveGround(allowLateJump).
pub fn leave_ground(state: &mut GameState, allow_late_jump: bool) {
    if state.grounded {
        state.grounded = false;
        game(state).able_to_land = false;
    }
    crate::player::charm_leave_ground(state);
    state.y_norm = 0.0;
    state.jump_holding = false;
    state.jump_timer = if allow_late_jump { -crate::player::COYOTE_TIME } else { 0.0 };
}

/// Antes de player.rs: pozo, cambio de gravedad pendiente, entrada y suelo para el snap de Move().
pub fn before_player(state: &mut GameState, input: &InputState, dt: f32) -> InputState {
    if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_ARMED && state.hit_stun_timer <= 0.0 {
        state.y_norm = 0.0;
        state.parry_timer = 0.0;
    }
    let shake = (state.shake_x, state.shake_y);
    game(state).cam.shake = shake;
    check_pit(state);
    if game_ref(state).flip_pending {
        // PlatformingLevelReverseGravitySwitch.OnParryPostPause
        gravity::flip(state);
        let g = game(state);
        g.flip_pending = false;
        g.rays.up = Ray::NONE;
        g.rays.down = Ray::NONE;
    }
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
    if g.exit_state > 0 {
        if state.dash_timer > 0.0 {
            state.dash_timer = 0.0;
            if state.grounded {
                state.dash_cooldown = DASH_COOLDOWN;
            }
        }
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
    // LookDirection: GravityReversed ? eje Y * -1
    if game_ref(state).reversed {
        inp.move_y = -inp.move_y;
        state.y = -state.y;
        gravity::mirror_muzzle(state);
    }
    // HandleJumping: abajo + salto sobre una LevelPlatform canFallThrough (solo con gravedad normal).
    let g = game_ref(state);
    let under = g.rays.down.col;
    let buffered = state.buffered_input == 1 && state.buffer_timer < INPUT_BUFFER_TIME;
    if !g.reversed
        && state.grounded
        && inp.move_y < 0
        && (inp.jump_pressed || buffered)
        && is_platform(under)
        && COLLIDERS[under as usize].fall_through
        && state.dash_timer <= 0.0
        && state.ex_timer <= 0.0
        && state.hit_stun_timer <= 0.0
    {
        let g = game(state);
        g.ignore_col = under;
        g.ignore_t = PLATFORM_IGNORE_TIME;
        crate::weapons::loadout::ws(state).hard_exit_parry = false;
        leave_ground(state, false);
        state.buffered_input = 0;
        state.buffer_timer = INPUT_BUFFER_TIME;
        inp.jump_pressed = false;
    }
    state.ground_y = if state.grounded { game_ref(state).rays.down.pos } else { -1.0e9 };
    let marks = gravity::snapshot(state);
    game(state).marks = marks;
    inp
}

/// Despues de player.rs: fuerza del suelo movil, paredes, HandleRaycasts, OnGrounded y ClampToBounds.
pub fn after_player(state: &mut GameState) {
    let reversed = game_ref(state).reversed;
    if state.hp > 0 {
        collide(state, 1.0 / 60.0);
    }
    if reversed {
        state.y = -state.y;
        state.ground_y = -state.ground_y;
        let marks = game_ref(state).marks;
        gravity::mirror_spawned(state, marks);
    }
}

fn collide(state: &mut GameState, dt: f32) {
    let g = game_ref(state);
    let prev = g.rays;
    // weaponManager.FreezePosition (EX): FixedUpdate sale antes de Move()
    if state.grounded && g.was_grounded && state.ex_timer <= 0.0 {
        state.x += g.floor_v * dt;
    }
    game(state).was_grounded = state.grounded;
    let prev_x = game_ref(state).prev_x;
    if (state.x > prev_x && !prev.right.able) || (state.x < prev_x && !prev.left.able) {
        state.x = prev_x;
    }
    let flag = prev.up.able;
    let mut r = raycasts(game_ref(state), state.x, state.y);
    game(state).rays = r;
    if !state.grounded {
        let in_start = state.dash_timer > DASH_TIME - 0.008;
        let able_to_land = if state.dash_timer > 0.0 && in_start {
            game_ref(state).able_to_land
        } else {
            state.y_norm > 0.0 || state.dash_timer > 0.0
        };
        game(state).able_to_land = able_to_land;
        let ignored = r.down.col >= 0 && r.down.col == game_ref(state).ignore_col;
        if !r.down.able {
            if able_to_land && !ignored {
                on_grounded(state);
            }
            r.left.able = true;
            r.right.able = true;
            let g = game(state);
            g.rays.left.able = true;
            g.rays.right.able = true;
        }
        // OnHitCeiling; invertido no aplica contra una plataforma canFallThrough
        let soft = game_ref(state).reversed && is_platform(r.up.col) && COLLIDERS[r.up.col as usize].fall_through;
        if !r.up.able && r.up.able != flag && !able_to_land && !soft {
            state.y_norm = 0.0;
            state.jump_holding = false;
        }
    }
    if state.grounded && (state.y - r.down.pos).abs() > MAX_GROUNDED_FALL {
        leave_ground(state, true);
    }
    clamp_to_bounds(state, &r);
    let wy = if game_ref(state).reversed { -state.y - DEFAULT_CY } else { state.y + DEFAULT_CY };
    let v = gravity::floor_force(state.x, wy);
    game(state).floor_v = v;
}

fn on_grounded(state: &mut GameState) {
    let g = game(state);
    g.ignore_col = -1;
    g.ignore_t = 0.0;
    state.ground_y = g.rays.down.pos;
    crate::player::land_player_pub(state);
}

fn clamp_to_bounds(state: &mut GameState, r: &Rays) {
    let half = DEFAULT_W * 0.5;
    let (cy, _, hh) = player_collider_box(state.y, state.p_collider);
    let top_y = cy + hh - state.y;
    let mut x = state.x;
    if !r.left.able && x < r.left.pos + half {
        x = r.left.pos + half;
    }
    if !r.right.able && x > r.right.pos - half {
        x = r.right.pos - half;
    }
    let soft = game_ref(state).reversed && is_platform(r.up.col) && COLLIDERS[r.up.col as usize].fall_through;
    if !r.up.able && !soft && state.y > r.up.pos - top_y {
        state.y = r.up.pos - top_y;
    }
    state.x = x.clamp(LEVEL_LEFT + half, LEVEL_RIGHT - half);
}
