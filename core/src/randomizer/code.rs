//! Codigo para compartir un reto: `XXXXX-XXXXX`, diez simbolos en base 32.
//!
//! De arriba abajo lleva 4 bits de version, 6 de opciones, 32 de semilla y 8 de comprobacion. Las opciones van dentro
//! para que quien lo escriba juegue lo mismo. El alfabeto no tiene I, L, O ni U: se confunden al copiarlas a mano.
use super::{OPT_ALL, VERSION};

pub const CODE_LEN: usize = 10;
/// Con el guion y el cero final de C.
pub const CODE_TEXT: usize = CODE_LEN + 2;
const DASH_AT: usize = CODE_LEN / 2;

pub const ALPHABET: [u8; 32] = *b"0123456789ABCDEFGHJKMNPQRSTVWXYZ";

/// Por que no sirve un codigo (RANDO_* en ffi_randomizer.h).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum CodeError {
    Length = 1,
    Symbol = 2,
    /// Algun simbolo esta mal copiado.
    Check = 3,
    /// Lo hizo otra version del modo.
    Version = 4,
}

/// CRC-8 de polinomio 0x11D. Es irreducible, asi que en un codigo detecta siempre un simbolo cambiado y dos
/// intercambiados.
pub fn crc8(bytes: &[u8]) -> u8 {
    let mut crc = 0u8;
    for &b in bytes {
        crc ^= b;
        for _ in 0..8 {
            crc = if crc & 0x80 != 0 { crc << 1 ^ 0x1D } else { crc << 1 };
        }
    }
    crc
}

fn check(payload: u64) -> u8 {
    crc8(&payload.to_be_bytes())
}

/// Valor de un simbolo escrito a mano: acepta minusculas, y O, I y L como 0, 1 y 1.
pub fn symbol(ch: u8) -> Option<u8> {
    let ch = match ch.to_ascii_uppercase() {
        b'O' => b'0',
        b'I' | b'L' => b'1',
        c => c,
    };
    ALPHABET.iter().position(|&a| a == ch).map(|i| i as u8)
}

pub fn encode(seed: u32, options: u8) -> [u8; CODE_LEN] {
    let payload = u64::from(VERSION) << 38 | u64::from(options & OPT_ALL) << 32 | u64::from(seed);
    let bits = payload << 8 | u64::from(check(payload));
    core::array::from_fn(|i| ALPHABET[(bits >> (5 * (CODE_LEN - 1 - i)) & 31) as usize])
}

/// (semilla, opciones). Los guiones y espacios no cuentan.
pub fn decode(text: &[u8]) -> Result<(u32, u8), CodeError> {
    let mut bits = 0u64;
    let mut n = 0;
    for &ch in text.iter().filter(|&&c| c != b'-' && !c.is_ascii_whitespace()) {
        let v = symbol(ch).ok_or(CodeError::Symbol)?;
        n += 1;
        if n > CODE_LEN {
            return Err(CodeError::Length);
        }
        bits = bits << 5 | u64::from(v);
    }
    if n != CODE_LEN {
        return Err(CodeError::Length);
    }
    let payload = bits >> 8;
    if check(payload) != bits as u8 {
        return Err(CodeError::Check);
    }
    let options = (payload >> 32) as u8 & 0x3F;
    if payload >> 38 != u64::from(VERSION) || options & !OPT_ALL != 0 {
        return Err(CodeError::Version);
    }
    Ok((payload as u32, options))
}

/// El codigo como se muestra, con guion y cero final.
pub fn text(code: &[u8; CODE_LEN]) -> [u8; CODE_TEXT] {
    let mut out = [0; CODE_TEXT];
    out[..DASH_AT].copy_from_slice(&code[..DASH_AT]);
    out[DASH_AT] = b'-';
    out[DASH_AT + 1..CODE_TEXT - 1].copy_from_slice(&code[DASH_AT..]);
    out
}

/// Posicion en `text` del simbolo `i`.
pub fn text_index(i: usize) -> usize {
    i + usize::from(i >= DASH_AT)
}
