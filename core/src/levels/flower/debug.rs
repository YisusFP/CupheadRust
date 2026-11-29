//! Formas de colision de la flor para el overlay de depuracion de plataform_pc.
//! Cada forma es [tipo, x, y, a, b, angulo]: tipo 0 circulo del jefe (a = radio), 1 caja del jefe (a, b = semiejes),
//! 2 caja que dana, 3 circulo que dana, 4 circulo de parry, 5 plataforma, 6 caja que dana girada (angulo en rad).
use super::game::*;
use super::hits::*;
use super::plants::col_box;
use super::shots::*;
use crate::types::*;
use super::colliders_plants::VINE_HAND_COLS;
use crate::coltab::frame;
use super::consts::*;
use crate::math::atan2f;

pub const MAX_SHAPES: usize = 64;

fn push(out: &mut [[f32; 6]], n: &mut usize, s: [f32; 6]) {
    if *n < out.len() {
        out[*n] = s;
        *n += 1;
    }
}

pub fn shapes(state: &GameState, out: &mut [[f32; 6]]) -> usize {
    let s = &game_ref(state).sim;
    let mut n = 0;
    if !s.dead {
        let b = body_circle(s);
        push(out, &mut n, [0.0, b.0, b.1, b.2, 0.0, 0.0]);
        let a = adr_box(s);
        push(out, &mut n, [1.0, a.0, a.1, a.2, a.3, 0.0]);
        let mut boxes = [(0.0, 0.0, 0.0, 0.0); 5];
        let k = damage_boxes(s, &mut boxes);
        for bx in boxes.iter().take(k) {
            push(out, &mut n, [2.0, bx.0, bx.1, bx.2, bx.3, 0.0]);
        }
        // el cuerpo tambien dana al jugador
        push(out, &mut n, [3.0, b.0, b.1, b.2, 0.0, 0.0]);
    }
    for q in s.seeds.iter().filter(|q| q.alive) {
        let b = seed_box(q);
        push(out, &mut n, [2.0, b.0, b.1, b.2, b.3, 0.0]);
    }
    for q in s.booms.iter().filter(|q| q.alive && q.stage != 2) {
        push(out, &mut n, [2.0, q.x, q.y, BOOM_BOX.0 * 0.5, BOOM_BOX.1 * 0.5, 0.0]);
    }
    for q in s.buls.iter().filter(|q| q.alive) {
        let (ox, oy, w, h) = BULLET_BOX;
        let ang = atan2f(q.dy, q.dx);
        let (sn, cs) = (crate::math::sinf(ang), crate::math::cosf(ang));
        push(out, &mut n, [6.0, q.x + ox * cs - oy * sn, q.y + ox * sn + oy * cs, w * 0.5, h * 0.5, ang]);
    }
    for c in s.clouds.iter().filter(|c| c.alive) {
        if c.exploding {
            push(out, &mut n, [2.0, c.x, c.y, 102.0, 102.0, 0.0]);
        } else {
            push(out, &mut n, [3.0, c.x, c.y, 30.0, 0.0, 0.0]);
        }
    }
    for q in s.pollen.iter().filter(|q| q.alive) {
        push(out, &mut n, [if q.pink { 4.0 } else { 3.0 }, q.x, q.y, POLLEN_R, 0.0, 0.0]);
    }
    for q in s.mbuls.iter().filter(|q| q.alive && !q.friendly) {
        push(out, &mut n, [2.0, q.x, q.y, MBUL_BOX.0 * 0.5, MBUL_BOX.1 * 0.5, 0.0]);
        push(out, &mut n, [4.0, q.x, q.y, 20.0, 0.0, 0.0]);
    }
    for v in s.venus.iter().filter(|v| v.alive && v.dying <= 0.0) {
        let b = venus_box(v);
        push(out, &mut n, [2.0, b.0, b.1, b.2, b.3, 0.0]);
        push(out, &mut n, [1.0, b.0, b.1, b.2, b.3, 0.0]);
    }
    for c in s.chomps.iter().filter(|c| c.alive && c.dying <= 0.0) {
        let b = chomp_box(c);
        push(out, &mut n, [2.0, b.0, b.1, b.2, b.3, 0.0]);
        push(out, &mut n, [1.0, b.0, b.1, b.2, b.3, 0.0]);
    }
    if s.mini.alive && s.mini.dying <= 0.0 {
        let m = mini_circle(s);
        push(out, &mut n, [if s.mini.attacking { 0.0 } else { 3.0 }, m.0, m.1, m.2, 0.0, 0.0]);
    }
    for h in s.hands.iter().filter(|h| h.alive) {
        let c = frame(VINE_HAND_COLS[h.stage as usize], 24.0, h.t, true);
        let b = col_box(c, h.x, VINE_Y);
        push(out, &mut n, [2.0, b.0, b.1, b.2, b.3, 0.0]);
    }
    for i in 0..3 {
        push(out, &mut n, [5.0, PLAT_X[i], super::plats::top(&s.plats, i), PLAT_HALF_W, 0.0, 0.0]);
    }
    n
}

#[unsafe(no_mangle)]
#[allow(clippy::not_unsafe_ptr_arg_deref)]
pub extern "C" fn flower_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != crate::types::LEVEL_FLOWER {
        return 0;
    }
    let buf = unsafe { core::slice::from_raw_parts_mut(out, (cap as usize).min(MAX_SHAPES)) };
    shapes(st, buf) as u32
}
