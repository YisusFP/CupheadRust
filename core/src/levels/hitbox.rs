//! Cajas de golpe de un jefe: donde recibe balas (`Hurt`) y donde lastima al tocarlo (`Hazard`), fijas o animadas.
//!
//! Una `Hitbox` es relativa al jefe y se elige caja por caja:
//! - **fija** (`Hitbox::fixed`): desplazamiento y forma constantes, activa en las fases de `phase_mask`;
//! - **animada** (`Hitbox::animated`): un clip de claves `HitKey` ordenadas por `t` que la prende, apaga, mueve y
//!   cambia de tamano, como un `AnimationClip` de Unity sobre un collider. Cada clave dice como se llega a la
//!   siguiente: `Interp::Step` (cambio seco) o `Interp::Ease` (la misma `Ease` de plataformas y movimientos).
//!
//! Reglas del clip:
//! - `enabled` y el tipo de forma nunca se interpolan: valen lo de la ultima clave alcanzada;
//! - antes de la primera clave la caja esta como en ella; con dos claves en el mismo `t` gana la segunda;
//! - `length` es la duracion del clip (0 = el `t` de su ultima clave). Con `looping` vuelve a la primera clave justo
//!   en `t == length`, sin interpolar entre la ultima y la primera; sin el, se queda en la pose de `length`.
//!
//! Cajas y claves viven en una `HitTable`, de tamano fijo, `Copy` y `#[repr(C)]`: sirve igual como `static` de un jefe
//! escrito a mano que dentro de un `LevelSpec`. Es solo lectura: la pose se calcula del reloj, sin estado que guardar.
//!
//! ```text
//! static CAJAS: HitTable<2, 4> = HitTable::new().with(Hitbox::fixed(..)).with_clip(Hitbox::animated(..), &[..]);
//! CAJAS.at(boss_x, boss_y, fase, reloj).circle_hits_hurtbox(bala_x, bala_y, bala_r)
//! ```
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::common::{box_box, circle_box};
use super::platform::Ease;
use crate::math::floorf;

/// `phase_mask` de una caja activa en todas las fases.
pub const ALL_PHASES: u8 = 0xFF;

/// Que hace una caja (bit 0 = recibe balas, bit 1 = dana por contacto).
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum HitRole {
    /// Recibe las balas del jugador.
    Hurt = 1,
    /// Hace dano de contacto al jugador.
    Hazard = 2,
    Both = 3,
}

impl HitRole {
    pub const fn is_hurt(self) -> bool {
        self as u8 & 1 != 0
    }
    pub const fn is_hazard(self) -> bool {
        self as u8 & 2 != 0
    }
}

/// Forma de una caja, centrada en su posicion.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Shape {
    /// Semiejes.
    Box {
        hw: f32,
        hh: f32,
    },
    Circle {
        r: f32,
    },
}

/// Forma de una caja animada (las medidas las ponen sus claves).
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ShapeKind {
    Box,
    Circle,
}

/// Como se va de una clave a la siguiente.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Interp {
    /// Se queda igual y cambia de golpe al llegar a la siguiente.
    Step,
    /// Posicion y medidas viajan con la curva.
    Ease(Ease),
}

/// Una clave del clip de una caja.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct HitKey {
    /// Segundos desde el inicio del clip.
    pub t: f32,
    /// Desplazamiento desde el jefe.
    pub ox: f32,
    pub oy: f32,
    /// Semieje horizontal, o radio si la caja es un circulo.
    pub hw_or_r: f32,
    /// Semieje vertical (un circulo lo ignora).
    pub hh: f32,
    /// La caja cuenta desde esta clave hasta la siguiente.
    pub enabled: bool,
    pub interp: Interp,
}

impl HitKey {
    pub const NONE: HitKey =
        HitKey { t: 0.0, ox: 0.0, oy: 0.0, hw_or_r: 0.0, hh: 0.0, enabled: false, interp: Interp::Step };
}

/// Una caja del jefe, fija o animada.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Hitbox {
    /// Desplazamiento desde el jefe (en una caja animada lo ponen las claves).
    pub ox: f32,
    pub oy: f32,
    /// Forma (en una caja animada solo cuenta el tipo).
    pub shape: Shape,
    /// Duracion del clip en segundos (0 = hasta su ultima clave).
    pub length: f32,
    pub role: HitRole,
    /// Bit `i` encendido = existe en la fase `i`.
    pub phase_mask: u8,
    /// Claves del clip en la tabla: `n_keys` desde `first_key` (0 claves = caja fija). Los pone `with_clip`.
    pub first_key: u8,
    pub n_keys: u8,
    /// Al terminar, el clip vuelve a empezar (si no, se queda en su ultima pose).
    pub looping: bool,
}

// Formato estable: forma parte del archivo de un `LevelSpec`.
const _: () = assert!(core::mem::size_of::<Shape>() == 12);
const _: () = assert!(core::mem::size_of::<HitKey>() == 24);
const _: () = assert!(core::mem::size_of::<Hitbox>() == 32);

