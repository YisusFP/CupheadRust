//! Lo que vuela: el racimo de la Baronesa, los chicles, las salpicaduras y las cabezas que persiguen.
use super::boxes::{ball, rect};
use super::fx::{self, Effects, FxKind};
use super::orbit;
use super::*;

pub type Shots = Pool<Proj, N_SHOTS>;

/// `Proj::tag`. Los tres primeros son las bolas de un racimo (la ultima es rosa).
pub const BUNCH_PINK: u8 = 2;
pub const GUMBALL: u8 = 3;
pub const SPLASH: u8 = 4;

/// Radio de las tres bolas del prefab; donde va cada una, en [`orbit`].
const BUNCH_R: [f32; 3] = [39.53, 36.0, 37.19];
/// El racimo crece durante sus primeros 0.3 s.
const GROW: f32 = 0.3;
/// `projectileHP`, guardado en `Proj::ttl` (aqui nadie lo descuenta).
const BUNCH_HP: f32 = 3.0;
const STEP: f32 = 1.0 / 60.0;
/// Lo que dura encendida una bola del racimo golpeada, en `Proj::bounces`.
pub const LIT_FRAMES: u8 = 3;
const GUM_R: f32 = 14.91;
/// Donde el chicle toca el suelo. Steam: vuela hasta y = -236.3 y se queda pegado donde cae, entre -236.9 y -254.
const GUM_LAND: f32 = -236.5;
/// La salpicadura lastima 0.333 s y su efecto dura 0.458 s.
const SPLASH_HURTS: f32 = 0.333;
const SPLASH_END: f32 = 0.458;

pub fn bunch(shots: &mut Shots, from: (f32, f32), at: (f32, f32), aim_from: (f32, f32), speed: f32) {
    let (ux, uy) = unit_to(aim_from.0, aim_from.1, at.0, at.1);
    for (tag, r) in BUNCH_R.iter().enumerate() {
        let kind = if tag as u8 == BUNCH_PINK { 2 } else { 1 };
        let (vx, vy) = (ux * speed, uy * speed);
        // su `Update` empieza a mover un cuadro despues de nacer (212544 f3286 -> f3287)
        let (x, y) = (from.0 - vx * STEP, from.1 - vy * STEP);
        shots.add(Proj { kind, tag: tag as u8, ttl: BUNCH_HP, x, y, vx, vy, r: *r, ..Proj::default() });
    }
}

pub fn gumball(shots: &mut Shots, x: f32, y: f32, vx: f32, vy: f32) {
    // `bounces`: cual de las seis bolas, sin gastar azar de la pelea
    let ball = ((vx.to_bits() >> 5) % 6) as u8;
    shots.add(Proj { kind: 1, tag: GUMBALL, bounces: ball, x, y, vx, vy, r: GUM_R, ..Proj::default() });
}

/// `StartSplashes`: tres a cada lado de `x`, una cada 0.4 s (`t` negativo = aun no sale).
pub fn splashes(shots: &mut Shots, x: f32) {
    for (side, order) in [(1.0, [0u8, 1, 2]), (-1.0, [2, 0, 1])] {
        for (i, k) in order.iter().enumerate() {
            let at = x + side * (200.0 + 75.0 * *k as f32);
            // `vx` guarda el lado: la caja va espejada
            // `bounces`: cual de los tres clips (a, b, c)
            let p = Proj { kind: 1, tag: SPLASH, bounces: *k, x: at, y: FLOOR, vx: side, ..Proj::default() };
            shots.add(Proj { t: -0.4 * i as f32, ..p });
        }
    }
}

/// Cuanto ha crecido el racimo (0..1).
pub fn growth(p: &Proj) -> f32 {
    (p.t / GROW).clamp(0.0, 1.0)
}

