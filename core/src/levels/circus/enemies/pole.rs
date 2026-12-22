//! CircusPlatformingLevelPoleHandler y sus CircusPlatformingLevelPoleBot: diez munecos apilados en un mastil; al caer
//! uno, los de arriba resbalan un puesto.
use super::super::camera::Cam;
use super::*;

const SLIDE_SPEED: f32 = 500.0; // poleSpeedMovement
const GRAVITY: f32 = 1000.0;
/// minVelocity (x) y maxVelocity (y) del prefab.
const VX: (f32, f32) = (-750.0, -250.0);
const VY: (f32, f32) = (150.0, 500.0);
const DEAD_SPIN: f32 = 360.0;
const IDLE_LEN: f32 = 1.0;
const FALL_LEN: f32 = 0.333_333_34;
const DEATH_LEN: f32 = 0.375;
/// Fall -> Idle con offset 0.34.
const IDLE_OFFSET: f32 = 0.34;

pub const B_IDLE: u8 = 0;
pub const B_FALL: u8 = 1;
pub const B_DEATH: u8 = 2;

const F_ALIVE: u8 = 1;
const F_SLIDING: u8 = 2;
const F_DYING: u8 = 4;
/// Ya salio de la lista del handler.
const F_REMOVED: u8 = 8;

#[derive(Clone, Copy, Default)]
pub struct PoleBot {
    pub x: f32,
    pub y: f32,
    vx: f32,
    vy: f32,
    /// `start`: altura desde la que resbala.
    start: f32,
    pub hp: f32,
    pub t: f32,
    pub anim: u8,
    flags: u8,
}

impl PoleBot {
    pub fn visible(&self) -> bool {
        self.flags & F_ALIVE != 0
    }
    pub fn body(&self) -> Option<(f32, f32, f32, f32)> {
        (self.flags & (F_ALIVE | F_DYING) == F_ALIVE).then_some((
            self.x + POLE_BOX.0,
            self.y + POLE_BOX.1,
            POLE_BOX.2,
            POLE_BOX.3,
        ))
    }
    pub fn rotation(&self) -> f32 {
        if self.flags & F_DYING != 0 { self.t * DEAD_SPIN } else { 0.0 }
    }
    pub fn kill(&mut self) {
        self.flags = F_REMOVED;
    }
    fn is(&self, f: u8) -> bool {
        self.flags & f != 0
    }
}

/// check_to_slide_cr: lista viva (indices de `bots`, de abajo arriba) y punto del for en que quedo.
#[derive(Clone, Copy)]
pub struct PoleHandler {
    list: [u8; POLE_BOTS],
    n: u8,
    to_slide: u8,
    /// i del for detenido en `while (isSliding) yield return null`, o -1.
    at: i8,
}

const NONE: u8 = 255;

pub fn init_handler() -> PoleHandler {
    PoleHandler { list: core::array::from_fn(|i| i as u8), n: POLE_BOTS as u8, to_slide: NONE, at: -1 }
}

pub fn init_bots(root: &(f32, f32), rng: &mut u32) -> [PoleBot; POLE_BOTS] {
    core::array::from_fn(|i| {
        let y = root.1 + POLE_STEP * i as f32;
        let (vx, vy) = (util::rnd(rng, VX), util::rnd(rng, VY));
        PoleBot { x: root.0, y, vx, vy, start: y, hp: POLE_HP, t: 0.0, anim: B_IDLE, flags: F_ALIVE }
    })
}

fn fly(b: &mut PoleBot, dt: f32) {
    b.x -= b.vx * dt;
    b.y += b.vy * dt;
    b.vy -= GRAVITY * dt;
}

/// Die(): fly_cr da dos pasos en el cuadro del golpe y el handler ya lo saca de su lista (ver cannon::damage).
pub fn die(h: &mut PoleHandler, bots: &mut [PoleBot; POLE_BOTS], i: usize, sfx: &mut u32) {
    let b = &mut bots[i];
    b.flags |= F_DYING;
    b.anim = B_DEATH;
    b.t = 0.0;
    fly(b, 1.0 / 60.0);
    fly(b, 1.0 / 60.0);
    *sfx |= SFX_POLE_DEATH;
    handler(h, bots, sfx);
}

/// WaitForFixedUpdate de slide_cr y fly_cr.
pub fn fixed(bots: &mut [PoleBot; POLE_BOTS], cam: &Cam, dt: f32) {
    let bottom = util::cam_bounds(cam).2;
    for b in bots.iter_mut().filter(|b| b.visible()) {
        if b.is(F_SLIDING) {
            if b.y > b.start - POLE_STEP {
                b.y -= SLIDE_SPEED * dt;
            }
            if b.y <= b.start - POLE_STEP {
                b.start = b.y;
                b.flags &= !F_SLIDING;
            }
        }
        if b.is(F_DYING) {
            if b.y > bottom {
                fly(b, dt);
            } else {
                b.kill();
            }
        }
    }
}

pub fn update(h: &mut PoleHandler, bots: &mut [PoleBot; POLE_BOTS], sfx: &mut u32, dt: f32) {
    let was_sliding = |b: &PoleBot| b.anim == B_FALL && !b.is(F_SLIDING);
    // Animator: vuelve a Idle al cuadro siguiente de Falling = false
    for b in bots.iter_mut().filter(|b| b.visible()) {
        if was_sliding(b) {
            b.anim = B_IDLE;
            b.t = IDLE_OFFSET * IDLE_LEN;
            continue;
        }
        b.t += dt;
        let len = [IDLE_LEN, FALL_LEN, f32::MAX][b.anim as usize];
        if b.t >= len {
            b.t -= len;
        }
    }
    handler(h, bots, sfx);
}

fn handler(h: &mut PoleHandler, bots: &mut [PoleBot; POLE_BOTS], sfx: &mut u32) {
    let resumed = h.at >= 0;
    let mut i = if resumed { h.at } else { h.n as i8 - 1 };
    h.at = -1;
    let mut skip_dying = resumed;
    while i >= 0 {
        let k = h.list[i as usize] as usize;
        if !skip_dying && bots[k].is(F_DYING | F_REMOVED) {
            h.list.copy_within(i as usize + 1..h.n as usize, i as usize);
            h.n -= 1;
            h.to_slide = i as u8;
            return;
        }
        skip_dying = false;
        if h.to_slide != NONE && i as u8 >= h.to_slide {
            if bots[k].is(F_SLIDING) {
                h.at = i;
                return;
            }
            // SlideDown: Falling = true; el primer paso llega en el FixedUpdate siguiente
            if bots[k].visible() {
                bots[k].flags |= F_SLIDING;
                bots[k].anim = B_FALL;
                bots[k].t = 0.0;
                *sfx |= SFX_POLE_FALL;
            }
        }
        if i == 0 {
            h.to_slide = NONE;
        }
        i -= 1;
    }
}

/// Largo del clip de muerte (para la vista).
pub const DEATH_CLIP: f32 = DEATH_LEN;
