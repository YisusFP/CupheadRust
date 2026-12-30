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
    let plane_boss = matches!(
        state.level_id,
        LEVEL_BLIMP | LEVEL_DJIMMI | LEVEL_WALLY | LEVEL_ROBOT | LEVEL_MERMAID | LEVEL_SHMUP_TUTORIAL
    ) || levels::custom::flying(state)
        || (ISLAS_2_3 && matches!(state.level_id, LEVEL_DICE_HORSE | LEVEL_DICE_MEMORY));
    match state.level_id {
        LEVEL_BLIMP => levels::blimp::begin_frame(state),
        LEVEL_DJIMMI => levels::djimmi::begin_frame(state),
        LEVEL_WALLY => levels::wally::begin_frame(state),
        LEVEL_ROBOT => levels::robot::begin_frame(state),
        LEVEL_MERMAID => levels::mermaid::begin_frame(state),
        LEVEL_DICE_HORSE if ISLAS_2_3 => levels::dice_palace::horse::begin_frame(state),
        LEVEL_DICE_MEMORY if ISLAS_2_3 => levels::dice_palace::memory::begin_frame(state),
        LEVEL_SHMUP_TUTORIAL => levels::shmup_tutorial::begin_frame(state),
        _ if levels::custom::flying(state) => levels::custom::begin_frame(state),
        _ => {}
    }
    let before = (state.x, state.y);
    update_frame(state, unsafe { &*input }, dt.min(0.1));
    if !plane_boss {
        weapons::fx::follow_sparks(state, before);
    }
    let dt_c = dt.min(0.1);
    match state.level_id {
        LEVEL_BLIMP => levels::blimp::end_frame(state, dt_c),
        LEVEL_DJIMMI => levels::djimmi::end_frame(state, dt_c),
        LEVEL_WALLY => levels::wally::end_frame(state, dt_c),
        LEVEL_ROBOT => levels::robot::end_frame(state, dt_c),
        LEVEL_MERMAID => levels::mermaid::end_frame(state, dt_c),
        LEVEL_DICE_HORSE if ISLAS_2_3 => levels::dice_palace::horse::end_frame(state, dt_c),
        LEVEL_DICE_MEMORY if ISLAS_2_3 => levels::dice_palace::memory::end_frame(state, dt_c),
        LEVEL_SHMUP_TUTORIAL => levels::shmup_tutorial::end_frame(state, dt_c),
        _ if levels::custom::flying(state) => levels::custom::end_frame(state, dt_c),
        _ => {}
    }
}

// Level.startPlatforming_cr: espera base + SceneLoader.EndTransitionDelay.
// anim_level_platforming_intro_intro (24 Hz): StartLevel en 4, OnAnimComplete en 27.
const RG_CARD_START: f32 = 0.4 + 0.6;
const RG_READY: f32 = 4.0 / 24.0;
const RG_EPS: f32 = 0.00001; // redondeo al sumar pasos de 1/60

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn platforming_intro_frame(state: *const GameState) -> i32 {
    let Some(s) = (unsafe { state.as_ref() }) else { return -1 };
    if !matches!(s.level_id, LEVEL_FOREST | LEVEL_TREE | LEVEL_CIRCUS | LEVEL_FUNHOUSE | LEVEL_MOUNTAIN | LEVEL_HARBOUR)
    {
        return -1;
    }
    let t = if s.intro_state == INTRO_STATE_BATTLE { s.intro_timer - RG_CARD_START } else { RG_READY + s.fight_time }
        + RG_EPS;
    if (0.0..27.0 / 24.0).contains(&t) { (t * 24.0) as i32 } else { -1 }
}

