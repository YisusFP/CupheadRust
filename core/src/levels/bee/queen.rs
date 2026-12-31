//! Fase 2: la reina (`BeeLevelQueen`) y sus hechizos, triangulos y seguidores, y la transformacion en avion.
//!
//! Tiempos medidos (222556, 222117): aviso 91 cuadros, `spell_start` 32, la carga sale en el primer multiplo de 20
//! cuadros que cubre `chargeTime`, `charge_end` 7, `attack_start` 13 (ahi nace el hechizo), y el ataque sale en el
//! primer multiplo de 10 que cubre `attackTime`. La carga siguiente cuenta desde que vencio `attackTime`.
use super::*;

pub const N_TRIANGLES: usize = 4;
pub const N_FOLLOWERS: usize = 3;
pub const N_SEEDS: usize = 24;
pub const FOLLOWER_R: f32 = 78.0;
pub const SEED_R: f32 = 20.0;
/// Circunradio del collider del triangulo (caja de traza: medio ancho 103).
pub const TRIANGLE_R: f32 = 118.0;
pub const SPELL_X: f32 = 290.0;
/// Bocas del triangulo: desplazamiento y angulo de disparo.
const MUZZLES: [(f32, f32, f32); 3] = [(0.5, 116.8, 90.0), (-101.6, -57.9, -152.7), (100.2, -56.9, -29.7)];

pub const WARNING: u16 = 91;
pub const SPELL_START: u16 = 32;
const CHARGE_STEP: u16 = 20;
const CHARGE_END: u16 = 7;
const ATTACK_START: u16 = 13;
const ATTACK_STEP: u16 = 10;
const REPEAT: u16 = 7;
/// Primera rafaga del triangulo, contada desde que se pone en marcha (222117: f2019, f2103, f2188).
pub const FIRST_VOLLEY: u16 = 7;
pub const ATTACK_END: u16 = 20;
/// Clave de un collider: cuadro, salida hacia afuera, y, semiejes.
type BoxKey = (u16, f32, f32, f32, f32);
/// Colliders del hechizo (222556 f2560..f2588): cuadro, salida hacia afuera, y, semiejes.
const GROW: [BoxKey; 7] = [
    (0, 180.0, 400.0, 80.0, 125.0),
    (6, 184.4, 301.0, 82.0, 155.0),
    (12, 188.7, 209.3, 85.4, 185.0),
    (18, 193.8, 169.0, 97.9, 200.0),
    (22, 196.0, 175.1, 111.9, 200.0),
    (25, 198.2, 184.9, 123.4, 200.0),
    (28, 200.0, 190.0, 132.5, 200.0),
];
const SHRINK: [BoxKey; 3] = [
    (0, 200.0, 236.9, 132.5, 150.6),
    (10, 200.0, 374.9, 132.5, 12.6),
    (ATTACK_END, 200.0, 374.9, 132.5, 12.6),
];

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum Attack {
    Follower,
    Triangle,
    Chain,
}

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum Act {
    Idle,
    Warning,
    SpellStart,
    Charge,
    ChargeEnd,
    AttackStart,
    AttackLoop,
    Repeat,
    AttackEnd,
    Rest,
    /// Cadena: `t` cuenta desde el aviso (`chain.rs`).
    Chain,
    /// Transformacion en avion.
    Morph,
    Gone,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Queen {
    pub x: f32,
    pub y: f32,
    pub t: u16,
    /// Cuadros de carga que faltan (corre mientras la reina termina la animacion anterior).
    charge: u16,
    pub act: Act,
    pub attack: Attack,
    /// Lado del hechizo (±1) y `scale.x` de la cadena.
    pub side: f32,
    pub casts: u8,
}

impl Queen {
    pub const fn new() -> Self {
        Queen { x: 0.0, y: 0.0, t: 0, charge: 0, act: Act::Idle, attack: Attack::Follower, side: 1.0, casts: 0 }
    }

    pub fn enter(&mut self, act: Act) {
        (self.act, self.t) = (act, 0);
    }

    /// Collider del cuerpo durante un hechizo (centro x, y, semiejes).
    pub fn spell_box(&self) -> Option<(f32, f32, f32, f32)> {
        let (table, t): (&[BoxKey], u16) = match self.act {
            Act::SpellStart => (&GROW, self.t),
            Act::Charge | Act::AttackStart | Act::Repeat => (&GROW, 28),
            // Steam 222556 y anim_level_bee_queen_spell_attack_loop_follower.anim.
            Act::ChargeEnd => return Some((self.x + self.side * 200.0, 206.4, 132.5, 183.6)),
            Act::AttackLoop => return Some((self.x + self.side * 200.0, 213.6, 132.5, 176.4)),
            Act::AttackEnd => (&SHRINK, self.t),
            _ => return None,
        };
        let i = table.iter().position(|k| k.0 >= t).unwrap_or(table.len() - 1);
        let (a, b) = (table[i.saturating_sub(1)], table[i]);
        let k = if b.0 > a.0 { f32::from(t.clamp(a.0, b.0) - a.0) / f32::from(b.0 - a.0) } else { 1.0 };
        let mix = |p: f32, q: f32| p + (q - p) * k;
        Some((self.x + self.side * mix(a.1, b.1), mix(a.2, b.2), mix(a.3, b.3), mix(a.4, b.4)))
    }
}

/// Triangulo: aparece sobre el jugador, gira y avanza disparando desde sus tres puntas.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Triangle {
    pub alive: bool,
    pub spin: i8,
    pub t: u16,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub angle: f32,
    pub volleys: u8,
}

