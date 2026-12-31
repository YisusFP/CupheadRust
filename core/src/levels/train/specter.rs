//! Fase 1, `TrainLevelBlindSpecter` y sus ojos, que rebotan hacia la izquierda.
use super::cart::Cart;
use super::fx::{Effects, FxKind};
use super::props;
use super::*;

pub const N_EYES: usize = 20;
pub const EYE_R: f32 = 35.0;
/// `EyeRoot` lo mueve la animacion: los dos ojos de cada vuelta de `attack_loop` y el de `attack_end`.
pub const EYE_A: (f32, f32) = (252.8, -266.2);
pub const EYE_B: (f32, f32) = (399.8, -268.1);
pub const EYE_LAST: (f32, f32) = (220.1, -170.2);
const EYE_END_X: f32 = -740.0;
/// Cuadros del aplastado entre rebote y rebote.
const SQUASH: f32 = 6.0;

pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
pub const ATTACK_START: u8 = 2;
pub const ATTACK_LOOP: u8 = 3;
pub const ATTACK_END: u8 = 4;
pub const DEATH: u8 = 5;
/// Segundos de intro que ya van en el primer cuadro de pelea (235541: norm 0.91).
pub const INTRO_DONE: f32 = 1.96;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Specter {
    pub hp: f32,
    pub clip: u8,
    pub t: f32,
    wait: f32,
    shots: u8,
}

impl Specter {
    /// `idle` empieza en f13 (235541); lo anterior es `INTRO_DONE`.
    pub fn new(hp: f32) -> Self {
        Specter { hp, clip: INTRO, t: 0.0, wait: 0.0, shots: 0 }
    }

    pub fn present(&self) -> bool {
        self.hp > 0.0
    }

    /// Collider (centro, semiejes): sigue a la animacion (235541 `B BlindSpecter`).
    pub fn body(&self) -> (f32, f32, f32, f32) {
        if self.clip == IDLE { (473.3, -85.4, 153.5, 194.0) } else { (397.0, -76.0, 230.0, 220.0) }
    }

    fn set(&mut self, clip: u8) {
        (self.clip, self.t) = (clip, 0.0);
    }

    pub fn kill(&mut self) {
        self.hp = 0.0;
        self.set(DEATH);
    }

    fn fire(&mut self, p: &props::Specter, root: (f32, f32), eyes: &mut Pool<Eye, N_EYES>, rng: &mut u32) {
        let v = rand_range(rng, 0.0, 1.0);
        let lerp = |(a, b): (f32, f32)| a + (b - a) * v;
        let time_x = rand_range(rng, p.time_x.0, p.time_x.1);
        let flip = self.shots % 2 == 1;
        eyes.add(Eye { flip, ..Eye::new(root, time_x, lerp(p.time_y), lerp(p.height), p.eye_hp) });
        self.shots += 1;
    }

    pub fn step(&mut self, p: &props::Specter, eyes: &mut Pool<Eye, N_EYES>, rng: &mut u32, dt: f32) {
        self.t += dt;
        if !self.present() {
            return;
        }
        let volley = p.loops * 2;
        match self.clip {
            INTRO if reached(self.t, 13.0) => {
                self.set(IDLE);
                self.wait = 122.0; // 235541: f13 -> f135
            }
            IDLE if reached(self.t, self.wait) => {
                self.shots = 0;
                self.set(ATTACK_START);
            }
            ATTACK_START if reached(self.t, 18.0) => self.set(ATTACK_LOOP),
            ATTACK_LOOP => {
                if self.shots < volley && reached(self.t, 2.0 + 30.0 * self.shots as f32) {
                    let root = if self.shots.is_multiple_of(2) { EYE_A } else { EYE_B };
                    self.fire(p, root, eyes, rng);
                }
                if self.shots >= volley && reached(self.t, 60.0 * p.loops as f32) {
                    self.set(ATTACK_END);
                }
            }
            ATTACK_END => {
                if self.shots == volley && reached(self.t, 2.0) {
                    self.fire(p, EYE_LAST, eyes, rng);
                }
                if reached(self.t, 18.0) {
                    self.set(IDLE);
                    self.wait = p.hesitate * 60.0 + 2.0;
                }
            }
            _ => {}
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Eye {
    pub alive: bool,
    pub leg: u8,
    pub hp: f32,
    pub x: f32,
    pub y: f32,
    pub time_x: f32,
    pub time_y: f32,
    pub top: f32,
    /// Donde nacio: a esa altura vuelve cuando no toca el vagon.
    root: (f32, f32),
    base: f32,
    pub age: f32,
    pub flip: bool,
    pub flash: f32,
    leg_t: f32,
}

impl Slot for Eye {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Eye {
    pub fn new(root: (f32, f32), time_x: f32, time_y: f32, top: f32, hp: f32) -> Self {
        let (x, y) = root;
        Eye { alive: true, leg: 0, hp, x, y, time_x, time_y, top, root, base: y, age: 0.0, flip: false, flash: 0.0, leg_t: 0.0 }
    }

    /// Escala vertical del dibujo: tras tocar el suelo/vagon aplasta a 0.5 y luego a 0.3 (1 cuadro a 24 fps c/u).
    pub fn squash(&self) -> f32 {
        if self.leg != 2 {
            1.0
        } else if reached(self.leg_t, 5.0) {
            0.3
        } else if reached(self.leg_t, 2.5) {
            0.5
        } else {
            1.0
        }
    }

    pub fn step(&mut self, cart: &Cart, dt: f32) {
        self.age += dt;
        self.leg_t += dt;
        self.flash -= dt;
        if self.age >= self.time_x {
            self.alive = false;
            return;
        }
        self.x = self.root.0 + (EYE_END_X - self.root.0) * (self.age / self.time_x);
        let p = self.leg_t / self.time_y;
        match self.leg {
            0 => {
                self.y = self.base + (self.top - self.base) * ease_out_sine(p);
                if p >= 1.0 {
                    (self.leg, self.leg_t, self.base) = (1, 0.0, self.root.1);
                }
            }
            1 => {
                self.y = self.top + (self.base - self.top) * ease_in_sine(p);
                // rebota en el vagon: el siguiente salto sale de su `transform.y + 20`
                if cart.touches(self.x, self.y, EYE_R) {
                    self.base = cart.y + 20.0;
                    self.y = self.base;
                    (self.leg, self.leg_t) = (2, 0.0);
                } else if p >= 1.0 {
                    self.y = self.base;
                    (self.leg, self.leg_t) = (2, 0.0);
                }
            }
            _ => {
                if reached(self.leg_t, SQUASH) {
                    (self.leg, self.leg_t) = (0, 0.0);
                }
            }
        }
    }
}

pub fn step_eyes(eyes: &mut Pool<Eye, N_EYES>, cart: &Cart, fx: &mut Effects, dt: f32) {
    for e in eyes.active_mut().iter_mut().filter(|e| e.alive) {
        let falling = e.leg == 1;
        e.step(cart, dt);
        if falling && e.leg == 2 {
            fx.add(FxKind::EyeBounce, e.x, e.y);
        }
    }
    eyes.trim();
}
