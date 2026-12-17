//! Vista de solo lectura de los proyectiles de las armas no-Peashooter para la capa de plataforma (FFI).
//! No cambia GameState: lee el WeaponsState opaco de `GameState.weapons`.
use super::loadout::{
    MAX_BOOMERANG_EX, MAX_BOOMERANGS, MAX_BOUNCER_EX, MAX_BOUNCERS, MAX_CHARGE_EX, MAX_HOMING_EX, MAX_HOMINGS,
    active_weapon, ws_ref,
};
use crate::math::{atan2f, sqrtf};
use crate::types::*;

pub const SHOT_SPREAD: u8 = 1; // sub: 1 = Large
pub const SHOT_SPREAD_EX: u8 = 2;
pub const SHOT_CHARGE: u8 = 3; // sub: 1 = cargado
pub const SHOT_CHARGE_EX: u8 = 4;
pub const SHOT_HOMING: u8 = 5; // sub: 1 = escala 0.8
pub const SHOT_HOMING_EX: u8 = 6;
pub const SHOT_BOUNCER: u8 = 7;
pub const SHOT_BOUNCER_EX: u8 = 8;
pub const SHOT_BOOMERANG: u8 = 9;
pub const SHOT_BOOMERANG_EX: u8 = 10; // sub: 1 = muriendo
pub const SHOT_CHARGE_FX: u8 = 11; // efecto de carga en la boca del arma; sub: 1 = cargado del todo

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct WeaponShotView {
    pub kind: u8,
    pub sub: u8,
    pub _pad: [u8; 2],
    pub x: f32,
    pub y: f32,
    /// Grados (0 = derecha, antihorario).
    pub rot: f32,
    pub scale: f32,
    /// Tiempo propio de la animacion cuando el proyectil lo lleva (si no, 0: el render usa su reloj).
    pub t: f32,
}
const _: () = assert!(core::mem::size_of::<WeaponShotView>() == 24);

fn deg(vx: f32, vy: f32) -> f32 {
    atan2f(vy, vx).to_degrees()
}

/// Llena `out` con hasta `max_out` proyectiles activos y devuelve cuantos escribio.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_weapon_shots(state: *const GameState, out: *mut WeaponShotView, max_out: i32) -> i32 {
    if state.is_null() || out.is_null() || max_out <= 0 {
        return 0;
    }
    let state = unsafe { &*state };
    let out = unsafe { core::slice::from_raw_parts_mut(out, max_out as usize) };
    let w = ws_ref(state);
    let mut n = 0usize;
    let mut push = |v: WeaponShotView| {
        if n < out.len() {
            out[n] = v;
            n += 1;
        }
    };
    let v = |kind: u8, sub: u8, x: f32, y: f32, rot: f32, scale: f32, t: f32| WeaponShotView {
        kind,
        sub,
        _pad: [0; 2],
        x,
        y,
        rot,
        scale,
        t,
    };
    for s in w.pool.shots.iter().filter(|s| s.active) {
        let rot = deg(s.vx, s.vy);
        if s.ex {
            push(v(SHOT_SPREAD_EX, 0, s.x, s.y, rot, 1.0, 0.0));
        } else if s.radius == 24.0 {
            // tiempo desde que nacio (va en linea recta a velocidad fija): los dos estados empiezan en 0 al nacer
            let (dx, dy) = (s.x - s.start_x, s.y - s.start_y);
            let speed = sqrtf(s.vx * s.vx + s.vy * s.vy);
            let age = if speed > 0.0 { sqrtf(dx * dx + dy * dy) / speed } else { 0.0 };
            push(v(SHOT_SPREAD, s.large as u8, s.x, s.y, rot, 1.0, age.max(1e-4)));
        } else {
            push(v(SHOT_CHARGE, s.large as u8, s.x, s.y, rot, 1.0, 0.0));
        }
    }
    for s in w.homings[..MAX_HOMINGS].iter().filter(|s| s.active) {
        push(v(SHOT_HOMING, s.small as u8, s.x, s.y, s.rotation, if s.small { 0.8 } else { 1.0 }, s.t));
    }
    for s in w.homing_ex[..MAX_HOMING_EX].iter().filter(|s| s.active) {
        push(v(SHOT_HOMING_EX, 0, s.x, s.y, s.rotation, 1.0, s.t));
    }
    for s in w.bouncers[..MAX_BOUNCERS].iter().filter(|s| s.active) {
        push(v(SHOT_BOUNCER, 0, s.x, s.y, deg(s.vx, s.vy), 1.0, 0.0));
    }
    for s in w.bouncer_ex[..MAX_BOUNCER_EX].iter().filter(|s| s.active) {
        push(v(SHOT_BOUNCER_EX, 0, s.x, s.y, deg(s.vx, s.vy), 1.0, 0.0));
    }
    for s in w.charge_ex[..MAX_CHARGE_EX].iter().filter(|s| s.active) {
        push(v(SHOT_CHARGE_EX, 0, s.x, s.y, 0.0, 1.0, s.t));
    }
    for s in w.boomerangs[..MAX_BOOMERANGS].iter().filter(|s| s.active) {
        let rot = crate::math::wrap_degrees(atan2f(s.fwd.1, s.fwd.0).to_degrees());
        push(v(SHOT_BOOMERANG, 0, s.x, s.y, rot, 1.0, 0.0));
    }
    for s in w.boomerang_ex[..MAX_BOOMERANG_EX].iter().filter(|s| s.active) {
        push(v(SHOT_BOOMERANG_EX, s.dead as u8, s.x, s.y, 0.0, 1.0, s.t));
    }
    // WeaponCharge.chargeEffect: sigue a GetBulletPosition mientras se carga
    if active_weapon(state) == WEAPON_CHARGE && w.charge.effect_on {
        let (mx, my) = super::shoot::muzzle_for(
            state.facing,
            state.aim_x,
            state.aim_y,
            state.ducking,
            state.grounded,
            w.cur_running && state.grounded && !state.locked && !state.ducking,
        );
        push(v(
            SHOT_CHARGE_FX,
            w.charge.fully_charged as u8,
            state.x + mx,
            state.y + my,
            0.0,
            1.0,
            w.charge.time_charged,
        ));
    }
    for f in w.fx.iter().filter(|f| f.kind != 0) {
        push(v(f.kind, f.spark & (super::fx::FRONT | super::fx::LEFT), f.x, f.y, f.rot, 1.0, f.t));
    }
    n as i32
}

/// Eventos de sonido de las armas en este cuadro y loops activos (WSFX_* de sfx.rs). Solo lectura.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_weapon_sfx(state: *const GameState) -> u32 {
    if state.is_null() {
        return 0;
    }
    ws_ref(unsafe { &*state }).sfx
}
