//! Fase del cofre (FlyingGenieLevelGenie: swords_cr, gems_cr, sphinx_cr, skull_attack_cr) y los prefabs
//! Sword, Gem, Sphinx y SphinxPiece.
use super::consts::*;
use super::shots::{self, *};
use super::state::*;
use crate::levels::common::{Cue, rand_int, rand_range};
use crate::levels::script::nums;
use crate::math::{atan2f, cosf, floorf, sinf, sqrtf};

/// `StartTreasure`: elige ataque y deja sus relojes al final de Chest_Intro.
pub fn start(g: &mut DjimmiState, attack: u8) {
    let p = g.props;
    let mut t = Treasure { attack, wait: CHEST_INTRO, wait_big: CHEST_INTRO, ..Default::default() };
    match attack {
        0 => {
            t.line = rand_int(&mut g.rng, 0, p.sword_positions.len() as i32) as u8;
            t.pink = Cue::start(p.sword_pink, &mut g.rng);
        }
        1 => {
            t.cue = Cue::start(p.gem_small_offsets, &mut g.rng);
            t.cue_big = Cue::start(p.gem_big_offsets, &mut g.rng);
            t.pink = Cue::start(p.gem_pink, &mut g.rng);
            (t.time, t.time_big) = (p.gem_small_time, p.gem_big_time);
        }
        _ => {
            t.cue = Cue::start(p.sphinx_count, &mut g.rng);
            t.pink = Cue::start(p.scarab_pink, &mut g.rng);
            t.item = rand_int(&mut g.rng, 0, p.scarab_pink[0].split(',').count() as i32) as u8;
        }
    }
    t.skull_wait = rand_range(&mut g.rng, p.skull_delay.0, p.skull_delay.1);
    t.skull_t = -1.0;
    g.treasure = t;
}

/// Un cuadro del cofre abierto (el director corta cuando la vida pide otra fase).
pub fn attack(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    skull(g, dt);
    match g.treasure.attack {
        0 => swords(g, dt),
        1 => gems(g, player, dt),
        _ => sphinxes(g, player, dt),
    }
}

/// El jefe ya pidio otra fase: `OnStateChanged` espera al final del clip que corre. True = ya puede cerrar el cofre.
pub fn finish(g: &mut DjimmiState, dt: f32) -> bool {
    let before = floorf(g.treasure.idle_t / CHEST_LOOP);
    // sin plazo para otra calavera: solo termina la que ya empezo
    g.treasure.skulls = u8::MAX;
    let spitting = g.treasure.skull_t >= 0.0;
    skull(g, dt);
    g.st >= CHEST_INTRO && !spitting && floorf(g.treasure.idle_t / CHEST_LOOP) > before
}

fn skull(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    if g.st >= CHEST_INTRO {
        g.treasure.idle_t += dt;
    }
    let t = &mut g.treasure;
    if t.skull_t >= 0.0 {
        let prev = t.skull_t;
        t.skull_t += dt;
        if prev < SKULL_SPIT && t.skull_t >= SKULL_SPIT {
            shots::add(g, T_SKULL, false, SKULL_ROOT, (-SKULL_SPEED, 0.0), 0.0);
        }
        if g.treasure.skull_t >= SKULL_ANIM {
            g.treasure.skull_t = -1.0;
            g.treasure.idle_t = 0.0;
            g.treasure.skulls = g.treasure.skulls.saturating_add(1);
            g.treasure.skull_wait = rand_range(&mut g.rng, p.skull_delay.0, p.skull_delay.1);
        }
    } else if t.skulls < p.skull_count && g.st >= CHEST_INTRO {
        t.skull_wait -= dt;
        if t.skull_wait <= 0.0 {
            t.skull_t = 0.0;
        }
    }
}

