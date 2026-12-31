//! Transformacion y marioneta de Cuphead (FlyingGenieLevelGenieTransform) con su sombrero
//! (FlyingGenieLevelSpawner).
use super::anim::{AIM_LOOP, AIM_OUT};
use super::consts::*;
use super::shots::{self, *};
use super::state::*;
use super::treasure::move_towards;
use crate::levels::common::{Cue, rand_int, rand_range};
use crate::levels::proj::{angle_of, rotate, unit_to};
use crate::math::ceilf;

pub fn start_morph(g: &mut DjimmiState) {
    (g.bx, g.by) = GENIE;
    g.shrunk_time = 0.0;
    g.hat = Hat::default();
    g.enter(Stage::Morph);
}

/// phase2_intro_cr: mide cuanto va encogido el avion durante la hipnosis y decide la ruta.
pub fn morph(g: &mut DjimmiState, shrunk: bool, dt: f32) {
    let p = g.props;
    let prev = g.st - dt;
    if prev < SCAN_TIME {
        if shrunk {
            g.shrunk_time += dt;
        }
        if g.st >= SCAN_TIME {
            g.skipped = p.scan_mini_time > 0.0 && g.shrunk_time >= p.scan_mini_time;
            g.clockwise = crate::levels::common::rand_bool(&mut g.rng);
        }
        return;
    }
    if prev < MORPH_SNAP + SCAN_TIME && g.st >= MORPH_SNAP + SCAN_TIME {
        (g.bx, g.by) = MORPH_POS;
    }
    if g.skipped {
        if g.st >= SCAN_TIME + MORPH_LEN + MORPH_PUPPET {
            super::giant::skip_marionette(g);
        }
        return;
    }
    if !g.hat.on && g.st >= SCAN_TIME + HAT_AT {
        spawn_hat(g);
    }
    if g.st >= SCAN_TIME + MORPH_LEN + MARIONETTE_INTRO {
        let line = rand_int(&mut g.rng, 0, p.shot_count.len() as i32) as u8;
        g.marionette = Marionette { line, wait: p.marionette_hesitate, ..Default::default() };
        g.enter(Stage::Marionette);
    }
}

/// MinMax.RandomInt() en Unity usa Random.Range(int, int), exclusivo en el maximo.
fn next_hat_moves(g: &mut DjimmiState) -> u8 {
    let p = g.props;
    let span = (p.hat_moves.1 - p.hat_moves.0).max(1);
    (p.hat_moves.0 + rand_int(&mut g.rng, 0, span)).min(255) as u8
}

fn spawn_hat(g: &mut DjimmiState) {
    let max = next_hat_moves(g);
    let rot = rand_range(&mut g.rng, 0.0, 360.0);
    g.hat = Hat { on: true, x: g.bx, y: HAT_START_Y, max_moves: max, rot, shot_t: -1.0, ..Default::default() };
}

fn count(g: &DjimmiState) -> (u8, u8) {
    let p = g.props;
    let line = p.shot_count[g.marionette.line as usize % p.shot_count.len()];
    let n = line.split(',').count();
    let v = line.split(',').nth(g.marionette.item as usize % n).map_or(0.0, crate::levels::script::num);
    (v as u8, n as u8)
}

/// shoot_cr + move_cr.
pub fn step(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    if !g.marionette.shooting {
        if g.bx > -MORPH_POS.0 {
            g.bx -= p.marionette_speed * dt;
        }
    } else if g.bx < MORPH_POS.0 {
        g.bx += p.marionette_return * dt;
    }
    let root = (g.bx + SHOOT_ROOT.0, g.by + SHOOT_ROOT.1);
    let m = &mut g.marionette;
    m.wait -= dt;
    m.idle_t += dt;
    match m.stage {
        0 if m.wait <= 0.0 => {
            // vuelve a la derecha desde ya, pero el clip de ataque espera al final de la vuelta de reposo
            let left = ceilf(m.idle_t / MARIONETTE_LOOP - 0.001) * MARIONETTE_LOOP - m.idle_t;
            (m.stage, m.shooting, m.wait) = (1, true, left + ATTACK_START);
        }
        1 if m.wait <= 0.0 => {
            (m.stage, m.wait, m.sub_wait, m.aim_t) = (2, 0.0, SPREAD_EVERY, 0.0);
            // `bursts_left` cuenta las entradas de la lista; `left_in_burst`, las balas de la entrada
            let (balls, entries) = count(g);
            (g.marionette.bursts_left, g.marionette.left_in_burst) = (entries, balls);
        }
        2 => {
            m.aim_t += dt;
            // balas decorativas (tambien dañan), una arriba y otra abajo
            m.sub_wait -= dt;
            if m.sub_wait <= 0.0 {
                m.sub_wait += SPREAD_EVERY;
                let ang: f32 = if m.sub_up { 100.0 } else { -100.0 };
                m.sub_up = !m.sub_up;
                let (vx, vy) = rotate(p.shot_speed, 0.0, ang);
                shots::add(g, T_SPREAD, false, root, (vx, vy), SPREAD_HALF.0);
            }
            if g.marionette.wait <= 0.0 {
                volley(g, root, player);
            }
        }
        _ => {}
    }
}

