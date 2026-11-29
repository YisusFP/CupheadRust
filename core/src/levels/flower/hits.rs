//! Colisiones de la flor: balas del jugador contra los objetivos, dano al jugador, parry y plataformas.
use super::anim_man_gen as am;
use super::anim_mini_gen as mg;
use super::colliders::*;
use super::colliders_plants::*;
use super::consts::GROUND_Y;
use super::consts::*;
use super::game::*;
use super::plants::col_box;
use super::sim::*;
use crate::coltab::frame;
use crate::levels::common::*;
use crate::math::atan2f;
use crate::types::*;

pub const T_NONE: u8 = 0;
pub const T_BODY: u8 = 1;
pub const T_VENUS: u8 = 2;
pub const T_CHOMP: u8 = 3;
pub const T_MINI: u8 = 4;

/// Circulo del cuerpo (centro, radio) cuando el collider esta habilitado.
pub fn body_circle(s: &FlowerSim) -> Option<(f32, f32, f32)> {
    // Curva m_Enabled de anim_level_flower_man_bottom_laser_attack_end.anim.
    // Se evalúa en tiempo de simulación porque las claves no coinciden con el muestreo de la geometría.
    if s.man.state == am::S_BOTTOMLASERATTACKEND && (0.111_111_11..0.166_666_67).contains(&s.man.t) {
        return None;
    }
    let c = frame(BODY_COLS[s.man.state as usize], 24.0, s.man.t, true);
    Some((FLOWER_POS.0 + c.0, FLOWER_POS.1 + c.1, c.2.max(0.0)))
}

pub fn adr_box(s: &FlowerSim) -> (f32, f32, f32, f32) {
    let c = frame(ADR_COLS[s.man.state as usize], 24.0, s.man.t, true);
    col_box(c, ADR_POS.0, ADR_POS.1)
}

/// Cajas de dano (manos, pies, enredadera principal) activas ahora.
pub fn damage_boxes(s: &FlowerSim, out: &mut [(f32, f32, f32, f32); 5]) -> usize {
    let st = s.man.state as usize;
    let mut n = 0;
    let parts: [(&[ColE], (f32, f32)); 4] = [
        (LHAND_COLS[st], LHAND_POS),
        (RHAND_COLS[st], RHAND_POS),
        (LFOOT_COLS[st], LFOOT_POS),
        (RFOOT_COLS[st], RFOOT_POS),
    ];
    for (rows, pos) in parts {
        let c = frame(rows, 24.0, s.man.t, true);
        if c.0 {
            out[n] = (pos.0 + c.1, pos.1 + c.2, c.3 * 0.5, c.4 * 0.5);
            n += 1;
        }
    }
    let v = frame(VINE_COLS[s.vine.state as usize], 24.0, s.vine.t, true);
    if v.0 && s.vine.state != 0 {
        out[n] = (VINE_POS.0 + v.1, VINE_POS.1 + v.2, v.3 * 0.5, v.4 * 0.5);
        n += 1;
    }
    n
}

pub fn mini_circle(s: &FlowerSim) -> (f32, f32, f32) {
    let m = &s.mini;
    let c = frame(MINI_COLS[(m.anim.state as usize).min(7)], 24.0, m.anim.t, true);
    (m.x + c.0, m.y + c.1, c.2)
}

pub fn venus_box(v: &super::state::Venus) -> (f32, f32, f32, f32) {
    col_box(VENUS_COLS[3][0], v.x, v.y)
}
pub fn chomp_box(c: &super::state::Chomp) -> (f32, f32, f32, f32) {
    col_box(CHOMPER_COLS[0][0], c.x, c.y)
}
pub fn seed_box(s: &super::state::Seed) -> (f32, f32, f32, f32) {
    col_box(SEED_COLS[0][0], s.x, s.y)
}

pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let s = &g.sim;
    let mut found = (T_NONE, 0u8);
    for (i, v) in s.venus.iter().enumerate() {
        let b = venus_box(v);
        if v.alive && v.dying <= 0.0 && circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_VENUS, i as u8);
        }
    }
    if found.0 == T_NONE {
        for (i, c) in s.chomps.iter().enumerate() {
            let b = chomp_box(c);
            if c.alive && c.dying <= 0.0 && circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
                found = (T_CHOMP, i as u8);
            }
        }
    }
    // la mini flor solo recibe dano mientras dispara (damageReceiver.enabled = isAttacking)
    if found.0 == T_NONE && s.mini.alive && s.mini.attacking && s.mini.dying <= 0.0 {
        let m = mini_circle(s);
        if (cx - m.0).powi(2) + (cy - m.1).powi(2) <= (r + m.2).powi(2) {
            found = (T_MINI, 0);
        }
    }
    if found.0 == T_NONE && !s.dead {
        let body_hit =
            body_circle(s).is_some_and(|(x, y, radius)| (cx - x).powi(2) + (cy - y).powi(2) <= (r + radius).powi(2));
        let a = adr_box(s);
        if body_hit || circle_box(cx, cy, r, a.0, a.1, a.2, a.3) {
            found = (T_BODY, 0);
        }
    }
    g.last_target = found.0;
    g.last_idx = found.1;
    found.0 != T_NONE
}

fn hurt(px: f32, py: f32, hw: f32, hh: f32, b: (f32, f32, f32, f32)) -> bool {
    box_box(b.0, b.1, b.2, b.3, px, py, hw, hh)
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let s = &mut game(state).sim;
    if s.dead {
        return false;
    }
    let mut hit = body_circle(s).is_some_and(|(x, y, radius)| circle_box(x, y, radius, px, py, hw, hh));
    let mut boxes = [(0.0, 0.0, 0.0, 0.0); 5];
    let n = damage_boxes(s, &mut boxes);
    for bx in boxes.iter().take(n) {
        hit |= hurt(px, py, hw, hh, *bx);
    }
    for sd in s.seeds.iter().filter(|q| q.alive) {
        hit |= hurt(px, py, hw, hh, seed_box(sd));
    }
    for q in s.booms.iter().filter(|q| q.alive && q.stage != 2) {
        hit |= hurt(px, py, hw, hh, (q.x, q.y, super::shots::BOOM_BOX.0 * 0.5, super::shots::BOOM_BOX.1 * 0.5));
    }
    for q in s.buls.iter_mut().filter(|q| q.alive) {
        let (ox, oy, w, h) = super::shots::BULLET_BOX;
        let ang = atan2f(q.dy, q.dx);
        let (sn, cs) = (crate::math::sinf(ang), crate::math::cosf(ang));
        let (cx, cy) = (q.x + ox * cs - oy * sn, q.y + ox * sn + oy * cs);
        if obb_box(cx, cy, w * 0.5, h * 0.5, ang, px, py, hw, hh) {
            hit = true;
            q.alive = false;
        }
    }
    for c in s.clouds.iter().filter(|c| c.alive) {
        hit |= if c.exploding {
            hurt(px, py, hw, hh, (c.x, c.y, 102.0, 102.0))
        } else {
            circle_box(c.x, c.y, 30.0, px, py, hw, hh)
        };
    }
    for q in s.pollen.iter_mut().filter(|q| q.alive) {
        if circle_box(q.x, q.y, super::shots::POLLEN_R, px, py, hw, hh) {
            hit = true;
            q.alive = false;
        }
    }
    for q in s.mbuls.iter_mut().filter(|q| q.alive && !q.friendly) {
        if hurt(px, py, hw, hh, (q.x, q.y, super::shots::MBUL_BOX.0 * 0.5, super::shots::MBUL_BOX.1 * 0.5)) {
            hit = true;
            q.alive = false;
        }
    }
    for v in s.venus.iter().filter(|v| v.alive && v.dying <= 0.0) {
        hit |= hurt(px, py, hw, hh, venus_box(v));
    }
    for c in s.chomps.iter().filter(|c| c.alive && c.dying <= 0.0) {
        hit |= hurt(px, py, hw, hh, chomp_box(c));
    }
    if s.mini.alive && s.mini.dying <= 0.0 && !s.mini.friendly {
        let m = mini_circle(s);
        hit |= circle_box(m.0, m.1, m.2, px, py, hw, hh);
    }
    for h in s.hands.iter().filter(|h| h.alive) {
        let rows = VINE_HAND_COLS[h.stage as usize];
        let c = frame(rows, 24.0, h.t, true);
        hit |= hurt(px, py, hw, hh, col_box(c, h.x, VINE_Y));
    }
    let _ = (am::S_IDLE, mg::S_DEATH);
    hit
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let mut hit: Option<(f32, f32, u8, usize)> = None;
    {
        let s = &game(state).sim;
        for (i, q) in s.pollen.iter().enumerate() {
            if q.alive
                && q.pink
                && (q.x - px).powi(2) + (q.y - py).powi(2) <= (PARRY_RADIUS + super::shots::POLLEN_R).powi(2)
            {
                hit = Some((q.x, q.y, 0, i));
            }
        }
        for (i, q) in s.mbuls.iter().enumerate() {
            if hit.is_none()
                && q.alive
                && !q.friendly
                && (q.x - px).powi(2) + (q.y - py).powi(2) <= (PARRY_RADIUS + 20.0).powi(2)
            {
                hit = Some((q.x, q.y, 1, i));
            }
        }
        for (i, q) in s.seeds.iter().enumerate() {
            if hit.is_none()
                && q.alive
                && q.kind == 2
                && !q.landed
                && (q.x - px).powi(2) + (q.y - py).powi(2) <= (PARRY_RADIUS + 16.0).powi(2)
            {
                hit = Some((q.x, q.y, 2, i));
            }
        }
    }
    let Some((cx, cy, kind, i)) = hit else { return false };
    let s = &mut game(state).sim;
    match kind {
        0 => s.pollen[i].alive = false,
        1 => {
            s.mbuls[i].alive = false;
            s.make_mini_friendly();
        }
        _ => s.seeds[i].alive = false,
    }
    do_parry(state, cx, cy);
    true
}

