//! Avion del jugador en Hilda Berg: dano recibido, vida de depuracion y paso del PlanePlayer.
use super::*;

/// PlayerDamageReceiver del avion: -1 HP, 2 s de invulnerabilidad y empujon a la izquierda.
pub(super) fn damage_player(state: &mut GameState) {
    let (hit, dead, hp) = {
        let g = game(state);
        let hit = g.plane.hit();
        (hit, g.plane.dead(), g.plane.status.health)
    };
    if !hit {
        return;
    }
    // El sonido (player_plane_hit + crack) lo deja PlanePlayer::hit en `plane.sfx`.
    crate::vfx::trigger_shake(state, 20.0, 0.60);
    state.hp = hp;
    if dead {
        state.hp = 0;
        state.sfx_flags |= crate::types::SFX_PLAYER_DEATH;
        state.death_timer = 0.0;
        state.death_progress = death_progress(state);
    }
}

/// Solo para depuracion (saltar a una fase): fija la vida actual del jefe.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn blimp_debug_set_hp(state: *mut GameState, hp: f32) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if s.level_id == LEVEL_BLIMP && hp.is_finite() {
        game(s).hp = hp.max(0.0);
    }
}

/// Proyectiles EX vivos (peashot EX + bombas EX), para sacudir la camara al crearlos.
pub(super) fn count_ex(a: &crate::plane::projectiles::Arsenal) -> usize {
    a.ex.iter().filter(|e| e.active).count() + a.bex.iter().filter(|b| b.active && b.needs_target).count()
}

/// Player::update para el nivel de avion (llamado desde player::update_player).
pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    // update_frame mantiene la pausa de la tarjeta KO. Despues se puede volar sin atacar.
    let flying = state.intro_state == INTRO_STATE_FIGHT && state.hp > 0;
    let fighting = flying && !state.level_won;
    let (mx, my) = if flying { (input.move_x, input.move_y) } else { (0, 0) };
    let mut right = PLANE_BOUNDS.1;
    // MoonLady.intro_cr: Level.Current.SetBounds(Right - 250) recien despues de WaitForAnimationToEnd("Morph_End").
    if game_ref(state).moon_started && game_ref(state).moon.state >= 2 {
        right = PLAYER_RIGHT_LOCK;
    }
    let bounds =
        crate::plane::PlaneBounds { left: PLANE_BOUNDS.0, right, ground: PLANE_BOUNDS.2, ceiling: PLANE_BOUNDS.3 };
    let shoot = fighting && input.shoot_held;
    let switch_pressed = crate::weapons::loadout::take_plane_switch(state);
    let bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    // Dash sostenido = encogerse (lock tambien, como antes); salto = parry.
    let inp = crate::plane::PlaneInput {
        mx,
        my,
        shrink_held: fighting && (input.lock_held || input.dash_held || input.dash_pressed),
        parry_pressed: fighting && input.jump_pressed,
        firing: shoot,
        ex_pressed: fighting && input.ex_pressed,
        switch_pressed: fighting && switch_pressed,
    };
    let (shot, new_ex) = {
        let mut rng = state.rng;
        let mut meter = state.super_meter;
        let g = game(state);
        g.plane.bomb_unlocked = bomb_unlocked;
        let before = count_ex(&g.arsenal);
        let shot = g.plane.step(&inp, &bounds, &mut rng, &mut meter, &mut g.arsenal, dt);
        let new_ex = count_ex(&g.arsenal) > before;
        let changed = g.plane.weapons.changed;
        crate::weapons::loadout::ws(state).plane_changed = changed;
        state.rng = rng;
        state.super_meter = meter;
        (shot, new_ex)
    };
    if new_ex {
        // AbstractPlaneWeapon.fireProjectile(Ex): CupheadLevelCamera.Current.Shake(5, 0.5)
        crate::vfx::trigger_shake(state, 5.0, 0.5);
    }
    if let Some(s) = shot {
        for i in 0..MAX_BULLETS {
            if !state.bullets[i].active {
                state.bullets[i] = Bullet { active: true, x: s.x, y: s.y, vx: s.speed, vy: 0.0 };
                // Variant del Animator: azar solo visual (se toma de vfx_rng para no tocar el del avion).
                let variant = crate::levels::rand::rand_int(&mut state.vfx_rng, 0, 3) as u8;
                game(state).arsenal.pea[i] = crate::plane::projectiles::PeaMeta {
                    start_x: s.x,
                    destroy_distance: s.destroy_distance as u16,
                    shrunk: s.shrunk,
                    variant,
                };
                break;
            }
        }
    }
    let (px, py, dead, inv) = {
        let g = game_ref(state);
        (g.plane.motor.x, g.plane.motor.y, g.plane.dead(), g.plane.invulnerable())
    };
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
