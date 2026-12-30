use crate::rng::next_rand;
use crate::types::*;

fn rand_range(seed: &mut u32, min: f32, max: f32) -> f32 {
    let u = (next_rand(seed) & 0xFFFF) as f32 / 65535.0;
    min + (max - min) * u
}

// AbstractCupheadGameCamera.cs: Shake(amount, time) -> falloffShake_cr
pub fn trigger_shake(state: &mut GameState, amount: f32, duration: f32) {
    state.shake_amount = amount;
    state.shake_duration = duration;
    state.shake_timer = 0.0;
}

// CupheadLevelCamera.cs: UpdateModeRelative (Level.Left/Right = Â±680; Â±860 en Devil Fases 2-4) -> Vector3.Lerp(..., dt * 5f)
pub fn update_camera(state: &mut GameState, dt: f32) {
    if crate::levels::is_platforming(state.level_id) {
        // CupheadLevelCamera (modo Path) ya suaviza su posicion en el update del nivel.
        state.cam_x = crate::levels::platforming_camera(state).0;
        return;
    }
    let hook_cam = crate::levels::hooks(state.level_id).and_then(|h| h.camera_x);
    let target = if let Some(f) = hook_cam {
        f(state)
    } else if state.level_id == LEVEL_DEVIL && state.devil.underground {
        // ZoomOut changes the level limits, while camera bounds stay at ±700.
        let span = 700.0 - 640.0 * state.devil.cam_zoom;
        (state.x / 932.0).clamp(-1.0, 1.0) * span
    } else if state.level_id == LEVEL_SLIME {
        crate::levels::slime::camera_target(state)
    } else {
        ((state.x / ARENA_BOUND_X).clamp(-1.0, 1.0)) * 40.0
    };
    let t = (dt * 5.0).min(1.0);
    state.cam_x += (target - state.cam_x) * t;
}

pub fn update_shake(state: &mut GameState, dt: f32) {
    if state.shake_duration <= 0.0 || state.shake_timer >= state.shake_duration {
        state.shake_x = 0.0;
        state.shake_y = 0.0;
        state.shake_duration = 0.0;
        state.shake_timer = 0.0;
        return;
    }
    let val = (1.0 - state.shake_timer / state.shake_duration).max(0.0);
    let half = state.shake_amount * 0.5;
    let rx = rand_range(&mut state.vfx_rng, -half, half);
    let ry = rand_range(&mut state.vfx_rng, -half, half);
    state.shake_x = rx * val;
    state.shake_y = ry * val;
    state.shake_timer += dt;
}

#[allow(clippy::too_many_arguments)]
pub fn spawn_vfx(
    state: &mut GameState,
    kind: u8,
    variant: u8,
    x: f32,
    y: f32,
    vx: f32,
    vy: f32,
    gravity: f32,
    rot_speed: f32,
    facing: i8,
) {
    for v in state.vfx.iter_mut() {
        if !v.active {
            *v =
                Vfx { x, y, vx, vy, anim_time: 0.0, gravity, rot: 0.0, rot_speed, kind, variant, active: true, facing };
            return;
        }
    }
}

pub fn update_parry_hitstop(state: &mut GameState, dt: f32) {
    for v in state.vfx.iter_mut() {
        if v.active && v.kind == VFX_PARRY {
            v.anim_time += dt;
            if v.anim_time >= 4.0 / 24.0 {
                v.active = false;
            }
        }
    }
}

pub fn update_vfx(state: &mut GameState, dt: f32) {
    for v in state.vfx.iter_mut() {
        if !v.active {
            continue;
        }
        v.anim_time += dt;
        match v.kind {
            VFX_PARRY => {
                if v.anim_time >= 4.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_POTATO_SPIT => {
                if v.anim_time >= 7.0 / 12.0 {
                    v.active = false;
                }
            }
            VFX_RADISH_POOF => {
                if v.anim_time >= 17.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_RADISH_BIT => {
                v.vy += v.gravity * dt;
                v.x += v.vx * dt;
                v.y += v.vy * dt;
                v.rot += v.rot_speed * dt;
                if v.y < -460.0 {
                    v.active = false;
                }
            }
            VFX_EX_HIT => {
                if v.anim_time >= 9.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_EX_CHARGE => {
                if v.anim_time >= 6.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_EX_DUST => {
                if v.anim_time >= 20.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_GROUND_DUST => {
                if v.anim_time >= 7.0 / 12.0 {
                    v.active = false;
                }
            }
            VFX_DASH_DUST => {
                if v.anim_time >= 8.0 / 12.8 {
                    v.active = false;
                }
            }
            VFX_SMOKE_DASH => {
                if v.anim_time >= 16.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_RUN_DUST => {
                if v.anim_time >= 10.0 / 12.6 {
                    v.active = false;
                }
            }
            VFX_PEASHOT_MUZZLE => {
                if v.variant & crate::weapons::fx::NEW != 0 {
                    v.variant &= !crate::weapons::fx::NEW;
                    v.anim_time = 0.0;
                }
                if v.anim_time + 0.000001 >= 0.20 {
                    v.active = false;
                }
            }
            VFX_PEASHOT_DIE => {
                if v.anim_time >= 0.25 {
                    v.active = false;
                }
            }
            VFX_BOSS_EXPLO => {
                if v.anim_time >= 11.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_POTATO_SHOT_DIE => {
                if v.anim_time >= 4.0 / 16.0 {
                    v.active = false;
                }
            }
            VFX_POTATO_PINK_DIE => {
                if v.anim_time >= 4.0 / 24.0 { // OnDieAnimationComplete en el cuarto cuadro
                    v.active = false;
                }
            }
            VFX_ONION_TEAR_DIE => {
                if v.anim_time >= 4.0 / 16.0 {
                    v.active = false;
                }
            }
            VFX_ONION_PINK_DIE => {
                if v.anim_time >= 6.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_CARROT_RING_DIE => {
                // anim_level_veggies_carrot_hypno_ring_die: OnDieAnimationComplete @0.0833s (2 frames)
                if v.anim_time >= 2.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_DEVIL_BOUNCE | VFX_DEVIL_BOUNCE_PINK => {
                if v.anim_time >= 8.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_DEVIL_SPARKLE | VFX_DEVIL_SPARKLE_PINK => {
                if v.anim_time >= 8.0 / 24.0 {
                    v.active = false;
                }
            }
            VFX_BLIMP_PIECE => {
                // FlyingBlimpLevelEnemyDeathPart.FixedUpdate: mueve y luego suma la gravedad.
                v.x += v.vx * dt;
                v.y += v.vy * dt;
                v.vy += v.gravity * dt;
                if v.y < -360.0 {
                    v.active = false;
                }
            }
            VFX_SLIME_DUST => {
                if v.anim_time >= crate::levels::slime::DUST_LEN[(v.variant & 3) as usize] {
                    v.active = false;
                }
            }
            _ => {
                v.active = false;
            }
        }
    }
}

pub fn spawn_radish_pieces(state: &mut GameState, x: f32, y: f32) {
    for variant in 0..4u8 {
        let vx = rand_range(&mut state.vfx_rng, -900.0, 900.0);
        let vy = rand_range(&mut state.vfx_rng, 1125.0, 2325.0);
        let rot_speed = rand_range(&mut state.vfx_rng, -540.0, 540.0);
        spawn_vfx(state, VFX_RADISH_BIT, variant, x, y, vx, vy, -6000.0, rot_speed, 1);
    }
}
