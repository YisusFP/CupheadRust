// Colisiones de Ribby & Croaks: balas del jugador contra los objetivos, dano al jugador y parry.
use super::consts::{CEILING_Y, DEMON, GROUND_Y};
use super::game::*;
use super::morph::*;
use super::anim::*;
use crate::types::*;

fn circle_box(cx: f32, cy: f32, r: f32, bx: f32, by: f32, hw: f32, hh: f32) -> bool {
    let dx = ((cx - bx).abs() - hw).max(0.0);
    let dy = ((cy - by).abs() - hh).max(0.0);
    dx * dx + dy * dy <= r * r
}

fn box_box(ax: f32, ay: f32, ahw: f32, ahh: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    (ax - bx).abs() < ahw + bhw && (ay - by).abs() < ahh + bhh
}

/// Caja de la rana baja (BoxCollider2D de Frog_Short; los clips la mueven y la escalan por fotograma,
/// ver colliders.rs). Con scale -1 (mirando a la derecha) el offset x se voltea.
pub fn short_box(g: &FrogsGame) -> (f32, f32, f32, f32) {
    let s = &g.sim;
    let c = short_col(s.short.anim, g.short_anim_t);
    let sg = if s.short.facing_right { -1.0 } else { 1.0 };
    (s.short.x + c.0 * sg, s.short.y + c.1, c.2 * 0.5, c.3 * 0.5)
}
pub fn tall_box(g: &FrogsGame) -> (f32, f32, f32, f32) {
    let s = &g.sim;
    let c = tall_col(s.tall.anim, g.tall_anim_t);
    (s.tall.x + c.0, -233.0 + c.1, c.2 * 0.5, c.3 * 0.5)
}
pub fn morph_box() -> (f32, f32, f32, f32) {
    (MORPH_POS.0 - 180.3 * 0.9, MORPH_POS.1 + 329.2 * 0.9, 282.0 * 0.9, 338.3 * 0.9)
}
/// El objetivo secreto del demonio esta desactivado en el original.
const DEMON_TRIGGER_ACTIVE: bool = false;
const DEMON_BOX: (f32, f32, f32) = (-139.0, 81.0, 42.8);

/// Una bala del jugador (circulo) toca algun objetivo. Guarda cual en FrogsGame.last_target.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let s = &g.sim;
    let (sb, tb) = (short_box(g), tall_box(g));
    let mut found = (T_NONE, 0u8);
    for (i, f) in s.fireflies.iter().enumerate() {
        if f.collidable() && (cx - f.x + 7.0).powi(2) + (cy - f.y).powi(2) <= (50.0 + r).powi(2) {
            found = (T_FIREFLY, i as u8);
            break;
        }
    }
    // scene_level_frogs: DEMONTRIGGER tiene m_IsActive = 0 y ningun script ni clip lo activa: nunca se puede golpear.
    if DEMON_TRIGGER_ACTIVE && found.0 == T_NONE && s.demon_alive && s.state != super::consts::State::Morph {
        let (x, y, h) = DEMON_BOX;
        if circle_box(cx, cy, r, x, y, h, h) {
            found = (T_DEMON, 0);
        }
    }
    // Los colliders siguen activos aunque no reciban dano (FINAL_FORM / maquina cerrada): la bala choca igual.
    if found.0 == T_NONE && !s.short.hidden {
        let b = sb;
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_SHORT, 0);
        }
    }
    if found.0 == T_NONE && !s.tall_hidden {
        let b = tb;
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_TALL, 0);
        }
    }
    if found.0 == T_NONE && s.morphed.active && !s.morphed.dead {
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
    // "Damage Shit!": caja 240x40 en el centro de la bala (AbstractFrogsLevelSlotBullet.Start).
    // La caja del prefab (185x40, +15) NO hace dano: es la plataforma donde se para el jugador.
    if box_box(b.x, b.y, 120.0, 20.0, px, py, hw, hh) {
        return true;
    }
    match b.kind {
        MODE_TIGER => circle_box(b.x + 7.0, b.y - 30.0 + b.ball_off, 40.0, px, py, hw, hh),
        MODE_BISON if b.flame_on => {
            // Flame: local (0,30); hacia abajo gira 180 y baja 115. Su caja la anima el clip Big.
            let c = bison_flame_col(if b.big { b.big_t } else { -1.0 });
            let cy = if b.up { b.y + 30.0 + c.1 } else { b.y + 30.0 - 115.0 - c.1 };
            box_box(b.x + c.0, cy, c.2 * 0.5, c.3 * 0.5, px, py, hw, hh)
        }
        MODE_ONI => box_box(b.x + 0.7, b.y + 114.0, 16.0, 16.0 * DEMON.flame_height, px, py, hw, hh),
        _ => false,
    }
}

