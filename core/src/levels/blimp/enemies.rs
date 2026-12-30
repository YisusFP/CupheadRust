//! Canoneros del nivel (FlyingBlimpLevelEnemy + spawnEnemy_cr de FlyingBlimpLevelBlimpLady).
use super::consts::*;
use super::shots;
use super::state::*;
use crate::levels::rand::{rand_int, rand_range};
use crate::math::atan2f;

/// Tamaño de los buffers de tokens (spawnString/typeString/positionString de props.rs: hasta 24).
pub const TOKENS: usize = 32;

/// `string.Split(sep)` sobre un buffer fijo (los typeString llegan a 24 entradas).
pub fn split_row<'a>(row: &'a str, out: &mut [&'a str], sep: char) -> usize {
    let mut n = 0;
    for tok in row.split(sep) {
        if n >= out.len() {
            break;
        }
        out[n] = tok.trim();
        n += 1;
    }
    n
}

/// Reinicia `spawnEnemy_cr` (el nivel lo hace en cada OnStateChanged).
pub fn restart_spawner(game: &mut BlimpGame) {
    let p = game.cur_state().enemy;
    let n_spawn = p.spawn_string.len();
    let n_type = p.type_string.len();
    let spawn_row = if n_spawn > 1 { rand_int(&mut game.rng, 0, n_spawn as i32) as u8 } else { 0 };
    let type_row = if n_type > 1 { rand_int(&mut game.rng, 0, n_type as i32) as u8 } else { 0 };
    let mut choices = [""; TOKENS];
    let total = split_row(p.spawn_string[spawn_row as usize], &mut choices, ',');
    let start = if total > 0 { rand_int(&mut game.rng, 0, total as i32) as u8 } else { 0 };
    game.spawner = Spawner {
        wait: 0.0,
        spawn_row,
        type_row,
        pattern_idx: start,
        type_idx: 0,
        counter: 0,
        started: true,
        running: true,
    };
}

fn spawner_tick(game: &mut BlimpGame, dt: f32) {
    if !game.spawner.running {
        return;
    }
    let p = game.cur_state().enemy;
    if game.spawner.wait > 0.0 {
        game.spawner.wait -= dt;
        return;
    }
    let mut rows = [""; TOKENS];
    let n = split_row(p.spawn_string[game.spawner.spawn_row as usize], &mut rows, ',');
    if n == 0 {
        return;
    }
    let idx = (game.spawner.pattern_idx as usize) % n;
    let entry = rows[idx];
    game.spawner.pattern_idx = ((idx + 1) % n) as u8;
    if let Some(rest) = entry.strip_prefix('D') {
        game.spawner.wait = rest.parse::<f32>().unwrap_or(0.0);
        return;
    }
    // spawnEnemy_cr: spawnPattern[i].Split('-') ("50-250" saca dos canoneros a la vez).
    let mut ys = [""; 8];
    let ny = split_row(entry, &mut ys, '-');
    let mut ty = [""; TOKENS];
    let nt = split_row(p.type_string[game.spawner.type_row as usize], &mut ty, ',');
    for ystr in ys.iter().take(ny) {
        let y: f32 = ystr.parse().unwrap_or(0.0);
        let letter = if nt > 0 { ty[(game.spawner.type_idx as usize) % nt] } else { "A" };
        let mut parry = false;
        if letter.starts_with('A') {
            let chance = rand_range(&mut game.rng, p.apink_occurance.0, p.apink_occurance.1);
            if game.spawner.counter as f32 >= chance {
                parry = true;
                game.spawner.counter = 0;
            } else {
                game.spawner.counter = game.spawner.counter.saturating_add(1);
            }
        }
        let variant = if letter.starts_with('A') { 0 } else { 1 };
        spawn_enemy(game, y, variant, parry);
        if nt > 0 {
            game.spawner.type_idx = (((game.spawner.type_idx as usize) + 1) % nt) as u8;
        }
    }
    game.spawner.wait = p.string_delay;
}

fn spawn_enemy(game: &mut BlimpGame, pattern_y: f32, variant: u8, parry: bool) {
    let p = game.cur_state().enemy;
    let stop_x = rand_range(&mut game.rng, p.stop_distance.0, p.stop_distance.1);
    for e in &mut game.enemies {
        if !e.active {
            *e = Enemy {
                x: ENEMY_SPAWN_X,
                y: 360.0 - pattern_y, // SummonEnemy: vector.y = 360f - startPoint.y
                hp: p.hp as f32,
                stop_x,
                t: 0.0,
                anim_t: 0.0,
                flash: 0.0,
                state: 0,
                anim: 0,
                variant,
                active: true,
                parry,
                flip: false,
                fired: false,
            };
            return;
        }
    }
}

