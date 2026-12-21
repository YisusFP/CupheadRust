//! Archivo `.chlvl`: un `LevelSpec` guardado campo por campo, para el editor de PC. `tools/chlvl.py` lee y escribe lo
//! mismo desde un `.json`; los bytes de `tests/fixtures/` atan a los dos.
//!
//! Todo es little-endian y sin relleno; nada se copia de la memoria de un struct.
//! - Cabecera (16 bytes): `CHLV`, `version: u16`, `flags: u16` (0), `payload_len: u32`, `crc32: u32` del contenido (el
//!   CRC-32 de zip y zlib).
//! - Contenido: arena, jefe, semilla y nueve tablas, cada una con su cuenta (`u8`) y solo sus casillas en uso:
//!   disparadores, plataformas, movimientos, cajas, claves, haces, esbirros, interruptores y avisos.
//! - Un `bool` es 0 o 1. Un `enum` es un `u8` y, si lleva datos, solo los campos de su variante.
//!
//! Cambiar un campo, su orden o el numero de una variante cambia el formato: hay que subir `VERSION`, decidir que hacer
//! con los archivos viejos y cambiar igual `tools/chlvl.py`.
use super::super::beam::{BeamAnchor, BeamSpec};
use super::super::hitbox::{HitKey, HitRole, Hitbox, Interp, Shape};
use super::super::minion::{MinionMove, MinionSpec};
use super::super::platform::Ease;
use super::super::proj::Motion;
use super::spec::*;

pub const MAGIC: [u8; 4] = *b"CHLV";
pub const VERSION: u16 = 1;
pub const HEADER_LEN: usize = 16;
/// Lo mas que puede ocupar un nivel: un buffer de este tamano siempre alcanza.
pub const MAX_LEVEL_BYTES: usize = HEADER_LEN + 4056;

/// Por que no se pudo guardar o cargar un nivel.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum CodecError {
    /// `out` es muy chico (`MAX_LEVEL_BYTES` siempre alcanza).
    BufferTooSmall,
    /// Faltan bytes.
    Truncated,
    /// No es un `.chlvl`.
    BadMagic,
    /// Version que este juego no conoce.
    BadVersion(u16),
    /// Opciones que este juego no conoce.
    BadFlags(u16),
    /// Sobran bytes, o el contenido no mide lo que dice la cabecera.
    BadLength,
    /// El contenido no es el que se guardo.
    BadCrc,
    /// Un `f32` es NaN o infinito.
    NotFinite,
    /// Un `bool` o un `enum` con un valor que no existe.
    BadValue(u8),
    /// Una tabla con mas casillas de las que caben.
    TooMany(u8),
    /// Una caja usa claves que no estan en la tabla.
    BadClip,
}

type Res<T> = Result<T, CodecError>;

struct Writer<'a> {
    out: &'a mut [u8],
    len: usize,
}

impl Writer<'_> {
    fn bytes(&mut self, b: &[u8]) -> Res<()> {
        let end = self.len + b.len();
        self.out.get_mut(self.len..end).ok_or(CodecError::BufferTooSmall)?.copy_from_slice(b);
        self.len = end;
        Ok(())
    }

    fn table<T: Wire>(&mut self, items: &[T]) -> Res<()> {
        (items.len() as u8).put(self)?;
        items.iter().try_for_each(|i| i.put(self))
    }
}

struct Reader<'a> {
    left: &'a [u8],
}

impl Reader<'_> {
    fn bytes<const N: usize>(&mut self) -> Res<[u8; N]> {
        let (b, rest) = self.left.split_first_chunk::<N>().ok_or(CodecError::Truncated)?;
        self.left = rest;
        Ok(*b)
    }

    /// Una tabla sobre `items` (que llega con sus casillas vacias). Devuelve cuantas trae.
    fn table<T: Wire, const N: usize>(&mut self, items: &mut [T; N]) -> Res<u8> {
        let n = u8::get(self)?;
        for i in items.get_mut(..n as usize).ok_or(CodecError::TooMany(n))? {
            *i = T::get(self)?;
        }
        Ok(n)
    }
}

/// Un valor que sabe escribirse y leerse.
trait Wire: Sized {
    fn put(&self, w: &mut Writer) -> Res<()>;
    fn get(r: &mut Reader) -> Res<Self>;
}

impl Wire for u8 {
    fn put(&self, w: &mut Writer) -> Res<()> {
        w.bytes(&[*self])
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(r.bytes::<1>()?[0])
    }
}

impl Wire for u32 {
    fn put(&self, w: &mut Writer) -> Res<()> {
        w.bytes(&self.to_le_bytes())
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(u32::from_le_bytes(r.bytes()?))
    }
}

impl Wire for f32 {
    fn put(&self, w: &mut Writer) -> Res<()> {
        if self.is_finite() { self.to_bits().put(w) } else { Err(CodecError::NotFinite) }
    }
    fn get(r: &mut Reader) -> Res<Self> {
        let v = f32::from_bits(u32::get(r)?);
        if v.is_finite() { Ok(v) } else { Err(CodecError::NotFinite) }
    }
}

