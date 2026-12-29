//! Frontera con C++ (`shared/ffi_speedrun.h`). Todo va por enteros o punteros: en PSP un `f32` suelto como argumento
//! viaja en registros distintos en cada lado, y el maximo es de 4 argumentos.
#![allow(clippy::not_unsafe_ptr_arg_deref)]
use super::categories::*;
use super::record::*;
use super::run::*;
use super::stages::*;
use core::ffi::c_char;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct CategoryInfo {
    pub id: *const c_char,
    pub name: *const c_char,
    /// Bit = `DIFF_*`; 0 si no se elige.
    pub difficulties: u8,
    pub nmg: u8,
    /// `Start`.
    pub start: u8,
    pub isle: u8,
}

#[unsafe(no_mangle)]
pub extern "C" fn speedrun_category(index: u8, out: *mut CategoryInfo) -> bool {
    let Some(c) = CATEGORIES.get(index as usize).filter(|_| !out.is_null()) else { return false };
    let info = CategoryInfo {
        id: c.id.as_ptr(),
        name: c.name.as_ptr(),
        difficulties: c.difficulties,
        nmg: c.nmg as u8,
        start: c.start as u8,
        isle: c.isle,
    };
    unsafe { out.write(info) };
    true
}

/// Nombre de un escenario por su indice, o null.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_stage_name(stage: u8) -> *const c_char {
    STAGES.get(stage as usize).map_or(core::ptr::null(), |s| s.name.as_ptr())
}

/// Indice del escenario de un `LEVEL_*`, o `NO_STAGE`.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_stage_of(level: u8) -> u8 {
    stage_of(level).unwrap_or(NO_STAGE)
}

/// Si `have` alcanza para terminar la categoria. En `out` (opcional) queda lo que falta.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_playable(category: u8, difficulty: u8, have: *const Content, out: *mut Missing) -> bool {
    let (Some(cat), Some(have)) = (CATEGORIES.get(category as usize), unsafe { have.as_ref() }) else { return false };
    let missing = cat.missing(difficulty, have);
    if !out.is_null() {
        unsafe { out.write(missing) };
    }
    cat.accepts(difficulty) && missing == Missing::default()
}

/// Deja lista una categoria. Si no se puede, `run` queda apagada y devuelve `false`.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_arm(run: *mut Run, category: u8, difficulty: u8, nmg: bool) -> bool {
    if run.is_null() {
        return false;
    }
    let armed = Run::armed(category, difficulty, nmg);
    unsafe { run.write(armed.unwrap_or(Run::off())) };
    armed.is_some()
}

/// Tiempo real desde la llamada anterior. Va despues de los eventos de ese mismo tramo.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_tick(run: *mut Run, real_us: u32, loading: bool) {
    if let Some(run) = unsafe { run.as_mut() } {
        run.tick(real_us, loading);
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn speedrun_event(run: *mut Run, event: *const Event) {
    if let (Some(run), Some(event)) = (unsafe { run.as_mut() }, unsafe { event.as_ref() }) {
        run.event(event);
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn speedrun_inventory(run: *mut Run, coins: u8, weapons: u8, charms: u8) {
    if let Some(run) = unsafe { run.as_mut() } {
        run.inventory(coins, weapons, charms);
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn speedrun_time_ms(run: *const Run, loadless: bool) -> u32 {
    unsafe { run.as_ref() }.map_or(0, |r| r.time_ms(loadless))
}

/// `false` si la carrera no ha terminado o tiene faltas.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_record(run: *const Run, out: *mut Record) -> bool {
    let record = unsafe { run.as_ref() }.and_then(Record::of).filter(|_| !out.is_null());
    if let Some(r) = record {
        unsafe { out.write(r) };
    }
    record.is_some()
}

#[unsafe(no_mangle)]
pub extern "C" fn speedrun_record_valid(record: *const Record) -> bool {
    unsafe { record.as_ref() }.is_some_and(Record::valid)
}

#[unsafe(no_mangle)]
pub extern "C" fn speedrun_record_beats(new: *const Record, old: *const Record) -> bool {
    match (unsafe { new.as_ref() }, unsafe { old.as_ref() }) {
        (Some(new), Some(old)) => new.beats(old),
        _ => false,
    }
}

/// Milisegundos del ultimo parcial contra la marca (negativo = vas ganando), o `NO_DELTA`.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_delta(run: *const Run, record: *const Record) -> i32 {
    match (unsafe { run.as_ref() }, unsafe { record.as_ref() }) {
        (Some(run), Some(record)) => record.delta(run),
        _ => NO_DELTA,
    }
}

/// `out` necesita 16 bytes. Devuelve el largo del texto.
#[unsafe(no_mangle)]
pub extern "C" fn speedrun_format(ms: u32, out: *mut u8) -> u32 {
    match unsafe { (out as *mut [u8; 16]).as_mut() } {
        Some(out) => format_time(ms, out) as u32,
        None => 0,
    }
}
