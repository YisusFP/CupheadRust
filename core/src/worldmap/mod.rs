#[rustfmt::skip]
pub mod world1_colliders;

use crate::math::sqrtf;
use crate::rng::next_rand;
use world1_colliders::*;

pub const MAX_MAP_DUST: usize = 8;
pub const MAP_MOVE_SPEED: f32 = 2.5; // MapPlayerMotor.cs: SPEED = 2.5f
pub const MAP_CAM_HALF_W: f32 = 6.4; // CupheadMapCamera.cs: Ortho 3.6 -> 12.8 x 7.2
pub const MAP_CAM_HALF_H: f32 = 3.6;
pub const MAP_CAM_LERP: f32 = 6.0;
pub const MAP_WALK_CYCLE: f32 = 16.0 / 30.0; // 0.53333336s

// scene_map_world_1.unity: MapLevelLoader de cada nivel (posicion del objeto + interactionPoint,
// interactionDistance y returnPositions.singlePlayer).
pub const ENTRY_NONE: u8 = 0;
pub const ENTRY_VEGGIES: u8 = 1; // The Root Pack (Levels.Veggies)
pub const ENTRY_SLIME: u8 = 2; // Ruse of an Ooze (Levels.Slime)
pub const ENTRY_FROGS: u8 = 3; // Ribby and Croaks (Levels.Frogs)

struct MapEntry {
    id: u8,
    point: (f32, f32),
    distance: f32,
    ret: (f32, f32),
}

const ENTRIES: [MapEntry; 3] = [
    MapEntry { id: ENTRY_VEGGIES, point: (-3.28, -4.99), distance: 1.57, ret: (-1.64, -4.70) },
    MapEntry { id: ENTRY_SLIME, point: (0.57, 3.10), distance: 0.80, ret: (0.30, 2.28) },
    MapEntry { id: ENTRY_FROGS, point: (0.45, -8.71), distance: 1.28, ret: (0.52, -7.38) },
];

// Posicion usada solo para partidas viejas que ya habian superado el primer nivel
const ROOT_PACK_ENTRY: (f32, f32) = (-1.64, -4.70);

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MapInput {
    pub move_x: i8,
    pub move_y: i8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MapDust {
    pub x: f32,
    pub y: f32,
    pub anim_time: f32,
    pub scale: f32,
    pub alpha: f32,
    pub active: bool,
    pub _pad0: u8,
    pub _pad1: u8,
    pub _pad2: u8,
}

#[repr(C)]
pub struct MapState {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub cam_x: f32,
    pub cam_y: f32,
    pub world_time: f32,
    pub anim_time: f32,
    pub dir: u8, // 0=Up, 1=DiagUp, 2=Side, 3=DiagDown, 4=Down
    pub flip_x: bool,
    pub walking: bool,
    pub step_sfx: u8, // 1 cuando ocurre WalkStepLeft / WalkStepRight en este tick
    pub dust: [MapDust; MAX_MAP_DUST],
    pub rng: u32,
}

const _: () = {
    assert!(core::mem::size_of::<MapInput>() == 2);
    assert!(core::mem::size_of::<MapDust>() == 24);
    assert!(core::mem::size_of::<MapState>() == 232);
};

fn clamp_cam(tx: f32, ty: f32) -> (f32, f32) {
    (
        tx.clamp(MAP_LEFT + MAP_CAM_HALF_W, MAP_RIGHT - MAP_CAM_HALF_W),
        ty.clamp(MAP_BOTTOM + MAP_CAM_HALF_H, MAP_TOP - MAP_CAM_HALF_H),
    )
}

/// Devuelve el nivel cuya zona de interaccion contiene al jugador (AbstractMapInteractiveEntity.PlayerWithinDistance).
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_entry_at(state: *const MapState) -> u8 {
    let Some(state) = (unsafe { state.as_ref() }) else { return ENTRY_NONE };
    let mut best = (ENTRY_NONE, f32::MAX);
    for e in &ENTRIES {
        let dx = state.x - e.point.0;
        let dy = state.y - e.point.1;
        let d2 = dx * dx + dy * dy;
        if d2 <= e.distance * e.distance && d2 < best.1 {
            best = (e.id, d2);
        }
    }
    best.0
}

/// Posicion a la que vuelve el jugador al salir del nivel (loader + returnPositions.singlePlayer).
///
/// # Safety
/// `x` and `y` must be null or valid for writes.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_entry_return_pos(id: u8, x: *mut f32, y: *mut f32) -> bool {
    let Some(e) = ENTRIES.iter().find(|e| e.id == id) else { return false };
    if let Some(x) = unsafe { x.as_mut() } {
        *x = e.ret.0;
    }
    if let Some(y) = unsafe { y.as_mut() } {
        *y = e.ret.1;
    }
    true
}

