//! Efectos que nacen de la pelea y no lastiman: el core sabe cuando y donde, y el dibujo solo los pinta.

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