/// Media anchura y altura de la cara superior de la plataforma de cada bala (BoxCollider2D del prefab).
fn platform(b: &SlotBullet) -> (f32, f32) {
    let hw = if b.kind == MODE_TIGER { 90.0 } else { 92.5 };
    (hw, b.y + 15.0 + 20.0)
}

/// Antes de mover al jugador: lo arrastra con la plataforma donde esta parado y fija el suelo
/// (ground_y) bajo sus pies. Las plataformas son de un solo sentido (se atraviesan desde abajo).
pub fn platforms_before_player(state: &mut GameState) {
    let (x, y, grounded) = (state.x, state.y, state.grounded);
    let g = game(state);
    let bullets = g.sim.morphed.bullets;
    let mut gy = GROUND_Y;
    let mut carry = 0.0;
    let mut fall = false;
    if grounded && g.ride >= 0 {
        let b = &bullets[g.ride as usize];
        let (hw, top) = platform(b);
        if b.alive && (x - b.x).abs() <= hw {
            carry = b.x - g.ride_x;
            gy = top;
        } else {
            g.ride = -1;
            fall = true;
        }
    } else if !grounded {
        for b in bullets.iter().filter(|b| b.alive) {
            let (hw, top) = platform(b);
            if (x - b.x).abs() <= hw && top <= y + 1.0 && top > gy {
                gy = top;
            }
        }
    }
    state.ground_y = gy;
    if carry != 0.0 {
        state.x = (state.x + carry).clamp(PLAYER_MIN_X, PLAYER_MAX_X);
        // si la pared lo frena, la plataforma se le escapa por debajo
        if (state.x - (x + carry)).abs() > 0.01 && (state.x - bullets[game(state).ride as usize].x).abs() > platform(&bullets[game(state).ride as usize]).0 {
            fall = true;
            game(state).ride = -1;
        }
    }
    if grounded && game(state).ride >= 0 {
        state.y = gy;
    }
    if fall {
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = GROUND_Y;
    }
}

/// Despues de mover al jugador y antes de mover las balas: anota sobre que plataforma aterrizo.
pub fn platforms_after_player(state: &mut GameState) {
    let (x, y, grounded) = (state.x, state.y, state.grounded);
    let g = game(state);
    g.ride = -1;
    if !grounded || y <= GROUND_Y + 1.0 {
        return;
    }
    for (i, b) in g.sim.morphed.bullets.iter().enumerate() {
        let (hw, top) = platform(b);
        if b.alive && (x - b.x).abs() <= hw && (top - y).abs() < 2.0 {
            g.ride = i as i8;
            g.ride_x = b.x;
            return;
        }
    }
}

/// Dano al jugador (rana baja/alta, maquina, proyectiles). Quita los proyectiles que mueren al tocar.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let (sb, tb) = (short_box(game(state)), tall_box(game(state)));
    let s = &mut game(state).sim;
    let mut hit = false;
    if !s.short.hidden {
        let b = sb;
        hit |= box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    }
    if !s.tall_hidden {
        let b = tb;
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
    do_parry(state, cx, cy);
    true
}

pub const FROGS_LIMITS: (f32, f32) = (GROUND_Y, CEILING_Y);
