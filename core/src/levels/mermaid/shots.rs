//! Todos los proyectiles enemigos: grito (`YellProjectile`), abanico y teledirigido de los peces, pez que salta,
//! bala de cañon y espiral de la tortuga, balas de anguila, craneos (`SkullBubble`), rayo del ojo (`HeadBlast`) y
//! pilares de coral (`YellowDot`).
use super::props::{BUBBLE_SPEED, WAVE_AMOUNT, WAVE_SPEED};
use super::util::{num, token};
use super::*;
use crate::math::{atan2f, cosf, sinf, sqrtf};
use core::f32::consts::{FRAC_PI_2, PI};

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Kind {
    Yell = 1,
    Spread,
    Homer,
    Fish,
    Cannon,
    Spiral,
    EelShot,
    Skull,
    Blast,
    Dot,
}

impl Kind {
    pub fn from_tag(t: u8) -> Kind {
        use Kind::*;
        [Yell, Spread, Homer, Fish, Cannon, Spiral, EelShot, Skull, Blast, Dot][(t.clamp(1, 10) - 1) as usize]
    }
}

/// `launchSpeed`, `stopTime`, `waitTime` y `attackEaseTime` del grito.
const YELL_LAUNCH: f32 = 2500.0;
const YELL_STOP: f32 = 0.4125;
/// 25 cuadros frenando y 6 parado: Unity cuenta cada tramo desde cero, en pasos enteros.
const YELL_AIM: f32 = 31.0 / 60.0 - 1e-4;
const YELL_EASE: f32 = 0.25;

/// Un craneo que ya toco al avion (`isDead`, en `Proj::bounces`): sigue la onda mientras revienta la burbuja y despues cae,
/// 205 px/s y 25 mas por cuadro (`224505` f4643..4690). `Proj::ttl` cuenta desde el golpe.
pub const POPPED: u8 = 1;
pub(super) const POP: f32 = 13.0 / 60.0;
const POP_FALL: f32 = 1500.0;

/// `PolygonCollider2D` de `FlyingMermaid_Fish_A.prefab` y `FlyingMermaid_Fish_C.prefab` (escala 1, sin rotacion).
const FISH_POLY: [(f32, f32); 4] =
    [(-17.491516, 66.9306), (177.0832, -71.325035), (-50.7126, -130.55199), (-231.26492, -16.108826)];

/// Interseccion exacta entre el poligono convexo de [`Kind::Fish`] en `(fx, fy)` y la caja `(bx, by, hw, hh)` (SAT).
pub(super) fn fish_hits_box(fx: f32, fy: f32, bx: f32, by: f32, hw: f32, hh: f32) -> bool {
    let v = FISH_POLY.map(|(px, py)| (fx + px - bx, fy + py - by));
    let (mut min_x, mut max_x, mut min_y, mut max_y) = (f32::MAX, f32::MIN, f32::MAX, f32::MIN);
    for &(x, y) in &v {
        (min_x, max_x) = (min_x.min(x), max_x.max(x));
        (min_y, max_y) = (min_y.min(y), max_y.max(y));
    }
    if max_x < -hw || min_x > hw || max_y < -hh || min_y > hh {
        return false;
    }
    for i in 0..4 {
        let (ax, ay) = v[i];
        let (cx, cy) = v[(i + 1) & 3];
        let (nx, ny) = (-(cy - ay), cx - ax);
        let (mut lo, mut hi) = (f32::MAX, f32::MIN);
        for &(x, y) in &v {
            let d = x * nx + y * ny;
            (lo, hi) = (lo.min(d), hi.max(d));
        }
        let r = hw * nx.abs() + hh * ny.abs();
        if hi < -r || lo > r {
            return false;
        }
    }
    true
}

/// Forma de un proyectil en el mundo.
pub fn shape(s: &Proj) -> Probe {
    let heading = || atan2f(s.vy, s.vx);
    match Kind::from_tag(s.tag) {
        Kind::Yell => {
            // al apuntar gira `direccion + 180`
            let a = if s.bounces > 0 { heading() + PI } else { 0.0 };
            let (sa, ca) = (sinf(a), cosf(a));
            let (ox, oy) = (-37.8, -3.15);
            Probe::Obb(s.x + ox * ca - oy * sa, s.y + ox * sa + oy * ca, 58.7, 36.77, a)
        }
        Kind::Spread | Kind::EelShot => Probe::Circle(s.x, s.y, 15.0),
        Kind::Homer => Probe::Circle(s.x, s.y, 45.0),
        Kind::Fish => Probe::Box(s.x, s.y, 85.0, 45.0),
        Kind::Cannon => Probe::Circle(s.x, s.y, 30.0),
        Kind::Spiral => {
            let a = heading();
            Probe::Circle(s.x + 35.0 * cosf(a), s.y + 35.0 * sinf(a), 15.0)
        }
        Kind::Skull => Probe::Circle(s.x, s.y - 14.2, 27.0),
        Kind::Blast => Probe::Box(s.x - 94.2, s.y + 10.5, 19.15, 80.6),
        Kind::Dot => Probe::Circle(s.x, s.y - 5.0, 36.1),
    }
}

