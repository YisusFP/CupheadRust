//! FlyingBlimpLevelMoonLady: morph de la blimp en luna, lluvia de estrellas y OVNIs con laser.
use super::anim_moon_gen as mo;
use super::consts::*;
use super::enemies::{TOKENS, split_row};
use super::props;
use super::state::*;
use crate::levels::rand::{rand_int, rand_range};

/// MoonLady.StartIntro(): aparece en MoonLadySpawnPoint y arranca `intro_cr`.
pub fn start(game: &mut BlimpGame) {
    let m = &mut game.moon;
    m.state = 1;
    m.sub = 0;
    m.x = game.lady.x + MOON_SPAWN_OFFSET.0;
    m.y = game.lady.y + MOON_SPAWN_OFFSET.1;
    m.timer = 0.1; // intro_cr: yield return null y el primer MoveTowards llega en el cuadro siguiente
    m.timer2 = 0.0;
    m.anim.play(mo::S_MOON_MORPH_START);
    m.anim.set_trigger(mo::P_TO_A);
    m.stars_on = false;
    game.moon_started = true;
    game.sfx |= SFX_MOON_TRANSFORM;
    // SpawnMoonLady destruye a la blimp
    game.lady.state = S_GONE;
    game.lady.moving = false;
    game.loops = 0;
    // spawnEnemy_cr corre en el nivel pero espera con CupheadTime.WaitForSeconds(blimpLady, ...): el
    // Destroy(blimpLady) mata esa espera y la corrutina queda colgada. Desde aqui no sale ningun canonero
    // (Steam: el ultimo aparece en 3780 / 3528, antes de que la luna termine de entrar).
    game.spawner.running = false;
}

/// MoonLady.StartDeath(): activa estado Death y trigger "Death".
pub fn start_death(game: &mut BlimpGame) {
    game.moon.state = 4;
    game.moon.anim.set_trigger(mo::P_DEATH);
}

/// Un cuadro de la luna y sus estrellas/OVNIs.
pub fn update(game: &mut BlimpGame, dt: f32, px: f32, py: f32) {
    let ev = game.moon.anim.step(&mo::TABLE, dt);
    game.moon.l1.step(&mo::TABLE_L1, dt);
    if ev & (1 << mo::EV_SMOKEEFFECT) != 0 {
        game.moon.l1.play(mo::S_L1_MOON_SMOKE);
    }
    match game.moon.state {
        1 => morph(game, dt),
        2 => idle(game, dt),
        3 => attack(game, dt),
        _ => {}
    }
    if game.moon.stars_on && game.moon.state != 4 {
        stars_tick(game, dt);
    }
    update_ufos(game, dt, px, py);
}

fn morph(game: &mut BlimpGame, dt: f32) {
    let mut init = false;
    let m = &mut game.moon;
    match m.sub {
        0 => {
            // intro_cr: yield null; while (pos != MorphEndPoint) { MoveTowards(300 * Delta); WaitForSeconds(0.1) }.
            // `timer` cuenta la espera de 0.1 s (start() la deja cumplida: el primer paso es el cuadro siguiente);
            // tras el ultimo paso todavia se espera 0.1 s antes de crazyAHold.
            m.timer += dt;
            if m.timer >= 0.1 {
                m.timer = 0.0;
                if m.x == MOON_MORPH_END.0 && m.y == MOON_MORPH_END.1 {
                    m.sub = 1;
                } else {
                    let step = MOON_MORPH_SPEED * dt;
                    let (dx, dy) = (MOON_MORPH_END.0 - m.x, MOON_MORPH_END.1 - m.y);
                    let len = crate::math::sqrtf(dx * dx + dy * dy);
                    if len <= step {
                        m.x = MOON_MORPH_END.0;
                        m.y = MOON_MORPH_END.1;
                    } else {
                        m.x += dx / len * step;
                        m.y += dy / len * step;
                    }
                }
            }
        }
        1 => {
            // yield WaitForSeconds(crazyAHold) ; pedal.Stop ; trigger "To B"
            let hold = props::STATES[game.state_index as usize].morph.crazy_ahold;
            m.timer += dt;
            if m.timer >= hold {
                m.timer = 0.0;
                m.anim.set_trigger(mo::P_TO_B);
                m.sub = 2;
            }
        }
        2 => {
            // yield WaitForSeconds(crazyBHold) ; trigger "End" ; stars_cr
            let hold = props::STATES[game.state_index as usize].morph.crazy_bhold;
            m.timer += dt;
            if m.timer >= hold {
                m.anim.set_trigger(mo::P_END);
                m.stars_on = true;
                init = true;
                m.timer = 0.0;
                m.sub = 3;
            }
        }
        _ => {
            // WaitForAnimationToEnd("Morph_End") -> Moon_Idle
            if m.anim.state == mo::S_MOON_IDLE {
                m.state = 2;
                m.sub = 0;
                m.timer = props::STATES[game.state_index as usize].u_fo.moon_wait_for_next_atk;
            }
        }
    }
    if init {
        init_stars(game);
    }
}

