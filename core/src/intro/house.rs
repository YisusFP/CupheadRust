// Extraido de intro/mod.rs (sin cambios de logica).
use super::*;

// =========================================================================
// ELDER KETTLE'S HOUSE (scene_level_house_elder_kettle.unity)
// =========================================================================

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn house_init(state: *mut HouseState, seed: u32, spawn_mode: u8) {
    if state.is_null() {
        return;
    }
    let (sx, first_visit) = match spawn_mode {
        1 => (-60.0, false),               // regreso desde Tutorial (frente a la mesa)
        2 => (-520.0, false),              // entrando desde Inkwell Isle 1 (junto a la puerta)
        _ => (HOUSE_SPAWN_SINGLE_X, true), // inicio de partida nueva (playerOneSingle = -460, -239)
    };
    let mut init = HouseState {
        player: init_player(sx, HOUSE_GROUND_Y, seed),
        bullets: [empty_bullet(); MAX_INTRO_BULLETS],
        ex_bullets: [empty_ex(); MAX_INTRO_EX],
        vfx: [empty_vfx(); MAX_INTRO_VFX],
        ek_anim_time: 0.0,
        notes_anim_time: 0.0,
        dialogue_active: first_visit,
        dialogue_page: 0,
        prompt: HOUSE_PROMPT_NONE,
        action: HOUSE_ACT_NONE,
        can_shoot: !first_visit,
        house_sfx: 0,
        _h0: if first_visit { 0 } else { 1 }, // 0 = dialogo inicial (11), 1 = post-tutorial (3)
        _h1: if first_visit { 1 } else { 0 }, // 1 = espera 0.5s, 2 = camina hasta Elder Kettle, 0 = dialogo
    };
    init.player.facing = 1;
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn house_update(state: *mut HouseState, input: *const InputState, interact_pressed: bool, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let s = unsafe { &mut *state };
    let inp = unsafe { &*input };

    s.action = HOUSE_ACT_NONE;
    s.house_sfx = 0;
    s.ek_anim_time += dt;
    s.notes_anim_time += dt;

    let confirm = interact_pressed || inp.jump_pressed;

    // Mientras Elder Kettle habla, Cuphead escucha y [Z]/Enter avanza las paginas del dialogo
    if s.dialogue_active {
        const HOUSE_DIALOGUE_X: f32 = 217.8;
        if s._h1 == 1 {
            s.player.sfx_flags = 0;
            s.player.is_shooting = false;
            s.player.world_time += dt;
            set_anim(&mut s.player, 0, dt);
            update_vfx(&mut s.vfx, dt, false);
            if s.ek_anim_time >= 0.5 {
                s._h1 = 2;
            }
            return;
        }
        if s._h1 == 2 {
            let walk_inp = InputState {
                move_x: 1,
                jump_pressed: false,
                jump_held: false,
                dash_pressed: false,
                move_y: 0,
                lock_held: false,
                shoot_held: false,
                ex_pressed: false,
                dash_held: false,
            };
            step_platform_player(
                &mut s.player,
                &mut s.bullets,
                &mut s.ex_bullets,
                &mut s.vfx,
                &walk_inp,
                dt,
                HOUSE_GROUND_Y,
                HOUSE_MIN_X,
                HOUSE_MAX_X,
                &[],
                &[],
                false,
            );
            if s.player.x >= HOUSE_DIALOGUE_X {
                s.player.x = HOUSE_DIALOGUE_X;
                s.player.facing = 1;
                s.player.sfx_flags = 0;
                s.player.is_shooting = false;
                set_anim(&mut s.player, 0, 0.0);
                s._h1 = 0;
                s.house_sfx |= HOUSE_SFX_TALK;
            }
            return;
        }
        s.player.sfx_flags = 0;
        s.player.is_shooting = false;
        s.player.world_time += dt;
        set_anim(&mut s.player, 0, dt);
        update_vfx(&mut s.vfx, dt, false);
        let max_pages = if s._h0 == 0 { HOUSE_DLG_INITIAL_PAGES } else { HOUSE_DLG_POST_PAGES };
        if confirm {
            if s.dialogue_page + 1 < max_pages {
                s.dialogue_page += 1;
                s.house_sfx |= HOUSE_SFX_TALK;
                if s._h0 == 0 && s.dialogue_page == HOUSE_DLG_POTION_PAGE && !s.can_shoot {
                    s.can_shoot = true;
                    s.house_sfx |= HOUSE_SFX_POTION;
                    spawn_vfx(&mut s.vfx, VFX_EX_CHARGE, s.player.x, s.player.y + 65.0, s.player.facing);
                }
            } else {
                s.dialogue_active = false;
                s.dialogue_page = 0;
            }
        }
        return;
    }

    // Zonas interactivas exactas de scene_level_house_elder_kettle.unity
    let px = s.player.x;
    s.prompt = if (px - (-603.4)).abs() <= 100.0 {
        HOUSE_PROMPT_EXIT
    } else if s.can_shoot && (px - (-60.0)).abs() <= 90.0 {
        HOUSE_PROMPT_TUTORIAL
    } else if (px - 432.4).abs() <= 115.0 {
        HOUSE_PROMPT_TALK
    } else {
        HOUSE_PROMPT_NONE
    };

    if s.prompt != HOUSE_PROMPT_NONE && s.player.grounded && confirm {
        match s.prompt {
            // AbstractLevelInteractiveEntity escucha Accept (boton 13), no Jump: con la misma tecla el motor del
            // jugador tambien salta en ese FixedUpdate (Steam house 194732 f1364: salta en la puerta y sale).
            HOUSE_PROMPT_EXIT => s.action = HOUSE_ACT_EXIT_WORLDMAP,
            HOUSE_PROMPT_TUTORIAL => s.action = HOUSE_ACT_ENTER_TUTORIAL,
            HOUSE_PROMPT_TALK => {
                s.player.sfx_flags = 0;
                s.player.is_shooting = false;
                s.dialogue_active = true;
                s.dialogue_page = 0;
                s._h0 = if s.can_shoot { 1 } else { 0 };
                s.house_sfx |= HOUSE_SFX_TALK;
                s.player.facing = 1;
                return;
            }
            _ => {}
        }
    }

    step_platform_player(
        &mut s.player,
        &mut s.bullets,
        &mut s.ex_bullets,
        &mut s.vfx,
        inp,
        dt,
        HOUSE_GROUND_Y,
        HOUSE_MIN_X,
        HOUSE_MAX_X,
        &[],
        &[],
        s.can_shoot,
    );
    step_projectiles(&mut s.bullets, &mut s.ex_bullets, dt, HOUSE_MIN_X, HOUSE_MAX_X);
}