/// La caja con la que ahora mismo existe el proyectil.
pub fn shape(p: &Proj) -> Option<PlacedBox> {
    match p.tag {
        _ if p.kind == 0 => None,
        GUMBALL => Some(ball(p.x, p.y, p.r, HitRole::Hazard)),
        SPLASH => {
            let x = p.x - 13.0 * p.vx;
            (0.0..SPLASH_HURTS).contains(&p.t).then(|| rect(x, p.y + 15.8, 89.2, 28.57, HitRole::Hazard))
        }
        tag => {
            let s = growth(p);
            let (dx, dy) = orbit::offset(tag as usize, p.t);
            Some(ball(p.x + dx * s, p.y + dy * s, p.r * s, HitRole::Both))
        }
    }
}

/// Las bolas de un racimo se pueden romper.
pub fn destructible(p: &Proj) -> bool {
    p.kind != 0 && p.tag <= BUNCH_PINK
}

pub fn step(shots: &mut Shots, fx: &mut Effects, gravity: f32, dt: f32) {
    for p in shots.active_mut().iter_mut().filter(|p| p.kind != 0) {
        p.t += dt;
        let gone = match p.tag {
            GUMBALL => {
                p.x += p.vx * dt;
                p.y += p.vy * dt;
                p.vy -= gravity * dt;
                let down = p.y <= GUM_LAND;
                if down {
                    fx::spawn(fx, FxKind::Gum, p.bounces, p.x, p.y);
                }
                down
            }
            SPLASH => p.t >= SPLASH_END,
            _ => {
                p.bounces = p.bounces.saturating_sub(1);
                p.x += p.vx * dt;
                p.y += p.vy * dt;
                p.x < LEFT - 150.0 || p.x > 800.0 || p.y < -500.0 || p.y > 600.0
            }
        };
        if gone {
            p.kind = 0;
        }
    }
    shots.trim();
}

/// `BaronessLevelFollowingProjectile`: va hacia donde estaba el jugador, se detiene, vuelve a apuntar y al final sigue de largo.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Head {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    tx: f32,
    ty: f32,
    /// Reloj del tramo; negativo = esperando para volver a apuntar.
    t: f32,
    count: u8,
    flying: bool,
    vx: f32,
    vy: f32,
}

impl Slot for Head {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

/// `BaronessTossPoint`.
const TOSS_FROM: (f32, f32) = (163.0, 118.0);
/// Radio medido en Steam.
const HEAD_R: f32 = 23.23;

impl Head {
    pub fn toss(player: (f32, f32)) -> Self {
        let (x, y) = TOSS_FROM;
        Head { alive: true, x, y, tx: player.0, ty: player.1, ..Head::default() }
    }

    pub fn step(&mut self, p: &props::VonBonbon, player: (f32, f32), dt: f32) {
        let step = p.final_speed * dt;
        if self.flying {
            self.x += self.vx * dt;
            self.y += self.vy * dt;
            self.alive = (LEFT - 200.0..800.0).contains(&self.x) && (-500.0..600.0).contains(&self.y);
            return;
        }
        let t0 = self.t;
        self.t += dt;
        if t0 < 0.0 {
            if self.t >= 0.0 {
                (self.tx, self.ty) = player;
                self.t = 0.0;
            }
            return;
        }
        let (dx, dy) = (self.tx - self.x, self.ty - self.y);
        if dx * dx + dy * dy <= step * step {
            (self.x, self.y) = (self.tx, self.ty);
        } else {
            let (ux, uy) = unit_to(self.x, self.y, self.tx, self.ty);
            self.x += ux * step;
            self.y += uy * step;
        }
        if self.t >= p.final_move_secs {
            self.count += 1;
            if self.count > p.final_redirects {
                let (ux, uy) = unit_to(self.x, self.y, player.0, player.1);
                (self.vx, self.vy) = (ux * p.final_speed, uy * p.final_speed);
                self.flying = true;
            } else {
                self.t = -p.final_redirect_delay;
            }
        }
    }

    pub fn shape(&self) -> PlacedBox {
        ball(self.x + 2.74, self.y - 6.64, HEAD_R, HitRole::Hazard)
    }
}
