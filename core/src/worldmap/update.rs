//! MapPlayerController: un cuadro del mapa (movimiento, polvo, colisiones, camara y puertas cerradas).
use super::*;

pub(super) fn spawn_map_dust(state: &mut MapState, left_foot: bool) {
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

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn map_init(state: *mut MapState, seed: u32) {
    map_init_world(state, seed, 1);
}

/// Deja al jugador en la entrada de la isla (Map.firstNode). `world`: 1 a 4.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn map_init_world(state: *mut MapState, seed: u32, world: u8) {
    if state.is_null() {
        return;
    }
    let world = if isle(world).is_some() { world } else { 1 };
    let (x, y) = isle(world).map_or((MAP_SPAWN_X, MAP_SPAWN_Y), |i| i.spawn);
    let (cx, cy) = clamp_cam(world, x, y);
    let mut init = MapState {
        x,
        y,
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
        world,
        hidden: false,
        over: 0,
        shade: 255,
        ortho: MAP_CAM_HALF_H,
    };
    camera::shade(&mut init);
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn map_update(state: *mut MapState, input: *const MapInput, dt: f32) {
    map_update_gated(state, input, dt, ALL_GATES);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn map_update_gated(state: *mut MapState, input: *const MapInput, dt: f32, unlocked_gates: u16) {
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
        resolve_map_collisions(state.world, &mut state.x, &mut state.y, unlocked_gates);
        if let Some(order) = passage_order(state.world, state.x, state.y, unlocked_gates) {
            state.hidden = order < 0;
            state.over = order.max(0) as u8;
        }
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

    // CupheadMapCamera.Update(): Lerp(..., dt * 6f) dentro de los limites de la isla
    let (tx, ty) = clamp_cam(state.world, state.x, state.y);
    let cam_t = (dt * MAP_CAM_LERP).min(1.0);
    state.cam_x += (tx - state.cam_x) * cam_t;
    state.cam_y += (ty - state.cam_y) * cam_t;
    camera::zoom(state, dt);
    camera::shade(state);
}