/// emerge_cr + FireSingle (A) / FireSpreadshot (B): emerge, espera, dispara, vuelve y desaparece.
/// `px, py` es `PlayerManager.GetNext().transform.position` (no el centro del collider).
pub fn update(game: &mut BlimpGame, dt: f32, px: f32, py: f32) {
    let p = game.cur_state().enemy;
    spawner_tick(game, dt);
    for i in 0..game.enemies.len() {
        let mut e = game.enemies[i];
        if !e.active {
            continue;
        }
        let mut fire = false;
        e.flash = (e.flash - dt).max(0.0);
        match e.state {
            0 => {
                e.anim_t += dt; // Enemy_Idle: 12 dibujos en bucle desde que nace
                // mientras (x > stopPoint) x -= speed * FixedDelta
                e.x -= p.speed * dt;
                if e.x <= e.stop_x {
                    e.x = e.stop_x;
                    e.t = 0.0;
                    e.state = 1;
                }
            }
            1 => {
                e.t += dt;
                e.anim_t += dt;
                if e.t >= p.shot_delay {
                    e.anim = 2; // Enemy_Attack
                    e.anim_t = 0.0;
                    e.t = 0.0;
                    e.state = 2;
                }
            }
            2 => {
                e.anim_t += dt;
                if !e.fired && e.anim_t >= 0.29166666 {
                    e.fired = true;
                    fire = true;
                }
                if e.anim_t >= 0.7083334 {
                    e.anim = 1; // Enemy_Turn
                    e.anim_t = 0.0;
                    e.state = 3;
                    e.fired = false;
                }
            }
            3 => {
                e.x += p.speed * dt;
                e.anim_t += dt;
                // Enemy_Turn (0.3333 s): evento FlipEnemy a 0.2917 una sola vez y luego Enemy_Idle.
                if e.anim == 1 {
                    if !e.fired && e.anim_t >= 0.29166666 {
                        e.fired = true;
                        e.flip = !e.flip;
                    }
                    if e.anim_t >= 0.3333333 {
                        e.anim = 0;
                        e.anim_t -= 0.3333333;
                    }
                }
                if e.x > ENEMY_SPAWN_X {
                    e.active = false;
                }
            }
            _ => {
                // muriendo: Enemy_Explode
                e.anim_t += dt;
                if e.anim_t >= 0.625 {
                    e.active = false;
                }
            }
        }
        if e.hp < 0.0 && e.state != 4 {
            game.sfx |= SFX_ENEMY_DIE;
            e.state = 4;
            e.anim = 3;
            e.anim_t = 0.0;
        }
        game.enemies[i] = e;
        if fire {
            // Evento del clip Enemy_Attack: FireSingle en el animator A, FireSpreadshot en el B.
            if e.variant == 0 {
                fire_single(game, e.x, e.y, e.parry, px, py, p.aspeed);
            } else {
                fire_spread(game, e.x, e.y, px, py);
            }
        }
    }
}

fn fire_single(game: &mut BlimpGame, ex: f32, ey: f32, parry: bool, px: f32, py: f32, speed: f32) {
    let x = ex + ENEMY_PROJ_ROOT.0;
    let y = ey + ENEMY_PROJ_ROOT.1;
    let mut angle = atan2f(py - ey, px - ex) * 180.0 / core::f32::consts::PI;
    if px > ex {
        angle = if py > ey { 90.0 } else { -90.0 };
    }
    let variant = if parry { rand_int(&mut game.rng, 0, 2) as u8 } else { rand_int(&mut game.rng, 0, 3) as u8 };
    game.sfx |= SFX_ENEMY_FIRE;
    shots::spawn_enemy_bullet(game, x, y, angle - 3.0, speed, variant, parry);
}

/// FlyingBlimpLevelEnemy.FireSpreadshot: numBullets balas a BSpeed repartidas en spreadAngle
/// (GetFloatAt(i / (n - 1)) - max / 2) alrededor del angulo al jugador.
fn fire_spread(game: &mut BlimpGame, ex: f32, ey: f32, px: f32, py: f32) {
    let p = game.cur_state().enemy;
    let x = ex + ENEMY_PROJ_ROOT.0;
    let y = ey + ENEMY_PROJ_ROOT.1;
    game.sfx |= SFX_ENEMY_FIRE;
    let n = p.num_bullets;
    for i in 0..n {
        let k = i as f32 / (n as f32 - 1.0);
        let (lo, hi) = p.spread_angle;
        let spread = lo + (hi - lo) * k - hi / 2.0;
        let mut angle = atan2f(py - ey, px - ex) * 57.29578;
        let variant = rand_int(&mut game.rng, 0, 3) as u8; // animationPicker
        if px > ex {
            angle = if py > ey { 90.0 } else { -90.0 };
        }
        shots::spawn_enemy_bullet(game, x, y, angle + spread, p.bspeed, variant, false);
    }
}

/// Daño del peashot a un canonero. Devuelve true si alguno recibio el golpe.
pub fn circle_hits(game: &mut BlimpGame, cx: f32, cy: f32, r: f32, dmg: f32) -> bool {
    for e in &mut game.enemies {
        if !e.active || e.state == 4 {
            continue;
        }
        let (bx, by) = (e.x + ENEMY_OFF.0, e.y + ENEMY_OFF.1);
        if crate::levels::common::circle_box(cx, cy, r, bx, by, ENEMY_HALF.0, ENEMY_HALF.1) {
            e.hp -= dmg;
            if e.flash <= 0.0 {
                e.flash = 0.125; // flash_cr: 0.0416 s con color y 0.0832 s sin el
            }
            return true;
        }
    }
    false
}

/// Caja de contacto del canonero (para dañar al jugador).
pub fn contact_box(e: &Enemy) -> (f32, f32, f32, f32) {
    (e.x + ENEMY_OFF.0, e.y + ENEMY_OFF.1, ENEMY_HALF.0, ENEMY_HALF.1)
}
