//! Ataques de Hilda Berg: Taurus, Sagittarius, Geminis, disparo "HA" y tornado, mas la
//! seleccion de constelacion que dispara el evento del clip Big_Cloud.
use super::anim_lady_gen as la;
use super::consts::*;
use super::lady;
use super::props;
use super::shots;
use super::state::*;
use crate::levels::rand::{rand_bool, rand_int, rand_range};

fn sp(game: &BlimpGame) -> &'static props::State {
    &props::STATES[game.state_index as usize]
}

/// select_constellation_cr (evento Select_Constellation_cr de Big_Cloud).
pub fn select_constellation(game: &mut BlimpGame) {
    if game.lady.summon {
        match game.lady.constellation {
            C_SAGITTARIUS => {
                game.lady.anim.play(la::S_SAGITTARIUS_IDLE);
                game.lady.l2.play(la::S_L2_SAG_CLOUD);
                start_sagittarius(game);
            }
            C_GEMINI => {
                game.lady.anim.play(la::S_GEMINI);
                game.lady.l3.play(la::S_L3_SPHERE_IDLE);
                start_gemini(game);
            }
            _ => {
                game.lady.anim.play(la::S_TAURUS_IDLE);
                start_taurus(game);
            }
        }
        game.lady.summon = false;
    } else {
        // ResetPivotPos(startPos) + Appear + vuelta al blimp
        game.lady.pivot_x = LADY_START.0;
        game.lady.pivot_y = LADY_START.1;
        game.lady.y = LADY_START.1 + LADY_LOOP_SIZE;
        game.sfx |= SFX_CONST_END;
        game.lady.anim.play(la::S_APPEAR);
        if game.lady.constellation == C_SAGITTARIUS {
            game.lady.l2.play(la::S_L2_SAG_OFF);
        }
        game.lady.state = S_APPEAR;
        game.lady.sub = 10;
    }
}

pub fn start_taurus(game: &mut BlimpGame) {
    let p = sp(game).taurus;
    let delay = rand_range(&mut game.rng, p.attack_delay_range.0, p.attack_delay_range.1);
    let l = &mut game.lady;
    l.state = S_TAURUS;
    l.moving = true;
    l.speed = p.movement_speed;
    l.wait_loop = delay;
    l.timer = 0.0;
    l.sub = 0;
}

pub fn start_sagittarius(game: &mut BlimpGame) {
    let p = sp(game).sagittarius;
    let delay = rand_range(&mut game.rng, p.attack_delay_range.0, p.attack_delay_range.1);
    let l = &mut game.lady;
    l.state = S_SAGITTARIUS;
    l.moving = true;
    l.speed = p.movement_speed as f32;
    l.wait_loop = delay;
    l.timer = 0.0;
    l.sub = 0;
}

pub fn start_gemini(game: &mut BlimpGame) {
    let p = sp(game).gemini;
    let delay = rand_range(&mut game.rng, p.spawner_delay.0, p.spawner_delay.1);
    let l = &mut game.lady;
    l.wait_loop = delay;
    l.pivot_x = l.x;
    l.pivot_y = l.y;
    l.moving = true;
    l.repeat = false;
    l.state = S_GEMINI;
    l.timer = 0.0;
    l.sub = 0;
    game.gemini = None;
}

/// taurus_cr: espera -> Taurus_Attack -> espera, mientras la pelea siga en Taurus.
pub fn taurus_update(game: &mut BlimpGame, dt: f32) {
    let l = &mut game.lady;
    match l.sub {
        0 => {
            l.timer += dt;
            if l.timer >= l.wait_loop {
                l.sub = 1;
                l.timer = 0.0;
                l.moving = false;
                l.trigger(la::P_TAURUSATK);
            }
        }
        1 => {
            if l.anim.state == la::S_TAURUS_ATTACK {
                game.sfx |= SFX_TAURUS_ATK;
                l.sub = 2;
            }
        }
        2 => {
            if l.anim.state == la::S_TAURUS_IDLE {
                l.moving = true;
                l.timer = 0.0;
                if l.looping {
                    l.sub = 0;
                } else {
                    end_constellation(game);
                }
            }
        }
        _ => {}
    }
}

