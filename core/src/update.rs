// Extraido de lib.rs (sin cambios de logica).
use super::*;

fn step_potato_intro_anim(state: &mut GameState, prev_t: f32, cur_t: f32, dt: f32) {
    if cur_t < INTRO_POTATO_SPAWN {
        return;
    }
    if prev_t < INTRO_POTATO_SPAWN {
        state.sfx_flags |= SFX_POTATO_GROUND;
        state.enemy.anim_id = 4;
        state.enemy.anim_time = cur_t - INTRO_POTATO_SPAWN;
    } else {
        state.enemy.anim_time += dt;
    }
    // anim_level_veggies_potato_in.anim dura 1.3333s (0.875s de tierra + 0.4583s saliendo)
    if state.enemy.anim_id == 4 && state.enemy.anim_time >= (4.0 / 3.0) {
        state.enemy.anim_id = 0;
        state.enemy.anim_time = 0.0;
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_update(state: *mut GameState, input: *const InputState, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let state = unsafe { &mut *state };
    let blimp = state.level_id == LEVEL_BLIMP;
    if blimp {
        levels::blimp::begin_frame(state);
    }
    update_frame(state, unsafe { &*input }, dt.min(0.1));
    if blimp {
        levels::blimp::end_frame(state, dt.min(0.1));
    }
}

fn update_frame(state: &mut GameState, raw_in: &InputState, dt: f32) {
    let sanitized_input =
        InputState { move_x: raw_in.move_x.clamp(-1, 1), move_y: raw_in.move_y.clamp(-1, 1), ..*raw_in };

    state.sfx_flags = 0;
    state.veggies.onion_drops = 0;
    state.devil.sfx_flags = 0;
    state.devil.sfx_p3_flags = 0;
    state.slime.sfx_flags = 0;

    // Secuencia de inicio de pelea (Level.startBattle_cr):
    // En t=0..0.65s Cuphead espera en Idle; a t=0.4s habla el locutor y tiembla la tierra de la Papa;
    // en t=0.65s Cuphead hace su intro; a 1.9s sale "READY?" y a 2.8167s ("WALLOP!") se libera.
    if state.intro_state == INTRO_STATE_BATTLE {
        let prev_intro = state.intro_timer;
        state.intro_timer += dt;
        state.world_time += dt;
        if state.world_time >= 3600.0 {
            state.world_time -= 3600.0;
        }
        const PLAYER_INTRO_DELAY: f32 = 0.65;
        // En The Devil PlayIntro usa Intro_Scared (LevelPlayerAnimationController.PlayIntro).
        let devil = state.level_id == LEVEL_DEVIL;
        let (intro_anim, intro_len) = if devil {
            (levels::devil::PLAYER_ANIM_SCARED, levels::devil::PLAYER_SCARED_LEN)
        } else {
            (40, 28.0 / 24.0)
        };
        #[allow(non_snake_case)]
        let PLAYER_INTRO_LEN = intro_len;
        if devil && prev_intro < PLAYER_INTRO_DELAY && state.intro_timer >= PLAYER_INTRO_DELAY {
            state.devil.sfx_flags |= DEVIL_SFX_PLAYER_SCARED;
        }
        if state.intro_timer < PLAYER_INTRO_DELAY {
            state.anim_id = 0;
            state.anim_time = state.intro_timer;
        } else if state.intro_timer < PLAYER_INTRO_DELAY + PLAYER_INTRO_LEN {
            state.anim_id = intro_anim;
            state.anim_time = state.intro_timer - PLAYER_INTRO_DELAY;
        } else {
            state.anim_id = 0;
            state.anim_time = state.intro_timer - (PLAYER_INTRO_DELAY + PLAYER_INTRO_LEN);
        }
        if state.level_id == LEVEL_DEVIL {
            levels::devil::step_devil_intro(state, prev_intro, state.intro_timer, dt);
        } else if state.level_id == LEVEL_SLIME {
            // El Animator ya corre Intro -> Intro_Loop durante las tarjetas;
            // el salto se encola hasta el inicio del nivel (WALLOP!).
            levels::slime::update_battle_intro(state, dt);
        } else if let Some(h) = levels::hooks(state.level_id) {
            // OnIntroEvent del nivel (ranas: Intro de la alta y, 1 s despues, de la baja)
            (h.update_intro)(state, dt);
        } else {
            step_potato_intro_anim(state, prev_intro, state.intro_timer, dt);
        }
        vfx::update_camera(state, dt);
        if state.intro_timer >= INTRO_CARD_START + INTRO_READY_LEN {
            state.intro_state = INTRO_STATE_SPAWN;
            state.intro_timer = 0.0;
            state.fight_time = 0.0;
        }
        return;
    }

    // KO: LevelEnd.win_cr pausa el juego mientras corre la tarjeta (1.125s) y luego sigue
    // contando hasta completar explosiones (2.3s) y el fade a WinScreen (3.0s).
    if state.level_won {
        let was_paused = state.win_timer < WIN_KO_LEN;
        state.win_timer += dt;
        if was_paused {
            return;
        }
    }

    // PlaneSuperBomb.StartSuper: PauseManager.Pause hasta EndIntroAnimation (solo anima el super).
    if state.level_id == LEVEL_BLIMP && levels::blimp::super_paused(state) {
        levels::blimp::step_super_paused(state, dt);
        return;
    }

    if state.hitstop_timer > 0.0 {
        state.hitstop_timer -= dt;
        state.buffer_timer += dt;
        vfx::update_parry_hitstop(state, dt);
        if state.hitstop_timer < INPUT_BUFFER_TIME {
            player::buffer_inputs(state, &sanitized_input);
        }
        return;
    }

    state.world_time += dt;
    if state.world_time >= 3600.0 {
        state.world_time -= 3600.0;
    }
    if state.hp > 0 && !state.level_won {
        state.fight_time += dt;
    }

    weapons::update_player_bullets(state, dt);
    weapons::update_ex_bullets(state, dt);
    if state.level_id == LEVEL_DEVIL && state.devil.underground && !state.level_won {
        levels::devil::step_devil_platforms(state, dt);
    }
    player::update_player(state, &sanitized_input, dt);
    if state.level_id == LEVEL_BLIMP && levels::blimp::super_paused(state) {
        // El super empezo en este FixedUpdate: el resto del cuadro ya corre en pausa.
        levels::blimp::step_super_paused(state, dt);
        return;
    }
    if state.intro_state == INTRO_STATE_SPAWN {
        if state.level_id == LEVEL_DEVIL {
            levels::devil::step_devil_intro(state, 1.0, 1.0 + dt, dt);
        } else if state.level_id == LEVEL_SLIME {
            // El Animator no se pausa en la fase de aparicion: sigue Intro -> Intro_Loop
            // y el trigger Jump de OnLevelStart arranca el ciclo en cuanto termina.
            levels::slime::update(state, dt);
        } else if let Some(h) = levels::hooks(state.level_id) {
            (h.update_intro)(state, dt);
        } else {
            step_potato_intro_anim(state, INTRO_POTATO_SPAWN, INTRO_POTATO_SPAWN + dt, dt);
        }
        combat::update_combat(state, dt);
        state.intro_timer += dt;
        if state.intro_timer >= INTRO_SPAWN_DELAY {
            state.intro_state = INTRO_STATE_FIGHT;
            state.intro_timer = 0.0;
            state.enemy.anim_id = 0;
            state.enemy.anim_time = 0.0;
            state.enemy_fire_timer = 0.0;
        }
    } else {
        match state.level_id {
            LEVEL_DEVIL => levels::devil::update_ai(state, dt),
            LEVEL_SLIME => levels::slime::update(state, dt),
            id => match levels::hooks(id) {
                Some(h) => (h.update)(state, dt),
                None => levels::veggies::update_ai(state, dt),
            },
        }
        combat::update_combat(state, dt);
    }
    vfx::update_camera(state, dt);
    vfx::update_shake(state, dt);
    vfx::update_vfx(state, dt);
}
