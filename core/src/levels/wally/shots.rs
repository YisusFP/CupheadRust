//! Todo lo que vuela contra el avion, como `Proj` de LevelKit (`tag` = [`Kind`], `kind` 2 = rosa).
//! `Proj::bounces` es la variante del dibujo, salvo en las pildoras (1 = ya cae).
use super::fx::FxKind;
use super::*;
use crate::levels::proj::{angle_of, unit_to};
use crate::math::{cosf, sinf};
use core::f32::consts::PI;

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Kind {
    Egg = 1,
    Shell,
    Feather,
    Laser,
    SonLaser,
    Pill,
    PinkPill,
    HalfA,
    HalfB,
    Apple,
    Boot,
    Fish,
    PinkBoot,
    Heart,
}

impl Kind {
    pub fn from_tag(t: u8) -> Kind {
        use Kind::*;
        const ALL: [Kind; 14] =
            [Egg, Shell, Feather, Laser, SonLaser, Pill, PinkPill, HalfA, HalfB, Apple, Boot, Fish, PinkBoot, Heart];
        ALL[(t.max(1) as usize - 1).min(ALL.len() - 1)]
    }

    fn radius(self) -> f32 {
        use Kind::*;
        match self {
            Egg => 50.0,
            Shell => 25.0,
            SonLaser => 16.0,
            Pill | PinkPill => 32.0,
            HalfA | HalfB => 20.0,
            Apple | Boot | Fish => 26.0,
            PinkBoot => 28.0,
            Heart => 16.53,
            // cajas: radio que las envuelve
            Feather => 50.0,
            Laser => 58.0,
        }
    }

    pub fn garbage(self) -> bool {
        matches!(self, Kind::Apple | Kind::Boot | Kind::Fish | Kind::PinkBoot)
    }
}

/// Caja del `HandBullet` (laser de la casa), del laser del hijo y de la pluma, giradas con su rumbo.
pub const LASER_HALF: (f32, f32) = (50.0, 30.0);
pub const SON_LASER_HALF: (f32, f32) = (65.0, 22.0);
pub const FEATHER_HALF: (f32, f32) = (50.0, 8.0);
const LASER_SIDE: f32 = 7.0;
const FEATHER_SIDE: f32 = 5.0;
/// El collider de la pildora queda 2 px arriba de su `transform`.
const PILL_UP: f32 = 2.0;
/// El huevo se rompe al llegar a `Level.Left`; los cascarones salen 42 px a la derecha.
const EGG_BREAK_X: f32 = -640.0;
const SHELL_DX: f32 = 42.0;
/// `velocity.y -= 10` por cuadro fijo.
const PILL_GRAVITY: f32 = 600.0;
/// La basura solo se mueve un cuadro de cada dos.
const GARBAGE_RATE: f32 = 0.5;
const GARBAGE_FLOOR: f32 = -560.0;
const NO_FLOOR: f32 = -1.0e6;

impl WallyState {
    pub(super) fn spawn_shot(&mut self, k: Kind, x: f32, y: f32, vx: f32, vy: f32) {
        let pink = matches!(k, Kind::SonLaser | Kind::PinkBoot | Kind::PinkPill);
        let kind = if pink { 2 } else { 1 };
        let pill = matches!(k, Kind::Pill | Kind::PinkPill);
        let bounces = if pill { 0 } else { self.next_look() };
        self.shots.add(Proj { kind, tag: k as u8, bounces, x, y, vx, vy, r: k.radius(), ttl: 30.0, t: 0.0 });
    }

    /// `Variant` y giro al azar de Unity: solo se ve, asi que no gasta el azar de la pelea.
    fn next_look(&mut self) -> u8 {
        self.look = self.look.wrapping_mul(13).wrapping_add(59);
        self.look >> 4
    }