fn update_frame(state: &mut GameState, raw_in: &InputState, dt: f32) {
    let sanitized_input =
        InputState { move_x: raw_in.move_x.clamp(-1, 1), move_y: raw_in.move_y.clamp(-1, 1), ..*raw_in };

    state.sfx_flags = 0;
    crate::weapons::loadout::ws(state).sfx = 0;
    state.veggies.onion_drops = 0;
    state.devil.sfx_flags = 0;
    state.devil.sfx_p3_flags = 0;
    state.slime.sfx_flags = 0;
    // Estos tres solo se limpiaban al avanzar la pelea: en la tarjeta de K.O. y en las pausas del parry y
    // del super el aviso seguia encendido y el mismo clip se disparaba en cada cuadro.
    match state.level_id {
        LEVEL_BLIMP => levels::blimp::clear_sfx(state),
        LEVEL_FLOWER => levels::flower::clear_sfx(state),
        LEVEL_FROGS => levels::frogs::clear_sfx(state),
        _ => {}
    }
    if state.level_id == LEVEL_FOREST {
        levels::forest::clear_sfx(state);
    }
    if state.level_id == LEVEL_TREE {
        levels::tree::clear_sfx(state);
    }
    if state.level_id == LEVEL_CIRCUS {
        levels::circus::clear_sfx(state);
    }
    if state.level_id == LEVEL_FUNHOUSE {
        levels::funhouse::clear_sfx(state);
    }
    if state.level_id == LEVEL_MOUNTAIN {
        levels::mountain::clear_sfx(state);
    }
    if state.level_id == LEVEL_HARBOUR {
        levels::harbour::clear_sfx(state);
    }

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
        if matches!(
            state.level_id,
            LEVEL_FOREST | LEVEL_TREE | LEVEL_CIRCUS | LEVEL_FUNHOUSE | LEVEL_MOUNTAIN | LEVEL_HARBOUR
        ) {
            // OnPlatformingLevelAwake omite PlayIntro y no hay espera de spawn de jefe.
            state.anim_id = 0;
            state.anim_time = state.intro_timer;
            if let Some(h) = levels::hooks(state.level_id) {
                (h.update_intro)(state, dt);
            }
            vfx::update_camera(state, dt);
            if state.intro_timer + RG_EPS >= RG_CARD_START + RG_READY {
                state.intro_state = INTRO_STATE_FIGHT;
                state.intro_timer = 0.0;
                state.fight_time = 0.0;
            }
            return;
        }
        const PLAYER_INTRO_DELAY: f32 = 0.65;
        // En The Devil PlayIntro usa Intro_Scared (LevelPlayerAnimationController.PlayIntro).
        let devil = state.level_id == LEVEL_DEVIL;
        let (intro_anim, intro_len) = if devil {
            (levels::devil::PLAYER_ANIM_SCARED, levels::devil::PLAYER_SCARED_LEN)
        } else {
            (40, 52.0 / 24.0) // anim_player_intro_cuphead: acaba con el WALLOP! (2.8167 s)
        };
        #[allow(non_snake_case)]
        let PLAYER_INTRO_LEN = intro_len;
        if devil && prev_intro < PLAYER_INTRO_DELAY && state.intro_timer >= PLAYER_INTRO_DELAY {
            state.devil.sfx_flags |= DEVIL_SFX_PLAYER_SCARED;
        }
        if state.intro_timer < PLAYER_INTRO_DELAY {
            state.anim_id = 0;
            state.anim_time = state.intro_timer;
        } else if state.intro_timer < PLAYER_INTRO_DELAY + PLAYER_INTRO_LEN
            && !levels::dice_palace::skips_player_intro(state)
        {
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
        // El tablero del Rey Dado no muestra `READY? WALLOP!`: espera un tiempo fijo.
        let cards_len = if state.level_id == LEVEL_KING_DICE {
            levels::dice_palace::COURT_INTRO
        } else {
            INTRO_CARD_START + INTRO_READY_LEN
        };
        if state.intro_timer >= cards_len {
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
    if state.level_id == LEVEL_DJIMMI && levels::djimmi::super_paused(state) {
        levels::djimmi::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_WALLY && levels::wally::super_paused(state) {
        levels::wally::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_ROBOT && levels::robot::super_paused(state) {
        levels::robot::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_MERMAID && levels::mermaid::super_paused(state) {
        levels::mermaid::step_super_paused(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_HORSE && levels::dice_palace::horse::super_paused(state) {
        levels::dice_palace::horse::step_super_paused(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY && levels::dice_palace::memory::super_paused(state) {
        levels::dice_palace::memory::step_super_paused(state, dt);
        return;
    }
    if levels::custom::super_paused(state) {
        levels::custom::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_SHMUP_TUTORIAL && levels::shmup_tutorial::super_paused(state) {
        levels::shmup_tutorial::step_super_paused(state, dt);
        return;
    }
    // Intro de un Super Art (AbstractPlayerSuper.StartSuper -> PauseManager.Pause): solo anima la carga.
    if weapons::loadout::super_world_paused(state) {
        player::step_super_beam_intro(state, dt);
        return;
    }

    if state.hitstop_timer > 0.0 {
        state.hitstop_timer -= dt;
        state.buffer_timer += dt;
        vfx::update_parry_hitstop(state, dt);
        // El FixedUpdate del motor en la pausa del parry tiene FixedDelta = 0 (Time.timeScale == 0 en la
        // mayoria de cuadros): un salto en Hold (parry forzado por P. Sugar) conserva jumpPower y no se
        // suelta por un jump_held=false pasajero durante hitstop (Steam 150445 f423-f434 y frogs 182857 f4179-f4192).
        if state.jump_holding {
            state.y_norm = JUMP_POWER;
        }
        // AbstractParryEffect.hit_cr llama BufferInputs en los ultimos 0.134 s, menos en el cuadro que ya sale del bucle
        // (pauseTime - t < FixedDelta): esa pulsacion se pierde (Steam: super en veggies 111133 f2283, dash en mouse
        // 222756 f1320). <= 0 es el cuadro que la pausa del port dura de mas.
        let last = state.hitstop_timer > 0.0 && state.hitstop_timer <= dt;
        if state.hitstop_timer < INPUT_BUFFER_TIME && !last {
            player::buffer_inputs(state, &sanitized_input);
        }
        if state.level_id == LEVEL_BLIMP {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::blimp::game(state).plane.sync_shrink_prev(held);
        } else if state.level_id == LEVEL_DJIMMI {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::djimmi::sync_shrink_prev(state, held);
        } else if state.level_id == LEVEL_WALLY {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::wally::sync_shrink_prev(state, held);
        } else if state.level_id == LEVEL_ROBOT {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::robot::sync_shrink_prev(state, held);
        } else if state.level_id == LEVEL_MERMAID {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::mermaid::sync_shrink_prev(state, held);
        } else if ISLAS_2_3 && state.level_id == LEVEL_DICE_HORSE {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::dice_palace::horse::sync_shrink_prev(state, held);
        } else if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::dice_palace::memory::sync_shrink_prev(state, held);
            levels::dice_palace::memory::paused(state, dt);
        } else if state.level_id == LEVEL_SHMUP_TUTORIAL {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::shmup_tutorial::sync_shrink_prev(state, held);
        } else if levels::custom::flying(state) {
            let held = sanitized_input.lock_held || sanitized_input.dash_held || sanitized_input.dash_pressed;
            levels::custom::sync_shrink_prev(state, held);
        }
        if state.level_id == LEVEL_TREE {
            // En la pausa del parry los enemigos no tienen Update (dt 0) y solo avanzan las corrutinas; el arnes da el
            // deltaTime del Update de Steam cuando la pausa acaba entre el FixedUpdate y el Update de ese cuadro.
            levels::tree::enemies::update(state, 0.0);
        }
        if state.level_id == LEVEL_CIRCUS {
            levels::circus::enemies::paused(state);
        }
        return;
    }

    state.world_time += dt;
    if state.world_time >= 3600.0 {
        state.world_time -= 3600.0;
    }
    if state.hp > 0 && !state.level_won {
        state.fight_time += dt;
        if (state.intro_state == INTRO_STATE_FIGHT || state.intro_state == INTRO_STATE_SPAWN)
            && crate::weapons::loadout::charm(state) == CHARM_SUPER_BUILDER
        {
            let w = crate::weapons::loadout::ws(state);
            w.coffee_timer += dt;
            if w.coffee_timer >= 1.0 {
                w.coffee_timer -= 1.0;
                state.super_meter = (state.super_meter + 0.4).min(SUPER_METER_MAX);
            }
        }
    }

    #[cfg(target_os = "psp")]
    let weapon_start = weapons::probe::start(state);
    if !weapons::take_skip_player_shots() {
        weapons::update_player_bullets(state, dt);
        weapons::update_ex_bullets(state, dt);
    }
    if state.level_id == LEVEL_FUNHOUSE {
        levels::funhouse::flush_ex(state); // de cabeza, el EX sale del otro lado
    } else {
        weapons::loadout::flush_pending_ex(state);
    }
    #[cfg(target_os = "psp")]
    weapons::probe::finish(weapon_start);
    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        levels::devil::step_devil_platforms(state, dt);
    }
    if state.level_id == LEVEL_FOREST {
        // Nivel de plataformas: suelo y paredes salen de los raycasts de LevelPlayerMotor.
        let inp = levels::forest::before_player(state, &sanitized_input, dt);
        player::update_player(state, &inp, dt);
        levels::forest::after_player(state);
    } else if state.level_id == LEVEL_TREE {
        let inp = levels::tree::before_player(state, &sanitized_input, dt);
        player::update_player(state, &inp, dt);
        levels::tree::after_player(state);
    } else if state.level_id == LEVEL_CIRCUS {
        let inp = levels::circus::before_player(state, &sanitized_input, dt);
        player::update_player(state, &inp, dt);
        levels::circus::after_player(state);
    } else if state.level_id == LEVEL_FUNHOUSE {
        let inp = levels::funhouse::before_player(state, &sanitized_input, dt);
        player::update_player(state, &inp, dt);
        levels::funhouse::after_player(state);
    } else if state.level_id == LEVEL_MOUNTAIN {
        let inp = levels::mountain::before_player(state, &sanitized_input, dt);
        player::update_player(state, &inp, dt);
        levels::mountain::after_player(state);
    } else if state.level_id == LEVEL_HARBOUR {
        let inp = levels::harbour::before_player(state, &sanitized_input, dt);
        player::update_player(state, &inp, dt);
        levels::harbour::after_player(state);
    } else {
        player::update_player(state, &sanitized_input, dt);
    }
    player::start_super(state, dt);
    if state.level_id == LEVEL_BLIMP && levels::blimp::super_paused(state) {
        // El super empezo en este FixedUpdate: el resto del cuadro ya corre en pausa.
        levels::blimp::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_DJIMMI && levels::djimmi::super_paused(state) {
        levels::djimmi::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_WALLY && levels::wally::super_paused(state) {
        levels::wally::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_ROBOT && levels::robot::super_paused(state) {
        levels::robot::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_MERMAID && levels::mermaid::super_paused(state) {
        levels::mermaid::step_super_paused(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_HORSE && levels::dice_palace::horse::super_paused(state) {
        levels::dice_palace::horse::step_super_paused(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY && levels::dice_palace::memory::super_paused(state) {
        levels::dice_palace::memory::step_super_paused(state, dt);
        return;
    }
    if levels::custom::super_paused(state) {
        levels::custom::step_super_paused(state, dt);
        return;
    }
    if state.level_id == LEVEL_SHMUP_TUTORIAL && levels::shmup_tutorial::super_paused(state) {
        levels::shmup_tutorial::step_super_paused(state, dt);
        return;
    }
    if weapons::loadout::super_world_paused(state) {
        return;
    }
    player::step_supers(state, dt);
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
    player::end_supers(state, dt);
    vfx::update_camera(state, dt);
    vfx::update_shake(state, dt);
    vfx::update_vfx(state, dt);
}
