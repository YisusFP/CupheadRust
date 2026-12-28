//! `TrainLevelGhostCannons`: el cuarto vagon dispara fantasmas que persiguen; al morir dejan una calavera rosa.
use super::cart::Cart;
use super::fx::{Effects, FxKind};
use super::props;
use super::*;
use crate::math::{atan2f, wrap_degrees};

pub const N_GHOSTS: usize = 6;
pub const N_SKULLS: usize = 6;
pub const SKULL_R: f32 = 35.0;
pub const GHOST_HALF: (f32, f32) = (30.0, 65.0);
/// `cannonRoots` con el tren ya en su sitio.
const ROOTS: [(f32, f32); 3] = [(-112.0, 85.0), (31.0, 91.0), (169.0, 85.0)];
/// Del disparo (`ShootAnim`) a que nace el fantasma.
const MUZZLE: f32 = 27.0;
const UP_Y: f32 = 500.0;
const UP_TIME: f32 = 0.4;
const EASE_TIME: f32 = 2.0;

pub const RISING: u8 = 0;
pub const WAITING: u8 = 1;
pub const HUNTING: u8 = 2;
pub const DYING: u8 = 3;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ghost {
    pub alive: bool,
    pub clip: u8,
    dropped: bool,
    pub hp: f32,
    pub x: f32,
    pub y: f32,
    from: f32,
    /// A donde quiere ir y a donde va de verdad, en grados (-90 = abajo); se dibuja hacia `heading`.
    pub angle: f32,
    pub heading: f32,
    pub t: f32,
    pub flash: f32,
    hunt: f32,
}

impl Slot for Ghost {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Ghost {
    /// Caja girada (el fantasma va de cabeza): centro, y angulo en radianes respecto de apuntar hacia abajo.
    pub fn body(&self) -> (f32, f32, f32) {
        let tilt = (self.heading + 90.0) * (core::f32::consts::PI / 180.0);
        (self.x - 5.0 * sinf(tilt), self.y + 5.0 * cosf(tilt), tilt)
    }

    pub fn touches_circle(&self, x: f32, y: f32, r: f32) -> bool {
        let (cx, cy, tilt) = self.body();
        let (s, c) = (sinf(tilt), cosf(tilt));
        let (dx, dy) = (x - cx, y - cy);
        circle_box(dx * c + dy * s, -dx * s + dy * c, r, 0.0, 0.0, GHOST_HALF.0, GHOST_HALF.1)
    }

    pub fn hurtable(&self) -> bool {
        self.alive && self.clip == HUNTING
    }

    pub fn die(&mut self) {
        (self.clip, self.t) = (DYING, 0.0);
    }

