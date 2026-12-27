//! Archivo `.charte`: el arte de un nivel. Se lee en el sitio, sin copiarlo ni reservar memoria, y no tiene tope de
//! sprites, piezas ni claves (solo `MAX_PARTS` piezas por titere).
//!
//! Little-endian. Cabecera de 16 bytes: `CHAR`, `version: u16`, `n_sections: u16`, `len: u32` (todo el archivo) y
//! `crc32: u32` de lo que sigue. Despues, por cada seccion, `offset: u32` (desde el inicio) y `count: u32`; y luego las
//! secciones, de registros de tamano fijo (`SIZES`), en este orden:
//! paginas, sprites, titeres, piezas, clips, pistas, claves, trajes (`Bind`) y capas (`Layer`). El orden de los campos de
//! cada registro es el de su `struct`. Los pixeles (un `.png` por pagina) van al final.
//!
//! `Art::open` revisa todo una sola vez: despues ninguna lectura se sale del archivo ni encuentra un indice que no existe.
use super::{Local, MAX_PARTS, NO_SPRITE, PROPS, Play, Prop, hermite};
use crate::levels::custom::codec::crc32;
use crate::math::floorf;

pub const MAGIC: [u8; 4] = *b"CHAR";
pub const VERSION: u16 = 1;
const HEADER: usize = 16;
const SECTIONS: usize = 9;
const SIZES: [usize; SECTIONS] = [12, 24, 8, 40, 12, 8, 16, 32, 32];
const PAGES: usize = 0;
const SPRITES: usize = 1;
const RIGS: usize = 2;
const PARTS: usize = 3;
const CLIPS: usize = 4;
const TRACKS: usize = 5;
const KEYS: usize = 6;
const BINDS: usize = 7;
const LAYERS: usize = 8;

/// Por que no se pudo abrir.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ArtError {
    Truncated,
    BadMagic,
    BadVersion(u16),
    BadLength,
    BadCrc,
    /// Un registro de esa seccion apunta a algo que no existe o trae un numero que no sirve.
    BadRecord(u8),
}

/// Un trozo de una pagina. (`left`, `top`) es su esquina de arriba a la izquierda desde el pivote, `y` hacia arriba.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Sprite {
    pub page: u16,
    pub x: u16,
    pub y: u16,
    pub w: u16,
    pub h: u16,
    pub left: f32,
    pub top: f32,
    /// Unidades del mundo por pixel.
    pub scale: f32,
}

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Rig {
    pub first_part: u16,
    pub n_parts: u16,
    pub first_clip: u16,
    pub n_clips: u16,
}

/// Una pieza: de quien cuelga (`>=` su propio indice = de nadie) y como esta si el clip no la mueve.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Part {
    pub parent: u16,
    pub additive: bool,
    pub rest: Local,
}

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Clip {
    pub first_track: u16,
    pub n_tracks: u16,
    pub secs: f32,
    pub looping: bool,
}

#[derive(Clone, Copy, Debug, PartialEq)]
struct Track {
    part: u16,
    prop: u8,
    n_keys: u16,
    first_key: usize,
}

#[derive(Clone, Copy, Debug, PartialEq)]
struct Key {
    t: f32,
    v: f32,
    /// Tangentes (valor por segundo). Infinita = salto seco.
    into: f32,
    out: f32,
}

/// A que parte del nivel viste un titere.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Role {
    /// El jefe mientras pelea (`index` no cuenta).
    Boss = 0,
    /// La pausa al salir de la fase `index`.
    BossChange = 1,
    BossDead = 2,
    /// El jefe cuando descarga el disparador, el grupo, el haz, el movimiento o el recorrido `index`.
    OnTrigger = 3,
    OnGroup = 4,
    OnBeam = 5,
    OnMove = 6,
    OnRide = 7,
    Minion = 8,
    /// Un proyectil del disparador `index`.
    Shot = 9,
    /// El aviso y el disparo de un haz.
    BeamWarn = 10,
    Beam = 11,
    Platform = 12,
    /// Un interruptor listo, y mientras espera.
    Switch = 13,
    SwitchIdle = 14,
}

/// `Bind::index` que vale para todos los que no tengan el suyo.
pub const ANY: u8 = u8::MAX;