/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_at_root_pack_entry(state: *const MapState) -> bool {
    unsafe { map_entry_at(state) == ENTRY_VEGGIES }
}

/// Reinicia el mapa y coloca al jugador en una posicion guardada (Map.CreatePlayers).
///
/// # Safety
/// A non-null pointer must uniquely reference an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_place_player(state: *mut MapState, x: f32, y: f32) {
    let Some(state) = (unsafe { state.as_mut() }) else { return };
    let seed = state.rng;
    map_init(state, seed);
    state.x = x.clamp(MAP_LEFT, MAP_RIGHT);
    state.y = y.clamp(MAP_BOTTOM, MAP_TOP);
    (state.cam_x, state.cam_y) = clamp_cam(state.x, state.y);
}

/// # Safety
/// A non-null pointer must uniquely reference an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_spawn_at_root_pack(state: *mut MapState) {
    let Some(state) = (unsafe { state.as_mut() }) else { return };
    let seed = state.rng;
    map_init(state, seed);
    state.x = ROOT_PACK_ENTRY.0;
    state.y = ROOT_PACK_ENTRY.1;
    (state.cam_x, state.cam_y) = clamp_cam(state.x, state.y);
}

fn rand_range(rng: &mut u32, min: f32, max: f32) -> f32 {
    let u = (next_rand(rng) & 0xFFFF) as f32 / 65535.0;
    min + (max - min) * u
}

fn spawn_map_dust(state: &mut MapState, left_foot: bool) {
    let off_x = if left_foot { -0.10 } else { 0.10 };
    let off_y = -0.06;
    let scale = rand_range(&mut state.rng, 0.70, 1.00);
    let alpha = rand_range(&mut state.rng, 0.55, 0.85);
    for d in &mut state.dust {
        if !d.active {
            *d = MapDust {
                x: state.x + off_x,
                y: state.y + off_y,
                anim_time: 0.0,
                scale,
                alpha,
                active: true,
                _pad0: 0,
                _pad1: 0,
                _pad2: 0,
            };
            return;
        }
    }
}

fn push_circle_from_segment(px: &mut f32, py: &mut f32, r: f32, x0: f32, y0: f32, x1: f32, y1: f32) {
    let dx = x1 - x0;
    let dy = y1 - y0;
    let len_sq = dx * dx + dy * dy;
    if len_sq < 1e-8 {
        return;
    }
    let t = (((*px - x0) * dx + (*py - y0) * dy) / len_sq).clamp(0.0, 1.0);
    let cx = x0 + t * dx;
    let cy = y0 + t * dy;
    let vx = *px - cx;
    let vy = *py - cy;
    let d_sq = vx * vx + vy * vy;
    if d_sq < r * r && d_sq > 1e-10 {
        let d = sqrtf(d_sq);
        let push = r - d;
        *px += (vx / d) * push;
        *py += (vy / d) * push;
    }
}

fn push_circle_from_circle(px: &mut f32, py: &mut f32, pr: f32, cx: f32, cy: f32, cr: f32) {
    let vx = *px - cx;
    let vy = *py - cy;
    let min_d = pr + cr;
    let d_sq = vx * vx + vy * vy;
    if d_sq < min_d * min_d && d_sq > 1e-10 {
        let d = sqrtf(d_sq);
        let push = min_d - d;
        *px += (vx / d) * push;
        *py += (vy / d) * push;
    }
}

fn push_circle_from_box(px: &mut f32, py: &mut f32, r: f32, bx: f32, by: f32, hw: f32, hh: f32) {
    let cx = (*px).clamp(bx - hw, bx + hw);
    let cy = (*py).clamp(by - hh, by + hh);
    let vx = *px - cx;
    let vy = *py - cy;
    let d_sq = vx * vx + vy * vy;
    if d_sq < r * r && d_sq > 1e-10 {
        let d = sqrtf(d_sq);
        let push = r - d;
        *px += (vx / d) * push;
        *py += (vy / d) * push;
    }
}