impl Slot for Triangle {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Triangle {
    /// Vertices del collider.
    pub fn corners(&self) -> [(f32, f32); 3] {
        [90.0, 210.0, 330.0].map(|a| {
            let (ux, uy) = rotate(1.0, 0.0, a + self.angle);
            (self.x + ux * TRIANGLE_R, self.y + uy * TRIANGLE_R)
        })
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Follower {
    pub alive: bool,
    pub t: u16,
    pub x: f32,
    pub y: f32,
    /// Rumbo en grados.
    pub heading: f32,
    /// Cuadros antes de poder parrearlo otra vez.
    pub cooldown: u16,
}

impl Slot for Follower {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

/// Cuadros que tarda el seguidor en llegar a su velocidad.
const FOLLOW_RAMP: u16 = 120;

fn outside(x: f32, y: f32) -> bool {
    x.abs() > 680.0 + 175.0 || !(-600.0 - 175.0..=500.0 + 175.0).contains(&y)
}

impl BeeState {
    pub(super) fn start_attack(&mut self, attack: Attack, rng: &mut u32) {
        let q = &mut self.queen;
        q.attack = attack;
        q.casts = 0;
        q.side = if rand_int(rng, 0, 2) == 0 { -1.0 } else { 1.0 };
        if attack == Attack::Chain {
            (q.x, q.y, q.side) = (-250.0, 0.0, 1.0);
            q.enter(Act::Chain);
        } else {
            (q.x, q.y) = (SPELL_X * q.side, 0.0);
            q.enter(Act::Warning);
        }
    }

    fn spell(&self) -> (u16, u16, u8, u16) {
        let p = self.props();
        match self.queen.attack {
            Attack::Triangle => (p.triangle.charge, p.triangle.attack, p.triangle.count, p.triangle.hesitate),
            _ => (p.follower.charge, p.follower.attack, p.follower.count, p.follower.hesitate),
        }
    }

    pub(super) fn step_queen(&mut self, player: (f32, f32), rng: &mut u32) {
        let (charge, attack, count, hesitate) = self.spell();
        self.queen.t = self.queen.t.saturating_add(1);
        self.queen.charge = self.queen.charge.saturating_sub(1);
        let t = self.queen.t;
        match self.queen.act {
            Act::Warning if t >= WARNING => self.queen.enter(Act::SpellStart),
            Act::SpellStart if t >= SPELL_START => {
                self.queen.charge = charge + 1;
                self.queen.enter(Act::Charge);
            }
            Act::Charge if self.queen.charge == 0 && t.is_multiple_of(CHARGE_STEP) => self.queen.enter(Act::ChargeEnd),
            Act::ChargeEnd if t >= CHARGE_END => self.queen.enter(Act::AttackStart),
            Act::AttackStart if t >= ATTACK_START => {
                self.cast(player, rng);
                self.queen.casts += 1;
                self.queen.enter(Act::AttackLoop);
            }
            Act::AttackLoop => {
                if t == attack + 1 {
                    self.queen.charge = charge + 1;
                }
                if t > attack && t.is_multiple_of(ATTACK_STEP) {
                    let more = self.queen.casts < count;
                    self.queen.enter(if more { Act::Repeat } else { Act::AttackEnd });
                }
            }
            Act::Repeat if t >= REPEAT => self.queen.enter(Act::Charge),
            Act::AttackEnd if t > ATTACK_END => {
                self.queen.x = 0.0;
                self.queen.enter(Act::Rest);
            }
            Act::Rest if t > hesitate => self.queen.enter(Act::Idle),
            Act::Chain => self.step_chain(),
            Act::Morph => self.step_morph(),
            _ => {}
        }
    }

    fn cast(&mut self, player: (f32, f32), rng: &mut u32) {
        if self.queen.attack == Attack::Triangle {
            let angle = rand_range(rng, 0.0, 360.0);
            let spin = if rand_int(rng, 0, 2) == 0 { -1 } else { 1 };
            let tri = Triangle { alive: true, spin, t: 0, x: player.0, y: player.1, vx: 0.0, vy: 0.0, angle, volleys: 0 };
            self.triangles.add(tri);
        } else {
            // followerRoot = reina + (-295, 159)·lado; Unity `Random.Range(-1, 1)` entero solo devuelve -1 o 0.
            let (dx, dy) = (rand_int(rng, -1, 1) as f32, rand_int(rng, -1, 1) as f32);
            let r = rand_range(rng, 0.0, 200.0) / sqrtf((dx * dx + dy * dy).max(1.0));
            let (x, y) = (-5.0 * self.queen.side + dx * r, 159.0 + dy * r);
            self.followers.add(Follower { alive: true, t: 0, x, y, heading: 0.0, cooldown: 0 });
        }
    }

    pub(super) fn step_spells(&mut self, player: (f32, f32), dt: f32) {
        for s in self.seeds.active_mut().iter_mut().filter(|s| s.kind != 0) {
            s.step(&Motion::Linear, player, 0.0, dt);
            if outside(s.x, s.y) || s.ttl <= 0.0 {
                s.kind = 0;
            }
        }
        self.seeds.trim();
        self.step_triangles(player, dt);
        self.step_followers(player, dt);
    }

    fn step_triangles(&mut self, player: (f32, f32), dt: f32) {
        let p = &self.props().triangle;
        for i in 0..self.triangles.used() {
            let mut tri = self.triangles[i];
            if !tri.alive {
                continue;
            }
            tri.t += 1;
            if tri.t == p.intro {
                let (ux, uy) = unit_to(tri.x, tri.y, player.0, player.1);
                (tri.vx, tri.vy) = (ux, uy);
            }
            if tri.t >= p.intro {
                let age = tri.t - p.intro;
                let ramp = (f32::from(age) * dt).min(1.0);
                tri.x += tri.vx * p.speed * ramp * dt;
                tri.y += tri.vy * p.speed * ramp * dt;
                tri.angle += f32::from(tri.spin) * p.spin * ramp * dt;
                if tri.volleys < p.volleys && age >= FIRST_VOLLEY + p.child_every * u16::from(tri.volleys) {
                    tri.volleys += 1;
                    self.volley(&tri, p.child_speed);
                }
                tri.alive = !outside(tri.x, tri.y);
            }
            self.triangles[i] = tri;
        }
        self.triangles.trim();
    }

    fn volley(&mut self, tri: &Triangle, speed: f32) {
        for (mx, my, dir) in MUZZLES {
            let (ox, oy) = rotate(mx, my, tri.angle);
            let (ux, uy) = rotate(1.0, 0.0, dir + tri.angle);
            let (x, y, vx, vy) = (tri.x + ox, tri.y + oy, ux * speed, uy * speed);
            self.seeds.add(Proj { kind: 2, x, y, vx, vy, r: SEED_R, ttl: 8.0, ..Proj::default() });
        }
    }

    fn step_followers(&mut self, player: (f32, f32), dt: f32) {
        let p = &self.props().follower;
        for f in self.followers.active_mut().iter_mut().filter(|f| f.alive) {
            f.t += 1;
            f.cooldown = f.cooldown.saturating_sub(1);
            if f.t < p.intro {
                continue;
            }
            let age = f.t - p.intro;
            let toward = angle_of(player.0 - f.x, player.1 - f.y);
            // `BeeLevelQueenFollower`: parte mirando a 0° y gira con `Quaternion.Slerp` hacia `player.center`.
            if age < FOLLOW_RAMP + p.homing {
                let mut diff = wrap_degrees(toward - f.heading);
                if diff > 180.0 {
                    diff -= 360.0;
                }
                f.heading += diff * (p.turn * dt).min(1.0);
            }
            let speed = p.speed * (f32::from(age) / f32::from(FOLLOW_RAMP)).min(1.0);
            let (ux, uy) = rotate(1.0, 0.0, f.heading);
            f.x += ux * speed * dt;
            f.y += uy * speed * dt;
            f.alive = !outside(f.x, f.y);
        }
        self.followers.trim();
    }
}