/// Hacia donde mira un dibujo.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Face {
    /// Siempre igual.
    Fixed = 0,
    /// Se voltea si avanza hacia la derecha (los dibujos miran a la izquierda, hacia el jugador).
    Flip = 1,
    /// Gira para seguir su rumbo (dibujado hacia la izquierda).
    Heading = 2,
}

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Bind {
    pub role: Role,
    pub index: u8,
    pub phase_mask: u8,
    pub face: Face,
    pub rig: u16,
    pub clip: u16,
    pub z: i16,
    /// Estira el dibujo a la medida de lo que viste: (`w`, `h`) es lo que mide sin estirar (0 = no se estira).
    pub w: f32,
    pub h: f32,
    pub scale: f32,
    /// Ataques: segundos antes del disparo en que empieza el clip.
    pub lead: f32,
    /// Ataques: segundos que tarda en entrar y salir de la pose. Proyectiles y esbirros: grados por segundo que gira.
    pub blend: f32,
}

/// Una capa del fondo o del frente.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Layer {
    pub rig: u16,
    pub clip: u16,
    pub z: i16,
    pub phase_mask: u8,
    pub x: f32,
    pub y: f32,
    /// Hacia donde corre, en px/s.
    pub vx: f32,
    pub vy: f32,
    /// Cada cuantos px se repite a lo ancho (0 = una sola vez).
    pub every: f32,
    /// Cuanto la mueve la camara: 1 = como la arena, 0 = pegada a la pantalla.
    pub parallax: f32,
}

#[derive(Clone, Copy)]
pub struct Art<'a> {
    b: &'a [u8],
    at: [(usize, usize); SECTIONS],
}

impl<'a> Art<'a> {
    fn u8(&self, i: usize) -> u8 {
        self.b.get(i).copied().unwrap_or(0)
    }
    fn u16(&self, i: usize) -> u16 {
        u16::from_le_bytes([self.u8(i), self.u8(i + 1)])
    }
    fn i16(&self, i: usize) -> i16 {
        self.u16(i) as i16
    }
    fn u32(&self, i: usize) -> u32 {
        self.u16(i) as u32 | (self.u16(i + 2) as u32) << 16
    }
    fn f32(&self, i: usize) -> f32 {
        f32::from_bits(self.u32(i))
    }

    /// Donde empieza el registro `i` de una seccion.
    fn rec(&self, section: usize, i: usize) -> Option<usize> {
        let (from, n) = self.at[section];
        (i < n).then(|| from + i * SIZES[section])
    }

    fn count(&self, section: usize) -> usize {
        self.at[section].1
    }

    /// Cuantas imagenes trae.
    pub fn pages(&self) -> usize {
        self.count(PAGES)
    }

    pub fn open(b: &'a [u8]) -> Result<Self, ArtError> {
        let a = Self::layout(b)?;
        if crc32(&b[HEADER..]) != a.u32(12) {
            return Err(ArtError::BadCrc);
        }
        a.check()?;
        Ok(a)
    }

    /// Un archivo que ya paso por `open`: no lo vuelve a revisar completo.
    pub fn checked(b: &'a [u8]) -> Option<Self> {
        Self::layout(b).ok()
    }

    /// La cabecera y donde esta cada seccion.
    fn layout(b: &'a [u8]) -> Result<Self, ArtError> {
        let mut a = Art { b, at: [(0, 0); SECTIONS] };
        let table = HEADER + 8 * SECTIONS;
        if b.len() < table {
            return Err(ArtError::Truncated);
        }
        if b[..4] != MAGIC {
            return Err(ArtError::BadMagic);
        }
        if a.u16(4) != VERSION || a.u16(6) as usize != SECTIONS {
            return Err(ArtError::BadVersion(a.u16(4)));
        }
        if a.u32(8) as usize != b.len() {
            return Err(if (a.u32(8) as usize) > b.len() { ArtError::Truncated } else { ArtError::BadLength });
        }
        for s in 0..SECTIONS {
            let (from, n) = (a.u32(HEADER + 8 * s) as usize, a.u32(HEADER + 8 * s + 4) as usize);
            let end = n.checked_mul(SIZES[s]).and_then(|len| len.checked_add(from));
            if from < table || end.is_none_or(|e| e > b.len()) || (s != KEYS && n > u16::MAX as usize) {
                return Err(ArtError::BadLength);
            }
            a.at[s] = (from, n);
        }
        Ok(a)
    }

