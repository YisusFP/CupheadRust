//! Titeres: dibujos hechos de piezas unidas entre si, movidos con curvas, como los `Transform` y `AnimationClip` de Unity.
//!
//! Antes cada jefe pegaba sus piezas a mano en C++ (una tabla de numeros por ataque) y sus curvas se guardaban como un
//! punto entero por cuadro de 24 fps. Aqui una pieza cuelga de otra: si el cuerpo sube, gira o se estira, lo que cuelga
//! de el va detras sin mas cuentas. Las curvas se evaluan a la hora exacta en que se dibuja, con las mismas tangentes de
//! Unity (Hermite), y nada se redondea a pixeles.
//!
//! - [`art::Art`] lee un archivo `.charte`: paginas de imagen, sprites con su pivote, titeres (`rig`) con sus piezas y
//!   clips, a que cosa del nivel viste cada uno y las capas del fondo. Lo escribe `tools/charte.py` desde un `.json`.
//! - [`draw`] da los cuadrilateros de un titere en un instante, en coordenadas del mundo.
//!
//! No sabe de texturas ni de plataformas, y no guarda estado: el mismo clip en el mismo instante es la misma pose.
use crate::math::{cosf, sinf};
use core::f32::consts::PI;

pub mod art;
#[cfg(test)]
mod tests;

pub use art::{Art, ArtError};

/// Piezas maximas de un titere.
pub const MAX_PARTS: usize = 96;
/// Una pieza sin dibujo (solo sirve para que otras cuelguen de ella).
pub const NO_SPRITE: u16 = u16::MAX;

/// Curva cubica de Hermite: valores `a` y `b`, tangentes `ma` y `mb` ya multiplicadas por el largo del tramo.
pub fn hermite(u: f32, a: f32, ma: f32, b: f32, mb: f32) -> f32 {
    let (u2, u3) = (u * u, u * u * u);
    (2.0 * u3 - 3.0 * u2 + 1.0) * a + (u3 - 2.0 * u2 + u) * ma + (3.0 * u2 - 2.0 * u3) * b + (u3 - u2) * mb
}

/// Transformacion afin: (`x`, `y`) -> (`a x + c y + tx`, `b x + d y + ty`).
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Affine {
    pub a: f32,
    pub b: f32,
    pub c: f32,
    pub d: f32,
    pub tx: f32,
    pub ty: f32,
}

impl Affine {
    pub const ID: Affine = Affine { a: 1.0, b: 0.0, c: 0.0, d: 1.0, tx: 0.0, ty: 0.0 };

    /// Escala, luego gira `deg` grados contra reloj y luego traslada, como un `Transform`.
    pub fn trs(x: f32, y: f32, deg: f32, sx: f32, sy: f32) -> Self {
        let (s, c) = if deg == 0.0 { (0.0, 1.0) } else { (sinf(deg * (PI / 180.0)), cosf(deg * (PI / 180.0))) };
        Affine { a: c * sx, b: s * sx, c: -s * sy, d: c * sy, tx: x, ty: y }
    }

    pub fn apply(&self, x: f32, y: f32) -> (f32, f32) {
        (self.a * x + self.c * y + self.tx, self.b * x + self.d * y + self.ty)
    }

    /// Primero `inner` y despues esta: la de una pieza dentro de la de su padre.
    pub fn then_inner(&self, inner: &Affine) -> Affine {
        let (tx, ty) = self.apply(inner.tx, inner.ty);
        Affine {
            a: self.a * inner.a + self.c * inner.b,
            b: self.b * inner.a + self.d * inner.b,
            c: self.a * inner.c + self.c * inner.d,
            d: self.b * inner.c + self.d * inner.d,
            tx,
            ty,
        }
    }
}

/// Lo que un clip puede mover de una pieza. El orden es el del archivo.
pub const PROPS: usize = 8;
#[allow(dead_code)] // las del medio solo las nombra el archivo
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Prop {
    X = 0,
    Y = 1,
    /// Grados contra reloj.
    Rot = 2,
    ScaleX = 3,
    ScaleY = 4,
    Alpha = 5,
    /// Indice de sprite (`NO_SPRITE` = nada); cambia de golpe.
    Sprite = 6,
    /// Orden de dibujo dentro del nivel; cambia de golpe.
    Z = 7,
}

/// Valores de una pieza respecto de su padre, en el orden de `Prop`.
pub type Local = [f32; PROPS];

