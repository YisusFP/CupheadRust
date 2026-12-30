//! Lo que solo se ve: gomitas y maices que revientan, chicles que se deshacen, el fantasma del rompemuelas y los
//! estallidos sobre un minijefe vencido. No tiene colliders ni gasta el azar de la pelea.
use super::super::boss::Bursts;
use super::*;

pub const N_FX: usize = 12;

/// Orden de `BaronessFx` en `ffi_core.h`.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum FxKind {
    #[default]
    None,
    /// `jellybean_death_a` / `_b` (`variant`): sigue corriendo mientras se deshace, y al final revienta (`Poof`).
    Bean,
    PinkBean,
    /// `mini_candycorn_death_effect`.
    Corn,
    /// `gumballs_die_*`: `variant` es la bola.
    Gum,
    /// `BaronessLevelJawbreakerGhost`: sube girando.
    Ghost,
    /// `Explosion_Small_Light`: gomitas y bolas del racimo.
    Poof,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Fx {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub t: f32,
    pub kind: FxKind,
    pub variant: u8,
}

/// Lo que dura cada uno.
fn life(kind: FxKind) -> f32 {
    match kind {
        FxKind::None => 0.0,
        // evento `DeathComplete`
        FxKind::Bean | FxKind::PinkBean => 3.0 / 24.0,
        FxKind::Corn => 17.0 / 24.0,
        FxKind::Gum => 10.0 / 24.0,
        // sube 2.3 px por cuadro hasta salir de la pantalla
        FxKind::Ghost => 6.0,
        FxKind::Poof => 14.0 / 24.0,
    }
}

impl Slot for Fx {
    fn is_free(&self) -> bool {
        self.kind == FxKind::None
    }
}

pub type Effects = Pool<Fx, N_FX>;

pub fn spawn(fx: &mut Effects, kind: FxKind, variant: u8, x: f32, y: f32) {
    fx.add(Fx { x, y, kind, variant, ..Fx::default() });
}

/// Una gomita vencida en su transform. `variant` sin azar de la pelea.
pub fn bean(fx: &mut Effects, b: &Bean, speed: f32) {
    let kind = if b.pink { FxKind::PinkBean } else { FxKind::Bean };
    fx.add(Fx { x: b.x, y: b.y, vx: -speed, t: 0.0, kind, variant: (b.t * 60.0) as u8 & 1 });
}

pub fn step(fx: &mut Effects, dt: f32) {
    for f in fx.active_mut().iter_mut().filter(|f| f.kind != FxKind::None) {
        f.t += dt;
        f.x += f.vx * dt;
        if f.kind == FxKind::Ghost {
            f.x += sinf(f.t) * 0.4 * 60.0 * dt;
            f.y += 138.0 * dt;
        }
        if f.t >= life(f.kind) {
            *f = match f.kind {
                FxKind::Bean | FxKind::PinkBean => Fx { x: f.x, y: f.y, kind: FxKind::Poof, ..Fx::default() },
                _ => Fx::default(),
            };
        }
    }
    fx.trim();
}

/// `LevelBossDeathExploder` del minijefe vencido: (centro relativo, radio) de cada prefab.
fn blast(id: u8) -> ((f32, f32), f32) {
    match id {
        mini::WAFFLE => ((-7.0, -21.7), 100.0),
        mini::CANDY => ((0.0, -12.4), 108.5),
        _ => ((0.0, 0.0), 100.0),
    }
}

impl BaronessState {
    /// Mientras el vencido siga en pantalla estalla cada 0.3 s.
    pub(super) fn step_husk_bursts(&mut self, state: &mut GameState, dt: f32) {
        if self.husk.id == 0 {
            return;
        }
        let ((ox, oy), radius) = blast(self.husk.id);
        let at = (self.husk.x + ox, self.husk.y + oy);
        self.husk.flash = (self.husk.flash - dt).max(0.0);
        // `go_cr` enciende el `HitFlash` del mismo objeto; el cupcake lo tiene en su `BoxCollider`
        if self.bursts.step(state, at, radius, dt) && self.husk.id != mini::CUPCAKE {
            self.husk.flash = flash_again(self.husk.flash);
        }
    }

    pub(super) fn start_bursts(&mut self) {
        self.bursts = Bursts::default();
        self.bursts.start();
    }
}
