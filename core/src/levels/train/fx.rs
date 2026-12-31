//! Efectos de un solo uso que el dibujo no puede deducir de las piezas (algo que desaparece de golpe).

pub const N_FX: usize = 12;
/// Segundos que se conserva un efecto; el clip mas largo dura menos.
const LIFE: f32 = 1.0;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum FxKind {
    #[default]
    None = 0,
    /// Ojo reventado a tiros.
    EyeDie = 1,
    BrickDie = 2,
    SkullDie = 3,
    FireDie = 4,
    /// Llamarada del corazon al soltar un fuego.
    FireSpawn = 5,
    /// Astillas del ojo al rebotar.
    EyeBounce = 6,
    /// La bomba deja de caer y sale corriendo.
    BombDust = 7,
}

/// Espeja el efecto en horizontal (`BombDust` cuando la bomba corre a la izquierda).
pub const FX_FLIP_X: u8 = 1;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct TrainFx {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub kind: FxKind,
    pub flags: u8,
    pub pad: [u8; 2],
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Effects {
    pub list: [TrainFx; N_FX],
    next: u8,
}

impl Effects {
    pub fn new() -> Self {
        Effects { list: [TrainFx::default(); N_FX], next: 0 }
    }

    /// Ocupa el hueco mas viejo: perder un efecto no cambia la partida.
    pub fn add(&mut self, kind: FxKind, x: f32, y: f32) {
        self.add_flags(kind, x, y, 0);
    }

    pub fn add_flags(&mut self, kind: FxKind, x: f32, y: f32, flags: u8) {
        self.list[self.next as usize % N_FX] = TrainFx { x, y, t: 0.0, kind, flags, pad: [0; 2] };
        self.next = (self.next + 1) % N_FX as u8;
    }

    pub fn step(&mut self, dt: f32) {
        for f in self.list.iter_mut().filter(|f| f.kind != FxKind::None) {
            f.t += dt;
            if f.t > LIFE {
                f.kind = FxKind::None;
            }
        }
    }
}
