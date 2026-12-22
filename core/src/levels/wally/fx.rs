//! Efectos que nacen de la pelea y no lastiman: el core sabe cuando y donde, y el dibujo solo los pinta.
use super::*;

/// `WallyPiece::kind` de cada efecto.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum FxKind {
    /// `FlyingBird_Egg_Death`, `FlyingBird_HandBullet_Effect` y `FlyingBlimp_EnemyEffect` (la boca del corazon).
    #[default]
    EggBreak = 40,
    Cannon,
    HeartPuff,
    /// Pajaritos que caen: el normal y el rosa.
    BirdPop,
    PinkPop,
    /// `deathEffectBack` y `deathEffectFront` de la casa.
    SmokeBack,
    SmokeFront,
}

impl FxKind {
    /// Duracion del clip hasta `OnEffectComplete`.
    fn secs(self) -> f32 {
        match self {
            FxKind::EggBreak => 0.625,
            FxKind::Cannon => 0.4583,
            FxKind::HeartPuff => 0.5,
            FxKind::BirdPop | FxKind::PinkPop | FxKind::SmokeBack => 0.4167,
            FxKind::SmokeFront => 0.7083,
        }
    }
}

#[derive(Clone, Copy, Default)]
pub struct Fx {
    pub kind: FxKind,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    on: bool,
}

pub const N_FX: usize = 8;

/// Los ultimos efectos; si no caben, el nuevo ocupa el lugar del mas viejo.
#[derive(Clone, Copy, Default)]
pub struct FxRing {
    slots: [Fx; N_FX],
    next: u8,
}

impl FxRing {
    pub fn add(&mut self, kind: FxKind, x: f32, y: f32) {
        self.slots[self.next as usize] = Fx { kind, x, y, t: 0.0, on: true };
        self.next = (self.next + 1) % N_FX as u8;
    }

    pub fn step(&mut self, dt: f32) {
        for f in self.slots.iter_mut().filter(|f| f.on) {
            f.t += dt;
            f.on = f.t < f.kind.secs();
        }
    }

    pub fn active(&self) -> impl Iterator<Item = &Fx> {
        self.slots.iter().filter(|f| f.on)
    }
}

/// `LevelBossDeathExploder`: una explosion cada 0.3 s, con sacudida y destello, mientras el jefe se va.
#[derive(Clone, Copy, Default)]
pub struct Bursts {
    wait: f32,
}
const EVERY: f32 = 0.3;

impl Bursts {
    pub fn start(&mut self) {
        self.wait = 0.0;
    }

    /// `(x, y)` es el centro y `radius` el del componente. Usa `vfx_rng`: no cambia la pelea.
    pub fn step(&mut self, state: &mut GameState, (x, y): (f32, f32), radius: f32, dt: f32) {
        if !expired(&mut self.wait, dt) {
            return;
        }
        self.wait = uwait(EVERY);
        // GetRandomPoint: Random.Range(-1, 1) entero solo da -1 y 0
        let rng = &mut state.vfx_rng;
        let (dx, dy) = (-(rand_bool(rng) as u8 as f32), -(rand_bool(rng) as u8 as f32));
        let mut reach = 2.0 * radius * rand_range(rng, 0.0, 1.0);
        if dx * dy != 0.0 {
            reach *= core::f32::consts::FRAC_1_SQRT_2;
        }
        boom(state, x + dx * reach, y + dy * reach);
        crate::vfx::trigger_shake(state, 10.0, 0.4);
        state.enemy.hit_flash = crate::levels::boss::HIT_FLASH_TIME;
    }
}
