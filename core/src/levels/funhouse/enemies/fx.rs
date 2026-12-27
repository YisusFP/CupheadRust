//! Efectos sin colision del nivel (`Effect` de Unity): variante, giro y espejo al azar con un RNG propio, asi que no
//! cambian la pelea. Cada uno dura lo que tarda su evento OnEffectComplete.

use super::{coin, next, range};
use crate::math::{cosf, sinf};

pub const NONE: u8 = 0;
/// Effect_Honk (3 variantes), hijo de la camara: `x`, `y` son relativos a ella.
pub const HONK: u8 = 1;
/// Funwall_Horn_FX (2), con espejo vertical al azar.
pub const HORN: u8 = 2;
/// Smoke_FX_Straight (0) y Smoke_FX_Diag (1) del canon.
pub const CANNON_SMOKE: u8 = 3;
/// FlyingBlimp_EnemyEffect (3): la estrella del canon al apagarse.
pub const STAR_POP: u8 = 4;
/// Jet_Explosion_FX y lo que va soltando: humo, lineas y 3 explosiones chicas.
pub const ROCKET: u8 = 5;
pub const ROCKET_SMOKE: u8 = 6;
pub const ROCKET_LINES: u8 = 7;
pub const ROCKET_MINI: u8 = 8;
/// SmallExplosion (3) con su rayo y sus estrellas (2).
pub const EXPLOSION: u8 = 9;
pub const LIGHTNING: u8 = 10;
pub const STARS: u8 = 11;

const N: usize = 24;
/// EffectRadius de Jet_Explosion_FX.
const MINI_RADIUS: f32 = 169.5;
/// anim_platforming_level_rocket_explosion: SpawnSmoke y los tres MiniExplosion.
const ROCKET_EVENTS: [f32; 4] = [0.0417, 0.2083, 0.2917, 0.5833];
/// SmallExplosion: lightningOnlyChance, starOnlyChance y starsPlusLightningChance.
const CHANCE: f32 = 0.3;

#[derive(Clone, Copy, Default)]
pub struct Fx {
    pub kind: u8,
    pub var: u8,
    pub flip_x: bool,
    pub flip_y: bool,
    pub x: f32,
    pub y: f32,
    /// Grados.
    pub rot: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Effects {
    rng: u32,
    pub list: [Fx; N],
}

fn life(kind: u8, var: u8) -> f32 {
    let pick = |v: [f32; 3]| v[(var as usize).min(2)];
    match kind {
        HONK => 0.9167,
        HORN => pick([0.3333, 0.375, 0.375]),
        CANNON_SMOKE | ROCKET => 0.5833,
        STAR_POP => pick([0.5, 0.5833, 0.4583]),
        ROCKET_SMOKE => 0.7917,
        ROCKET_LINES | LIGHTNING => 0.4583,
        ROCKET_MINI => 0.2917,
        EXPLOSION => pick([0.7083, 0.8333, 0.7917]),
        STARS => pick([0.625, 0.5833, 0.5833]),
        _ => 0.0,
    }
}

impl Effects {
    pub fn new(seed: u32) -> Effects {
        Effects { rng: (seed ^ 0x5F37_59DF).max(1), list: [Fx::default(); N] }
    }

    fn put(&mut self, fx: Fx) {
        if let Some(slot) = self.list.iter_mut().find(|f| f.kind == NONE) {
            *slot = fx;
        }
    }

    fn pick(&mut self, n: u32) -> u8 {
        (next(&mut self.rng) >> 8).wrapping_rem(n) as u8
    }

    fn spin(&mut self) -> f32 {
        range(&mut self.rng, 0.0, 360.0)
    }

    /// `flip`: ducksTop voltea el claxon del carril de abajo.
    pub fn honk(&mut self, dx: f32, dy: f32, flip_y: bool) {
        let var = self.pick(3);
        self.put(Fx { kind: HONK, var, flip_y, x: dx, y: dy, ..Fx::default() });
    }

    pub fn horn(&mut self, x: f32, y: f32) {
        let (var, flip_y) = (self.pick(2), coin(&mut self.rng));
        self.put(Fx { kind: HORN, var, flip_y, x, y, ..Fx::default() });
    }

    pub fn cannon(&mut self, x: f32, y: f32, diag: bool) {
        self.put(Fx { kind: CANNON_SMOKE, var: diag as u8, x, y, ..Fx::default() });
    }

    pub fn star_pop(&mut self, x: f32, y: f32) {
        let var = self.pick(3);
        self.put(Fx { kind: STAR_POP, var, x, y, ..Fx::default() });
    }

    pub fn rocket(&mut self, x: f32, y: f32) {
        let (rot, flip_x) = (self.spin(), coin(&mut self.rng));
        self.put(Fx { kind: ROCKET, x, y, rot, ..Fx::default() });
        self.put(Fx { kind: ROCKET_LINES, x, y, flip_x, ..Fx::default() });
    }

    /// PlatformingLevelGenericExplosion.Create (SmallExplosion).
    pub fn explosion(&mut self, x: f32, y: f32) {
        let n = range(&mut self.rng, 0.0, 1.0);
        if n < CHANCE || (2.0 * CHANCE..3.0 * CHANCE).contains(&n) {
            self.tumbling(LIGHTNING, 1, x, y);
        }
        if (CHANCE..3.0 * CHANCE).contains(&n) {
            self.tumbling(STARS, 2, x, y);
        }
        self.tumbling(EXPLOSION, 3, x, y);
    }

    /// randomRotation, randomMirrorX y randomMirrorY.
    fn tumbling(&mut self, kind: u8, variants: u32, x: f32, y: f32) {
        let (var, rot) = (self.pick(variants), self.spin());
        let (flip_x, flip_y) = (coin(&mut self.rng), coin(&mut self.rng));
        self.put(Fx { kind, var, flip_x, flip_y, x, y, rot, t: 0.0 });
    }

    pub fn update(&mut self, dt: f32) {
        for i in 0..N {
            let f = &mut self.list[i];
            if f.kind == NONE {
                continue;
            }
            let was = f.t;
            f.t += dt;
            let f = *f;
            if f.kind == ROCKET {
                for (k, _) in ROCKET_EVENTS.iter().enumerate().filter(|e| was < *e.1 && f.t >= *e.1) {
                    self.rocket_event(k, f.x, f.y);
                }
            }
            if f.t >= life(f.kind, f.var) {
                self.list[i].kind = NONE;
            }
        }
    }

    fn rocket_event(&mut self, k: usize, x: f32, y: f32) {
        let rot = self.spin();
        if k == 0 {
            self.put(Fx { kind: ROCKET_SMOKE, x, y, rot, ..Fx::default() });
            return;
        }
        // EffectRadius.CreateInRadius
        let (var, a) = (self.pick(3), self.spin().to_radians());
        let d = range(&mut self.rng, 0.0, MINI_RADIUS);
        self.put(Fx { kind: ROCKET_MINI, var, x: x + cosf(a) * d, y: y + sinf(a) * d, rot, ..Fx::default() });
    }
}
