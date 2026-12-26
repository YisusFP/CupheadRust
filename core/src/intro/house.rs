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
        exit_timer: 0.0,
        dialogue_active: first_visit,
        dialogue_page: 0,
        prompt: HOUSE_PROMPT_NONE,
        action: HOUSE_ACT_NONE,
        can_shoot: !first_visit,
        house_sfx: 0,
        _h0: if first_visit { HOUSE_TALK_INITIAL } else { HOUSE_TALK_POST },
        _h1: if first_visit { HOUSE_STAGE_WAIT } else { HOUSE_STAGE_TALK },
        cam_x: camera_target(sx),
        ek_t: 0.0,
        page_lock: 0.0,
        power_t: -1.0,
        cue_t: 0.0,
        cue: 0,
        ek_clip: HOUSE_EK_IDLE,
        ek_loops: 0,
        ek_flags: 0,
        voice: 0,
        voice_alt: 0,
        walk: 0,
        _h2: 0,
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

    if s._h1 == HOUSE_STAGE_EXIT_RUN {
        step_exit_run(s, dt);
        return;
    }

    let confirm = interact_pressed || inp.jump_pressed;
    step_kettle(s, dt);
    s.cam_x += (camera_target(s.player.x) - s.cam_x) * (dt * 5.0).min(1.0);
    if s.cue != 0 {
        s.cue_t -= dt;
        if s.cue_t <= 1e-4 {
            s.house_sfx |= s.cue;
            if s.cue == HOUSE_SFX_POTION {
                s.power_t = 0.0;
                s.can_shoot = true;
            }
            s.cue = 0;
        }
    } else if s.power_t >= 0.0 {
        s.power_t += dt;
        if s.power_t >= HOUSE_POWER_UP_LEN {
            s.power_t = -1.0;
        }
    }

    if s.dialogue_active && !step_dialogue(s, confirm, dt) {
        return;
    }

    // Zonas interactivas exactas de scene_level_house_elder_kettle.unity
    let (px, py) = (s.player.x, s.player.y);
    s.prompt = if within(px, py, -603.4, -221.0, HOUSE_EXIT_RADIUS) {
        HOUSE_PROMPT_EXIT
    } else if s.can_shoot && within(px, py, -60.0, -221.0, HOUSE_TUTORIAL_RADIUS) {
        HOUSE_PROMPT_TUTORIAL
    } else if within(px, py, 432.4, -190.8, HOUSE_TALK_RADIUS) {
        HOUSE_PROMPT_TALK
    } else {
        HOUSE_PROMPT_NONE
    };

    if s.prompt != HOUSE_PROMPT_NONE && s.player.grounded && s.player.dash_timer <= 0.0 && confirm {
        match s.prompt {
            // AbstractLevelInteractiveEntity escucha Accept (boton 13), no Jump: con la misma tecla el motor del
            // jugador tambien salta en ese FixedUpdate (Steam house 194732 f1364: salta en la puerta y sale).
            HOUSE_PROMPT_EXIT => s._h1 = HOUSE_STAGE_EXIT_RUN,
            HOUSE_PROMPT_TUTORIAL => s.action = HOUSE_ACT_ENTER_TUTORIAL,
            HOUSE_PROMPT_TALK => {
                s.player.sfx_flags = 0;
                s.player.is_shooting = false;
                s.dialogue_active = true;
                s.dialogue_page = 0;
                if s._h0 == HOUSE_TALK_INITIAL && s.can_shoot {
                    s._h0 = HOUSE_TALK_POST;
                }
                start_walk(s);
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

/// HouseLevelExit: el jugador baja al suelo, corre hacia la puerta a 490 px/s y al cumplirse 1 s se pide el mapa.
fn step_exit_run(s: &mut HouseState, dt: f32) {
    let p = &mut s.player;
    p.sfx_flags = 0;
    p.is_shooting = false;
    p.world_time += dt;
    p.y = HOUSE_GROUND_Y;
    p.y_norm = 0.0;
    p.grounded = true;
    p.jump_holding = false;
    p.ducking = false;
    p.locked = false;
    p.facing = -1;
    // Sin limite de sala: sale de cuadro.
    p.x -= MOVE_SPEED * dt;
    set_anim(p, 1, dt);
    s.prompt = HOUSE_PROMPT_NONE;
    update_vfx(&mut s.vfx, dt, false);
    step_projectiles(&mut s.bullets, &mut s.ex_bullets, dt, HOUSE_MIN_X, HOUSE_MAX_X);
    s.exit_timer += dt;
    if s.exit_timer + 1e-4 >= HOUSE_EXIT_RUN_TIME {
        s.action = HOUSE_ACT_EXIT_WORLDMAP;
    }
}

/// Conversacion que toca al hablar otra vez (HouseLevel.Start). La fija quien conoce la partida guardada.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn house_set_talk(state: *mut HouseState, talk: u8) {
    if state.is_null() || talk as usize >= HOUSE_TALK_COUNT {
        return;
    }
    let s = unsafe { &mut *state };
    if !s.dialogue_active {
        s._h0 = talk;
    }
}

fn camera_target(x: f32) -> f32 {
    (x / HOUSE_LEVEL_HALF_W).clamp(-1.0, 1.0) * HOUSE_CAM_SPAN
}

/// LevelPlayerMotor.MoveToX_cr: a paso normal hasta cruzar la marca, venga de donde venga.
fn start_walk(s: &mut HouseState) {
    s._h1 = HOUSE_STAGE_WALK;
    s.walk = if s.player.x < HOUSE_DIALOGUE_X { 1 } else { -1 };
}

const STILL: InputState = InputState {
    move_x: 0,
    jump_pressed: false,
    jump_held: false,
    dash_pressed: false,
    move_y: 0,
    lock_held: false,
    shoot_held: false,
    ex_pressed: false,
    dash_held: false,
};

/// La charla de la tetera. Devuelve true en el cuadro en que termina: el jugador ya vuelve a mandar en ese mismo
/// cuadro (Steam 205615 f680: el boton que cierra la ultima pagina tambien salta).
fn step_dialogue(s: &mut HouseState, confirm: bool, dt: f32) -> bool {
    s.prompt = HOUSE_PROMPT_NONE;
    match s._h1 {
        HOUSE_STAGE_WAIT => {
            stand(s, dt);
            if s.ek_anim_time + 1e-4 >= HOUSE_WALK_DELAY {
                start_walk(s);
            }
        }
        HOUSE_STAGE_WALK => {
            let inp = InputState { move_x: s.walk, ..STILL };
            step_platform_player(
                &mut s.player,
                &mut s.bullets,
                &mut s.ex_bullets,
                &mut s.vfx,
                &inp,
                dt,
                HOUSE_GROUND_Y,
                HOUSE_MIN_X,
                HOUSE_MAX_X,
                &[],
                &[],
                false,
            );
            if (HOUSE_DIALOGUE_X - s.player.x) * s.walk as f32 <= 0.0 {
                s.player.facing = 1;
                set_anim(&mut s.player, 0, 0.0);
                s._h1 = HOUSE_STAGE_ARRIVED;
                s.page_lock = HOUSE_TALK_DELAY;
            }
        }
        HOUSE_STAGE_ARRIVED => {
            stand(s, dt);
            s.page_lock -= dt;
            if s.page_lock <= 1e-4 {
                s._h1 = HOUSE_STAGE_TALK;
                s.ek_flags = EK_TALKING;
                s.ek_loops = pick_loops(s);
                show_page(s);
            }
        }
        _ => {
            stand(s, dt);
            s.page_lock -= dt;
            if !confirm || s.page_lock > 1e-4 {
                return false;
            }
            let pages = HOUSE_TALK_VOICES[s._h0 as usize % HOUSE_TALK_COUNT].len() as u8;
            if s.dialogue_page + 1 < pages {
                s.dialogue_page += 1;
                show_page(s);
            } else if s.power_t < 0.0 {
                // ReactivateInputsCoroutine espera a que acabe Power_Up.
                s.dialogue_active = false;
                s.dialogue_page = 0;
                s.ek_flags &= !EK_TALKING;
                if s.ek_clip == HOUSE_EK_TALK_B {
                    s.ek_flags |= EK_CONTINUE;
                }
                if s._h0 == HOUSE_TALK_INITIAL {
                    s._h0 = HOUSE_TALK_POST;
                }
                return true;
            }
        }
    }
    false
}

fn stand(s: &mut HouseState, dt: f32) {
    s.player.sfx_flags = 0;
    s.player.is_shooting = false;
    s.player.world_time += dt;
    set_anim(&mut s.player, 0, dt);
    update_vfx(&mut s.vfx, dt, false);
}

/// HouseElderKettle.OnDialogueTextSound y los mensajes que llegan con cada pagina.
fn show_page(s: &mut HouseState) {
    let voices = HOUSE_TALK_VOICES[s._h0 as usize % HOUSE_TALK_COUNT];
    let base = match voices[s.dialogue_page as usize % voices.len()] {
        b'l' => HOUSE_VOICE_LAUGH,
        b'e' => HOUSE_VOICE_EXCITED,
        _ => HOUSE_VOICE_MCKELLEN,
    };
    let bit = 1 << (base / 2);
    s.voice = base + u8::from(s.voice_alt & bit != 0);
    s.voice_alt ^= bit;
    s.house_sfx |= HOUSE_SFX_TALK;
    s.page_lock = HOUSE_PAGE_LOCK;
    if s._h0 == HOUSE_TALK_INITIAL && !s.can_shoot {
        if s.dialogue_page == HOUSE_DLG_BOTTLE_PAGE {
            s.ek_flags |= EK_BOTTLE;
            s.page_lock = HOUSE_BOTTLE_LOCK;
            (s.cue, s.cue_t) = (HOUSE_SFX_REVEAL, HOUSE_REVEAL_AT);
        } else if s.dialogue_page == HOUSE_DLG_POTION_PAGE {
            s.ek_flags |= EK_CONTINUE;
            s.page_lock = HOUSE_POTION_LOCK;
            (s.cue, s.cue_t) = (HOUSE_SFX_POTION, HOUSE_POTION_AT);
        }
    }
}

const EK_CONTINUE: u8 = 1 << 0;
const EK_BOTTLE: u8 = 1 << 1;
const EK_TALKING: u8 = 1 << 2;

/// Random.Range(2, 7)
fn pick_loops(s: &mut HouseState) -> u8 {
    2 + (next_rand(&mut s.player.rng) >> 8) as u8 % 5
}

/// Animator "Elder Kettle" y talking_crs.
fn step_kettle(s: &mut HouseState, dt: f32) {
    let len = HOUSE_EK_FRAMES[s.ek_clip as usize % HOUSE_EK_FRAMES.len()] / 24.0;
    let before = s.ek_t;
    s.ek_t += dt;
    let go = |s: &mut HouseState, clip: u8, t: f32| {
        s.ek_clip = clip;
        s.ek_t = t;
    };
    if s.ek_flags & EK_BOTTLE != 0 {
        s.ek_flags &= !EK_BOTTLE;
        go(s, HOUSE_EK_BOTTLE, 0.0);
        return;
    }
    let talking = s.ek_flags & EK_TALKING != 0;
    if s.ek_clip == HOUSE_EK_IDLE && talking {
        go(s, HOUSE_EK_TALK_A, 0.0);
        return;
    }
    // Evento LoopAnimation, un cuadro del clip antes de cerrar la vuelta.
    let event = len - 1.0 / 24.0;
    if talking && matches!(s.ek_clip, HOUSE_EK_TALK_A | HOUSE_EK_TALK_B) && before < event && s.ek_t >= event {
        s.ek_loops = s.ek_loops.saturating_sub(1);
        if s.ek_loops == 0 {
            s.ek_flags |= EK_CONTINUE;
            s.ek_loops = pick_loops(s);
        }
    }
    if s.ek_t < len {
        return;
    }
    let t = s.ek_t - len;
    let next = s.ek_flags & EK_CONTINUE != 0;
    let clip = match s.ek_clip {
        HOUSE_EK_TALK_A if next => HOUSE_EK_AB,
        HOUSE_EK_TALK_A if !talking => HOUSE_EK_IDLE,
        HOUSE_EK_AB => HOUSE_EK_TALK_B,
        HOUSE_EK_TALK_B if next => HOUSE_EK_BA,
        HOUSE_EK_BA if !talking => HOUSE_EK_IDLE,
        HOUSE_EK_BA => HOUSE_EK_TALK_A,
        HOUSE_EK_BOTTLE => HOUSE_EK_BOIL,
        HOUSE_EK_BOIL if next => HOUSE_EK_DRINK,
        HOUSE_EK_DRINK => HOUSE_EK_TALK_A,
        same => same,
    };
    if next && matches!(s.ek_clip, HOUSE_EK_TALK_A | HOUSE_EK_TALK_B | HOUSE_EK_BOIL) {
        s.ek_flags &= !EK_CONTINUE;
    }
    go(s, clip, t);
}
