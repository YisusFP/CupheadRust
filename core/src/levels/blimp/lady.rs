//! FlyingBlimpLevelBlimpLady: intro, vuelo en bucle (PathMovement), dash/summon y aparicion
//! de nuevo tras una constelacion. Los ataques de cada constelacion viven en attacks.rs.
use super::anim_lady_gen as la;
use super::attacks;
use super::consts::*;
use super::props;
use super::state::*;
use crate::levels::rand::{rand_bool, rand_range};
use crate::math::{cosf, sinf};

/// properties.CurrentState.move.pathSpeed al empezar la pelea (estado Main).
pub const ORIGINAL_SPEED: f32 = 5.0;

/// LevelInit: `moving = true` y arranca `intro_cr`.
pub fn start(game: &mut BlimpGame) {
    let l = &mut game.lady;
    l.anim.play(la::S_INTRO_START);
    l.state = S_INTRO;
    l.sub = 0;
    l.timer = 0.0;
    l.speed = 0.0;
    l.moving = true;
    game.sfx |= SFX_INTRO;
}

fn reset_pivot(l: &mut Lady, x: f32, y: f32) {
    l.pivot_x = x;
    l.pivot_y = y;
    l.y = y + LADY_LOOP_SIZE;
}

/// Un frame de la jefa: animadores, corrutina activa, PathMovement y efectos.
pub fn update(game: &mut BlimpGame, dt: f32) {
    step_animators(game, dt);
    match game.lady.state {
        S_INTRO => intro(game, dt),
        S_DASH => dash(game, dt),
        S_SHOOT => attacks::shoot_update(game, dt),
        S_TORNADO => attacks::tornado_update(game, dt),
        S_TAURUS => attacks::taurus_update(game, dt),
        S_SAGITTARIUS => attacks::sagittarius_update(game, dt),
        S_GEMINI => attacks::gemini_update(game, dt),
        S_APPEAR => appear(game, dt),
        _ => {}
    }
    paths_and_fx(game, dt);
}

/// Avanza los 5 Animator (cuerpo + 3 capas + constelacion) y despacha sus eventos.
fn step_animators(game: &mut BlimpGame, dt: f32) {
    let ev = game.lady.anim.step(&la::TABLE, dt);
    let ev1 = game.lady.l1.step(&la::TABLE_L1, dt);
    game.lady.l2.step(&la::TABLE_L2, dt);
    game.lady.l3.step(&la::TABLE_L3, dt);
    game.lady.cst.step(&super::anim_const_gen::TABLE, dt);
    if ev & (1 << la::EV_STARTSMOKE) != 0 {
        game.lady.l1.play(la::S_L1_DASH_SMOKE);
        game.lady.dash_explosions = true;
        game.lady.expl_t = 0.0;
    }
    if ev & (1 << la::EV_MOVETORNADO) != 0 {
        game.tornado.moving = true;
    }
    if ev & (1 << la::EV_TAURUSIDLESFX) != 0 {
        game.sfx |= SFX_TAURUS_IDLE;
    }
    if ev & (1 << la::EV_FIREARROWSSTARS) != 0 {
        attacks::fire_arrows_stars(game);
    }
    if ev & (1 << la::EV_SAGATTACKSFX) != 0 {
        game.sfx |= SFX_SAG_ATTACK;
    }
    if (ev | ev1) & (1 << la::EV_SELECT_CONSTELLATION_CR) != 0 {
        attacks::select_constellation(game);
    }
}

fn intro(game: &mut BlimpGame, dt: f32) {
    let mut play_pedal = false;
    let mut done = false;
    {
        let l = &mut game.lady;
        match l.sub {
            0 => {
                // intro_cr: WaitForAnimationToEnd(Intro_End) -> el Animator ya esta en Idle
                if l.anim.state == la::S_IDLE {
                    l.sub = 1;
                    play_pedal = true;
                    // move_cr: angle = Rand.Bool() ? 2 PI : 0 (con 2 PI el primer paso invierte el bucle)
                    l.angle = if rand_bool(&mut game.rng) { core::f32::consts::TAU } else { 0.0 };
                }
            }
            1 => {
                // while (movementSpeed < originalSpeed) movementSpeed += 0.2f; (por frame)
                if l.speed < ORIGINAL_SPEED {
                    l.speed += 0.2;
                } else {
                    let delay = rand_range(&mut game.rng, 1.3, 3.0); // initalAttackDelayRange (Main)
                    l.timer = delay;
                    l.sub = 2;
                }
            }
            _ => {
                l.timer -= dt;
                if l.timer <= 0.0 {
                    l.state = S_IDLE;
                    l.sub = 0;
                    l.timer = 0.0;
                    done = true;
                }
            }
        }
    }
    if play_pedal {
        game.loops |= SFX_PEDAL_LOOP;
    }
    if done {
        game.lady.pattern_ready = true;
    }
}

