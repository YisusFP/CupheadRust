//! Sarcofago (FlyingGenieLevelGenie.coffin_cr, FlyingGenieLevelGoop y FlyingGenieLevelMummy).
use super::consts::*;
use super::shots::{self, T_HEART};
use super::state::*;
use crate::levels::common::{Cue, Minion, Motion, Proj};
use crate::levels::proj::rotate;
use crate::math::{sinf, sqrtf};

pub fn start(g: &mut DjimmiState) {
    let p = g.props;
    g.coffin = Coffin {
        x: COFFIN_START.0,
        y: COFFIN_START.1,
        goop_y: GOOP_START_Y,
        goop_up: false,
        attack_t: -1.0,
        heart_wait: crate::levels::common::rand_range(&mut g.rng, p.heart_delay.0, p.heart_delay.1)
            + GOOP_INTRO
            + HEART_LAG,
        mummy_wait: MUMMY_FIRST,
        ..Default::default()
    };
    g.cue_mummy_y = Cue::start(p.mummy_y, &mut g.rng);
    g.cue_mummy_dir = Cue::start(p.mummy_dir, &mut g.rng);
    g.cue_mummy_type = Cue::start(p.mummy_type, &mut g.rng);
}

/// Centro del corazon (goop) en el mundo: el objetivo de esta fase.
pub fn goop_at(c: &Coffin) -> (f32, f32) {
    (c.x + GOOP_X, c.y + c.goop_y)
}

pub fn step(g: &mut DjimmiState, dt: f32) {
    if g.life.phase >= 2 {
        g.coffin.open = false;
        g.enter(Stage::CoffinExit);
        return;
    }
    // baja desde arriba tras 1 s y se abre
    if g.st < 1.0 {
        return;
    }
    if g.coffin.y > COFFIN_FLOOR {
        g.coffin.y = (g.coffin.y - COFFIN_FALL * dt).max(COFFIN_FLOOR);
        if g.coffin.y <= COFFIN_FLOOR {
            g.st = 1.0;
        }
        return;
    }
    if !g.coffin.open {
        g.coffin.open = g.st >= 1.0 + COFFIN_OPEN;
        return;
    }
    // durante goop_intro el corazon ni se mueve ni cuenta para atacar
    let intro = g.st - 1.0 - COFFIN_OPEN < GOOP_INTRO;
    if !intro {
        heart(g, dt);
    } else {
        g.coffin.heart_wait -= dt;
    }
    g.coffin.idle_t = if intro || g.coffin.attack_t >= 0.0 { 0.0 } else { g.coffin.idle_t + dt };
    let p = g.props;
    g.coffin.mummy_wait -= dt;
    if g.coffin.mummy_wait <= 0.0 {
        mummy(g);
        g.coffin.mummy_wait = p.mummy_delay;
    }
}

fn heart(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    let c = &mut g.coffin;
    let dir = if c.goop_up { 1.0 } else { -1.0 };
    c.goop_y = (c.goop_y + dir * p.goop_speed * dt).clamp(GOOP_RANGE.0, GOOP_RANGE.1);
    if c.goop_y >= GOOP_RANGE.1 || c.goop_y <= GOOP_RANGE.0 {
        c.goop_up = !c.goop_up;
    }
    if c.attack_t < 0.0 {
        c.heart_wait -= dt;
        if c.heart_wait <= 0.0 {
            c.attack_t = 0.0;
        }
        return;
    }
    let prev = c.attack_t;
    c.attack_t += dt;
    let (x, y) = goop_at(c);
    if prev < HEART_EVENT && c.attack_t >= HEART_EVENT {
        for (top, off) in [(1u8, HEART_TOP), (0, HEART_BOTTOM)] {
            let at = (x + off.0, y + off.1);
            if let Some(i) = shots::add(g, T_HEART, false, at, (-p.heart_vx, 0.0), HEART_R) {
                g.shots[i].bounces = top;
            }
        }
    }
    if g.coffin.attack_t >= HEART_ANIM {
        g.coffin.attack_t = -1.0;
        let wait = crate::levels::common::rand_range(&mut g.rng, p.heart_delay.0, p.heart_delay.1);
        g.coffin.heart_wait = wait + HEART_LAG;
    }
}

fn mummy(g: &mut DjimmiState) {
    let p = g.props;
    let y = g.cue_mummy_y.next_num(p.mummy_y);
    let angle = g.cue_mummy_dir.next_num(p.mummy_dir);
    let kind = match g.cue_mummy_type.next(p.mummy_type) {
        "B" => 1,
        "C" => 2,
        _ => 0,
    };
    let x = g.coffin.x + MUMMY_DX;
    // velocidad -speed con el sprite girado -angle
    let (vx, vy) = rotate(-p.mummy_speed[kind as usize], 0.0, -angle);
    g.coffin.spawned += 1;
    let pink = MUMMY_PINK_EVERY != 0 && g.coffin.spawned.is_multiple_of(MUMMY_PINK_EVERY);
    let body = Proj { kind: 1, x, y, vx, vy, r: MUMMY_BOX.3, ttl: 30.0, ..Default::default() };
    let m = Minion { alive: true, x, y, x0: x, y0: y, hp: p.mummy_hp, ..Default::default() };
    g.mummies.add(Mummy { m, body, kind, pink });
}

pub fn update_objects(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    for mu in g.mummies.active_mut().iter_mut().filter(|m| m.m.alive) {
        mu.m.fly(&mut mu.body, &Motion::Linear, player, -1000.0, dt);
        if mu.kind == 0 {
            let (nx, ny) = sine_normal(mu);
            let step = sinf(MUMMY_WAVE.1 * mu.body.t) * MUMMY_WAVE.0 * dt * 60.0;
            mu.body.x += nx * step;
            mu.body.y += ny * step;
            (mu.m.x, mu.m.y) = (mu.body.x, mu.body.y);
        }
        mu.m.alive = !shots::offscreen(mu.m.x, mu.m.y);
    }
    g.mummies.trim();
}

/// CalculateSin del original: perpendicular a la recta que va del punto de salida al vector direccion
/// (no a la direccion), asi que sube o baja primero segun la altura a la que nace la momia.
pub fn sine_normal(mu: &Mummy) -> (f32, f32) {
    let speed = sqrtf(mu.body.vx * mu.body.vx + mu.body.vy * mu.body.vy);
    if speed <= 0.0 {
        return (0.0, 0.0);
    }
    let (dx, dy) = (-mu.body.vx / speed - mu.m.x0, -mu.body.vy / speed - mu.m.y0);
    if dy.abs() < 0.001 {
        return (0.0, 1.0);
    }
    let slope = -dx / dy;
    let len = sqrtf(1.0 + slope * slope);
    (1.0 / len, slope / len)
}

/// Muere el corazon, se cierra la tapa y el sarcofago se va por la derecha.
pub fn leave(g: &mut DjimmiState, dt: f32) {
    if g.st < 0.5 + COFFIN_CLOSE {
        return;
    }
    if g.coffin.x < COFFIN_LEAVE_X {
        g.coffin.x += COFFIN_LEAVE_SPEED * dt;
        if g.coffin.x >= COFFIN_LEAVE_X {
            g.coffin.x = COFFIN_LEAVE_X;
            g.st = 100.0;
        }
        return;
    }
    // 1 s de espera + el genio reaparece (0.3 s)
    if g.st >= 101.0 {
        g.enter(Stage::ToPuppet);
    }
}
