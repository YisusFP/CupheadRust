//! Partida del reto en 16 bytes: el codigo, los lugares superados, las muertes y un CRC-8. El reparto no se guarda
//! porque sale del codigo.
use super::code::{CODE_LEN, CodeError, crc8, decode, encode};
use super::{PLACES, RandoRun};

pub const SAVE_LEN: usize = 16;

pub fn save(run: &RandoRun) -> [u8; SAVE_LEN] {
    let mut out = [0; SAVE_LEN];
    out[..CODE_LEN].copy_from_slice(&encode(run.seed, run.options));
    out[10..13].copy_from_slice(&run.cleared.to_le_bytes()[..3]);
    out[13..15].copy_from_slice(&run.deaths.to_le_bytes());
    out[15] = crc8(&out[..15]);
    out
}

pub fn load(bytes: &[u8; SAVE_LEN]) -> Result<RandoRun, CodeError> {
    if crc8(&bytes[..15]) != bytes[15] {
        return Err(CodeError::Check);
    }
    let (seed, options) = decode(&bytes[..CODE_LEN])?;
    let mut run = RandoRun::new(seed, options);
    run.cleared = u32::from_le_bytes([bytes[10], bytes[11], bytes[12], 0]) & ((1 << PLACES) - 1);
    run.deaths = u16::from_le_bytes([bytes[13], bytes[14]]);
    Ok(run)
}