/// StartDash: el nivel llama aqui cuando toca un patron Dash (Taurus/Sagitario/Geminis).
pub fn start_dash(game: &mut BlimpGame, constellation: u8) {
    let l = &mut game.lady;
    l.constellation = constellation;
    l.state = S_DASH;
    l.sub = 0;
    l.timer = 0.0;
    l.timer2 = 0.0;
    l.moving = false;
    l.summon = true;
    l.small_clouds = true;
    l.started_clouds = false;
    l.dash_explosions = false;
    l.fading = false;
    l.cloud_t = 0.0;
    game.gemini = None;
}

/// dash_cr: D0.5,1 -> inhala, Dash_Start, hold, exhala, vuela a -1280 y vuelve hasta startPos.
fn dash(game: &mut BlimpGame, dt: f32) {
    let mut stop_pedal = false;
    let mut start_pedal = false;
    {
        let l = &mut game.lady;
        match l.sub {
            0 => {
                l.timer += dt; // patternString "D0.5,1"
                if l.timer >= 0.5 {
                    l.sub = 1;
                    l.timer = 0.0;
                }
            }
            1 => {
                l.timer += dt;
                if l.timer >= 0.1 {
                    stop_pedal = true;
                    game.sfx |= SFX_INHALE;
                    l.anim.play(la::S_DASH_START);
                    l.sub = 2;
                }
            }
            2 => {
                if l.anim.state == la::S_DASH_HOLD {
                    l.sub = 3;
                    l.timer = 0.0;
                }
            }
            3 => {
                l.timer += dt;
                let hold = props::STATES[game.state_index as usize].dash_summon.hold;
                if l.timer >= hold {
                    game.sfx |= SFX_EXHALE;
                    l.anim.set_bool(la::P_DEFLATE, true);
                    l.sub = 4;
                    l.timer = 0.0;
                }
            }
            4 => {
                l.timer += dt;
                if l.timer >= 0.2 {
                    l.fading = true;
                    start_constellation_fade(l, 1);
                    game.sfx |= SFX_CONST_LOOP;
                    let cs = constellation_state(l.constellation);
                    l.cst.play(cs);
                    l.trigger(la::P_MOVE);
                    l.sub = 5;
                }
            }
            5 => {
                l.x -= 2700.0 * dt; // dashSpeed
                if l.x <= -1280.0 {
                    l.dash_explosions = false;
                    l.trigger(la::P_TOOFF);
                    l.sub = 6;
                    l.timer = 0.0;
                }
            }
            6 => {
                l.timer += dt;
                let reeentry = props::STATES[game.state_index as usize].dash_summon.reeentry_delay;
                if l.timer >= reeentry {
                    l.trigger(la::P_STARTSUMMON);
                    game.sfx |= SFX_CONST_TRANSFORM;
                    start_pedal = true;
                    let mut end_x = LADY_START.0;
                    if l.constellation == C_GEMINI {
                        end_x += 100.0; // endPos.x = startPos.x + 100
                        reset_pivot(l, end_x, LADY_START.1);
                    }
                    l.end_x = end_x;
                    l.y = LADY_START.1;
                    l.sub = 7;
                    l.started_clouds = false;
                }
            }
            7 => {
                if !l.started_clouds && l.x >= TRANSFORMATION_X {
                    l.fading = false;
                    start_constellation_fade(l, 2);
                    game.sfx |= SFX_CONST_END;
                    l.started_clouds = true;
                }
                let summon_speed = props::STATES[game.state_index as usize].dash_summon.summon_speed;
                if l.x < l.end_x {
                    l.x = (l.x + summon_speed * dt).min(l.end_x);
                }
                if l.x >= l.end_x {
                    l.summon = props::STATES[game.state_index as usize].name != props::States::Generic;
                    stop_pedal = true;
                    l.l1.play(la::S_L1_BIG_CLOUD);
                    l.small_clouds = false;
                    l.anim.set_bool(la::P_DEFLATE, false);
                    l.sub = 8;
                }
            }
            _ => {}
        }
    }
    if stop_pedal {
        game.loops &= !SFX_PEDAL_LOOP;
    }
    if start_pedal {
        game.loops |= SFX_PEDAL_LOOP;
    }
}

/// Aparicion de la jefa tras una constelacion: Appear, pedal, summonHesitate y vuelve a Idle.
fn appear(game: &mut BlimpGame, dt: f32) {
    let mut pedal = false;
    let mut idle = false;
    {
        let l = &mut game.lady;
        match l.sub {
            10 => {
                if l.anim.state == la::S_IDLE {
                    l.moving = true;
                    pedal = true;
                    l.timer = props::STATES[game.state_index as usize].dash_summon.summon_hesitate;
                    l.sub = 11;
                }
            }
            _ => {
                l.timer -= dt;
                if l.timer <= 0.0 {
                    l.state = S_IDLE;
                    l.sub = 0;
                    l.pattern_ready = true;
                    idle = true;
                }
            }
        }
    }
    if pedal || idle {
        game.loops |= SFX_PEDAL_LOOP;
    }
}

