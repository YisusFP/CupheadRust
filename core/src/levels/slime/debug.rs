//! Formas de colision reales de Goopy Le Grande para el overlay de depuracion (F1 / H) de plataform_pc.
//! Mismo contrato que `blimp_debug_shapes` / `flower_debug_shapes`: cada forma es `[tipo, x, y, a, b, angulo]`.
//! - 0 circulo que recibe disparos (a = radio) / 1 caja que recibe disparos (a, b = semiejes): amarillo.
//! - 2 caja que dana al tocar / 3 circulo que dana al tocar: rojo.
//! - 4 circulo de parry (signos `?`, sin dano por contacto): magenta.
//! - 5 circulo sin receptor ni dano este cuadro (lapida entre DisableDamageReceiver y Enable sin dealDamage): gris.
//!
//! Un collider que recibe disparos y dana sale dos veces (0/1 y despues 2/3, el rojo queda encima), igual que en
//! `flower_debug_shapes`. El `ArmCollider` (DamageReceiverChild sin DamageDealer) solo sale como 1: se ve amarillo.
//! Todo sale de `anim_cols::current` y `hitboxes.rs`, asi que el overlay muestra exactamente lo que usa el combate
//! (`weapons::hits` -> `circle_hits`/`vulnerable`, `combat` -> `contact_hits_player`, `try_parry_qmark`).
use super::anim_cols;
use super::hitboxes::{QMARK_RADIUS, qmark_active, qmark_center, vulnerable};
use super::*;

/// Peor caso: 2 circulos x2, caja raiz x2, ArmCollider, cuerpo aplastado x2 y 3 signos = 12.
pub const MAX_SHAPES: usize = 16;

fn push(out: &mut [[f32; 6]], n: &mut usize, s: [f32; 6]) {
    if *n < out.len() {
        out[*n] = s;
        *n += 1;
    }
}

pub fn shapes(state: &GameState, out: &mut [[f32; 6]]) -> usize {
    let mut n = 0;
    // Sin jefe vivo no hay receptor (vulnerable) ni contacto (contact_hits_player).
    if !state.enemy.alive || state.level_won {
        return 0;
    }
    let s = &state.slime;
    let cols = anim_cols::current(state);
    let hurt = vulnerable(state);
    // Slime chico/grande: los CircleCollider2D y la caja raiz siempre danan. Lapida: solo con dealDamage
    // (EnableDamageDealer @0.1667 .. Disable @0.4583 del clip Smash -> tomb_damage).
    let body_dmg = s.mode != MODE_TOMB || s.tomb_damage;
    // circles[..n_circles]: vacio en Punch_Start_Turn (body_off); en MODE_TOMB es el circulo de la lapida
    // (TOMB_CLIPS[2] mientras tomb_smash_timer > 0).
    for &(x, y, r) in &cols.circles[..cols.n_circles] {
        if hurt {
            push(out, &mut n, [0.0, x, y, r, 0.0, 0.0]);
        }
        if body_dmg {
            push(out, &mut n, [3.0, x, y, r, 0.0, 0.0]);
        }
        if !hurt && !body_dmg {
            push(out, &mut n, [5.0, x, y, r, 0.0, 0.0]);
        }
    }
    // BoxCollider2D raiz del Big Slime durante el puno: recibe disparos y dana.
    if let Some((x, y, hw, hh)) = cols.root_box {
        if hurt {
            push(out, &mut n, [1.0, x, y, hw, hh, 0.0]);
        }
        if body_dmg {
            push(out, &mut n, [2.0, x, y, hw, hh, 0.0]);
        }
    }
    // ArmCollider: solo recibe disparos (girado segun el brazo).
    if let Some((x, y, hw, hh, ang)) = cols.arm_box {
        if hurt {
            push(out, &mut n, [1.0, x, y, hw, hh, ang]);
        }
    }
    // BigSlime aplastado por la lapida hasta Explode(): r 160 (contiene al de r 80), dana sin condicion.
    if let Some((x, y)) = cols.big_body {
        if hurt {
            push(out, &mut n, [0.0, x, y, 160.0, 0.0, 0.0]);
        }
        push(out, &mut n, [3.0, x, y, 160.0, 0.0, 0.0]);
    }
    // Signos de interrogacion activos en Morph: solo parry.
    for i in 0..3 {
        if qmark_active(state, i) {
            let (x, y) = qmark_center(state, i);
            push(out, &mut n, [4.0, x, y, QMARK_RADIUS, 0.0, 0.0]);
        }
    }
    n
}

/// Rellena `out` con las formas de Goopy activas este cuadro (ver la cabecera del modulo). Devuelve cuantas.
#[unsafe(no_mangle)]
#[allow(clippy::not_unsafe_ptr_arg_deref)]
pub extern "C" fn slime_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() || cap == 0 {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_SLIME {
        return 0;
    }
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    shapes(st, buf) as u32
}