    /// Todos los indices existen y todos los numeros sirven.
    fn check(&self) -> Result<(), ArtError> {
        let bad = |s: usize| Err(ArtError::BadRecord(s as u8));
        let room = |s: usize, first: usize, n: usize| first + n <= self.count(s);
        for i in 0..self.count(PAGES) {
            if self.page(i).is_none_or(|p| p.png.is_empty() || p.w == 0 || p.h == 0) {
                return bad(PAGES);
            }
        }
        for i in 0..self.count(SPRITES) {
            let Some(s) = self.sprite(i as u16) else { return bad(SPRITES) };
            let fits = self
                .page(s.page as usize)
                .is_some_and(|p| s.x as u32 + s.w as u32 <= p.w as u32 && s.y as u32 + s.h as u32 <= p.h as u32);
            if !fits || !(s.left.is_finite() && s.top.is_finite() && s.scale.is_finite()) {
                return bad(SPRITES);
            }
        }
        let sprite_ok = |v: f32| v == NO_SPRITE as f32 || (v >= 0.0 && v < self.count(SPRITES) as f32);
        for i in 0..self.count(RIGS) {
            let Some(r) = self.rig(i as u16) else { return bad(RIGS) };
            if r.n_parts as usize > MAX_PARTS
                || r.n_clips == 0
                || !room(PARTS, r.first_part as usize, r.n_parts as usize)
                || !room(CLIPS, r.first_clip as usize, r.n_clips as usize)
            {
                return bad(RIGS);
            }
            for c in 0..r.n_clips {
                let clip = self.clip(&r, c);
                if !room(TRACKS, clip.first_track as usize, clip.n_tracks as usize)
                    || !clip.secs.is_finite()
                    || clip.secs < 0.0
                {
                    return bad(CLIPS);
                }
                for t in 0..clip.n_tracks as usize {
                    let t = self.track(clip.first_track as usize + t);
                    if t.part >= r.n_parts
                        || t.prop as usize >= PROPS
                        || t.n_keys == 0
                        || !room(KEYS, t.first_key, t.n_keys as usize)
                    {
                        return bad(TRACKS);
                    }
                    let mut before = f32::NEG_INFINITY;
                    for k in 0..t.n_keys as usize {
                        let k = self.key(t.first_key + k);
                        let slopes = !k.into.is_nan() && !k.out.is_nan();
                        let known = t.prop != Prop::Sprite as u8 || sprite_ok(k.v);
                        if !(k.t.is_finite() && k.v.is_finite() && k.t >= before && slopes && known) {
                            return bad(KEYS);
                        }
                        before = k.t;
                    }
                }
            }
        }
        for i in 0..self.count(PARTS) {
            let p = self.part(i);
            if !p.rest.iter().all(|v| v.is_finite()) || !sprite_ok(p.rest[Prop::Sprite as usize]) {
                return bad(PARTS);
            }
        }
        let has = |rig: u16, clip: u16| self.rig(rig).is_some_and(|r| clip < r.n_clips);
        for i in 0..self.count(BINDS) {
            let ok = self.bind(i).is_some_and(|b| {
                has(b.rig, b.clip) && [b.w, b.h, b.scale, b.lead, b.blend].iter().all(|v| v.is_finite())
            });
            if !ok {
                return bad(BINDS);
            }
        }
        for i in 0..self.count(LAYERS) {
            let l = self.layer(i);
            if !has(l.rig, l.clip) || ![l.x, l.y, l.vx, l.vy, l.every, l.parallax].iter().all(|v| v.is_finite()) {
                return bad(LAYERS);
            }
        }
        Ok(())
    }