/// Antes de mover al jugador: lo baja con la plataforma donde esta parado y fija el suelo.
pub fn platforms_before_player(state: &mut GameState) {
    let (x, y, grounded) = (state.x, state.y, state.grounded);
    let g = game(state);
    let mut gy = GROUND_Y;
    let mut fall = false;
    if grounded && g.ride >= 0 {
        let i = g.ride as usize;
        if (x - PLAT_X[i]).abs() <= PLAT_HALF_W {
            gy = super::plats::top(&g.sim.plats, i);
        } else {
            g.ride = -1;
            fall = true;
        }
    } else if !grounded {
        for i in 0..3 {
            let top = super::plats::top(&g.sim.plats, i);
            if (x - PLAT_X[i]).abs() <= PLAT_HALF_W && top <= y + 1.0 && top > gy {
                gy = top;
            }
        }
    }
    state.ground_y = gy;
    if grounded && game(state).ride >= 0 {
        state.y = gy;
    }
    if fall {
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = GROUND_Y;
    }
}

/// Despues de mover al jugador: anota sobre que plataforma aterrizo (son de un solo sentido).
pub fn platforms_after_player(state: &mut GameState) {
    let (x, y, grounded) = (state.x, state.y, state.grounded);
    let g = game(state);
    g.ride = -1;
    if !grounded || y <= GROUND_Y + 1.0 {
        return;
    }
    for i in 0..3 {
        let top = super::plats::top(&g.sim.plats, i);
        if (x - PLAT_X[i]).abs() <= PLAT_HALF_W && (top - y).abs() < 3.0 {
            g.ride = i as i8;
            return;
        }
    }
}

/// Solo para pruebas: polen listo para parry.
pub fn testing_pollen(x: f32, y: f32, pink: bool) -> super::state::Pollen {
    super::state::Pollen { alive: true, pink, moving: true, x, y, y0: y, time: 0.0, pct: 0.0, age: 0.0 }
}
