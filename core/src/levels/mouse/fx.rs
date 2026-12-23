//! Efectos que solo se ven: humo, polvo y restos. Nada de aqui toca la pelea.
use super::*;

pub const N_FX: usize = 16;

/// Que es cada efecto (`MouseSprite::variant` lleva la suya).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum FxKind {
    #[default]
    None,
    /// `Mouse_Cloud_FX_Fast` sobre una bomba que revienta.
    Cloud,
    /// `Explosion_Small_Light_SkipFrames`: resorte aplastado o tabla contra el suelo.
    Puff,
    /// Bola de fantasma deshecha (`variant` 2 = rosa).
    BallDeath,
    /// Tabla rota (`variant` = cual de las tres).
    WoodDeath,
}

impl FxKind {
    /// Cuadros que dura su clip.
    fn frames(self) -> u16 {
        match self {
            FxKind::None => 0,
            FxKind::Cloud => 35,
            FxKind::Puff => 20,
            FxKind::BallDeath => 12,
            FxKind::WoodDeath => 15,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Fx {
    pub kind: FxKind,
    pub variant: u8,
    pub t: u16,
    pub x: f32,
    pub y: f32,
}

impl Slot for Fx {
    fn is_free(&self) -> bool {
        self.kind == FxKind::None
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Effects {
    pub pool: Pool<Fx, N_FX>,
}

impl Effects {
    pub fn add(&mut self, kind: FxKind, variant: u8, x: f32, y: f32) {
        self.pool.add(Fx { kind, variant, t: 0, x, y });
    }

    pub fn step(&mut self) {
        for f in self.pool.active_mut().iter_mut().filter(|f| f.kind != FxKind::None) {
            f.t += 1;
            if f.t >= f.kind.frames() {
                f.kind = FxKind::None;
            }
        }
        self.pool.trim();
    }
}
