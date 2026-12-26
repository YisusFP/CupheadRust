//! Efectos que solo se ven: humo, polvo y restos. Nada de aqui toca la pelea.
use super::super::boss::{Bursts, HIT_FLASH_TIME, KO_BURSTS};
use super::can::CAN_Y;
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

/// Las explosiones del K.O.: los `LevelBossDeathExploder` de `Cat`, `Mouse_BrokenCan` y `Mouse`, cada uno cada 0.3 s
/// hasta que se cierra el nivel.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Blasts {
    bursts: [Bursts; 2],
}

impl Blasts {
    pub fn step(&mut self, state: &mut GameState, life: &mut BossLife, stage: Stage, broken: &Broken, dt: f32) {
        let on_can = [((broken.x, CAN_Y), 100.0), ((broken.x, broken.mouse_y() + 70.0), 140.0)];
        let sources: &[((f32, f32), f32)] = if stage == Stage::Cat { &[((0.0, 200.0), 200.0)] } else { &on_can };
        for (bursts, &(center, radius)) in self.bursts.iter_mut().zip(sources) {
            if !bursts.step(state, center, radius, dt) {
                continue;
            }
            state.enemy.hit_flash = HIT_FLASH_TIME;
            if life.ko_burst == 0 {
                state.sfx_flags |= SFX_BOSS_EXPLO;
            }
            life.ko_burst = (life.ko_burst + 1).min(KO_BURSTS);
        }
    }
}
