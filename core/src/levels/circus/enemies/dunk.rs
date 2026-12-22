//! CircusPlatformingLevelDunkPlatform: el proyectil del canon toca el blanco y la tabla cae 1.1 s.
use super::super::scene_gen::DUNK_COLS;
use super::*;

/// Spark: evento Drop.
const DROP_EV: f32 = 0.166_67;
/// platformDown y evento ActivatePlatform del clip Raise (len 0.2917).
const DOWN: f32 = 1.1;
const RAISE_EV: f32 = 0.25;
/// targetSpin.
const SPIN: f32 = 1.0;

pub const D_IDLE: u8 = 0;
pub const D_HIT: u8 = 1;
pub const D_DOWN: u8 = 2;
pub const D_RAISE: u8 = 3;

#[derive(Clone, Copy, Default)]
pub struct Dunk {
    pub st: u8,
    pub t: f32,
    /// Tiempo desde el golpe al blanco (< SPIN: gira).
    pub spin: f32,
}

impl Dunk {
    pub fn spinning(&self) -> bool {
        self.st != D_IDLE && self.spin < SPIN
    }
}

/// OnCollision con un CircusPlatformingLevelCannonProjectile: el blanco se apaga hasta ActivatePlatform. La chispa
/// arranca en el Animator de este mismo cuadro (t = 0 tras `update`).
pub fn collide(g: &mut ForestGame) {
    let en = &mut g.en;
    for (k, d) in en.dunks.iter_mut().enumerate() {
        if d.st != D_IDLE {
            continue;
        }
        let (x, y) = DUNKS[k];
        let hit = en.shots.iter().any(|s| {
            s.kind == shots::K_CANNON
                && s.alive()
                && util::circle_box(s.x, s.y, shots::CANNON_R, x, y, TARGET_HALF.0, TARGET_HALF.1)
        });
        if hit {
            *d = Dunk { st: D_HIT, t: -1.0, spin: 0.0 };
            en.sfx |= SFX_PLANK_TARGET;
        }
    }
}

pub fn update(g: &mut ForestGame, dt: f32) {
    for k in 0..DUNKS.len() {
        let mut d = g.en.dunks[k];
        if d.st == D_IDLE {
            continue;
        }
        if d.t < 0.0 {
            d.t = 0.0;
            g.en.dunks[k] = d;
            continue;
        }
        d.t += dt;
        d.spin += dt;
        match d.st {
            D_HIT if d.t >= DROP_EV - EPS => {
                // Drop(): platform.enabled = false y WaitForSeconds(platformDown)
                d.st = D_DOWN;
                d.t = 0.0;
                g.terrain.set_col_enabled(DUNK_COLS[k], false);
                g.en.sfx |= SFX_PLANK_DROP;
            }
            D_DOWN if d.t >= DOWN - EPS => {
                d.st = D_RAISE;
                d.t = 0.0;
                g.en.sfx |= SFX_PLANK_RAISE;
            }
            D_RAISE if d.t >= RAISE_EV - EPS => {
                d.st = D_IDLE;
                d.t = 0.0;
                g.terrain.set_col_enabled(DUNK_COLS[k], true);
            }
            _ => {}
        }
        g.en.dunks[k] = d;
    }
}