    pub fn page(&self, i: usize) -> Option<Page<'a>> {
        let r = self.rec(PAGES, i)?;
        let (from, len) = (self.u32(r) as usize, self.u32(r + 4) as usize);
        Some(Page { png: self.b.get(from..from.checked_add(len)?)?, w: self.u16(r + 8), h: self.u16(r + 10) })
    }

    pub fn sprite(&self, i: u16) -> Option<Sprite> {
        let r = self.rec(SPRITES, i as usize)?;
        Some(Sprite {
            page: self.u16(r),
            x: self.u16(r + 2),
            y: self.u16(r + 4),
            w: self.u16(r + 6),
            h: self.u16(r + 8),
            left: self.f32(r + 12),
            top: self.f32(r + 16),
            scale: self.f32(r + 20),
        })
    }

    pub fn rig(&self, i: u16) -> Option<Rig> {
        let r = self.rec(RIGS, i as usize)?;
        Some(Rig {
            first_part: self.u16(r),
            n_parts: self.u16(r + 2),
            first_clip: self.u16(r + 4),
            n_clips: self.u16(r + 6),
        })
    }

    pub fn part(&self, i: usize) -> Part {
        let r = self.rec(PARTS, i).unwrap_or(usize::MAX - 64);
        let mut rest = [0.0; PROPS];
        for (k, v) in rest.iter_mut().enumerate() {
            *v = self.f32(r + 8 + 4 * k);
        }
        Part { parent: self.u16(r), additive: self.u8(r + 2) != 0, rest }
    }

    pub fn clip(&self, rig: &Rig, i: u16) -> Clip {
        let r = self.rec(CLIPS, rig.first_clip as usize + i as usize).unwrap_or(usize::MAX - 64);
        Clip {
            first_track: self.u16(r),
            n_tracks: self.u16(r + 2),
            secs: self.f32(r + 4),
            looping: self.u8(r + 8) != 0,
        }
    }

    fn track(&self, i: usize) -> Track {
        let r = self.rec(TRACKS, i).unwrap_or(usize::MAX - 64);
        // la primera clave va en 24 bits, junto a la propiedad
        let w = self.u32(r + 4);
        Track { part: self.u16(r), n_keys: self.u16(r + 2), prop: (w >> 24) as u8, first_key: (w & 0xFF_FFFF) as usize }
    }

    fn key(&self, i: usize) -> Key {
        let r = self.rec(KEYS, i).unwrap_or(usize::MAX - 64);
        Key { t: self.f32(r), v: self.f32(r + 4), into: self.f32(r + 8), out: self.f32(r + 12) }
    }

    pub fn bind(&self, i: usize) -> Option<Bind> {
        let r = self.rec(BINDS, i)?;
        use Role::*;
        const ROLES: [Role; 15] = [
            Boss, BossChange, BossDead, OnTrigger, OnGroup, OnBeam, OnMove, OnRide, Minion, Shot, BeamWarn, Beam,
            Platform, Switch, SwitchIdle,
        ];
        Some(Bind {
            role: *ROLES.get(self.u8(r) as usize)?,
            index: self.u8(r + 1),
            phase_mask: self.u8(r + 2),
            face: *[Face::Fixed, Face::Flip, Face::Heading].get(self.u8(r + 3) as usize)?,
            rig: self.u16(r + 4),
            clip: self.u16(r + 6),
            z: self.i16(r + 8),
            w: self.f32(r + 12),
            h: self.f32(r + 16),
            scale: self.f32(r + 20),
            lead: self.f32(r + 24),
            blend: self.f32(r + 28),
        })
    }

    pub fn binds(&self) -> impl Iterator<Item = Bind> + '_ {
        (0..self.count(BINDS)).filter_map(|i| self.bind(i))
    }

    pub fn layer(&self, i: usize) -> Layer {
        let r = self.rec(LAYERS, i).unwrap_or(usize::MAX - 64);
        Layer {
            rig: self.u16(r),
            clip: self.u16(r + 2),
            z: self.i16(r + 4),
            phase_mask: self.u8(r + 6),
            x: self.f32(r + 8),
            y: self.f32(r + 12),
            vx: self.f32(r + 16),
            vy: self.f32(r + 20),
            every: self.f32(r + 24),
            parallax: self.f32(r + 28),
        }
    }

    pub fn layers(&self) -> impl Iterator<Item = Layer> + '_ {
        (0..self.count(LAYERS)).map(|i| self.layer(i))
    }

    /// Los valores de la pieza `i` del titere en ese instante del clip.
    pub fn pose(&self, rig: &Rig, play: Play, i: u16, part: &Part) -> Local {
        let mut l = part.rest;
        let c = self.clip(rig, play.clip);
        let t = clip_time(&c, play.t);
        for k in 0..c.n_tracks as usize {
            let track = self.track(c.first_track as usize + k);
            if track.part == i {
                l[track.prop as usize] = self.sample(&track, t);
            }
        }
        l
    }

    fn sample(&self, track: &Track, t: f32) -> f32 {
        // la ultima clave alcanzada, por mitades
        let (mut lo, mut hi) = (0, track.n_keys as usize);
        while lo < hi {
            let mid = (lo + hi) / 2;
            if self.key(track.first_key + mid).t <= t { lo = mid + 1 } else { hi = mid }
        }
        let a = self.key(track.first_key + lo.max(1) - 1);
        if lo == 0 || lo == track.n_keys as usize || track.prop >= Prop::Sprite as u8 {
            return a.v;
        }
        let b = self.key(track.first_key + lo);
        if a.out.is_infinite() || b.into.is_infinite() {
            return a.v;
        }
        let d = b.t - a.t;
        hermite((t - a.t) / d, a.v, a.out * d, b.v, b.into * d)
    }
}

/// Una imagen: su `.png` completo y lo que mide.
#[derive(Clone, Copy, Debug)]
pub struct Page<'a> {
    pub png: &'a [u8],
    pub w: u16,
    pub h: u16,
}

/// El instante de un clip: uno en bucle da la vuelta (tambien con `t` negativo) y los demas esperan en sus extremos.
fn clip_time(c: &Clip, t: f32) -> f32 {
    if c.secs <= 0.0 {
        0.0
    } else if c.looping {
        let w = t - c.secs * floorf(t / c.secs);
        if w < c.secs { w } else { 0.0 }
    } else {
        t.clamp(0.0, c.secs)
    }
}