impl Wire for bool {
    fn put(&self, w: &mut Writer) -> Res<()> {
        (*self as u8).put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        match u8::get(r)? {
            0 => Ok(false),
            1 => Ok(true),
            b => Err(CodecError::BadValue(b)),
        }
    }
}

impl Wire for [f32; 3] {
    fn put(&self, w: &mut Writer) -> Res<()> {
        self.iter().try_for_each(|v| v.put(w))
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok([f32::get(r)?, f32::get(r)?, f32::get(r)?])
    }
}

/// Structs: sus campos en este orden. Olvidar uno no compila.
macro_rules! wire_struct {
    ($($t:ident { $($f:ident),+ $(,)? })+) => {$(
        impl Wire for $t {
            fn put(&self, w: &mut Writer) -> Res<()> {
                let $t { $($f),+ } = self;
                $($f.put(w)?;)+
                Ok(())
            }
            fn get(r: &mut Reader) -> Res<Self> {
                $(let $f = Wire::get(r)?;)+
                Ok($t { $($f),+ })
            }
        }
    )+};
}

/// Enums: el numero de cada variante y, detras, sus campos.
macro_rules! wire_enum {
    ($($t:ident { $($n:literal = $v:ident $({ $($f:ident),+ })?),+ $(,)? })+) => {$(
        impl Wire for $t {
            fn put(&self, w: &mut Writer) -> Res<()> {
                match self {
                    $($t::$v $({ $($f),+ })? => { ($n as u8).put(w)?; $($($f.put(w)?;)+)? })+
                }
                Ok(())
            }
            fn get(r: &mut Reader) -> Res<Self> {
                Ok(match u8::get(r)? {
                    $($n => { $($(let $f = Wire::get(r)?;)+)? $t::$v $({ $($f),+ })? })+
                    b => return Err(CodecError::BadValue(b)),
                })
            }
        }
    )+};
}

wire_enum! {
    Ease { 0 = Linear, 1 = InOutSine, 2 = OutSine }
    EmitterKind { 0 = Aimed, 1 = Fan, 2 = Spiral, 3 = Rain }
    HitRole { 1 = Hurt, 2 = Hazard, 3 = Both }
    BeamAnchor { 0 = Boss, 1 = Arena }
    PlatDir { 0 = Start, 1 = End }
    Shape { 0 = Box { hw, hh }, 1 = Circle { r } }
    Motion {
        0 = Linear,
        1 = Gravity { gravity, restitution, bounces },
        2 = Homing { turn_deg_s, homing_secs },
        3 = Wave { amplitude, freq },
    }
    MinionMove { 0 = Patrol { dx, dy, secs }, 1 = Chase { speed, fly }, 2 = Fall { gravity, vx } }
    SwitchAction { 0 = MovePlatform { plat_idx, dir }, 1 = OpenHurtbox { box_idx, secs } }
}

/// 0 = `Step`; las curvas van corridas una casilla.
impl Wire for Interp {
    fn put(&self, w: &mut Writer) -> Res<()> {
        let n: u8 = match self {
            Interp::Step => 0,
            Interp::Ease(Ease::Linear) => 1,
            Interp::Ease(Ease::InOutSine) => 2,
            Interp::Ease(Ease::OutSine) => 3,
        };
        n.put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(match u8::get(r)? {
            0 => Interp::Step,
            1 => Interp::Ease(Ease::Linear),
            2 => Interp::Ease(Ease::InOutSine),
            3 => Interp::Ease(Ease::OutSine),
            b => return Err(CodecError::BadValue(b)),
        })
    }
}

impl Wire for SwitchAnchor {
    fn put(&self, w: &mut Writer) -> Res<()> {
        match self {
            SwitchAnchor::Arena => 0u8.put(w),
            SwitchAnchor::Boss => 1u8.put(w),
            SwitchAnchor::Plat(i) => w.bytes(&[2, *i]),
        }
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(match u8::get(r)? {
            0 => SwitchAnchor::Arena,
            1 => SwitchAnchor::Boss,
            2 => SwitchAnchor::Plat(u8::get(r)?),
            b => return Err(CodecError::BadValue(b)),
        })
    }
}

