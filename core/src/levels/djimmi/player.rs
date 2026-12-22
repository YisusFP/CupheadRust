//! El avion del jugador en el nivel: intro, paso, combate, super y sonidos. Todo lo que `update.rs`,
//! `player/update.rs`, `combat.rs` y `weapons/bullets.rs` deberan llamar (ver BITACORA_IA.md).
use super::consts::*;
use super::state::*;
use super::{game, game_ref, hits, pweapons};
use crate::plane::{PlaneBounds, PlaneInput, SCREEN_BOUNDS, anim_plane_gen as pa};
use crate::types::*;

/// Level.startBattle_cr llama a PlayIntro del avion a los 0.4 + 0.25 s.
pub const PLANE_PLAY_INTRO: f32 = 0.4 + 0.25;

pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state != INTRO_STATE_BATTLE {
        return;
    }
    let t = state.intro_timer;
    let g = game(state);
    if g.intro_played {
        g.plane.anim.step(&pa::TABLE, dt);
    } else if t >= PLANE_PLAY_INTRO {
        g.intro_played = true;
        g.plane.anim.play(pa::S_INTRO);
        g.plane.anim.step(&pa::TABLE, t - PLANE_PLAY_INTRO);
    }
}

/// Bordes del avion: en las columnas entran el techo y el suelo del escenario.
pub fn bounds(g: &DjimmiState) -> PlaneBounds {
    let mut b = SCREEN_BOUNDS;
    if g.stage == Stage::Pillars {
        let k = g.st.min(1.0);
        b.ground += (PILLAR_FLOOR - b.ground) * k;
        b.ceiling += (PILLAR_CEILING - b.ceiling) * k;
    }
    b
}

/// Caja de impacto actual del avion.
pub fn hurtbox(g: &DjimmiState) -> hits::Rect {
    g.plane.hurtbox()
}

/// Player::update del nivel de avion.
pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    let flying = state.intro_state == INTRO_STATE_FIGHT && state.hp > 0;
    let fighting = flying && !state.level_won;
    let (mx, my) = if flying { (input.move_x, input.move_y) } else { (0, 0) };
    let shoot = fighting && input.shoot_held;
    let switch_pressed = crate::weapons::loadout::take_plane_switch(state);
    let bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    let inp = PlaneInput {
        mx,
        my,
        shrink_held: fighting && (input.lock_held || input.dash_held || input.dash_pressed),
        parry_pressed: fighting && input.jump_pressed,
        firing: shoot,
        ex_pressed: fighting && input.ex_pressed,
        switch_pressed: fighting && switch_pressed,
    };
    let mut rng = state.rng;
    let mut meter = state.super_meter;
    let g = game(state);
    g.plane.bomb_unlocked = bomb_unlocked;
    let area = bounds(g);
    let ex_before = count_ex(g);
    let shot = g.plane.step(&inp, &area, &mut rng, &mut meter, &mut g.arsenal, dt);
    let new_ex = count_ex(g) > ex_before;
    state.rng = rng;
    state.super_meter = meter;
    if new_ex {
        crate::vfx::trigger_shake(state, 5.0, 0.5);
    }
    if let Some(s) = shot
        && let Some(i) = (0..MAX_BULLETS).find(|&i| !state.bullets[i].active)
    {
        state.bullets[i] = Bullet { active: true, x: s.x, y: s.y, vx: s.speed, vy: 0.0 };
        let variant = crate::levels::rand::rand_int(&mut state.vfx_rng, 0, 3) as u8;
        game(state).arsenal.pea[i] = crate::plane::projectiles::PeaMeta {
            start_x: s.x,
            destroy_distance: s.destroy_distance as u16,
            shrunk: s.shrunk,
            variant,
        };
    }
    let g = game_ref(state);
    let (px, py, dead, inv) = (g.plane.motor.x, g.plane.motor.y, g.plane.dead(), g.plane.invulnerable());
    state.x = px;
    state.y = py;
    state.invuln_timer = if inv { 1.0 } else { 0.0 };
    state.is_shooting = shoot;
    if dead {
        state.death_timer += dt;
        state.anim_id = 41;
        state.anim_time = state.death_timer;
    }
}