/// Un sprite ya colocado: sus esquinas en el mundo y su rectangulo en la pagina.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct SpriteDraw {
    /// Arriba izquierda, arriba derecha, abajo derecha y abajo izquierda del dibujo: x, y cada una.
    pub quad: [f32; 8],
    pub src: [u16; 4],
    /// Menor = mas atras. El jugador se dibuja en 0.
    pub z: i16,
    pub page: u16,
    pub alpha: u8,
    /// Destello de golpe.
    pub flash: bool,
    /// Se suma a lo de atras (luces) en vez de taparlo.
    pub additive: bool,
    pub _pad: u8,
}

const _: () = assert!(core::mem::size_of::<SpriteDraw>() == 48);

/// Lista de tamano fijo que se va llenando con cuadrilateros; lo que no cabe se cuenta en `lost`.
pub struct DrawList<'a> {
    items: &'a mut [SpriteDraw],
    pub n: usize,
    pub lost: usize,
}

impl<'a> DrawList<'a> {
    pub fn new(items: &'a mut [SpriteDraw]) -> Self {
        DrawList { items, n: 0, lost: 0 }
    }

    pub fn push(&mut self, d: SpriteDraw) {
        match self.items.get_mut(self.n) {
            Some(slot) => {
                *slot = d;
                self.n += 1;
            }
            None => self.lost += 1,
        }
    }

    #[allow(dead_code)] // el simulador y las pruebas
    pub fn as_slice(&self) -> &[SpriteDraw] {
        &self.items[..self.n]
    }

    /// De atras hacia delante; lo que empata queda en el orden en que se agrego.
    pub fn sort(&mut self) {
        for i in 1..self.n {
            let (d, mut j) = (self.items[i], i);
            while j > 0 && self.items[j - 1].z > d.z {
                self.items[j] = self.items[j - 1];
                j -= 1;
            }
            self.items[j] = d;
        }
    }
}

/// Que clip toca un titere y en que instante.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Play {
    pub clip: u16,
    pub t: f32,
}

/// Como se dibuja un titere completo.
#[derive(Clone, Copy, Debug)]
pub struct Look {
    pub at: Affine,
    pub z: i16,
    pub alpha: f32,
    pub flash: bool,
}

/// Agrega a `out` las piezas del titere `rig` en la pose de `play`. Con `mix` = (otro clip, cuanto) la pose va de una a la
/// otra, para que un ataque empiece y termine sin salto.
pub fn draw(art: &Art, rig: u16, play: Play, mix: Option<(Play, f32)>, look: Look, out: &mut DrawList) {
    let Some(r) = art.rig(rig) else { return };
    let mut world = [(Affine::ID, 1.0f32); MAX_PARTS];
    let n = (r.n_parts as usize).min(MAX_PARTS);
    for i in 0..n {
        let part = art.part(r.first_part as usize + i);
        let mut l = art.pose(&r, play, i as u16, &part);
        if let Some((other, k)) = mix {
            let o = art.pose(&r, other, i as u16, &part);
            for p in 0..Prop::Sprite as usize {
                l[p] += (o[p] - l[p]) * k;
            }
            if k >= 0.5 {
                (l[Prop::Sprite as usize], l[Prop::Z as usize]) = (o[Prop::Sprite as usize], o[Prop::Z as usize]);
            }
        }
        let [x, y, rot, sx, sy, alpha, sprite, z] = l;
        // el archivo ya garantiza que el padre va antes
        let (up, up_alpha) = if part.parent < i as u16 { world[part.parent as usize] } else { (look.at, look.alpha) };
        let here = up.then_inner(&Affine::trs(x, y, rot, sx, sy));
        world[i] = (here, up_alpha * alpha);
        let shown = (world[i].1.clamp(0.0, 1.0) * 255.0 + 0.5) as u8;
        if shown > 0 {
            place(art, sprite as u16, &here, look.z.saturating_add(z as i16), shown, look.flash, part.additive, out);
        }
    }
}

/// Agrega el sprite `id` con su pivote en el origen de `at`.
#[allow(clippy::too_many_arguments)] // son los campos de un `SpriteDraw`
pub fn place(art: &Art, id: u16, at: &Affine, z: i16, alpha: u8, flash: bool, additive: bool, out: &mut DrawList) {
    let Some(s) = art.sprite(id) else { return };
    let (x0, y0) = (s.left, s.top);
    let (x1, y1) = (x0 + s.w as f32 * s.scale, y0 - s.h as f32 * s.scale);
    let mut quad = [0.0; 8];
    for (k, (x, y)) in [(x0, y0), (x1, y0), (x1, y1), (x0, y1)].into_iter().enumerate() {
        (quad[2 * k], quad[2 * k + 1]) = at.apply(x, y);
    }
    out.push(SpriteDraw { quad, src: [s.x, s.y, s.w, s.h], z, page: s.page, alpha, flash, additive, _pad: 0 });
}
