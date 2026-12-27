//! El arte de los niveles custom (`.charte`) y su avion, para la capa que dibuja.
//!
//! El core no copia el archivo: lee el buffer que le dan, que tiene que seguir ahi hasta la siguiente llamada a
//! `custom_load_art`. Los titeres tambien sirven sueltos (`rig_check`, `rig_draw`) para un jefe escrito a mano.
use super::*;
use crate::levels::custom::{self, CustomView, scene};
use crate::plane::view::PlaneView;
use crate::rig::{self, Affine, Art, ArtError, DrawList, Look, Play, SpriteDraw};

struct ArtSlot(core::cell::UnsafeCell<Option<Art<'static>>>);
// SAFETY: el juego llama al core desde un solo hilo, igual que con `CUSTOM_SLOT`.
unsafe impl Sync for ArtSlot {}
static ART: ArtSlot = ArtSlot(core::cell::UnsafeCell::new(None));

fn art() -> Option<&'static Art<'static>> {
    unsafe { (*ART.0.get()).as_ref() }
}

/// Un codigo por cada `ArtError`, para que el juego y el editor puedan decir que paso.
fn code(e: ArtError) -> i32 {
    match e {
        ArtError::Truncated => -2,
        ArtError::BadMagic => -3,
        ArtError::BadVersion(_) => -4,
        ArtError::BadLength => -5,
        ArtError::BadCrc => -6,
        ArtError::BadRecord(section) => -10 - section as i32,
    }
}

/// SAFETY: quien llama garantiza `len` bytes legibles.
unsafe fn bytes<'a>(p: *const u8, len: usize) -> Option<&'a [u8]> {
    (!p.is_null() && len > 0).then(|| unsafe { core::slice::from_raw_parts(p, len) })
}

/// Usa ese arte desde ahora; sin bytes, ninguno. Devuelve cuantas paginas tiene, o un error negativo (y ningun arte).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_load_art(data: *const u8, len: usize) -> i32 {
    let slot = unsafe { &mut *ART.0.get() };
    *slot = None;
    let Some(b) = (unsafe { bytes::<'static>(data, len) }) else { return 0 };
    match Art::open(b) {
        Ok(a) => {
            *slot = Some(a);
            a.pages() as i32
        }
        Err(e) => code(e),
    }
}

/// El arte en uso trae fondo.
#[unsafe(no_mangle)]
pub extern "C" fn custom_art_layers() -> i32 {
    art().map_or(0, |a| a.layers().count() as i32)
}

/// El nivel de esos bytes es de avion (hay que saberlo antes de empezarlo, para cargar lo que usa).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_is_flight(data: *const u8, len: usize) -> i32 {
    let Some(b) = (unsafe { bytes(data, len) }) else { return 0 };
    custom::decode_level(b).is_ok_and(|s| s.flight.on) as i32
}

/// El `.png` de la pagina `i` de un `.charte` ya revisado. Devuelve sus bytes (0 = no hay mas).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rig_page(data: *const u8, len: usize, i: u32, png: *mut *const u8) -> usize {
    let Some(p) = (unsafe { bytes(data, len) }).and_then(Art::checked).and_then(|a| a.page(i as usize)) else {
        return 0;
    };
    if png.is_null() {
        return 0;
    }
    unsafe { *png = p.png.as_ptr() };
    p.png.len()
}

fn custom_state<'a>(s: *const GameState) -> Option<&'a GameState> {
    unsafe { s.as_ref() }.filter(|s| s.level_id == LEVEL_CUSTOM && custom::FITS)
}

/// Los sprites de este cuadro, de atras hacia delante, hasta `cap`. `prev` (puede ser nulo) es el cuadro anterior y `k`,
/// de 0 a 1, cuanto se avanzo de el a este. Devuelve cuantos, o -1 si no hay arte.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_scene(
    state: *const GameState,
    prev: *const GameState,
    k: f32,
    out: *mut SpriteDraw,
    cap: u32,
) -> i32 {
    let (Some(s), Some(a)) = (custom_state(state), art()) else { return -1 };
    if out.is_null() {
        return -1;
    }
    let mut list = DrawList::new(unsafe { core::slice::from_raw_parts_mut(out, cap as usize) });
    let was = custom_state(prev).map(|was| scene::Between { was, k });
    scene::scene(a, s, was, &mut list);
    list.n as i32
}

/// Como `custom_view`, pero sin lo que ya sale en `custom_scene`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_view_undressed(state: *const GameState, out: *mut CustomView) -> i32 {
    let Some(s) = custom_state(state) else { return 0 };
    if out.is_null() {
        return 0;
    }
    let mut v = CustomView::of(s);
    if let Some(a) = art() {
        scene::undressed(a, s, &mut v);
    }
    unsafe { *out = v };
    1
}

/// El avion del nivel custom. Devuelve 0 si el nivel es de tierra.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_plane(state: *const GameState, out: *mut PlaneView) -> i32 {
    let Some(v) = custom_state(state).and_then(custom::plane_view) else { return 0 };
    if !out.is_null() {
        unsafe { *out = v };
    }
    1
}

/// La caja del avion que recibe golpes: centro y semiejes, en `out[0..4]`. Devuelve 0 si el nivel es de tierra.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_plane_box(state: *const GameState, out: *mut f32) -> i32 {
    let Some(s) = custom_state(state).filter(|s| custom::flying(s)) else { return 0 };
    if out.is_null() {
        return 0;
    }
    let (x, y, hw, hh) = custom::game_ref(s).rig.plane.hurtbox();
    unsafe { core::slice::from_raw_parts_mut(out, 4) }.copy_from_slice(&[x, y, hw, hh]);
    1
}

/// Revisa un archivo de titeres para usarlo con `rig_draw`. 0 = correcto; si no, el error de `custom_load_art`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rig_check(data: *const u8, len: usize) -> i32 {
    let Some(b) = (unsafe { bytes(data, len) }) else { return -2 };
    Art::open(b).map_or_else(code, |_| 0)
}

/// El titere `rig` en el segundo `t` de su clip, con su raiz en (`x`, `y`) girada `deg` y escalada. `data` ya paso por
/// `rig_check`. Devuelve cuantos sprites puso en `out`.
#[allow(clippy::not_unsafe_ptr_arg_deref, clippy::too_many_arguments)]
#[unsafe(no_mangle)]
pub extern "C" fn rig_draw(
    data: *const u8,
    len: usize,
    rig: u16,
    clip: u16,
    t: f32,
    x: f32,
    y: f32,
    deg: f32,
    sx: f32,
    sy: f32,
    flash: bool,
    out: *mut SpriteDraw,
    cap: u32,
) -> i32 {
    let Some(a) = (unsafe { bytes(data, len) }).and_then(Art::checked) else { return 0 };
    if out.is_null() || a.rig(rig).is_none_or(|r| clip >= r.n_clips) {
        return 0;
    }
    let mut list = DrawList::new(unsafe { core::slice::from_raw_parts_mut(out, cap as usize) });
    let look = Look { at: Affine::trs(x, y, deg, sx, sy), z: 0, alpha: 1.0, flash };
    rig::draw(&a, rig, Play { clip, t }, None, look, &mut list);
    list.sort();
    list.n as i32
}