fn swords(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    g.treasure.wait -= dt;
    if g.treasure.wait > 0.0 {
        return;
    }
    let line = p.sword_positions[g.treasure.line as usize % p.sword_positions.len()];
    let Some(entry) = line.split(',').nth(g.treasure.item as usize) else {
        g.treasure.line = (g.treasure.line + 1) % p.sword_positions.len() as u8;
        g.treasure.item = 0;
        g.treasure.wait = p.sword_repeat;
        return;
    };
    // "x-y" (una entrada con mas numeros se queda con el ultimo par, como el for del C#)
    let mut end = (0.0, 0.0);
    for (j, v) in nums(entry).enumerate() {
        if j % 2 == 0 {
            end.0 = -640.0 + v;
        } else {
            end.1 = 360.0 - v;
        }
    }
    let pink = g.treasure.pink.next(p.sword_pink) == "P";
    let (x, y) = TREASURE_ROOT;
    g.swords.add(Sword { on: true, pink, x, y, tx: end.0, ty: end.1, ..Default::default() });
    g.treasure.item += 1;
    g.treasure.wait = p.sword_spawn_delay;
}

fn gems(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    if g.st < CHEST_INTRO {
        return;
    }
    g.treasure.time -= dt;
    g.treasure.time_big -= dt;
    // cuando una de las dos corrutinas termina, gems_cr reinicia ambas tras repeatDelay
    if g.treasure.time <= 0.0 || g.treasure.time_big <= 0.0 {
        g.treasure.time = p.gem_small_time + p.gem_repeat;
        g.treasure.time_big = p.gem_big_time + p.gem_repeat;
        g.treasure.wait = p.gem_repeat;
        g.treasure.wait_big = p.gem_repeat;
        return;
    }
    g.treasure.wait -= dt;
    if g.treasure.wait <= 0.0 {
        let offset = g.treasure.cue.next_num(p.gem_small_offsets);
        let pink = g.treasure.pink.next(p.gem_pink) == "P";
        gem(g, player, offset, p.gem_small_speed, pink, T_GEM);
        g.treasure.wait = rand_range(&mut g.rng, p.gem_small_delay.0, p.gem_small_delay.1);
    }
    g.treasure.wait_big -= dt;
    if g.treasure.wait_big <= 0.0 {
        let offset = g.treasure.cue_big.next_num(p.gem_big_offsets);
        gem(g, player, offset, p.gem_big_speed, false, T_GEM_BIG);
        g.treasure.wait_big = rand_range(&mut g.rng, p.gem_big_delay.0, p.gem_big_delay.1);
    }
}

/// Gem.Start: el angulo se toma desde `pos + (0, offset)` hacia el jugador.
fn gem(g: &mut DjimmiState, player: (f32, f32), offset: f32, speed: f32, pink: bool, tag: u8) {
    let (x, y) = TREASURE_ROOT;
    let (ux, uy) = crate::levels::proj::unit_to(x, y + offset, player.0, player.1);
    let variant = match (tag, pink) {
        (T_GEM_BIG, _) => rand_int(&mut g.rng, 0, 3) as u8,
        (_, true) => GEM_PINK,
        _ => rand_int(&mut g.rng, 2, 9) as u8,
    };
    if let Some(k) = shots::add(g, tag, pink, (x, y), (ux * speed, uy * speed), GEM_SHAPES[variant as usize].0) {
        g.shots[k].bounces = variant;
    }
}

fn sphinxes(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    g.treasure.wait -= dt;
    if g.treasure.wait > 0.0 {
        return;
    }
    if g.treasure.left == 0 {
        g.treasure.left = g.treasure.cue.next_num(p.sphinx_count) as u8;
    }
    let (x, y) = TREASURE_ROOT;
    let pink_at = g.treasure.item;
    g.sphinxes.add(Sphinx { on: true, pink_at, x, y, tx: player.0, ty: player.1, ..Default::default() });
    let n = p.scarab_pink[0].split(',').count() as u8;
    g.treasure.item = (g.treasure.item + p.minis_per_sphinx as u8) % n.max(1);
    g.treasure.left = g.treasure.left.saturating_sub(1);
    g.treasure.wait = p.sphinx_delay + if g.treasure.left == 0 { p.sphinx_repeat } else { 0.0 };
}

/// Momento (desde que sale) en que se parte la esfinge que llego a los `arrive` segundos: pasado
/// `SPLIT_DELAY` espera a la siguiente vuelta del clip (si cae justo en el borde, una mas).
pub fn split_time(arrive: f32) -> f32 {
    let loops = floorf((arrive + SPLIT_DELAY) / SPHINX_LOOP + 0.001) + 1.0;
    loops * SPHINX_LOOP + SPLIT_EVENT
}