impl MermaidState {
    /// Añade un proyectil. `extra` es el dato propio de cada tipo (ver `step_shots`).
    pub(super) fn shoot(&mut self, kind: Kind, pink: bool, at: (f32, f32), v: (f32, f32), extra: f32) {
        self.shots.add(Proj {
            kind: if pink { 2 } else { 1 },
            tag: kind as u8,
            bounces: 0,
            x: at.0,
            y: at.1,
            vx: v.0,
            vy: v.1,
            r: extra,
            ttl: 10.0,
            t: 0.0,
        });
    }

    pub(super) fn step_shots(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props();
        let mut boom: [(f32, f32); 4] = [(0.0, 0.0); 4];
        let mut n = 0;
        for s in self.shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
            let kind = Kind::from_tag(s.tag);
            // Unity no mueve el proyectil en el cuadro en que nace, salvo los que van en `FixedUpdate`: el grito (`223940` f521)
            // y el teledirigido (`224144` f479) ya avanzaron
            if s.ttl > 9.5 && !matches!(kind, Kind::Yell | Kind::Homer) {
                s.ttl = 9.0;
                continue;
            }
            s.t += dt;
            match kind {
                // (vx, vy) es la direccion unitaria
                Kind::Yell => {
                    let speed = if s.t < YELL_STOP {
                        YELL_LAUNCH * (1.0 - sinf(s.t / YELL_STOP * FRAC_PI_2))
                    } else if s.t < YELL_AIM {
                        0.0
                    } else {
                        if s.bounces == 0 {
                            s.bounces = 1;
                            (s.vx, s.vy) = unit_to(s.x, s.y, player.0, player.1);
                        }
                        let k = ((s.t - YELL_AIM) / YELL_EASE).min(1.0);
                        p.yell_speed * (1.0 - cosf(k * FRAC_PI_2))
                    };
                    s.x += s.vx * speed * dt;
                    s.y += s.vy * speed * dt;
                }
                // (vx, vy) direccion, `r` angulo de salida en grados
                Kind::Homer => {
                    if s.t <= p.homer_life {
                        let (tx, ty) = unit_to(s.x, s.y, player.0, player.1);
                        let turn = atan2f(s.vx * ty - s.vy * tx, s.vx * tx + s.vy * ty);
                        let (sa, ca) = {
                            let a = turn * (dt * p.homer_turn).min(1.0);
                            (sinf(a), cosf(a))
                        };
                        (s.vx, s.vy) = (s.vx * ca - s.vy * sa, s.vx * sa + s.vy * ca);
                        let (mut x, mut y) = (s.vx * p.homer_bullet, s.vy * p.homer_bullet);
                        if s.t < p.homer_ease {
                            let k = sinf(s.t / p.homer_ease * FRAC_PI_2);
                            let (lx, ly) = rotate(1.0, 0.0, s.r);
                            x = lx * p.homer_speed * (1.0 - k) + x * k;
                            y = ly * p.homer_speed * (1.0 - k) + y * k;
                        }
                        s.x += x * dt;
                        s.y += y * dt;
                    } else {
                        s.x += s.vx * p.homer_bullet * 1.4 * dt;
                        s.y += s.vy * p.homer_bullet * 1.4 * dt;
                    }
                }
                // la gravedad entra antes de mover (`223940`: primer paso +4.1 con vy0 = 300)
                Kind::Fish => {
                    s.vy -= 3200.0 * dt;
                    s.x += s.vx * dt;
                    s.y += s.vy * dt;
                }
                // vx = altura a la que revienta, vy = velocidad de salida; y = y0 + v t - 1000 t²
                Kind::Cannon => {
                    s.y += s.vy * dt - 1000.0 * dt * (2.0 * s.t - dt);
                    if s.t >= s.vy / 2000.0 && s.y <= s.vx && n < boom.len() {
                        boom[n] = (s.x, s.y);
                        n += 1;
                        s.kind = 0;
                    }
                }
                // (vx, vy) direccion, `r` pendiente de la perpendicular de la onda
                Kind::Skull => {
                    let len = sqrtf(1.0 + s.r * s.r);
                    let side = sinf(WAVE_SPEED * s.t) * WAVE_AMOUNT;
                    s.x += side / len + s.vx * BUBBLE_SPEED * dt;
                    s.y += side * s.r / len + s.vy * BUBBLE_SPEED * dt;
                    if s.bounces == POPPED {
                        s.ttl += dt;
                        let fall = s.ttl - POP - dt;
                        if fall > -1e-4 {
                            s.y -= (BUBBLE_SPEED + POP_FALL * fall) * dt;
                        }
                    }
                }
                _ => {
                    s.x += s.vx * dt;
                    s.y += s.vy * dt;
                }
            }
            if s.x.abs() > 800.0 || s.y < -600.0 || s.y > 800.0 || s.t > 10.0 {
                s.kind = 0;
            }
        }
        self.shots.trim();
        for &at in &boom[..n] {
            self.explode_cannon(at);
        }
    }

    /// La bala de cañon revienta en los angulos del patron ("350-35-...").
    fn explode_cannon(&mut self, at: (f32, f32)) {
        let p = self.props();
        let angles = token(p.turtle_strings[0], 0);
        for item in angles.split('-') {
            let (ux, uy) = rotate(1.0, 0.0, num(item));
            self.shoot(Kind::Spiral, false, at, (ux * p.turtle_spread, uy * p.turtle_spread), 0.0);
        }
    }
}