fn count_ex(g: &DjimmiState) -> usize {
    let a = &g.arsenal;
    a.ex.iter().filter(|e| e.active).count() + a.bex.iter().filter(|b| b.active && b.needs_target).count()
}

/// Parry de algun objeto rosa con la ventana del avion abierta.
pub fn try_parry(state: &mut GameState, _cy: f32) -> bool {
    if !game_ref(state).plane.parrying() || !hits::try_parry(game(state)) {
        return false;
    }
    let pl = &mut game(state).plane;
    pl.attack_parry_used = true;
    pl.parry_hit();
    state.parries_count = state.parries_count.saturating_add(1);
    state.hitstop_timer = HITSTOP_TIME;
    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
    true
}

pub fn hits_player(state: &mut GameState, _x: f32, _cy: f32, _hw: f32, _hh: f32) -> bool {
    let g = game_ref(state);
    hits::hits_player(g, hurtbox(g))
}

fn damage_player(state: &mut GameState) {
    let g = game(state);
    let hit = g.plane.hit();
    let (dead, hp) = (g.plane.dead(), g.plane.status.health);
    if !hit {
        return;
    }
    crate::vfx::trigger_shake(state, 20.0, 0.60);
    state.hp = hp;
    if dead {
        state.hp = 0;
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.death_timer = 0.0;
        state.death_progress = super::death_progress(state);
    }
}

/// Parry, contacto y explosion del super (lo que hace `combat.rs` en los niveles de avion).
pub fn combat(state: &mut GameState, dt: f32) {
    if state.hp > 0 && !game_ref(state).plane.paused {
        if !state.level_won
            && !try_parry(state, 0.0)
            && crate::weapons::loadout::charm(state) == CHARM_PARRY_ATTACK
            && !game_ref(state).plane.attack_parry_used
            && game_ref(state).plane.parrying()
            && pweapons::try_whetstone(state)
        {
            let pl = &mut game(state).plane;
            pl.attack_parry_used = true;
            pl.sfx |= crate::plane::sfx::PSFX_PARRY;
            state.hitstop_timer = 0.13875;
        }
        let g = game_ref(state);
        let area = hurtbox(g);
        if !g.plane.invulnerable() && hits::hits_player(g, area) {
            let smoke = crate::weapons::loadout::charm(state) == CHARM_SMOKE_DASH && g.plane.shrinking;
            if state.level_won {
                game(state).plane.hit_ending();
            } else if g.plane.weapons.in_super {
                game(state).plane.hit();
            } else if !smoke {
                damage_player(state);
            }
        }
        hits::contact_deaths(game(state), area);
    }
    let pl = &game_ref(state).plane;
    if pl.super_active() || pl.weapons.in_super {
        pweapons::super_hits(state);
        game(state).plane.post_step(dt);
    }
}

/// El super tiene el juego pausado.
pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).plane.world_paused()
}

pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).plane.super_intro_step(dt);
}

pub fn begin_frame(state: &mut GameState) {
    game(state).psfx = 0;
}

/// Junta los sonidos del avion; parry con la barra llena y carta nueva del HUD (igual que Hilda).
pub fn end_frame(state: &mut GameState, dt: f32) {
    use crate::plane::sfx::*;
    let meter = state.super_meter;
    let g = game(state);
    g.incr_playing = (g.incr_playing - dt).max(0.0);
    let mut s = g.psfx | g.plane.take_sfx();
    if s & PSFX_PARRY_POWER != 0 && meter >= SUPER_METER_MAX {
        s = (s & !PSFX_PARRY_POWER) | PSFX_PARRY_POWER_FULL;
    }
    let cards = (meter / (SUPER_METER_MAX / 5.0)).clamp(0.0, 5.0) as u8;
    if cards > g.meter_cards && g.incr_playing <= 0.0 {
        s |= PSFX_POWER_INCREMENT;
        g.incr_playing = POWER_INCREMENT_LEN;
    }
    g.meter_cards = cards;
    g.psfx = s;
}
