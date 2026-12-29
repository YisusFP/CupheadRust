//! Vista plana C FFI de los mausoleos.
use super::consts::*;
use super::sim::{MAX_GHOSTS, MAX_HATS, game_ref};
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct MausoleumGhostView {
    pub x: f32,
    pub y: f32,
    pub kind: u8,
    pub flip_y: u8,
    pub active: u8,
    pub variant: u8,
    pub anim_t: f32,
    pub angle: f32,
}

/// Sombrero que suelta un fantasma ondulado al morir.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct MausoleumHatView {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub variant: u8,
    pub active: u8,
    pub _pad: u16,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MausoleumView {
    pub wave: u8,
    pub urn_state: u8,
    pub ghost_count: u8,
    pub won: u8,
    pub ghosts_left: u8,
    pub chalice_state: u8,
    pub chalice_page: u8,
    pub no_chalice: u8,
    pub urn_shake_kind: u8,
    pub help_sign_out: u8,
    pub talking: u8,
    /// 1 a 3: decorado y urna.
    pub isle: u8,
    /// Charla del caliz (0, 1 o 2): cual de los tres dialogos.
    pub talk: u8,
    pub _pad: [u8; 3],
    pub sfx_flags: u32,
    pub chalice_t: f32,
    pub chalice_x: f32,
    pub chalice_y: f32,
    pub urn_x: f32,
    pub urn_y: f32,
    /// Desde el ultimo disparo de la animacion de la urna.
    pub urn_shake_t: f32,
    /// Power_Up del jugador (< 0: no corre).
    pub power_t: f32,
    pub ghosts: [MausoleumGhostView; MAX_GHOSTS],
    pub hats: [MausoleumHatView; MAX_HATS],
}

const _: () = assert!(core::mem::size_of::<MausoleumView>() == 592);

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mausoleum_set_already_cleared(state: *mut GameState, cleared: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if is_mausoleum(s.level_id) {
        super::sim::game(s).no_chalice = cleared != 0;
    }
}

/// Cuantos mausoleos se ganaron antes de entrar: de ahi sale lo que dice el caliz.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mausoleum_set_talk(state: *mut GameState, won_before: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if is_mausoleum(s.level_id) {
        super::sim::game(s).talk = won_before.min(2);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mausoleum_confirm(state: *mut GameState) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if is_mausoleum(s.level_id) {
        super::sim::confirm_dialogue(s);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mausoleum_view(state: *const GameState, out: *mut MausoleumView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if !is_mausoleum(s.level_id) {
        return 0;
    }
    let g = game_ref(s);
    let mut ghosts = [MausoleumGhostView::default(); MAX_GHOSTS];
    let mut n = 0usize;
    for gh in &g.ghosts {
        if gh.active && n < MAX_GHOSTS {
            ghosts[n] = MausoleumGhostView {
                x: gh.x,
                y: gh.y,
                kind: gh.kind,
                flip_y: u8::from(gh.flip_y),
                active: 1,
                variant: gh.variant,
                anim_t: gh.anim_t,
                angle: gh.angle,
            };
            n += 1;
        }
    }
    let mut hats = [MausoleumHatView::default(); MAX_HATS];
    for (out, h) in hats.iter_mut().zip(&g.hats).filter(|(_, h)| h.active) {
        *out = MausoleumHatView { x: h.x, y: h.y, t: h.t, variant: h.variant, active: 1, _pad: 0 };
    }
    let view = MausoleumView {
        wave: g.wave,
        urn_state: if g.urn_hit {
            2
        } else if g.won {
            1
        } else {
            0
        },
        ghost_count: n as u8,
        won: u8::from(g.won),
        ghosts_left: g.props().ghost_count.saturating_sub(g.spawn_counter),
        chalice_state: g.chalice_state,
        chalice_page: g.chalice_page,
        no_chalice: u8::from(g.no_chalice),
        urn_shake_kind: g.urn_shake_kind,
        help_sign_out: u8::from(!g.no_chalice && g.help_sign_t < HELP_SIGN_TIME),
        talking: u8::from(g.talking),
        isle: g.isle,
        talk: g.talk.min(2),
        _pad: [0; 3],
        sfx_flags: g.sfx,
        chalice_t: g.chalice_t,
        chalice_x: g.chalice_x,
        chalice_y: g.chalice_y,
        urn_x: URN_POS.0,
        urn_y: URN_POS.1,
        urn_shake_t: g.urn_shake_t,
        power_t: g.power_t,
        ghosts,
        hats,
    };
    unsafe { *out = view };
    1
}