fn resolve_map_collisions(px: &mut f32, py: &mut f32) {
    let r = MAP_PLAYER_RADIUS;
    for _ in 0..3 {
        for seg in MAP_SEGMENTS {
            push_circle_from_segment(px, py, r, seg[0], seg[1], seg[2], seg[3]);
        }
        for cir in MAP_CIRCLES {
            push_circle_from_circle(px, py, r, cir[0], cir[1], cir[2]);
        }
        for bx in MAP_BOXES {
            push_circle_from_box(px, py, r, bx[0], bx[1], bx[2], bx[3]);
        }
        *px = (*px).clamp(MAP_LEFT + r, MAP_RIGHT - r);
        *py = (*py).clamp(MAP_BOTTOM + r, MAP_TOP - r);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn map_init(state: *mut MapState, seed: u32) {
    if state.is_null() {
        return;
    }
    let (cx, cy) = clamp_cam(MAP_SPAWN_X, MAP_SPAWN_Y);
    let init = MapState {
        x: MAP_SPAWN_X,
        y: MAP_SPAWN_Y,
        vx: 0.0,
        vy: 0.0,
        cam_x: cx,
        cam_y: cy,
        world_time: 0.0,
        anim_time: 0.0,
        dir: 4, // Down (mirando hacia el frente)
        flip_x: false,
        walking: false,
        step_sfx: 0,
        dust: [MapDust {
            x: 0.0,
            y: 0.0,
            anim_time: 0.0,
            scale: 1.0,
            alpha: 1.0,
            active: false,
            _pad0: 0,
            _pad1: 0,
            _pad2: 0,
        }; MAX_MAP_DUST],
        rng: if seed != 0 { seed } else { 0xCAFE_BABE },
    };
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn map_update(state: *mut MapState, input: *const MapInput, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let state = unsafe { &mut *state };
    let inp = unsafe { &*input };
    let ix = inp.move_x.clamp(-1, 1);
    let iy = inp.move_y.clamp(-1, 1);

    state.step_sfx = 0;
    state.world_time += dt;
    if state.world_time >= 3600.0 {
        state.world_time -= 3600.0;
    }

    let mut ax = ix as f32;
    let mut ay = iy as f32;
    let mag = sqrtf(ax * ax + ay * ay);
    if mag > 0.0001 {
        ax /= mag;
        ay /= mag;
    } else {
        ax = 0.0;
        ay = 0.0;
    }

    // MapPlayerMotor.MoveWalking(): Vector2.Lerp(velocity, axis * 2.5f, dt * 100f)
    let blend = (dt * 100.0).min(1.0);
    state.vx += (ax * MAP_MOVE_SPEED - state.vx) * blend;
    state.vy += (ay * MAP_MOVE_SPEED - state.vy) * blend;

    // Sub-stepping simple para evitar atravesar bordes finos en frames grandes
    let prev_x = state.x;
    let prev_y = state.y;
    let steps = 2;
    let sub_dt = dt / (steps as f32);
    for _ in 0..steps {
        state.x += state.vx * sub_dt;
        state.y += state.vy * sub_dt;
        resolve_map_collisions(&mut state.x, &mut state.y);
    }
    // Si quedo bloqueado contra un muro, reflejar la velocidad real
    if (state.x - prev_x).abs() < 1e-5 && (state.y - prev_y).abs() < 1e-5 && mag < 0.0001 {
        state.vx = 0.0;
        state.vy = 0.0;
    }

    // Animacion direccional (MapPlayerAnimationController.cs)
    let was_walking = state.walking;
    state.walking = mag > 0.3;
    if state.walking {
        state.flip_x = ix < 0;
        state.dir = match (ix != 0, iy.signum()) {
            (false, 1) => 0, // Up
            (true, 1) => 1,  // DiagUp
            (true, 0) => 2,  // Side
            (true, -1) => 3, // DiagDown
            _ => 4,          // Down
        };
    }

    let prev_anim = state.anim_time;
    if state.walking != was_walking {
        state.anim_time = 0.0;
    } else {
        state.anim_time += dt;
    }

    // WalkStepRight @ 0.20s (0.2333s en Up) y WalkStepLeft @ 0.4667s dentro del ciclo de 0.5333s
    if state.walking && was_walking {
        let a = prev_anim % MAP_WALK_CYCLE;
        let b = a + dt;
        let step_r = if state.dir == 0 { 0.2333333 } else { 0.20 };
        let step_l = 0.4666667;
        if a < step_r && b >= step_r {
            state.step_sfx = 1;
            spawn_map_dust(state, false);
        } else if a < step_l && b >= step_l {
            state.step_sfx = 1;
            spawn_map_dust(state, true);
        }
    }

    // Actualizar polvo de pasos (anim_map_player_dust_A: 19 frames @ 24fps = 0.7917s)
    for d in &mut state.dust {
        if d.active {
            d.anim_time += dt;
            if d.anim_time >= 19.0 / 24.0 {
                d.active = false;
            }
        }
    }

    // CupheadMapCamera.Update(): Lerp(..., dt * 6f) dentro de los limites de Inkwell Isle 1
    let (tx, ty) = clamp_cam(state.x, state.y);
    let cam_t = (dt * MAP_CAM_LERP).min(1.0);
    state.cam_x += (tx - state.cam_x) * cam_t;
    state.cam_y += (ty - state.cam_y) * cam_t;
}
