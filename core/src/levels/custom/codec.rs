//! Archivo `.chlvl`: un `LevelSpec` guardado campo por campo, para el editor de PC. `tools/chlvl.py` lee y escribe lo
//! mismo desde un `.json`; los bytes de `tests/fixtures/` atan a los dos.
//!
//! Todo es little-endian y sin relleno; nada se copia de la memoria de un struct.
//! - Cabecera (16 bytes): `CHLV`, `version: u16`, `flags: u16` (0), `payload_len: u32`, `crc32: u32` del contenido (el
//!   CRC-32 de zip y zlib).
//! - Contenido: arena, jefe, ajustes de Simple y de Expert, semilla y diez tablas, cada una con su cuenta (`u8`) y solo
//!   sus casillas en uso: disparadores, plataformas, movimientos, cajas, claves, haces, esbirros, interruptores, avisos
//!   y grupos. La version 3 agrega al final el avion y cuatro tablas: rutas, oleadas, recorridos del jefe y armas.
//! - Un nivel que no usa nada de la 3 se sigue escribiendo como 2, byte por byte igual que antes, y las dos se leen.
//! - Un `bool` es 0 o 1. Un `enum` es un `u8` y, si lleva datos, solo los campos de su variante.
//!
//! Cambiar un campo, su orden o el numero de una variante cambia el formato: hay que subir `VERSION`, decidir que hacer
//! con los archivos viejos y cambiar igual `tools/chlvl.py`. El orden de cada pieza esta en `codec/wire.rs`.
use super::super::hitbox::Hitbox;
use super::spec::{FlightSpec, LevelSpec};

mod wire;
use wire::{Reader, Res, Wire, Writer};

pub const MAGIC: [u8; 4] = *b"CHLV";
/// 2: grupos de ataques, disparadores `manual` y dificultades. La 1 ya no se lee: se vuelve a empacar desde su `.json`.
pub const OLDEST: u16 = 2;
/// 3: niveles de avion, rutas, oleadas, recorridos y armas, y tablas mas grandes.
pub const VERSION: u16 = 3;
/// Casillas que cabian en cada tabla de la version 2, en el orden del archivo.
const OLD_ROOM: [usize; 10] = [16, 6, 8, 12, 64, 8, 8, 6, 8, 6];
pub const HEADER_LEN: usize = 16;
/// Lo mas que puede ocupar un nivel: un buffer de este tamano siempre alcanza.
pub const MAX_LEVEL_BYTES: usize = HEADER_LEN + 10029;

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

/// Usa algo que la version 2 no conoce.
fn needs_new(spec: &LevelSpec, keys: usize) -> bool {
    let used = [
        spec.active_triggers().len(),
        spec.active_plats().len(),
        spec.active_moves().len(),
        spec.hit.boxes().len(),
        keys,
        spec.active_beams().len(),
        spec.active_minions().len(),
        spec.active_switches().len(),
        spec.active_cues().len(),
        spec.active_groups().len(),
    ];
    let extra =
        spec.active_routes().len() + spec.active_waves().len() + spec.active_rides().len() + spec.active_guns().len();
    extra > 0 || spec.flight != FlightSpec::GROUND || used.iter().zip(OLD_ROOM).any(|(n, room)| *n > room)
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
    spec.simple.put(&mut w)?;
    spec.expert.put(&mut w)?;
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
    w.table(spec.active_groups())?;
    let version = if needs_new(spec, keys.len()) { VERSION } else { OLDEST };
    if version > OLDEST {
        spec.flight.put(&mut w)?;
        w.table(spec.active_routes())?;
        w.table(spec.active_waves())?;
        w.table(spec.active_rides())?;
        w.table(spec.active_guns())?;
    }
    let len = w.len;
    let crc = crc32(&payload[..len]);
    let mut h = Writer { out: header, len: 0 };
    h.bytes(&MAGIC)?;
    h.bytes(&version.to_le_bytes())?;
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
    if !(OLDEST..=VERSION).contains(&version) {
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
    let (arena, boss) = (Wire::get(&mut r)?, Wire::get(&mut r)?);
    let (simple, expert) = (Wire::get(&mut r)?, Wire::get(&mut r)?);
    let mut s = LevelSpec::new(arena, boss, &[], &[], Wire::get(&mut r)?).with_difficulty(simple, expert);
    s.n_triggers = r.table(&mut s.triggers)?;
    s.n_plats = r.table(&mut s.plats)?;
    s.n_moves = r.table(&mut s.moves)?;
    s.hit.n_boxes = r.table(&mut s.hit.boxes)?;
    s.hit.n_keys = r.table(&mut s.hit.keys)?;
    s.n_beams = r.table(&mut s.beams)?;
    s.n_minions = r.table(&mut s.minions)?;
    s.n_switches = r.table(&mut s.switches)?;
    s.n_cues = r.table(&mut s.cues)?;
    s.n_groups = r.table(&mut s.groups)?;
    if version > OLDEST {
        s.flight = Wire::get(&mut r)?;
        s.n_routes = r.table(&mut s.routes)?;
        s.n_waves = r.table(&mut s.waves)?;
        s.n_rides = r.table(&mut s.rides)?;
        s.n_guns = r.table(&mut s.guns)?;
    }
    if !r.left.is_empty() {
        return Err(CodecError::BadLength);
    }
    check_clips(s.hit.boxes(), s.hit.n_keys as usize)?;
    Ok(s.sanitized())
}