/// Un paso de la rafaga: dispara o, agotada la entrada, pasa a la siguiente.
fn volley(g: &mut DjimmiState, root: (f32, f32), player: (f32, f32)) {
    let p = g.props;
    if g.marionette.left_in_burst > 0 {
        let line = p.marionette_pink[0];
        let pink = line.split(',').nth(g.marionette.pink_at as usize) == Some("P");
        g.marionette.pink_at = (g.marionette.pink_at + 1) % line.split(',').count() as u8;
        let (mut ux, uy) = unit_to(root.0, root.1, player.0, player.1);
        ux = ux.min(0.0);
        let a = angle_of(ux, uy);
        let (vx, vy) = rotate(p.shot_speed, 0.0, a);
        shots::add(g, T_PUPPET, pink, root, (vx, vy), SHOT_R);
        g.marionette.left_in_burst -= 1;
        g.marionette.wait = p.shot_delay;
        if g.marionette.left_in_burst == 0 {
            g.marionette.wait += p.shot_delay;
        }
        return;
    }
    g.marionette.item += 1;
    if g.marionette.item >= count(g).1 {
        g.marionette.item = 0;
        g.marionette.line = (g.marionette.line + 1) % p.shot_count.len() as u8;
    }
    g.marionette.bursts_left = g.marionette.bursts_left.saturating_sub(1);
    if g.marionette.bursts_left == 0 {
        g.marionette.stage = 0;
        g.marionette.shooting = false;
        g.marionette.wait = p.marionette_hesitate;
        // la vuelta de Marionette_Shoot que corre, y luego Genie_Aim_End
        let loops = g.marionette.aim_t / AIM_LOOP;
        g.marionette.idle_t = (loops - ceilf(loops)) * AIM_LOOP - AIM_OUT;
    } else {
        g.marionette.left_in_burst = count(g).0;
        g.marionette.wait = 0.0;
    }
}

/// El sombrero sigue su propia corrutina (tambien mientras se va).
pub fn update_objects(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    let mut h = g.hat;
    if !h.on {
        return;
    }
    h.rot = (h.rot + p.hat_rotate * dt) % 360.0;
    h.t += dt;
    if h.shot_t >= 0.0 {
        h.shot_t += dt;
    }
    if g.stage > Stage::Marionette {
        h.leaving = true;
    }
    h.wait -= dt;
    match h.stage {
        0 => {
            if move_towards(&mut h.x, &mut h.y, 0.0, 0.0, p.hat_speed * dt) || h.y <= 0.0 {
                (h.stage, h.wait) = (1, 0.0);
            }
        }
        // elige el siguiente punto, hacia el jugador (o huye recto hacia el al caer la marioneta)
        1 if h.leaving => {
            let (ux, uy) = unit_to(h.x, h.y, player.0, player.1);
            (h.tx, h.ty, h.stage) = (ux, uy, 4);
        }
        1 if h.wait <= 0.0 => {
            let (ux, uy) = unit_to(h.x, h.y, player.0, player.1);
            h.tx = (h.x + ux * p.hat_distance).clamp(-640.0 + HAT_R, 640.0 - HAT_R);
            h.ty = (h.y + uy * p.hat_distance).clamp(-360.0 + HAT_R, 360.0 - HAT_R);
            h.stage = 2;
        }
        2 => {
            if move_towards(&mut h.x, &mut h.y, h.tx, h.ty, p.hat_speed * dt) {
                h.moves = h.moves.saturating_add(1);
                (h.stage, h.wait) = (1, p.hat_move_delay);
                if h.moves >= h.max_moves && p.hat_shots > 0 {
                    (h.stage, h.volleys) = (3, 0);
                    h.wait = p.hat_move_delay;
                }
            }
        }
        // ataque: las cuatro bocas a la vez
        3 if h.wait <= 0.0 => {
            for k in 0..4 {
                let (ux, uy) = rotate(1.0, 0.0, h.rot + 90.0 * k as f32);
                let at = (h.x + ux * HAT_MOUTH, h.y + uy * HAT_MOUTH);
                shots::add(g, T_CHILD, false, at, (ux * p.child_speed, uy * p.child_speed), CHILD_R);
            }
            h.volleys += 1;
            h.shot_t = 0.0;
            h.wait = p.hat_shot_delay;
            if h.volleys >= p.hat_shots {
                h.moves = 0;
                (h.stage, h.wait) = (1, p.hat_shot_delay + p.hat_hesitate);
                g.hat = h;
                g.hat.max_moves = next_hat_moves(g);
                return;
            }
        }
        4 => {
            h.x += h.tx * p.hat_speed * dt;
            h.y += h.ty * p.hat_speed * dt;
            h.on = !shots::offscreen(h.x, h.y);
        }
        _ => {}
    }
    g.hat = h;
}

/// Lista de colores del titere pequeño (Scan.bulletString).
pub const TINY_STRING: &[&str] = &["R,P,R,P"];

pub fn tiny_cue(g: &mut DjimmiState) -> Cue {
    Cue::start(TINY_STRING, &mut g.rng)
}
