//! LevelBossDeathExploder del canon, la maquina y el puesto de hot dogs: una explosion en el acto y otra cada 0.3 s, con
//! CupheadLevelCamera.Shake(10, 0.4) en cada una. El punto al azar es solo visual (circus_fx.cpp).
use super::*;

/// STEADY_DELAY.
const EVERY: f32 = 0.3;
/// Explosion_cr de la maquina y el puesto (el canon para al salir de la pantalla).
const LASTS: f32 = 2.5;
const SHAKE: (f32, f32) = (10.0, 0.4);

pub const B_CANNON: usize = 0;
pub const B_ARCADE: usize = 1;
pub const B_HOTDOG: usize = 2;
const BITS: [u32; 3] = [SFX_BLAST_CANNON, SFX_BLAST_ARCADE, SFX_BLAST_HOTDOG];

#[derive(Clone, Copy, Default)]
pub struct Blast {
    wait: UWait,
    left: f32,
}

impl Blast {
    /// StartExplosion.
    pub fn start(&mut self) {
        *self = Blast { wait: UWait::default(), left: LASTS };
    }
    fn step(&mut self, dt: f32) -> bool {
        if self.left <= 0.0 {
            return false;
        }
        self.left -= dt;
        let now = self.wait.poll(dt);
        if now {
            self.wait = UWait::start(EVERY, dt);
        }
        now
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    let en = &mut game(state).en;
    if en.cannon.gone() {
        en.blasts[B_CANNON].left = 0.0;
    }
    let mut bits = 0;
    for (b, bit) in en.blasts.iter_mut().zip(BITS) {
        if b.step(dt) {
            bits |= bit;
        }
    }
    en.sfx |= bits;
    if bits != 0 {
        crate::vfx::trigger_shake(state, SHAKE.0, SHAKE.1);
    }
}