impl Hitbox {
    /// Casilla vacia (no se usa si `n_boxes` no la cuenta).
    pub const NONE: Hitbox = Hitbox::fixed(HitRole::Hurt, 0.0, 0.0, Shape::Circle { r: 0.0 }).phases(0);

    /// Caja fija, activa en todas las fases.
    pub const fn fixed(role: HitRole, ox: f32, oy: f32, shape: Shape) -> Self {
        Hitbox { ox, oy, shape, length: 0.0, role, phase_mask: ALL_PHASES, first_key: 0, n_keys: 0, looping: false }
    }

    /// Caja animada, activa en todas las fases; las claves se dan en `HitTable::with_clip`.
    pub const fn animated(role: HitRole, kind: ShapeKind) -> Self {
        let shape = match kind {
            ShapeKind::Box => Shape::Box { hw: 0.0, hh: 0.0 },
            ShapeKind::Circle => Shape::Circle { r: 0.0 },
        };
        Hitbox::fixed(role, 0.0, 0.0, shape)
    }

    /// Solo existe en las fases de `mask`.
    pub const fn phases(mut self, mask: u8) -> Self {
        self.phase_mask = mask;
        self
    }

    /// El clip dura `length` segundos (0 = hasta su ultima clave) y se repite.
    pub const fn looping(mut self, length: f32) -> Self {
        self.length = length;
        self.looping = true;
        self
    }

    /// Pose de la caja en el tiempo `t`, con el jefe en (`x`, `y`). `None` = apagada. `keys` son las de la tabla;
    /// si el rango de claves no existe ahi (archivo danado) la caja queda apagada.
    fn place(&self, keys: &[HitKey], x: f32, y: f32, phase: u8, t: f32) -> Option<PlacedBox> {
        if (self.phase_mask >> phase.min(7)) & 1 == 0 {
            return None;
        }
        if self.n_keys == 0 {
            return Some(PlacedBox { x: x + self.ox, y: y + self.oy, shape: self.shape, role: self.role });
        }
        let first = self.first_key as usize;
        let k = sample(keys.get(first..first + self.n_keys as usize)?, t, self.length, self.looping);
        let shape = match self.shape {
            Shape::Box { .. } => Shape::Box { hw: k.hw_or_r, hh: k.hh },
            Shape::Circle { .. } => Shape::Circle { r: k.hw_or_r },
        };
        k.enabled.then_some(PlacedBox { x: x + k.ox, y: y + k.oy, shape, role: self.role })
    }
}

/// Clave del clip `keys` (no vacio) en el tiempo `t`, ya interpolada.
fn sample(keys: &[HitKey], t: f32, length: f32, looping: bool) -> HitKey {
    let last = keys.len() - 1;
    let len = if length > 0.0 { length } else { keys[last].t };
    let t = if !looping {
        t.min(len)
    } else if len > 0.0 {
        let w = t - len * floorf(t / len);
        if w >= len { 0.0 } else { w }
    } else {
        0.0
    };
    let Some(i) = keys.iter().rposition(|k| k.t <= t) else { return keys[0] };
    let a = keys[i];
    let Interp::Ease(ease) = a.interp else { return a };
    if i == last {
        return a;
    }
    // `rposition` garantiza a.t <= t < b.t
    let b = keys[i + 1];
    let k = ease.apply((t - a.t) / (b.t - a.t));
    let mix = |p: f32, q: f32| p + (q - p) * k;
    HitKey { ox: mix(a.ox, b.ox), oy: mix(a.oy, b.oy), hw_or_r: mix(a.hw_or_r, b.hw_or_r), hh: mix(a.hh, b.hh), ..a }
}

/// Caja activa, ya en coordenadas del mundo.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct PlacedBox {
    pub x: f32,
    pub y: f32,
    pub shape: Shape,
    pub role: HitRole,
}

impl PlacedBox {
    pub fn touches_circle(&self, cx: f32, cy: f32, r: f32) -> bool {
        match self.shape {
            Shape::Box { hw, hh } => circle_box(cx, cy, r, self.x, self.y, hw, hh),
            Shape::Circle { r: own } => {
                let (dx, dy, reach) = (cx - self.x, cy - self.y, r + own);
                dx * dx + dy * dy <= reach * reach
            }
        }
    }

    /// Contra una caja de centro (`px`, `py`) y semiejes (`phw`, `phh`).
    pub fn touches_box(&self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        match self.shape {
            Shape::Box { hw, hh } => box_box(self.x, self.y, hw, hh, px, py, phw, phh),
            Shape::Circle { r } => circle_box(self.x, self.y, r, px, py, phw, phh),
        }
    }
}

/// Cajas de un jefe con sus claves: hasta `B` cajas y `K` claves repartidas entre todas.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct HitTable<const B: usize, const K: usize> {
    pub boxes: [Hitbox; B],
    pub keys: [HitKey; K],
    pub n_boxes: u8,
    pub n_keys: u8,
}

