// Colisiones de Ribby & Croaks: balas del jugador contra los objetivos, dano al jugador y parry.
use super::consts::{CEILING_Y, DEMON, GROUND_Y};
use super::game::*;
use super::morph::*;
use super::sim::*;
use crate::types::*;

fn circle_box(cx: f32, cy: f32, r: f32, bx: f32, by: f32, hw: f32, hh: f32) -> bool {
    let dx = ((cx - bx).abs() - hw).max(0.0);
    let dy = ((cy - by).abs() - hh).max(0.0);
    dx * dx + dy * dy <= r * r
}

fn box_box(ax: f32, ay: f32, ahw: f32, ahh: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    (ax - bx).abs() < ahw + bhw && (ay - by).abs() < ahh + bhh
}

/// Caja de la rana baja (Frog_Short: BoxCollider2D 200x320 desplazado (-150,175); se voltea con la escala).
pub fn short_box(s: &FrogsSim) -> (f32, f32, f32, f32) {
    let sg = if s.short.facing_right { -1.0 } else { 1.0 };
    (s.short.x - 150.0 * sg, s.short.y + 175.0, 100.0, 160.0)
}
pub fn tall_box(s: &FrogsSim) -> (f32, f32, f32, f32) {
    (s.tall.x - 115.4, -233.0 + 250.0, 142.1, 252.5)
}
pub fn morph_box() -> (f32, f32, f32, f32) {
    (MORPH_POS.0 - 180.3 * 0.9, MORPH_POS.1 + 329.2 * 0.9, 282.0 * 0.9, 338.3 * 0.9)
}
const DEMON_BOX: (f32, f32, f32) = (-139.0, 81.0, 42.8);

/// Una bala del jugador (circulo) toca algun objetivo. Guarda cual en FrogsGame.last_target.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let s = &g.sim;
    let mut found = (T_NONE, 0u8);
    for (i, f) in s.fireflies.iter().enumerate() {
        if f.collidable() && (cx - f.x + 7.0).powi(2) + (cy - f.y).powi(2) <= (50.0 + r).powi(2) {
            found = (T_FIREFLY, i as u8);
            break;
        }
    }
    if found.0 == T_NONE && s.demon_alive && s.state != super::consts::State::Morph {
        let (x, y, h) = DEMON_BOX;
        if circle_box(cx, cy, r, x, y, h, h) {
            found = (T_DEMON, 0);
        }
    }
    if found.0 == T_NONE && !s.short.hidden && !s.final_form {
        let b = short_box(s);
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_SHORT, 0);
        }
    }
    if found.0 == T_NONE && !s.tall_hidden && !s.final_form {
        let b = tall_box(s);
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_TALL, 0);
        }
    }
    if found.0 == T_NONE && s.morphed.active && s.morphed.damageable && !s.morphed.dead {
        let b = morph_box();
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_MORPHED, 0);
        }
    }
    g.last_target = found.0;
    g.last_idx = found.1;
    found.0 != T_NONE
}

fn slot_hits(b: &SlotBullet, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    // caja base creada por el codigo (240x40) + caja del prefab (185x40, +15)
    if box_box(b.x, b.y, 120.0, 20.0, px, py, hw, hh) || box_box(b.x, b.y + 15.0, 92.5, 20.0, px, py, hw, hh) {
        return true;
    }
    match b.kind {
        MODE_TIGER => circle_box(b.x + 7.0, b.y - 30.0 + b.ball_off, 40.0, px, py, hw, hh),
        MODE_BISON if b.flame_on => {
            let (cy, hh2) = if b.up { (b.y + 100.0, if b.big { 70.0 } else { 35.0 }) } else { (b.y - 155.0, if b.big { 70.0 } else { 35.0 }) };
            box_box(b.x, cy, 35.0, hh2, px, py, hw, hh)
        }
        MODE_ONI => box_box(b.x + 0.7, b.y + 114.0, 26.0, 16.0 * DEMON.flame_height, px, py, hw, hh),
        _ => false,
    }
}

