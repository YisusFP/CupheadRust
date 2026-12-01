//! Verificador A/V (solo con `--features avcheck`, nunca en el juego ni en los tests): reproduce una traza
//! de Steam con el mismo arnes que `tests/golden_master.rs` y expone el estado cuadro a cuadro por FFI para
//! que `tools/avcheck` (C++) lo dibuje con la capa real de `plataform_pc/` y lo compare contra `_av.jsonl`.
#![allow(dead_code)]
use super::*;
use core::mem::MaybeUninit;

mod replay;
mod steam_events;

use core::ffi::c_char;
use replay::Replay;

/// Abre `<traza>.csv`; con `av_jsonl` no nulo sincroniza el azar con esa captura de Steam. Devuelve null si
/// no se puede leer o parsear (el motivo va a stderr).
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_open(csv_path: *const c_char, av_jsonl: *const c_char) -> *mut Replay {
    if csv_path.is_null() {
        return core::ptr::null_mut();
    }
    let path = unsafe { std::ffi::CStr::from_ptr(csv_path) }.to_string_lossy().into_owned();
    let av =
        (!av_jsonl.is_null()).then(|| unsafe { std::ffi::CStr::from_ptr(av_jsonl) }.to_string_lossy().into_owned());
    match Replay::open(&path, av.as_deref()) {
        Ok(r) => Box::into_raw(Box::new(r)),
        Err(e) => {
            std::eprintln!("avcheck: {path}: {e}");
            core::ptr::null_mut()
        }
    }
}

/// Avanza una fila de la traza. Devuelve el `frame` de Steam de esa fila o -1 al terminar.
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_step(r: *mut Replay) -> i32 {
    if r.is_null() {
        return -1;
    }
    unsafe { &mut *r }.step()
}

/// Estado tras la fila actual (lo que dibujaria `render_game` en ese cuadro).
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_state(r: *const Replay) -> *const GameState {
    if r.is_null() {
        return core::ptr::null();
    }
    unsafe { &*r }.state()
}

/// Banderas de sonido de todos los `game_update` de la fila (incluye los cuadros sin fila: intro del super,
/// explosion y tarjeta KNOCKOUT): `GameState.sfx_flags` y `BlimpView.sfx` acumulados con OR.
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_sfx(r: *const Replay, state_flags: *mut u32, blimp_flags: *mut u32) {
    if r.is_null() || state_flags.is_null() || blimp_flags.is_null() {
        return;
    }
    let (a, b) = unsafe { &*r }.sfx();
    unsafe {
        *state_flags = a;
        *blimp_flags = b;
    }
}

/// Sonidos del jugador (`BlimpView.psfx`, bits `plane::sfx::PSFX_*`) de todos los `game_update` de la fila.
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_psfx(r: *const Replay) -> u32 {
    if r.is_null() {
        return 0;
    }
    unsafe { &*r }.psfx()
}

/// Angulo z (grados) del sprite del avion (HandleRotation), para auditarlo contra los bounds de Steam.
#[unsafe(no_mangle)]
pub extern "C" fn av_plane_rotation(state: *const GameState) -> f32 {
    if state.is_null() {
        return 0.0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_BLIMP {
        return 0.0;
    }
    crate::levels::blimp::game_ref(st).plane.rotation
}

/// Cuantos `game_update` corrio la ultima fila (tiempo de juego que paso, para el K.O.).
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_updates(r: *const Replay) -> u32 {
    if r.is_null() {
        return 0;
    }
    unsafe { &*r }.updates()
}

/// Divergencias de fisica del arnes (x, y, hp, p_box, b_box...) en la fila actual y su descripcion.
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_sim_errors(r: *const Replay, buf: *mut u8, cap: u32) -> u32 {
    if r.is_null() {
        return 0;
    }
    let rr = unsafe { &*r };
    let msg = rr.sim_errors();
    if !buf.is_null() && cap > 0 {
        let n = msg.len().min(cap as usize - 1);
        unsafe {
            core::ptr::copy_nonoverlapping(msg.as_ptr(), buf, n);
            *buf.add(n) = 0;
        }
    }
    rr.sim_error_count()
}

/// Linea `i` del registro de sincronizacion del azar (cuadro y texto); devuelve -1 si no existe.
#[unsafe(no_mangle)]
pub extern "C" fn av_replay_steer_log(r: *const Replay, i: u32, buf: *mut u8, cap: u32) -> i32 {
    if r.is_null() || buf.is_null() || cap == 0 {
        return -1;
    }
    let Some((f, msg)) = unsafe { &*r }.steer_log().get(i as usize) else { return -1 };
    let n = msg.len().min(cap as usize - 1);
    unsafe {
        core::ptr::copy_nonoverlapping(msg.as_ptr(), buf, n);
        *buf.add(n) = 0;
    }
    *f as i32
}

#[unsafe(no_mangle)]
pub extern "C" fn av_replay_close(r: *mut Replay) {
    if !r.is_null() {
        drop(unsafe { Box::from_raw(r) });
    }
}

/// Igual que `blimp_debug_shapes` (mismo orden) y ademas la entidad de cada forma (`debug::tag`).
#[unsafe(no_mangle)]
pub extern "C" fn av_blimp_shapes_tagged(state: *const GameState, out: *mut [f32; 6], tags: *mut u8, cap: u32) -> u32 {
    if state.is_null() || out.is_null() || tags.is_null() || cap == 0 {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_BLIMP {
        return 0;
    }
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let tg = unsafe { core::slice::from_raw_parts_mut(tags, cap as usize) };
    let mut n = 0usize;
    crate::levels::blimp::debug::for_each_shape(st, &mut |t, s| {
        if n < buf.len() {
            buf[n] = s;
            tg[n] = t;
            n += 1;
        }
    });
    n as u32
}