fn idle(game: &mut BlimpGame, dt: f32) {
    let m = &mut game.moon;
    m.timer -= dt;
    if m.timer <= 0.0 {
        // ufo_cr: trigger "To ATK" y espera moonATKAnticipation
        m.state = 3;
        m.sub = 0;
        m.timer = props::STATES[game.state_index as usize].u_fo.moon_atkanticipation;
        game.sfx |= SFX_MOON_ANTICIPATION;
        m.anim.set_trigger(mo::P_TO_ATK);
    }
}

fn attack(game: &mut BlimpGame, dt: f32) {
    let p = props::STATES[game.state_index as usize].u_fo;
    let mut spawn = false;
    let m = &mut game.moon;
    match m.sub {
        0 => {
            m.timer -= dt;
            if m.timer <= 0.0 {
                m.anim.set_trigger(mo::P_CONTINUE);
                game.sfx |= SFX_MOON_EXTEND;
                m.atk_time = 0.0;
                m.next_ufo = 0.0;
                m.sub = 1;
            }
        }
        1 => {
            // WaitForAnimationToEnd("Moon_Attack"); time = 0; timer_cr; y el primer OVNI sale en este cuadro.
            if m.anim.state == mo::S_MOON_ATTACK_LOOP {
                let rows = p.ufostring.len();
                m.ufo_row = if rows > 1 { rand_int(&mut game.rng, 0, rows as i32) as u8 } else { 0 };
                let mut ty = [""; TOKENS];
                let n = split_row(p.ufostring[m.ufo_row as usize], &mut ty, ',');
                m.ufo_idx = if n > 0 { rand_int(&mut game.rng, 0, n as i32) as u8 } else { 0 };
                spawn = true;
                m.next_ufo = p.ufodelay;
                m.sub = 2;
            }
        }
        2 => {
            // while (time < moonATKDuration) { SpawnUFO; WaitForSeconds(UFODelay) }: la condicion solo se mira al
            // acabar cada espera, asi que con 9 s y 2 s por OVNI el ataque dura 10 s (5 OVNIs).
            m.atk_time += dt;
            m.next_ufo -= dt;
            if m.next_ufo <= 0.0 {
                if m.atk_time >= p.moon_atkduration {
                    // trigger "End"; gears.Stop(); AudioManager.Play("level_flying_blimp_moon_gears_idle")
                    // (Steam 130144: una vez al acabar el ataque, cuadro 5016).
                    m.anim.set_trigger(mo::P_END);
                    m.sub = 3;
                    game.sfx |= SFX_MOON_GEARS;
                } else {
                    spawn = true;
                    m.next_ufo = p.ufodelay;
                }
            }
        }
        _ => {
            if m.anim.state == mo::S_MOON_IDLE {
                m.state = 2;
                m.sub = 0;
                m.timer = p.moon_wait_for_next_atk;
            }
        }
    }
    if spawn {
        spawn_ufo(game);
    }
}

fn init_stars(game: &mut BlimpGame) {
    let p = props::STATES[game.state_index as usize].stars;
    let n_pos = p.position_string.len();
    let n_typ = p.type_string.len();
    let row = if n_pos > 1 { rand_int(&mut game.rng, 0, n_pos as i32) as u8 } else { 0 };
    let trow = if n_typ > 1 { rand_int(&mut game.rng, 0, n_typ as i32) as u8 } else { 0 };
    let mut toks = [""; TOKENS];
    let n = split_row(p.position_string[row as usize], &mut toks, ',');
    let mut ty = [""; TOKENS];
    let nt = split_row(p.type_string[trow as usize], &mut ty, ',');
    let m = &mut game.moon;
    m.star_row = row;
    m.type_row = trow;
    m.star_pos = if n > 0 { rand_int(&mut game.rng, 0, n as i32) as u8 } else { 0 };
    m.star_type = if nt > 0 { rand_int(&mut game.rng, 0, nt as i32) as u8 } else { 0 };
    m.star_wait = 0.0;
}

