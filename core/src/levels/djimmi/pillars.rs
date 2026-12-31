//! Columnas (FlyingGenieLevelObelisk): cinco bloques que tapan el pasillo; las cabezas se rompen a tiros y
//! el daño va al jefe. Desde la segunda columna llega un rebotador (FlyingGenieLevelObeliskBouncer).
use super::consts::*;
use super::state::*;
use crate::levels::common::{Cue, rand_range};
use crate::levels::proj::rotate;
use crate::levels::script::nums;

pub fn start(g: &mut DjimmiState) {
    g.column_wait = 0.0;
    g.column_count = 0;
    g.cue_heads = Cue::start(g.props.obelisk_heads, &mut g.rng);
    g.cue_angle = Cue::start(g.props.bouncer_angles, &mut g.rng);
}

/// obelisk_cr: saca `obelisk_count` columnas y, cuando todas pasaron, llama al sarcofago.
pub fn step(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    if g.column_count < p.obelisk_count {
        g.column_wait -= dt;
        if g.column_wait <= 0.0 && spawn(g) {
            g.column_count += 1;
            g.column_wait = p.obelisk_delay + COLUMN_LAG;
        }
    } else if g.columns.active().iter().all(|c| !c.on || c.x <= -640.0) {
        g.enter(Stage::Coffin);
        super::coffin::start(g);
    }
}

fn spawn(g: &mut DjimmiState) -> bool {
    let p = g.props;
    let mut heads = 0u8;
    for v in nums(g.cue_heads.next(p.obelisk_heads)) {
        heads |= 1u8 << ((v as u8).clamp(1, 5) - 1);
    }
    // el sentido de giro se alterna y la base sale al azar; no usa `rng` para no mover la pelea
    let look = g.column_count | (g.rng >> 16) as u8 & 0x80;
    let mut c = Column { on: true, heads, look, x: COLUMN_START_X, hp: [p.head_hp; 5], ..Default::default() };
    if p.bouncers && g.column_count >= 1 {
        let a = g.cue_angle.next_num(p.bouncer_angles);
        let (vx, vy) = rotate(0.0, 1.0, a * 0.5 - 90.0);
        c.ball = true;
        c.gap = p.obelisk_speed * p.obelisk_delay;
        c.bx = BALL_START_X;
        c.by = rand_range(&mut g.rng, -210.0, 210.0);
        (c.bvx, c.bvy) = (vx * p.bouncer_speed, vy * p.bouncer_speed);
    }
    g.columns.add(c).is_some()
}

/// Centro del bloque `l` (0 = arriba) de una columna.
pub fn block_at(c: &Column, l: usize) -> (f32, f32) {
    (c.x, 360.0 - l as f32 * BLOCK_STEP - BLOCK_STEP / 1.5 - 10.0)
}

/// El bloque `l` sigue ahi: uno solido, o una cabeza con vida (Unity destruye con `health < 0`).
pub fn block_alive(c: &Column, l: usize) -> bool {
    c.heads & (1 << l) == 0 || c.hp[l] >= 0.0
}

pub fn update_objects(g: &mut DjimmiState, dt: f32) {
    let speed = g.props.obelisk_speed;
    for c in g.columns.active_mut().iter_mut().filter(|c| c.on) {
        c.x -= speed * dt;
        if c.ball {
            // rebota entre su columna y la anterior (paredes relativas) y entre techo y suelo
            let (lo, hi) = (-c.gap + BLOCK_HALF.0 + BALL_R, BALL_RIGHT);
            c.bx += c.bvx * dt;
            c.by += c.bvy * dt;
            if (c.bx < lo && c.bvx < 0.0) || (c.bx > hi && c.bvx > 0.0) {
                c.bvx = -c.bvx;
            }
            c.bx = c.bx.min(hi);
            if (c.by < BALL_GROUND && c.bvy < 0.0) || (c.by > BALL_CEILING && c.bvy > 0.0) {
                c.bvy = -c.bvy;
            }
            c.by = c.by.clamp(BALL_GROUND, BALL_CEILING);
        }
        c.on = c.x > COLUMN_END_X;
    }
    g.columns.trim();
}