/// sagittarius_cr: Sagittarius_Attack_Loop -> Continue (dispara flechas) -> espera -> repite.
pub fn sagittarius_update(game: &mut BlimpGame, dt: f32) {
    let warning = sp(game).sagittarius.arrow_warning;
    let l = &mut game.lady;
    match l.sub {
        0 => {
            l.trigger(la::P_SAGITTARIUSATK);
            l.sub = 1;
        }
        1 => {
            if l.anim.state == la::S_SAGITTARIUS_ATTACK_LOOP {
                game.sfx |= SFX_SAG_ANTICIPATION;
                l.timer = 0.0;
                l.sub = 2;
            }
        }
        2 => {
            l.timer += dt;
            if l.timer >= warning {
                l.trigger(la::P_CONTINUE);
                l.timer = 0.0;
                l.sub = 3;
            }
        }
        3 => {
            l.timer += dt;
            if l.timer >= l.wait_loop || !l.looping {
                if l.looping {
                    l.sub = 0;
                } else {
                    end_constellation(game);
                }
            }
        }
        _ => {}
    }
}

/// gemini_cr: espera -> Gemini_Attack -> SpawnGemini; se repite mientras siga en Gemini.
pub fn gemini_update(game: &mut BlimpGame, dt: f32) {
    let spawner_speed = sp(game).gemini.spawner_speed;
    let mut spawn = false;
    let mut end = false;
    let l = &mut game.lady;
    match l.sub {
        0 => {
            if game.gemini.is_none() {
                if l.repeat {
                    game.sfx |= SFX_GEMINI_REAPPEAR;
                    l.l3.play(la::S_L3_SPHERE_REAPPEAR);
                }
                l.timer = 0.0;
                l.sub = 1;
            } else if !l.looping {
                // do { ... } while (isLooping): check_state_cr lo apaga al cambiar de estado
                end = true;
            }
        }
        1 => {
            // while (t < waitLoopTime) { if (!isLooping) break; } y luego WaitForAnimationToEnd("Gemini")
            l.timer += dt;
            if (l.timer >= l.wait_loop || !l.looping) && l.anim.state != la::S_GEMINI {
                // SetTrigger("GeminiATK") + Play("Gemini_Attack"): el trigger saca a la esfera (capa 3) de
                // Sphere_Idle a Sphere_Leave; Play solo cambia la capa 0.
                l.trigger(la::P_GEMINIATK);
                game.sfx |= SFX_GEMINI_ATTACK;
                l.anim.play(la::S_GEMINI_ATTACK);
                l.timer = 0.0;
                l.sub = 2;
            }
        }
        2 => {
            l.timer += dt;
            if l.timer >= spawner_speed {
                l.repeat = true;
                l.sub = 0;
                spawn = true;
            }
        }
        _ => {}
    }
    if spawn {
        spawn_gemini(game);
    }
    if end {
        end_constellation(game);
    }
}

/// Fin de una constelacion: Big_Cloud (evento -> Appear) y velocidad normal.
fn end_constellation(game: &mut BlimpGame) {
    game.lady.l1.play(la::S_L1_BIG_CLOUD);
    game.lady.speed = lady::ORIGINAL_SPEED;
    game.lady.sub = 99;
    game.lady.fading = false;
    game.lady.dim_target = 0.0;
    lady::start_constellation_fade(&mut game.lady, 3); // final_fade_cr
}

/// SpawnGemini: punto aleatorio dentro de GeminiSpawnRadius y orbe que gira y dispara.
fn spawn_gemini(game: &mut BlimpGame) {
    let rx = rand_range(&mut game.rng, -1.0, 1.0);
    let ry = rand_range(&mut game.rng, -1.0, 1.0);
    let len = crate::math::sqrtf(rx * rx + ry * ry).max(0.0001);
    let dist = GEMINI_SPAWN_RADIUS * rand_range(&mut game.rng, 0.0, 1.0);
    let x = GEMINI_SPAWN.0 + (rx / len) * dist;
    let y = GEMINI_SPAWN.1 + (ry / len) * dist;
    let up = rand_int(&mut game.rng, 0, 2) == 0;
    let dir = if rand_bool(&mut game.rng) { 360.0 } else { -360.0 };
    let mut anim = crate::animctl::Animator::new(&super::anim_gemini_gen::TABLE);
    super::anim_gemini_gen::init_params(&mut anim);
    game.gemini = Some(GeminiSphere {
        anim,
        l1: crate::animctl::Animator::new(&super::anim_gemini_gen::TABLE_L1),
        x,
        y,
        rot: 0.0,
        dir,
        pct: 0.0,
        t: 0.0,
        bullet_cd: 0.0,
        up,
        attacking: false,
        small_t: 0.0,
        leave: false,
    });
    game.sfx |= SFX_WHEEL_START;
}

