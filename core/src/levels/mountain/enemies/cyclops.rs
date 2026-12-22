//! MountainPlatformingLevelCyclops: persecucion final. Se despierta cuando el jugador lo pasa por 1300 px, corre a 380
//! px/s, bloquea la camara hasta que asoma y la lleva en autoscroll; rompe cada MountainLevelGiantPlatform que toca y se
//! cae al pasar endPosition.
use super::super::camera::{Cam, OFFSET_NONE, OFFSET_RIGHT};
use super::data::CYCLOPS;
use super::types::*;
use super::util::box_box;
use super::{SFX_CYCLOPS_FALL, SFX_CYCLOPS_STEP};

const SPEED: f32 = 200.0 * CYCLOPS.mult;
/// lockDistance = -1300, MAX_AUTOSCROLL_DIST y MAX_CYCLOPS_DIST.
const LOCK_DIST: f32 = 1300.0;
const MAX_SCROLL: f32 = 1300.0;
const MAX_BEHIND: f32 = 1600.0;
const SHOW_AT: f32 = 650.0;
const RUN_LEN: f32 = 6.0 / 7.0;
const STEPS: [f32; 2] = [0.085_714_3, 0.514_285_7];
const FALL_LEN: f32 = 25.0 / 24.0;

pub const P_SLEEP: u8 = 0;
/// Camara bloqueada hasta que asoma.
pub const P_LOCKED: u8 = 1;
pub const P_CHASE: u8 = 2;
/// Paso endPosition: espera a estar a 1300 px de la camara.
pub const P_END: u8 = 3;
pub const P_FALL: u8 = 4;
pub const P_FALLEN: u8 = 5;
pub const P_GONE: u8 = 6;

#[derive(Clone, Copy, Default)]
pub struct Cyclops {
    pub x: f32,
    pub t: f32,
    pub wait: Delay,
    pub phase: u8,
    /// Cuadros de retraso entre pasar la distancia y despertar.
    pub lag: u8,
}

pub fn init() -> Cyclops {
    Cyclops { x: CYCLOPS.x, wait: Delay::new(0.1), ..Default::default() }
}

/// BoxCollider2D (IsEnabled(true) al bloquear la camara; sigue encendido mientras cae).
pub fn bounds(c: &Cyclops) -> Option<(f32, f32, f32, f32)> {
    (P_LOCKED..=P_FALLEN).contains(&c.phase).then_some((
        c.x + CYCLOPS.off.0,
        CYCLOPS.y + CYCLOPS.off.1,
        CYCLOPS.half.0,
        CYCLOPS.half.1,
    ))
}

pub fn breaks(c: &Cyclops, b: (f32, f32, f32, f32)) -> bool {
    bounds(c).is_some_and(|k| box_box(k.0, k.1, k.2, k.3, b.0, b.1, b.2, b.3))
}

/// Corrutinas de un cuadro (despues del Update de la camara). `px` = PlayerManager.Center.x. True = CameraShake().
pub fn update(c: &mut Cyclops, cam: &mut Cam, px: f32, sfx: &mut u32, dt: f32) -> bool {
    let cam_x = cam.x + cam.shake.0;
    if c.phase == P_SLEEP {
        // check_to_lock_cr compara la distancia leida el cuadro anterior; start_scrolling_cr ve isLocked un cuadro
        // despues (Steam 233333: pasa los 1300 px en f5459 y el primer paso es en f5461)
        if !c.wait.poll(dt) {
            return false;
        }
        match c.lag {
            0 if px - CYCLOPS.x >= LOCK_DIST => c.lag = 1,
            1 => {
                cam.locked = true;
                c.lag = 2;
            }
            2 => c.phase = P_LOCKED,
            _ => {}
        }
        if c.phase == P_SLEEP {
            return false;
        }
    }
    if c.phase >= P_FALL {
        fall(c, cam, dt);
        return false;
    }
    if c.phase == P_LOCKED && c.x >= cam_x - SHOW_AT {
        // StartAutoscroll
        c.phase = P_CHASE;
        cam.locked = false;
        cam.offset = OFFSET_RIGHT;
        set_scroll(cam);
    }
    if c.phase == P_CHASE {
        c.x = c.x.max(cam_x - MAX_BEHIND);
        if px - c.x > MAX_SCROLL {
            cam.scrolling = false;
        } else if !cam.scrolling {
            set_scroll(cam);
        }
        if c.x > CYCLOPS.end_x {
            cam.scrolling = false;
            c.phase = P_END;
        }
    }
    if c.phase == P_END && c.x >= cam_x - MAX_SCROLL {
        cam.locked = true;
        c.phase = P_FALL;
        c.t = 0.0;
        *sfx |= SFX_CYCLOPS_FALL;
        return false;
    }
    c.x += SPEED * dt;
    c.t += dt;
    if c.t >= RUN_LEN {
        c.t -= RUN_LEN;
    }
    let step = STEPS.iter().any(|&s| fires(s, c.t, dt));
    if step {
        *sfx |= SFX_CYCLOPS_STEP;
    }
    step
}

fn set_scroll(cam: &mut Cam) {
    cam.scrolling = true;
    cam.scroll_mult = CYCLOPS.mult;
}

fn fall(c: &mut Cyclops, cam: &mut Cam, dt: f32) {
    if c.phase == P_FALL {
        c.t += dt;
        if c.t >= FALL_LEN {
            cam.locked = false;
            cam.offset = OFFSET_NONE;
            c.wait = Delay::new(0.5);
            c.phase = P_FALLEN;
        }
    } else if c.phase == P_FALLEN && c.wait.poll(dt) {
        c.phase = P_GONE;
    }
}