    /// `HomingProjectile.move_cr`.
    fn hunt(&mut self, p: &props::Ghouls, target: (f32, f32), dt: f32) {
        self.hunt += dt;
        let want = atan2f(target.1 - self.y, target.0 - self.x) * (180.0 / core::f32::consts::PI);
        let mut diff = wrap_degrees(want - self.angle);
        if diff > 180.0 {
            diff -= 360.0;
        }
        self.angle += diff * (dt * p.ghost_aim).min(1.0);
        let rad = self.angle * (core::f32::consts::PI / 180.0);
        let k = if self.hunt < EASE_TIME { ease_out_sine(self.hunt / EASE_TIME) } else { 1.0 };
        let vx = p.ghost_speed * cosf(rad) * k;
        let vy = -p.ghost_speed * (1.0 - k) + p.ghost_speed * sinf(rad) * k;
        self.x += vx * dt;
        self.y += vy * dt;
        self.heading = atan2f(vy, vx) * (180.0 / core::f32::consts::PI);
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Skull {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    from: f32,
    fallen: f32,
}

impl Slot for Skull {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Cannons {
    pub ghosts: Pool<Ghost, N_GHOSTS>,
    pub skulls: Pool<Skull, N_SKULLS>,
    pub cannon: u8,
    dir: i8,
    /// Segundos hasta el siguiente disparo (< 0 = sin empezar).
    wait: f32,
    /// Segundos para que salga el fantasma ya disparado (< 0 = ninguno).
    pub muzzle: f32,
    /// Ultimo canon que disparo y hace cuantos segundos (< 0 = ninguno).
    pub shot: u8,
    pub since: f32,
}

impl Cannons {
    pub fn new(rng: &mut u32) -> Self {
        Cannons {
            ghosts: Pool::default(),
            skulls: Pool::default(),
            cannon: rand_int(rng, 0, 3) as u8,
            dir: 1,
            wait: -1.0,
            muzzle: -1.0,
            shot: 0,
            since: -1.0,
        }
    }

    pub fn step(&mut self, p: &props::Ghouls, on: bool, dt: f32) {
        if self.since >= 0.0 {
            self.since += dt;
        }
        if self.muzzle >= 0.0 {
            self.muzzle += dt;
            if reached(self.muzzle, MUZZLE) {
                self.muzzle = -1.0;
                let (x, y) = ROOTS[self.shot as usize];
                let g = Ghost {
                    alive: true,
                    hp: p.ghost_hp,
                    x,
                    y,
                    from: y,
                    angle: -90.0,
                    heading: -90.0,
                    ..Ghost::default()
                };
                self.ghosts.add(g);
            }
        }
        if !on {
            return;
        }
        if self.wait < 0.0 {
            self.wait = p.init_delay + p.cannon_delay;
        }
        self.wait -= dt;
        if self.wait <= 0.0001 {
            self.wait += p.cannon_delay + 1.0;
            (self.shot, self.muzzle, self.since) = (self.cannon, 0.0, 0.0);
            let next = self.cannon as i8 + self.dir;
            let (next, dir) = match next {
                3.. => (1, -1),
                ..0 => (1, 1),
                n => (n, self.dir),
            };
            (self.cannon, self.dir) = (next as u8, dir);
        }
    }

    /// Fantasmas y calaveras que siguen en el aire. `target` es el centro del jugador.
    pub fn step_shots(&mut self, p: &props::Ghouls, target: (f32, f32), cart: &mut Cart, fx: &mut Effects, dt: f32) {
        for i in 0..self.ghosts.used() {
            let g = &mut self.ghosts[i];
            if !g.alive {
                continue;
            }
            g.t += dt;
            g.flash -= dt;
            match g.clip {
                RISING => {
                    g.y = g.from + (UP_Y - g.from) * (g.t / UP_TIME).min(1.0);
                    if reached(g.t, UP_TIME * 60.0) {
                        (g.clip, g.t) = (WAITING, 0.0);
                    }
                }
                WAITING if reached(g.t, p.ghost_delay * 60.0 + 1.0) => (g.clip, g.t) = (HUNTING, 0.0),
                HUNTING => {
                    g.hunt(p, target, dt);
                    g.alive = g.x.abs() < 1000.0 && g.y > -700.0 && g.y < 900.0;
                }
                DYING => {
                    let (x, y) = (g.x, g.y);
                    if !g.dropped && reached(g.t, 8.0) {
                        g.dropped = true;
                        self.skulls.add(Skull { alive: true, x, y, from: y, t: 0.0, fallen: 0.0 });
                    }
                    let g = &mut self.ghosts[i];
                    g.alive = !reached(g.t, 18.0);
                }
                _ => {}
            }
        }
        for s in self.skulls.active_mut().iter_mut().filter(|s| s.alive) {
            s.t += dt;
            // sube 100 px y despues cae acelerando hasta `skull_speed`
            let speed = p.skull_speed * ((s.t - UP_TIME) / UP_TIME).clamp(0.0, 1.0);
            s.fallen += speed * dt;
            s.y = s.from + 100.0 * ease_out_cubic(s.t / UP_TIME) - s.fallen;
            if let Some(side) = cart.valve_at(s.x, s.y, SKULL_R) {
                cart.activate(side);
                s.alive = false;
            } else if s.y < -325.0 || cart.touches(s.x, s.y, SKULL_R) {
                s.alive = false;
            }
            if !s.alive {
                fx.add(FxKind::SkullDie, s.x, s.y);
            }
        }
        self.ghosts.trim();
        self.skulls.trim();
    }
}