/// shoot_cr: espera 0.5, Shoot_Start, proyectil "HA", 0.7 s + hesitacion, vuelve a Idle.
pub fn shoot_update(game: &mut BlimpGame, dt: f32) {
    let hesitate = sp(game).shoot.hesitate_after_attack_range;
    let mut fire = false;
    let l = &mut game.lady;
    match l.sub {
        0 => {
            l.timer += dt;
            if l.timer >= 0.5 {
                game.sfx |= SFX_FIRE;
                l.anim.play(la::S_SHOOT_START);
                l.sub = 1;
                l.timer = 0.0;
            }
        }
        1 => {
            if l.anim.state == la::S_SHOOT_END {
                fire = true;
                l.timer = 0.0;
                l.sub = 2;
            }
        }
        2 => {
            l.timer += dt;
            if l.timer >= 0.7 {
                let d = rand_range(&mut game.rng, hesitate.0, hesitate.1);
                l.timer = d;
                l.sub = 3;
            }
        }
        _ => {
            l.timer -= dt;
            if l.timer <= 0.0 {
                l.state = S_IDLE;
                l.sub = 0;
                l.pattern_ready = true;
            }
        }
    }
    if fire {
        shots::spawn_ha(game);
    }
}

/// tornado_cr: para, invoca el tornado, Tornado_Start/Hold, espera y vuelve a Idle.
pub fn tornado_update(game: &mut BlimpGame, dt: f32) {
    let p = sp(game).tornado;
    let mut spawn = false;
    let l = &mut game.lady;
    match l.sub {
        0 => {
            l.timer += dt;
            if l.timer >= 0.2 {
                game.loops &= !SFX_PEDAL_LOOP;
                game.sfx |= SFX_TORNADO;
                spawn = true;
                l.anim.play(la::S_TORNADO_START);
                l.sub = 1;
                l.timer = 0.0;
            }
        }
        1 => {
            if l.anim.state == la::S_TORNADO_HOLD {
                l.timer = 0.0;
                l.sub = 2;
            }
        }
        2 => {
            l.timer += dt;
            if l.timer >= p.loop_duration {
                l.trigger(la::P_FINISHTORNADO);
                l.sub = 3;
            }
        }
        3 => {
            if l.anim.state == la::S_IDLE {
                game.loops |= SFX_PEDAL_LOOP;
                l.moving = true;
                l.timer = 0.0;
                l.sub = 4;
            }
        }
        _ => {
            l.timer += dt;
            if l.timer >= p.hesitate_after_attack {
                l.state = S_IDLE;
                l.sub = 0;
                l.pattern_ready = true;
            }
        }
    }
    if spawn {
        shots::spawn_tornado(game);
    }
}

/// FireArrowsStars (evento de Sagittarius_Attack): 3 flechas teledirigidas + flecha grande.
pub fn fire_arrows_stars(game: &mut BlimpGame) {
    let p = sp(game).sagittarius;
    let (ax, ay) = (game.lady.x + ARROW_STAR_ROOT.0, game.lady.y + ARROW_STAR_ROOT.1);
    for i in 0..3 {
        let t = i as f32 / 2.0;
        let spread = p.homing_spread_angle.0 + (p.homing_spread_angle.1 - p.homing_spread_angle.0) * t;
        let angle = 180.0 + spread - p.homing_spread_angle.1 * 0.5;
        let death = rand_range(&mut game.rng, p.homing_duration_range.0, p.homing_duration_range.1);
        shots::spawn_arrow(game, ax, ay, angle, p.arrow_initial_speed, p.arrow_hp as f32, death, p.homing_speed);
    }
    let (mx, my) = (game.lady.x + ARROW_ROOT.0, game.lady.y + ARROW_ROOT.1);
    shots::spawn_main_arrow(game, mx, my, p.arrow_initial_speed);
    game.sfx |= SFX_SAG_ATTACK;
}