fn stars_tick(game: &mut BlimpGame, dt: f32) {
    let p = props::STATES[game.state_index as usize].stars;
    if game.moon.star_wait > 0.0 {
        game.moon.star_wait -= dt;
        return;
    }
    let mut toks = [""; TOKENS];
    let n = split_row(p.position_string[game.moon.star_row as usize], &mut toks, ',');
    if n == 0 {
        return;
    }
    let idx = (game.moon.star_pos as usize) % n;
    let entry = toks[idx];
    game.moon.star_pos = ((idx + 1) % n) as u8;
    if let Some(rest) = entry.strip_prefix('D') {
        game.moon.star_wait = rest.parse::<f32>().unwrap_or(0.0);
        return;
    }
    let mut ty = [""; TOKENS];
    let nt = split_row(p.type_string[game.moon.type_row as usize], &mut ty, ',');
    let mut ys = [""; 8];
    let ny = split_row(entry, &mut ys, '-'); // positionPattern[i].Split('-')
    for ystr in ys.iter().take(ny) {
        let y: f32 = ystr.parse().unwrap_or(0.0);
        let letter = if nt > 0 { ty[(game.moon.star_type as usize) % nt] } else { "A" };
        let kind = match letter.chars().next() {
            Some('B') => 1,
            Some('C') => 2,
            Some('P') => 3,
            _ => 0,
        };
        spawn_star(game, 360.0 - y, kind);
        if nt > 0 {
            game.moon.star_type = (((game.moon.star_type as usize) + 1) % nt) as u8;
        }
    }
    game.moon.star_wait = p.delay;
}

fn spawn_star(game: &mut BlimpGame, y: f32, kind: u8) {
    let p = props::STATES[game.state_index as usize].stars;
    let speed = rand_range(&mut game.rng, p.speed_x.0, p.speed_x.1);
    let flip = rand_int(&mut game.rng, 0, 2) == 0;
    for st in &mut game.stars {
        if !st.active {
            *st = Star { x: 640.0, y, speed, angle: 0.0, r: STAR_R[kind as usize], kind, flip, active: true, t: 0.0 };
            return;
        }
    }
}

fn spawn_ufo(game: &mut BlimpGame) {
    let p = props::STATES[game.state_index as usize].u_fo;
    let mut ty = [""; TOKENS];
    let n = split_row(p.ufostring[game.moon.ufo_row as usize], &mut ty, ',');
    let letter = if n > 0 { ty[(game.moon.ufo_idx as usize) % n] } else { "A" };
    let kind = if letter.starts_with('B') { 1 } else { 0 };
    game.moon.ufo_idx = if n > 0 { (((game.moon.ufo_idx as usize) + 1) % n) as u8 } else { 0 };
    for u in &mut game.ufos {
        if !u.active {
            *u = Ufo {
                x: UFO_POS[0].0,
                y: UFO_POS[0].1,
                t: 0.0,
                beam_t: 0.0,
                state: 0,
                kind,
                beam_clock: 0.0,
                beam_on: false,
                counted: false,
                active: true,
            };
            return;
        }
    }
}

fn move_towards(x: &mut f32, y: &mut f32, tx: f32, ty: f32, speed: f32, dt: f32) -> bool {
    let (dx, dy) = (tx - *x, ty - *y);
    let len = crate::math::sqrtf(dx * dx + dy * dy);
    let step = speed * dt;
    if len <= step || len < 0.0001 {
        *x = tx;
        *y = ty;
        return true;
    }
    *x += dx / len * step;
    *y += dy / len * step;
    false
}

fn update_ufos(game: &mut BlimpGame, dt: f32, px: f32, _py: f32) {
    let p = props::STATES[game.state_index as usize].u_fo;
    for u in &mut game.ufos {
        if !u.active {
            continue;
        }
        u.t += dt;
        match u.state {
            0 => {
                if move_towards(&mut u.x, &mut u.y, UFO_POS[1].0, UFO_POS[1].1, p.ufospeed, dt) {
                    u.state = 1;
                }
            }
            1 => {
                if move_towards(&mut u.x, &mut u.y, UFO_POS[2].0, UFO_POS[2].1, p.ufospeed, dt) {
                    u.state = 2;
                }
            }
            _ => {
                u.x -= p.ufospeed * dt;
                let proximity = if u.kind == 0 { p.ufoproximity_a } else { p.ufoproximity_b };
                let dist = px - u.x;
                if !u.counted && dist > -proximity && dist < proximity {
                    u.counted = true;
                    u.beam_t = p.ufowarning_beam_duration + p.beam_duration;
                }
                if u.beam_t > 0.0 {
                    u.beam_t -= dt;
                    let elapsed = p.ufowarning_beam_duration + p.beam_duration - u.beam_t;
                    if u.beam_on {
                        u.beam_clock += dt;
                    }
                    if elapsed >= p.ufowarning_beam_duration && !u.beam_on {
                        u.beam_on = true;
                        u.beam_clock = 0.0;
                        game.sfx |= SFX_UFO_LASER;
                    }
                    if u.beam_t <= 0.0 {
                        u.beam_t = 0.0;
                        u.beam_on = false;
                        u.beam_clock = 0.0; // trigger End -> beam_end
                    }
                }
                if u.beam_ended() && u.beam_clock < UFO_BEAM_END_LEN + 1.0 {
                    u.beam_clock += dt;
                }
                if u.x < -690.0 {
                    u.active = false;
                }
            }
        }
    }
}
