//! Interfaz C del Randomizer (`shared/ffi_randomizer.h`).
#![allow(clippy::not_unsafe_ptr_arg_deref)]
use super::code::{CODE_TEXT, decode, encode, text};
use super::save::{SAVE_LEN, load, save};
use super::setup::ACT_NONE;
use super::{RandoLoadout, RandoRun, RandoSetup};
use crate::menu::MenuInput;

/// Empieza un reto con una semilla y las opciones RANDO_OPT_*.
#[unsafe(no_mangle)]
pub extern "C" fn rando_start(run: *mut RandoRun, seed: u32, options: u8) {
    if !run.is_null() {
        unsafe { run.write(RandoRun::new(seed, options)) };
    }
}

/// Empieza el reto de un codigo. Devuelve 0, o por que no sirve (RANDO_BAD_*); entonces `run` no cambia.
#[unsafe(no_mangle)]
pub extern "C" fn rando_start_code(run: *mut RandoRun, code: *const u8, len: usize) -> u8 {
    if run.is_null() || code.is_null() {
        return super::CodeError::Length as u8;
    }
    match decode(unsafe { core::slice::from_raw_parts(code, len) }) {
        Ok((seed, options)) => {
            unsafe { run.write(RandoRun::new(seed, options)) };
            0
        }
        Err(e) => e as u8,
    }
}

/// Escribe el codigo del reto, con guion y cero final.
#[unsafe(no_mangle)]
pub extern "C" fn rando_code(run: *const RandoRun, out: *mut [u8; CODE_TEXT]) {
    if let (Some(r), false) = (unsafe { run.as_ref() }, out.is_null()) {
        unsafe { out.write(text(&encode(r.seed, r.options))) };
    }
}

/// Entra a un lugar del mapa. Devuelve la entrada cuyo nivel hay que cargar.
#[unsafe(no_mangle)]
pub extern "C" fn rando_enter(run: *mut RandoRun, entry: u8) -> u8 {
    unsafe { run.as_mut() }.map_or(entry, |r| r.enter(entry))
}

/// Lo mismo sin entrar, para la tarjeta del mapa.
#[unsafe(no_mangle)]
pub extern "C" fn rando_fight_at(run: *const RandoRun, entry: u8) -> u8 {
    unsafe { run.as_ref() }.map_or(entry, |r| r.fight_at(entry))
}

/// Cambia `loadout`, que trae el equipo de la partida, por el que toca en el lugar actual.
#[unsafe(no_mangle)]
pub extern "C" fn rando_loadout(run: *const RandoRun, loadout: *mut RandoLoadout) {
    if let (Some(r), Some(l)) = (unsafe { run.as_ref() }, unsafe { loadout.as_mut() }) {
        *l = r.loadout(*l);
    }
}

/// Fin de un intento en el lugar actual.
#[unsafe(no_mangle)]
pub extern "C" fn rando_result(run: *mut RandoRun, won: u8) {
    if let Some(r) = unsafe { run.as_mut() } {
        r.result(won != 0);
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn rando_is_cleared(run: *const RandoRun, entry: u8) -> u8 {
    u8::from(unsafe { run.as_ref() }.is_some_and(|r| r.is_cleared(entry)))
}

/// 1 con los 17 jefes vencidos.
#[unsafe(no_mangle)]
pub extern "C" fn rando_finished(run: *const RandoRun) -> u8 {
    u8::from(unsafe { run.as_ref() }.is_some_and(RandoRun::finished))
}

#[unsafe(no_mangle)]
pub extern "C" fn rando_save(run: *const RandoRun, out: *mut [u8; SAVE_LEN]) {
    if let (Some(r), false) = (unsafe { run.as_ref() }, out.is_null()) {
        unsafe { out.write(save(r)) };
    }
}

/// Devuelve 0, o RANDO_BAD_* si los datos no sirven; entonces `run` no cambia.
#[unsafe(no_mangle)]
pub extern "C" fn rando_load(run: *mut RandoRun, data: *const [u8; SAVE_LEN]) -> u8 {
    let (false, Some(bytes)) = (run.is_null(), unsafe { data.as_ref() }) else {
        return super::CodeError::Length as u8;
    };
    match load(bytes) {
        Ok(r) => {
            unsafe { run.write(r) };
            0
        }
        Err(e) => e as u8,
    }
}

/// Abre la pantalla previa. `entropy`: reloj o ticks, para que la primera semilla no se repita.
#[unsafe(no_mangle)]
pub extern "C" fn rando_setup_init(setup: *mut RandoSetup, entropy: u32, options: u8) {
    if !setup.is_null() {
        unsafe { setup.write(RandoSetup::new(entropy, options)) };
    }
}

/// Un cuadro de la pantalla previa. Devuelve RANDO_ACT_*.
#[unsafe(no_mangle)]
pub extern "C" fn rando_setup_update(setup: *mut RandoSetup, input: *const MenuInput) -> u8 {
    match (unsafe { setup.as_mut() }, unsafe { input.as_ref() }) {
        (Some(s), Some(i)) => s.update(i),
        _ => ACT_NONE,
    }
}

/// Un caracter del teclado o del portapapeles mientras se escribe el codigo.
#[unsafe(no_mangle)]
pub extern "C" fn rando_setup_type(setup: *mut RandoSetup, ch: u8) -> u8 {
    unsafe { setup.as_mut() }.map_or(ACT_NONE, |s| s.type_char(ch))
}