wire_struct! {
    ArenaSpec { min_x, max_x, ground_y, ceiling_y, hazard_floor }
    BossSpec {
        x, y, half_w, half_h, max_hp, thresholds, transition_secs, n_phases, transition_invuln_mask,
    }
    TriggerSpec {
        at_time, repeat_every, speed, angle, spread, spin, radius, spawn_dx, spawn_dy, motion, kind, count, phase_mask,
        parryable, aim,
    }
    PlatSpec { x0, y0, x1, y1, half_w, secs, sag_depth, ease, phase_mask, manual }
    MoveSpec { at_time, repeat_every, x, y, secs, ease, phase_mask }
    Hitbox { ox, oy, shape, length, role, phase_mask, first_key, n_keys, looping, gated }
    HitKey { t, ox, oy, hw_or_r, hh, enabled, interp }
    BeamSpec {
        at_time, repeat_every, ox, oy, angle, length, width, telegraph_secs, active_secs, phase_mask, anchor, aim,
    }
    MinionSpec {
        at_time, repeat_every, x, y, half_w, half_h, hp, ttl, motion, death_sfx, phase_mask, max_alive, from_boss,
        contact, parryable, shares_boss_hp,
    }
    SwitchSpec { x, y, radius, cooldown, action, anchor, phase_mask }
    CueSpec { at_time, repeat_every, shake, shake_secs, sfx, phase_mask }
}

/// Las claves de cada caja animada existen.
fn check_clips(boxes: &[Hitbox], n_keys: usize) -> Res<()> {
    let ok = boxes.iter().all(|b| b.n_keys == 0 || b.first_key as usize + b.n_keys as usize <= n_keys);
    if ok { Ok(()) } else { Err(CodecError::BadClip) }
}

/// CRC-32 de zip y zlib (polinomio reflejado 0xEDB88320).
pub fn crc32(bytes: &[u8]) -> u32 {
    !bytes.iter().fold(!0u32, |crc, b| {
        (0..8).fold(crc ^ *b as u32, |c, _| if c & 1 == 1 { (c >> 1) ^ 0xEDB8_8320 } else { c >> 1 })
    })
}

/// Escribe `spec` al principio de `out` y devuelve cuantos bytes ocupa. Lo que quede fuera de las cuentas de cada tabla
/// no se guarda. Si falla, lo que haya en `out` no sirve.
pub fn encode_level(spec: &LevelSpec, out: &mut [u8]) -> Result<usize, CodecError> {
    let (header, payload) = out.split_at_mut_checked(HEADER_LEN).ok_or(CodecError::BufferTooSmall)?;
    let keys = &spec.hit.keys[..(spec.hit.n_keys as usize).min(spec.hit.keys.len())];
    check_clips(spec.hit.boxes(), keys.len())?;
    let mut w = Writer { out: payload, len: 0 };
    spec.arena.put(&mut w)?;
    spec.boss.put(&mut w)?;
    spec.seed.put(&mut w)?;
    w.table(spec.active_triggers())?;
    w.table(spec.active_plats())?;
    w.table(spec.active_moves())?;
    w.table(spec.hit.boxes())?;
    w.table(keys)?;
    w.table(spec.active_beams())?;
    w.table(spec.active_minions())?;
    w.table(spec.active_switches())?;
    w.table(spec.active_cues())?;
    let len = w.len;
    let crc = crc32(&payload[..len]);
    let mut h = Writer { out: header, len: 0 };
    h.bytes(&MAGIC)?;
    h.bytes(&VERSION.to_le_bytes())?;
    h.bytes(&0u16.to_le_bytes())?;
    (len as u32).put(&mut h)?;
    crc.put(&mut h)?;
    Ok(HEADER_LEN + len)
}

/// Lee un archivo `.chlvl` completo. El nivel sale saneado (`LevelSpec::sanitized`), listo para `init`.
pub fn decode_level(bytes: &[u8]) -> Result<LevelSpec, CodecError> {
    let mut r = Reader { left: bytes };
    if r.bytes()? != MAGIC {
        return Err(CodecError::BadMagic);
    }
    let version = u16::from_le_bytes(r.bytes()?);
    if version != VERSION {
        return Err(CodecError::BadVersion(version));
    }
    let flags = u16::from_le_bytes(r.bytes()?);
    if flags != 0 {
        return Err(CodecError::BadFlags(flags));
    }
    let (len, crc) = (u32::get(&mut r)? as usize, u32::get(&mut r)?);
    if r.left.len() != len {
        return Err(if r.left.len() < len { CodecError::Truncated } else { CodecError::BadLength });
    }
    if crc32(r.left) != crc {
        return Err(CodecError::BadCrc);
    }
    let (arena, boss, seed) = (Wire::get(&mut r)?, Wire::get(&mut r)?, Wire::get(&mut r)?);
    let mut s = LevelSpec::new(arena, boss, &[], &[], seed);
    s.n_triggers = r.table(&mut s.triggers)?;
    s.n_plats = r.table(&mut s.plats)?;
    s.n_moves = r.table(&mut s.moves)?;
    s.hit.n_boxes = r.table(&mut s.hit.boxes)?;
    s.hit.n_keys = r.table(&mut s.hit.keys)?;
    s.n_beams = r.table(&mut s.beams)?;
    s.n_minions = r.table(&mut s.minions)?;
    s.n_switches = r.table(&mut s.switches)?;
    s.n_cues = r.table(&mut s.cues)?;
    if !r.left.is_empty() {
        return Err(CodecError::BadLength);
    }
    check_clips(s.hit.boxes(), s.hit.n_keys as usize)?;
    Ok(s.sanitized())
}