/// Dano al jugador (rana baja/alta, maquina, proyectiles). Quita los proyectiles que mueren al tocar.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let s = &mut game(state).sim;
    let mut hit = false;
    if !s.short.hidden {
        let b = short_box(s);
        hit |= box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    }
    if !s.tall_hidden {
        let b = tall_box(s);
        hit |= box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    }
    if s.morphed.active && !s.morphed.dead {
        let b = morph_box();
        hit |= box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    }
    for f in s.fireballs.iter_mut().filter(|f| f.alive) {
        let dir = if f.vx >= 0.0 { 1.0 } else { -1.0 };
        if circle_box(f.x + 35.0 * dir, f.y, 35.0, px, py, hw, hh) {
            f.alive = false;
            hit = true;
        }
    }
    for c in s.claps.iter_mut().filter(|c| c.alive) {
        if circle_box(c.x, c.y, 40.0, px, py, hw, hh) {
            c.alive = false;
            hit = true;
        }
    }
    for f in s.fireflies.iter_mut() {
        if f.alive && f.dying <= 0.0 && f.inv <= 0.0 && circle_box(f.x - 7.0, f.y, 50.0, px, py, hw, hh) {
            f.kill();
            hit = true;
        }
    }
    for c in s.morphed.coins.iter_mut().filter(|c| c.alive) {
        if circle_box(c.x, c.y, 30.0, px, py, hw, hh) {
            hit = true; // la moneda no muere al tocar (CollisionDeath.None)
        }
    }
    for b in s.morphed.bullets.iter() {
        if b.alive && slot_hits(b, px, py, hw, hh) {
            hit = true;
        }
    }
    hit
}

fn do_parry(state: &mut GameState, cx: f32, cy: f32) {
    state.sfx_flags |= SFX_PARRY;
    state.parry_timer = 0.0;
    state.parry_ready = true;
    state.parries_count = state.parries_count.saturating_add(1);
    state.grounded = false;
    state.jump_holding = false;
    state.y_norm = PARRY_POWER;
    state.hitstop_timer = HITSTOP_TIME;
    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
    state.sfx_flags |= if state.super_meter >= SUPER_METER_MAX { SFX_PARRY_FULL } else { SFX_PARRY_POWER };
    crate::vfx::spawn_vfx(state, VFX_PARRY, 0, cx, cy, 0.0, 0.0, 0.0, 0.0, 1);
}

/// Parry: bolas de fuego rosas, caja de parry del oni y la palanca de la maquina.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let mut hit: Option<(f32, f32, u8, usize)> = None;
    {
        let s = &game(state).sim;
        for (i, f) in s.fireballs.iter().enumerate() {
            if f.alive && f.parry {
                let dir = if f.vx >= 0.0 { 1.0 } else { -1.0 };
                let (cx, cy) = (f.x + 35.0 * dir, f.y);
                if (cx - px).powi(2) + (cy - py).powi(2) <= (PARRY_RADIUS + 35.0).powi(2) {
                    hit = Some((cx, cy, 0, i));
                }
            }
        }
        if hit.is_none() && s.morphed.handle_enabled {
            let (cx, cy) = SWITCH_POS;
            if (cx - px).powi(2) + (cy - py).powi(2) <= (PARRY_RADIUS + SWITCH_RADIUS).powi(2) {
                hit = Some((cx, cy, 1, 0));
            }
        }
        if hit.is_none() {
            for (i, b) in s.morphed.bullets.iter().enumerate() {
                if b.alive && b.kind == MODE_ONI {
                    let (cx, cy) = (b.x + 1.0, b.y + 118.0);
                    let hh = 16.0 * DEMON.parry_height;
                    if circle_box(px, py, PARRY_RADIUS, cx, cy, 27.0, hh) {
                        hit = Some((cx.clamp(px - 40.0, px + 40.0), py, 2, i));
                    }
                }
            }
        }
    }
    let Some((cx, cy, kind, i)) = hit else { return false };
    let s = &mut game(state).sim;
    match kind {
        0 => s.fireballs[i].alive = false,
        1 => s.morphed.parry_switch(),
        _ => s.morphed.bullets[i].alive = false,
    }
    if kind == 1 {
        game(state).sfx |= FSFX_SWITCH;
    }
    do_parry(state, cx, cy);
    true
}

pub const FROGS_LIMITS: (f32, f32) = (GROUND_Y, CEILING_Y);