/// Arranca fade_constellation_cr(true/false) (1/2) o final_fade_cr (3).
pub fn start_constellation_fade(l: &mut Lady, mode: u8) {
    l.cst_mode = mode;
    l.cst_fade_t = 0.0;
}

/// fade_constellation_cr y final_fade_cr: alfa del ConstellationHandler y del BlackDim (0.5 s).
fn constellation_fade(l: &mut Lady, dt: f32) {
    const FADE: f32 = 0.5;
    const BLACK_MAX: f32 = 0.25;
    const BLACK_MID: f32 = 0.13;
    let t = l.cst_fade_t;
    let done = t >= FADE;
    match l.cst_mode {
        1 => {
            l.const_alpha = if done { 1.0 } else { t / FADE };
            l.dim = if done { BLACK_MAX } else { t / 3.0 };
        }
        2 => {
            l.const_alpha = if done { 0.0 } else { 1.0 - t / FADE };
            l.dim = if done { BLACK_MID } else { BLACK_MAX - t / 3.0 };
        }
        3 => {
            l.dim = if done { 0.0 } else { (BLACK_MID - t / 3.0).max(0.0) };
            if done {
                l.const_alpha = 0.0;
            }
        }
        _ => return,
    }
    if done {
        l.cst_mode = 0;
    } else {
        l.cst_fade_t += dt;
    }
}

/// PathMovement + nubes del dash + explosiones.
fn paths_and_fx(game: &mut BlimpGame, dt: f32) {
    constellation_fade(&mut game.lady, dt);
    {
        let l = &mut game.lady;
        if l.moving {
            l.angle += l.speed * dt;
            if l.angle > core::f32::consts::TAU {
                l.invert = !l.invert;
                l.angle -= core::f32::consts::TAU;
            }
            if l.angle < 0.0 {
                l.angle += core::f32::consts::TAU;
            }
            let (bx, by, sign) = if l.invert {
                (l.pivot_x, l.pivot_y + 2.0 * LADY_LOOP_SIZE, -1.0)
            } else {
                (l.pivot_x, l.pivot_y, 1.0)
            };
            l.x = bx + (-sinf(l.angle)) * LADY_LOOP_SIZE;
            l.y = by + cosf(l.angle) * sign * LADY_LOOP_SIZE;
        }
    }
    if game.lady.small_clouds {
        game.lady.cloud_t -= dt;
        while game.lady.cloud_t <= 0.0 {
            game.lady.cloud_t += 0.05;
            spawn_cloud(game, false);
        }
    }
    if game.lady.dash_explosions {
        game.lady.expl_t -= dt;
        while game.lady.expl_t <= 0.0 {
            game.lady.expl_t += 0.2;
            spawn_cloud(game, true);
        }
    }
    for c in &mut game.clouds {
        c.t += dt;
    }
}

/// Instantiate(cloudEffect) en GetRandomPoint(): centro + direccion aleatoria * radio * rand * 2.
fn spawn_cloud(game: &mut BlimpGame, explosion: bool) {
    let rx = rand_range(&mut game.rng, -1.0, 1.0);
    let ry = rand_range(&mut game.rng, -1.0, 1.0);
    let len = crate::math::sqrtf(rx * rx + ry * ry).max(0.0001);
    let dist = DASH_EXPL_RADIUS * rand_range(&mut game.rng, 0.0, 1.0) * 2.0;
    let x = game.lady.x + (rx / len) * dist;
    let y = game.lady.y + (ry / len) * dist;
    let variant = crate::levels::rand::rand_int(&mut game.rng, 0, 3) as u8;
    let _flip = rand_bool(&mut game.rng);
    for c in &mut game.clouds {
        if c.t >= 2.0 {
            *c = Cloud { x, y, vx: 0.0, vy: 0.0, t: 0.0, kind: if explosion { 1 } else { 2 + variant } };
            return;
        }
    }
}

/// StartDeath (die_cr): trigger Death y collider fuera.
pub fn start_death(game: &mut BlimpGame) {
    let l = &mut game.lady;
    l.state = S_DEATH;
    l.moving = false;
    l.dash_explosions = false;
    l.small_clouds = false;
    l.trigger(la::P_DEATH);
    game.loops = 0;
}

fn constellation_state(c: u8) -> u8 {
    match c {
        C_SAGITTARIUS => super::anim_const_gen::S_SAGITTARIUS,
        C_GEMINI => super::anim_const_gen::S_GEMINI,
        _ => super::anim_const_gen::S_TAURUS,
    }
}
