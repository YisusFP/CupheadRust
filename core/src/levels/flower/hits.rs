//! Colisiones de la flor: balas del jugador contra los objetivos, dano al jugador, parry y plataformas.
use super::anim_man_gen as am;
use super::anim_mini_gen as mg;
use super::colliders::*;
use super::colliders_hands::*;
use super::colliders_plants::*;
use super::consts::GROUND_Y;
use super::consts::*;
use super::game::*;
use super::plants::col_box;
use super::sim::*;
use crate::coltab::frame;
use crate::levels::common::*;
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

#[inline]
fn sq(x: f32) -> f32 {
    x * x
}

fn obb_frame(rows: &[ObbCol], t: f32) -> ObbCol {
    let i = (crate::math::floorf(t * 24.0).max(0.0) as usize) % rows.len();
    rows[i]
}

pub fn adr_box(s: &FlowerSim) -> (f32, f32, f32, f32) {
    let c = obb_frame(ADR_WORLD_COLS[s.man.state as usize], s.man.t);
    (c.1, c.2, c.3 * 0.5, c.4 * 0.5)
}

/// Cajas de dano (manos, pies, enredadera principal) activas ahora: `(cx, cy, hw, hh, ang)`.
pub fn damage_boxes(s: &FlowerSim, out: &mut [(f32, f32, f32, f32, f32); 5]) -> usize {
    let st = s.man.state as usize;
    let mut n = 0;
    let parts = [LHAND_WORLD_COLS[st], RHAND_WORLD_COLS[st], LFOOT_WORLD_COLS[st], RFOOT_WORLD_COLS[st]];
    for rows in parts {
        let c = obb_frame(rows, s.man.t);
        if c.0 {
            out[n] = (c.1, c.2, c.3 * 0.5, c.4 * 0.5, c.5);
            n += 1;
        }
    }
    let v = frame(VINE_COLS[s.vine.state as usize], 24.0, s.vine.t, true);
    if v.0 && s.vine.state != 0 {
        out[n] = (VINE_POS.0 + v.1, VINE_POS.1 + v.2, v.3 * 0.5, v.4 * 0.5, 0.0);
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
    // Spawn (6 fotogramas a 24 fps) y Path_A_Start antes de la primera mordida.
    let col = if v.t < 0.25 {
        frame(VENUS_COLS[0], 24.0, v.t, false)
    } else if v.t < 10.0 / 24.0 {
        frame(VENUS_COLS[1 + (v.variant / 3) as usize], 12.0, v.t - 0.25, false)
    } else {
        let i = (v.variant % 6) as usize;
        let clip = [3, 7, 8, 4, 9, 10][i];
        frame(VENUS_COLS[clip], if i == 0 { 24.0 } else { 12.0 }, v.t - 10.0 / 24.0, true)
    };
    col_box(col, v.x, v.y)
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
        if sq(cx - m.0) + sq(cy - m.1) <= sq(r + m.2) {
            found = (T_MINI, 0);
        }
    }
    if found.0 == T_NONE && !s.dead {
        let body_hit = body_circle(s).is_some_and(|(x, y, radius)| sq(cx - x) + sq(cy - y) <= sq(r + radius));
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
    let mut boxes = [(0.0, 0.0, 0.0, 0.0, 0.0); 5];
    let n = damage_boxes(s, &mut boxes);
    for bx in boxes.iter().take(n) {
        hit |= obb_box(bx.0, bx.1, bx.2, bx.3, bx.4, px, py, hw, hh);
    }
    for sd in s.seeds.iter().filter(|q| q.alive) {
        hit |= hurt(px, py, hw, hh, seed_box(sd));
    }
    for q in s.booms.iter().filter(|q| q.alive && q.stage != 2) {
        hit |= hurt(px, py, hw, hh, (q.x, q.y, super::shots::BOOM_BOX.0 * 0.5, super::shots::BOOM_BOX.1 * 0.5));
    }
    // Die() apaga el collider: la bellota que ya choco con el suelo (Flower_Bullet_Poof) no hace dano
    for q in s.buls.iter_mut().filter(|q| q.alive && q.dead_t <= 0.0) {
        let (_, _, w, h) = super::shots::BULLET_BOX;
        let (cx, cy, ang) = super::shots::bullet_obb(q);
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
            s.fx_pollen.remaining = 2.2;
            s.fx_pollen.serial = s.fx_pollen.serial.wrapping_add(1);
            hit = true;
            q.alive = false;
        }
    }
    for q in s.mbuls.iter_mut().filter(|q| q.alive && !q.friendly) {
        let (x, y, angle) = super::shots::mini_bullet_obb(q);
        let (w, h) = super::shots::MBUL_BOX;
        if obb_box(x, y, w * 0.5, h * 0.5, angle, px, py, hw, hh) {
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
    if s.mini.alive && s.mini.dying <= 0.0 {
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
    // Golden Master: con los ataques sincronizados las semillas caen a destiempo; el parry sale de la traza.
    #[cfg(test)]
    if super::sync::FLOWER_SYNC.with(|c| c.borrow().is_some()) {
        return false;
    }
    if !can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let mut hit: Option<(f32, f32, u8, usize)> = None;
    {
        let s = &game(state).sim;
        for (i, q) in s.pollen.iter().enumerate() {
            if q.alive && q.pink && sq(q.x - px) + sq(q.y - py) <= sq(PARRY_RADIUS + super::shots::POLLEN_R) {
                hit = Some((q.x, q.y, 0, i));
            }
        }
        for (i, q) in s.seeds.iter().enumerate() {
            if hit.is_none()
                && q.alive
                && q.kind == 2
                && !q.landed
                && sq(q.x - px) + sq(q.y - py) <= sq(PARRY_RADIUS + 16.0)
            {
                hit = Some((q.x, q.y, 2, i));
            }
        }
    }
    let Some((cx, cy, kind, i)) = hit else { return false };
    let s = &mut game(state).sim;
    match kind {
        0 => s.pollen[i].alive = false,
        _ => s.seeds[i].alive = false,
    }
    do_parry(state, cx, cy);
    true
}

/// Media anchura efectiva para apoyar el BoxCast de 50 px del jugador (70 + 25 + 0.01 contactOffset).
const PLAT_HIT_HALF_W: f32 = PLAT_HALF_W + 25.01;

/// Antes de mover al jugador: lo baja con la plataforma donde esta parado y fija el suelo.
pub fn platforms_before_player(state: &mut GameState) {
    let (x, y, grounded) = (state.x, state.y, state.grounded);
    let g = game(state);
    let mut gy = GROUND_Y;
    let mut fall = false;
    if grounded && g.ride >= 0 {
        let i = g.ride as usize;
        if (x - PLAT_X[i]).abs() <= PLAT_HIT_HALF_W {
            gy = super::plats::top(&g.sim.plats, i);
        } else {
            g.ride = -1;
            fall = true;
        }
    } else if !grounded {
        for i in 0..3 {
            // IsPlatformIgnored: 1 s o hasta pisar otra cosa (ResetAll), aunque un golpe lo suba de nuevo por encima
            // (Steam 111818: baja en f1942, lo golpean en f1951 y en f1960 vuelve a caer a traves de ella).
            if i as i8 == g.ignore_plat {
                continue;
            }
            let top = super::plats::top(&g.sim.plats, i);
            if (x - PLAT_X[i]).abs() <= PLAT_HIT_HALF_W && top <= y + 20.0 && top > gy {
                gy = top;
            }
        }
    }
    if grounded {
        g.ignore_plat = -1;
    }
    state.ground_y = gy;
    if grounded && game(state).ride >= 0 {
        state.y = gy;
    }
    if fall {
        crate::player::reset_super_and_ex(state);
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = GROUND_Y;
    }
}

/// Despues de mover al jugador: anota sobre que plataforma aterrizo (son de un solo sentido),
/// o si camino fuera del borde (HandleRaycasts -> LeaveGround(true) en Unity).
pub fn platforms_after_player(state: &mut GameState) {
    let (x, y, ground_y, grounded) = (state.x, state.y, state.ground_y, state.grounded);
    let prev_ride = game(state).ride;
    let g = game(state);
    g.ride = -1;
    if !grounded || y <= GROUND_Y + 1.0 {
        return;
    }
    if prev_ride >= 0 && (x - PLAT_X[prev_ride as usize]).abs() > PLAT_HIT_HALF_W {
        crate::player::reset_super_and_ex(state);
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = GROUND_Y;
        state.jump_timer = -0.0834;
        return;
    }
    for i in 0..3 {
        let top = super::plats::top(&g.sim.plats, i);
        if (x - PLAT_X[i]).abs() <= PLAT_HIT_HALF_W && (ground_y - top).abs() < 0.1 {
            g.ride = i as i8;
            return;
        }
    }
}

/// Solo para pruebas: polen listo para parry.
pub fn testing_pollen(x: f32, y: f32, pink: bool) -> super::state::Pollen {
    super::state::Pollen { alive: true, pink, moving: true, x, y, y0: y, time: 0.0, pct: 0.0, age: 0.0 }
}

#[test]
fn spawn_and_projectile_match_flower_colliders() {
    use super::state::{VENUS0, MBUL0, MBul};
    let mut v = VENUS0;
    v.x = 0.0;
    v.y = 0.0;
    v.t = 0.0;
    assert_eq!(venus_box(&v), (0.0, -16.4, 0.5, 0.5));
    v.t = 0.125;
    assert_eq!(venus_box(&v), (1.0, -5.9, 15.05, 12.85));
    v.t = 0.5;
    assert_eq!(venus_box(&v).2, 24.75);
    let b = MBul { dx: 1.0, dy: 0.0, x: 0.0, y: 0.0, ..MBUL0 };
    let (x, y, a) = super::shots::mini_bullet_obb(&b);
    assert!((x + 0.1).abs() < 0.001 && (y + 0.9985657).abs() < 0.001);
    assert!((a - core::f32::consts::FRAC_PI_2).abs() < 0.001);
}