/// Vector.MoveTowards; true al llegar.
pub(super) fn move_towards(x: &mut f32, y: &mut f32, tx: f32, ty: f32, step: f32) -> bool {
    let (dx, dy) = (tx - *x, ty - *y);
    let d = sqrtf(dx * dx + dy * dy);
    if d <= step {
        (*x, *y) = (tx, ty);
        return true;
    }
    *x += dx / d * step;
    *y += dy / d * step;
    false
}

/// Espadas, esfinges y medias esfinges siguen vivas aunque cambie la etapa.
pub fn update_objects(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    let rise_end = TREASURE_ROOT.1 + SWORD_RISE;
    for s in g.swords.active_mut().iter_mut().filter(|s| s.on) {
        s.t += dt;
        match s.stage {
            0 => {
                s.angle = core::f32::consts::FRAC_PI_2;
                s.y += SWORD_RISE_SPEED * dt;
                if s.y >= rise_end {
                    s.stage = 1;
                    s.angle = atan2f(s.ty - s.y, s.tx - s.x);
                }
            }
            1 => {
                if move_towards(&mut s.x, &mut s.y, s.tx, s.ty, p.sword_speed * dt) {
                    (s.stage, s.t) = (2, 0.0);
                }
            }
            2 => {
                s.angle += SWORD_SPIN.to_radians() * dt;
                if s.t >= p.sword_attack_delay {
                    (s.stage, s.t) = (3, 0.0);
                }
            }
            3 => {
                s.angle = 35.0_f32.to_radians();
                if s.t >= SWORD_FAST_SPIN {
                    s.stage = 4;
                    s.angle = atan2f(player.1 - s.y, player.0 - s.x);
                }
            }
            _ => {
                s.x += cosf(s.angle) * p.sword_speed * dt;
                s.y += sinf(s.angle) * p.sword_speed * dt;
                s.on = !shots::offscreen(s.x, s.y);
            }
        }
    }
    g.swords.trim();
    for i in 0..g.sphinxes.used() {
        let mut s = g.sphinxes[i];
        if !s.on {
            continue;
        }
        s.t += dt;
        s.age += dt;
        match s.stage {
            0 => {
                s.y += SWORD_RISE_SPEED * dt;
                if s.y >= rise_end {
                    s.stage = 1;
                }
            }
            1 => {
                if move_towards(&mut s.x, &mut s.y, s.tx, s.ty, p.sphinx_speed * dt) {
                    (s.stage, s.t) = (2, 0.0);
                    s.split_at = split_time(s.age);
                }
            }
            _ => {
                if s.age >= s.split_at - 0.001 {
                    let n = p.scarab_pink[0].split(',').count() as u8;
                    for (k, dir) in [(0u8, -1.0f32), (1, 1.0)] {
                        g.halves.add(Half {
                            on: true,
                            left: (p.minis_per_sphinx / 2.0 + 0.5) as u8,
                            pink_at: (s.pink_at + k * 2) % n.max(1),
                            dir,
                            x: s.x,
                            y: s.y,
                            wait: MINI_FIRST,
                            t: 0.0,
                        });
                    }
                    s.on = false;
                }
            }
        }
        g.sphinxes[i] = s;
    }
    g.sphinxes.trim();
    halves(g, dt);
}

fn halves(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    for i in 0..g.halves.used() {
        let mut h = g.halves[i];
        if !h.on {
            continue;
        }
        h.t += dt;
        h.x += p.sphinx_split_speed * h.dir * dt;
        h.wait -= dt;
        if h.wait <= 0.0 && h.left > 0 {
            let line = p.scarab_pink[0];
            let pink = line.split(',').nth(h.pink_at as usize) == Some("P");
            h.pink_at = (h.pink_at + 1) % line.split(',').count() as u8;
            let secs = rand_range(&mut g.rng, p.homing.0, p.homing.1);
            if let Some(k) = shots::add(g, T_MINI, pink, (h.x, h.y), (MINI_SPEED, 0.0), MINI_R) {
                g.shots[k].bounces = (secs * 10.0 + 0.5) as u8;
            }
            h.left -= 1;
            h.wait = p.mini_delay;
        }
        h.on = !shots::offscreen(h.x, h.y);
        g.halves[i] = h;
    }
    g.halves.trim();
}
