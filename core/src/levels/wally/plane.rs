//! El enganche del avion, igual que en `blimp`: paso del jugador, pausa del super, sonidos y combate.
// sin usar fuera de tests hasta conectar `player/`, `weapons/`, `combat.rs` y `update.rs` (BITACORA_IA.md)
#![allow(dead_code)]
use super::*;
use crate::plane::anim_plane_gen as pa;
use crate::plane::{PlaneInput, SCREEN_BOUNDS};

/// `PlayIntro`: 0.4 + 0.25 s dentro de las tarjetas.
const PLAY_INTRO: f32 = 0.65;
/// `anim_id` de la muerte del avion.
const ANIM_DEAD: u8 = 41;

pub(super) fn step_intro(state: &mut GameState, dt: f32) {
    if state.intro_state != INTRO_STATE_BATTLE {
        return;
    }
    let t = state.intro_timer;
    let g = game(state);
    if g.plane_intro {
        g.plane.anim.step(&pa::TABLE, dt);
    } else if t >= PLAY_INTRO {
        g.plane_intro = true;
        g.plane.anim.play(pa::S_INTRO);
        g.plane.anim.step(&pa::TABLE, t - PLAY_INTRO);
    }
}

fn count_ex(a: &Arsenal) -> usize {
    a.ex.iter().filter(|e| e.active).count() + a.bex.iter().filter(|b| b.active && b.needs_target).count()
}

/// Hitstop: evita que soltar o apretar encoger durante la pausa cuente como flanco (`update.rs`).
pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).plane.sync_shrink_prev(shrink_held);
}

/// `Player::update` del nivel de avion.
pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    let flying = state.intro_state == INTRO_STATE_FIGHT && state.hp > 0;
    let fighting = flying && !state.level_won;
    let switch_pressed = crate::weapons::loadout::take_plane_switch(state);
    let bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    let inp = PlaneInput {
        mx: if flying { input.move_x } else { 0 },
        my: if flying { input.move_y } else { 0 },
        shrink_held: fighting && (input.lock_held || input.dash_held || input.dash_pressed),
        parry_pressed: fighting && input.jump_pressed,
        firing: fighting && input.shoot_held,
        ex_pressed: fighting && input.ex_pressed,
        switch_pressed: fighting && switch_pressed,
    };
    let mut rng = state.rng;
    let mut meter = state.super_meter;
    let g = game(state);
    g.plane.bomb_unlocked = bomb_unlocked;
    let before = count_ex(&g.arsenal);
    let shot = g.plane.step(&inp, &SCREEN_BOUNDS, &mut rng, &mut meter, &mut g.arsenal, dt);
    let new_ex = count_ex(&g.arsenal) > before;
    state.rng = rng;
    state.super_meter = meter;
    if new_ex {
        crate::vfx::trigger_shake(state, 5.0, 0.5);
    }
    if let Some(s) = shot {
        if let Some(i) = state.bullets.iter().position(|b| !b.active) {
            state.bullets[i] = Bullet { active: true, x: s.x, y: s.y, vx: s.speed, vy: 0.0 };
            let variant = rand_int(&mut state.vfx_rng, 0, 3) as u8;
            game(state).arsenal.pea[i] = crate::plane::projectiles::PeaMeta {
                start_x: s.x,
                destroy_distance: s.destroy_distance as u16,
                shrunk: s.shrunk,
                variant,
            };
        }
    }
    let g = game_ref(state);
    let (x, y, dead, inv) = (g.plane.motor.x, g.plane.motor.y, g.plane.dead(), g.plane.invulnerable());
    (state.x, state.y) = (x, y);
    state.invuln_timer = if inv { 1.0 } else { 0.0 };
    state.is_shooting = inp.firing;
    if dead {
        state.death_timer += dt;
        state.anim_id = ANIM_DEAD;
        state.anim_time = state.death_timer;
    }
}

/// Inicio de `game_update`: limpia los sonidos del cuadro anterior.
pub fn begin_frame(state: &mut GameState) {
    game(state).psfx = 0;
}

/// Final de `game_update`: junta los sonidos del avion (tambien en pausa).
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

/// El super tiene el juego pausado.
pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).plane.world_paused()
}

/// Cuadro en pausa por el super: solo corre su Animator.
pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).plane.super_intro_step(dt);
}

fn damage_player(state: &mut GameState) {
    let g = game(state);
    if !g.plane.hit() {
        return;
    }
    let (hp, dead) = (g.plane.status.health, g.plane.dead());
    crate::vfx::trigger_shake(state, 20.0, 0.60);
    state.hp = hp;
    if dead {
        state.hp = 0;
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.death_timer = 0.0;
        state.death_progress = death_progress(state);
    }
}

/// Parry, contacto y super: lo que `combat::update_combat` debe llamar en este nivel.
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
        // los proyectiles mueren al tocar aunque el avion sea invulnerable
        let invulnerable = game_ref(state).plane.invulnerable();
        if game(state).touch_player() && !invulnerable {
            if state.level_won {
                game(state).plane.hit_ending();
            } else if game_ref(state).plane.weapons.in_super {
                game(state).plane.hit();
            } else if !(crate::weapons::loadout::charm(state) == CHARM_SMOKE_DASH && game_ref(state).plane.shrinking) {
                damage_player(state);
            }
        }
    }
    let p = &game_ref(state).plane;
    if p.super_active() || p.weapons.in_super {
        pweapons::super_hits(state);
        game(state).plane.post_step(dt);
    }
}