impl<const B: usize, const K: usize> HitTable<B, K> {
    pub const fn new() -> Self {
        assert!(B <= u8::MAX as usize && K <= u8::MAX as usize);
        HitTable { boxes: [Hitbox::NONE; B], keys: [HitKey::NONE; K], n_boxes: 0, n_keys: 0 }
    }

    /// Agrega una caja fija (si la tabla ya esta llena se descarta).
    pub const fn with(self, b: Hitbox) -> Self {
        self.with_clip(b, &[])
    }

    /// Agrega una caja con sus claves, en orden de `t` (sin claves es fija). Si la caja o el clip entero no caben no
    /// se agrega nada: nunca queda un clip a medias.
    pub const fn with_clip(mut self, mut b: Hitbox, clip: &[HitKey]) -> Self {
        let (nb, nk) = (self.n_boxes as usize, self.n_keys as usize);
        if nb >= B || clip.len() > K - nk {
            return self;
        }
        let mut i = 0;
        while i < clip.len() {
            self.keys[nk + i] = clip[i];
            i += 1;
        }
        b.first_key = nk as u8;
        b.n_keys = clip.len() as u8;
        self.boxes[nb] = b;
        self.n_boxes += 1;
        self.n_keys += clip.len() as u8;
        self
    }

    pub fn boxes(&self) -> &[Hitbox] {
        &self.boxes[..(self.n_boxes as usize).min(B)]
    }

    /// Todas las cajas en el tiempo `t` de la fase `phase` (o del clip que este tocando el jefe), con el jefe en
    /// (`x`, `y`).
    pub fn at(&self, x: f32, y: f32, phase: u8, t: f32) -> HitPose<'_> {
        HitPose { boxes: self.boxes(), keys: &self.keys[..(self.n_keys as usize).min(K)], x, y, phase, t }
    }

    /// Deja valores seguros: cuentas dentro de la tabla, medidas y duraciones no negativas y claves que no retroceden.
    pub fn sanitized(mut self) -> Self {
        self.n_boxes = self.n_boxes.min(B as u8);
        self.n_keys = self.n_keys.min(K as u8);
        for b in self.boxes.iter_mut() {
            b.length = b.length.max(0.0);
            b.shape = match b.shape {
                Shape::Box { hw, hh } => Shape::Box { hw: hw.max(0.0), hh: hh.max(0.0) },
                Shape::Circle { r } => Shape::Circle { r: r.max(0.0) },
            };
            let first = b.first_key as usize;
            let mut prev = 0.0f32;
            for k in self.keys.iter_mut().skip(first).take(b.n_keys as usize) {
                k.t = k.t.max(prev);
                prev = k.t;
                k.hw_or_r = k.hw_or_r.max(0.0);
                k.hh = k.hh.max(0.0);
            }
        }
        self
    }
}

/// Las cajas de una tabla en un instante, con el jefe en un punto.
#[derive(Clone, Copy, Debug)]
pub struct HitPose<'a> {
    boxes: &'a [Hitbox],
    keys: &'a [HitKey],
    x: f32,
    y: f32,
    phase: u8,
    t: f32,
}

impl<'a> HitPose<'a> {
    /// Cajas activas con su indice en la tabla (para la vista de depuracion o el editor).
    pub fn iter(self) -> impl Iterator<Item = (usize, PlacedBox)> + 'a {
        let boxes = self.boxes.iter().enumerate();
        boxes.filter_map(move |(i, b)| Some((i, b.place(self.keys, self.x, self.y, self.phase, self.t)?)))
    }

    /// Primera caja `Hurt` que toca el circulo: su indice distingue objetivos con vida propia (el Tren, los ojos del
    /// Diablo).
    pub fn hurtbox_hit(self, cx: f32, cy: f32, r: f32) -> Option<usize> {
        self.iter().find(|(_, b)| b.role.is_hurt() && b.touches_circle(cx, cy, r)).map(|(i, _)| i)
    }

    /// Primera caja `Hazard` que toca al jugador (centro `px`, `py`, semiejes `phw`, `phh`).
    pub fn hazard_hit(self, px: f32, py: f32, phw: f32, phh: f32) -> Option<usize> {
        self.iter().find(|(_, b)| b.role.is_hazard() && b.touches_box(px, py, phw, phh)).map(|(i, _)| i)
    }

    /// Una bala del jugador (circulo) da en alguna caja `Hurt` activa.
    pub fn circle_hits_hurtbox(self, cx: f32, cy: f32, r: f32) -> bool {
        self.hurtbox_hit(cx, cy, r).is_some()
    }

    /// El jugador toca alguna caja `Hazard` activa.
    pub fn box_hits_hazard(self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        self.hazard_hit(px, py, phw, phh).is_some()
    }
}

#[cfg(test)]
mod tests;
