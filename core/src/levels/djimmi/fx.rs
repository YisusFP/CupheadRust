//! Efectos que nacen de la pelea y no lastiman: el core sabe cuando y donde, y el dibujo solo los pinta.
use super::anim::F;

/// `DjimmiPiece::kind` de cada efecto.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum FxKind {
    /// Cabeza de una columna que se rompe.
    #[default]
    HeadPop = 40,
    /// Momia que estalla en confeti.
    MummyPop,
    /// Final de una bala de estrellas de la marioneta.
    StreamTail,
}

impl FxKind {
    fn secs(self) -> f32 {
        match self {
            // pillar_explode: `OnEffectComplete` llega con el cuadro 22 de 23; un poco mas y el clip volvia a empezar
            FxKind::HeadPop => 22.0 * F,
            FxKind::MummyPop => 0.9,
            FxKind::StreamTail => 14.0 * F,
        }
    }
}

#[derive(Clone, Copy, Default)]
pub struct Fx {
    pub kind: FxKind,
    /// Numero fijo para sortear los trozos.
    pub look: u8,
    on: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Radianes de la bala, o segundos que vivio la momia (el morado que le quedaba).
    pub extra: f32,
}

pub const N_FX: usize = 6;

/// Los ultimos efectos; si no caben, el nuevo ocupa el lugar del mas viejo.
#[derive(Clone, Copy, Default)]
pub struct FxRing {
    slots: [Fx; N_FX],
    next: u8,
    look: u8,
}

impl FxRing {
    pub fn add(&mut self, kind: FxKind, (x, y): (f32, f32), t: f32, extra: f32) {
        self.look = self.look.wrapping_add(37);
        self.slots[self.next as usize] = Fx { kind, look: self.look, on: true, x, y, t, extra };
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