    /// Cascarones al romperse: 2 en Simple, 3 en Regular, 5 en Expert.
    fn break_egg(&mut self, x: f32, y: f32, speed: f32) {
        let angles: &[f32] = match self.difficulty {
            DIFF_EASY => &[90.0, -90.0],
            DIFF_NORMAL => &[0.0, -45.0, 45.0],
            _ => &[0.0, -45.0, 45.0, 90.0, -90.0],
        };
        self.fx.add(FxKind::EggBreak, x, y);
        for &a in angles {
            let rad = a * PI / 180.0;
            self.spawn_shot(Kind::Shell, x + SHELL_DX, y, cosf(rad) * speed, sinf(rad) * speed);
        }
    }

    /// La pildora se parte en dos mitades opuestas, una hacia el jugador; las de una rosa se parrean.
    fn split_pill(&mut self, x: f32, y: f32, player: (f32, f32), pink: bool) {
        let speed = self.props().nurses.bullet_speed;
        let (ux, uy) = unit_to(x, y, player.0, player.1);
        for (k, s) in [(Kind::HalfA, 1.0), (Kind::HalfB, -1.0)] {
            let r = k.radius();
            let kind = if pink { 2 } else { 1 };
            let (vx, vy) = (ux * speed * s, uy * speed * s);
            self.shots.add(Proj { kind, tag: k as u8, bounces: 0, x, y, vx, vy, r, ttl: 30.0, t: 0.0 });
        }
    }

    pub(super) fn step_shots(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props();
        for i in 0..self.shots.used() {
            let mut s = self.shots.active()[i];
            if s.kind == 0 {
                continue;
            }
            let k = Kind::from_tag(s.tag);
            if k.garbage() {
                let h = dt * GARBAGE_RATE;
                s.t += dt;
                s.x += s.vx * h;
                s.y += s.vy * h;
                if s.y >= p.garbage.max_y || s.vy < p.garbage.speed_y {
                    s.vy = (s.vy - 4.0 * p.garbage.speed_y * h).max(-p.garbage.speed_y);
                }
            } else if matches!(k, Kind::Pill | Kind::PinkPill) && s.bounces == 0 {
                s.step(&Motion::Linear, player, NO_FLOOR, dt);
                if s.y >= p.nurses.pill_max_y {
                    (s.bounces, s.t) = (1, 0.0);
                }
            } else if matches!(k, Kind::Pill | Kind::PinkPill) {
                let fall = Motion::Gravity { gravity: PILL_GRAVITY, restitution: 0.0, bounces: 0 };
                s.step(&fall, player, NO_FLOOR, dt);
                if s.t >= p.nurses.explode_delay {
                    self.shots.active_mut()[i].kind = 0;
                    self.split_pill(s.x, s.y, player, k == Kind::PinkPill);
                    continue;
                }
            } else {
                s.step(&Motion::Linear, player, NO_FLOOR, dt);
            }
            if k == Kind::Egg && s.x < EGG_BREAK_X {
                self.shots.active_mut()[i].kind = 0;
                self.break_egg(s.x, s.y, -s.vx);
                continue;
            }
            if s.x.abs() > 760.0 || s.y > 520.0 || s.y < GARBAGE_FLOOR || s.ttl <= 0.0 {
                s.kind = 0;
            }
            self.shots.active_mut()[i] = s;
        }
        self.shots.trim();
    }
}

/// Centro del collider.
pub fn center(s: &Proj) -> (f32, f32) {
    let side = match Kind::from_tag(s.tag) {
        Kind::Laser => LASER_SIDE,
        Kind::Feather => FEATHER_SIDE,
        Kind::Pill | Kind::PinkPill => return (s.x, s.y + PILL_UP),
        _ => return (s.x, s.y),
    };
    let h = heading(s);
    (s.x - sinf(h) * side, s.y + cosf(h) * side)
}

/// Angulo (radianes) del rumbo, para las cajas giradas.
pub fn heading(s: &Proj) -> f32 {
    angle_of(s.vx, s.vy) * PI / 180.0
}
