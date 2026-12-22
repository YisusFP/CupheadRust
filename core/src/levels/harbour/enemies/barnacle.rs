//! HarbourPlatformingLevelBarnacle (PlatformingLevelShootingEnemy): percebe fijo que lanza tres balas en parabola.
//! EnemyDatabase "barnacle": 35 de vida, AimMode.Spread a 60 grados, velocidad 700-1100, gravedad 1500, espera 0.1-1.
use super::barnacle_anim::*;
use super::cr::Ranged;
use super::shots::{self, SHOT_BARNACLE, SHOTS, Shot};
use super::types::Shape;
use super::util::rnd;
use crate::animctl::MiniAnimator;

pub const HP: f32 = 35.0;
const RANGE: f32 = 800.0;
const ANGLE: f32 = 60.0;
const SPEED: (f32, f32) = (700.0, 1100.0);
const GRAVITY: f32 = 1500.0;
const DELAY: (f32, f32) = (0.1, 1.0);
/// ProjectileRoot (escala 0.85 aplicada).
const ROOT_Y: f32 = 20.4;

#[derive(Clone, Copy)]
pub struct Barnacle {
    pub alive: bool,
    pub hp: f32,
    pub anim: MiniAnimator,
    cr: Ranged,
}

pub fn init() -> Barnacle {
    Barnacle { alive: true, hp: HP, anim: MiniAnimator::new(&TABLE, false), cr: Ranged::default() }
}

/// OnLevelStart.
pub fn on_start(b: &mut Barnacle, rng: &mut u32) {
    b.cr.start(rng, DELAY);
}

pub fn shape(p: (f32, f32)) -> Shape {
    Shape::Circle(p.0, p.1 - 42.7 * 0.85, 80.01 * 0.85)
}

/// ranged_cr y Animator. Devuelve true si sono AttackSFX.
pub fn update(
    b: &mut Barnacle,
    p: (f32, f32),
    target: (f32, f32),
    list: &mut [Shot; SHOTS],
    rng: &mut u32,
    dt: f32,
) -> bool {
    if !b.alive {
        return false;
    }
    let (dx, dy) = (target.0 - p.0, target.1 - p.1);
    if b.cr.step(dx * dx + dy * dy <= RANGE * RANGE, b.anim.state == S_SHOOT, dt) {
        b.anim.set_trigger(P_SHOOT);
    }
    let ev = b.anim.step(&TABLE, dt);
    if ev & (1 << EV_SHOOT) != 0 {
        // Shoot() en Spread: una velocidad para las tres (recta arriba, 180 - angulo y angulo)
        let speed = rnd(rng, SPEED);
        for rot in [90.0, 180.0 - ANGLE, ANGLE] {
            shots::spawn(list, SHOT_BARNACLE, (p.0, p.1 + ROOT_Y), rot, speed, GRAVITY);
        }
    }
    ev & (1 << EV_ATTACKSFX) != 0
}
