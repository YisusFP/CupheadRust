pub const MENU_SCREEN_SPLASH: u8 = 0;
pub const MENU_SCREEN_TITLE: u8 = 1;
pub const MENU_SCREEN_MAIN: u8 = 2;
pub const MENU_SCREEN_SLOTS: u8 = 3;
pub const MENU_SCREEN_PLAYER_SELECT: u8 = 4;
pub const MENU_SCREEN_CONFIRM_DELETE: u8 = 5;
pub const MENU_SCREEN_OPTIONS: u8 = 6;
pub const MENU_SCREEN_OPT_AUDIO: u8 = 7;
pub const MENU_SCREEN_OPT_VISUAL: u8 = 8;
pub const MENU_SCREEN_OPT_CONTROLS: u8 = 9;
pub const MENU_SCREEN_OPT_LANGUAGE: u8 = 10;
pub const MENU_SCREEN_PAUSE: u8 = 11;

pub const MENU_ACT_NONE: u8 = 0;
pub const MENU_ACT_START_NEW_GAME: u8 = 1;
pub const MENU_ACT_CONTINUE_GAME: u8 = 2;
pub const MENU_ACT_QUIT: u8 = 3;
pub const MENU_ACT_APPLY_OPTIONS: u8 = 4;
pub const MENU_ACT_PAUSE_RESUME: u8 = 5;
pub const MENU_ACT_PAUSE_RETRY: u8 = 6;
pub const MENU_ACT_PAUSE_EXIT_MAP: u8 = 7;
pub const MENU_ACT_PAUSE_EXIT_TITLE: u8 = 8;
pub const MENU_ACT_SAVE_SLOTS: u8 = 9;

pub const MENU_SFX_MDHR_STING: u32 = 1 << 0;
pub const MENU_SFX_START_BGM: u32 = 1 << 1;
pub const MENU_SFX_MOVE: u32 = 1 << 2;
pub const MENU_SFX_SELECT: u32 = 1 << 3;
pub const MENU_SFX_CONFIRM: u32 = 1 << 4;
pub const MENU_SFX_BACK: u32 = 1 << 5;
pub const MENU_SFX_LEVEL_SELECT: u32 = 1 << 6;
pub const MENU_SFX_SLOT_MOVE: u32 = 1 << 7;
pub const MENU_SFX_PLAYER_OK: u32 = 1 << 8;
pub const MENU_SFX_LOCKED: u32 = 1 << 9;

pub const FILTER_NONE: u8 = 0;
pub const FILTER_2STRIP: u8 = 1;
pub const FILTER_BW: u8 = 2;

pub const LANG_EN: u8 = 0;
pub const LANG_ES_LA: u8 = 1;
pub const LANG_ES_EU: u8 = 2;

pub const PSEL_NONE: u8 = 0;
pub const PSEL_ZOOM_IN: u8 = 1;
pub const PSEL_ACTIVE: u8 = 2;
pub const PSEL_ZOOM_OUT: u8 = 3;
pub const PSEL_CONFIRM: u8 = 4;
pub const PSEL_LAUNCH: u8 = 5;

// Tiempos exactos de StartScreen.cs, SlotSelectScreen.cs y SceneLoader.cs:
pub const MDHR_PRE_WAIT: f32 = 1.0;
pub const MDHR_FADE_IN: f32 = 1.0;
pub const MDHR_SPLASH_FPS: f32 = 24.0;
pub const MDHR_SPLASH_FRAMES: f32 = 100.0;
pub const MDHR_ANIM_END: f32 = MDHR_PRE_WAIT + MDHR_FADE_IN + MDHR_SPLASH_FRAMES / MDHR_SPLASH_FPS;
pub const MDHR_TOTAL_DUR: f32 = MDHR_ANIM_END + 0.4;
pub const TITLE_IRIS_DUR: f32 = 0.6666667;
pub const PSEL_ZOOM_DUR: f32 = 0.125;
pub const PSEL_CONFIRM_DUR: f32 = 0.75; // 45 frames @ 60fps (game_start_cr)
pub const SLOT_NOISE_RESTORE_DUR: f32 = 10.0 / 60.0; // activate_noise_cr

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MenuInput {
    pub up: bool,
    pub down: bool,
    pub left: bool,
    pub right: bool,
    pub confirm: bool,
    pub back: bool,
    pub delete_pressed: bool,
    pub any_key: bool,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct SaveSlot {
    pub used: bool,
    pub is_mugman: bool,
    pub percent: u8,
    pub world: u8,
}

#[repr(C)]
pub struct MenuState {
    pub screen: u8,
    pub main_cursor: u8,     // 0=Start, 1=Options, 2=Exit
    pub slot_cursor: u8,     // 0..2
    pub player_cursor: u8,   // 0=Cuphead, 1=Mugman
    pub delete_cursor: u8,   // 0=No, 1=Yes
    pub opt_cursor: u8,      // 0=Audio, 1=Visual, 2=Controls, 3=Language, 4=Back
    pub sub_cursor: u8,      // submenu cursor
    pub pause_cursor: u8,    // 0..N in Pause Menu
    pub master_vol: u8,      // 0..10
    pub music_vol: u8,       // 0..10
    pub sfx_vol: u8,         // 0..10
    pub vintage_mode: bool,
    pub resolution: u8,      // 0=1280x720, 1=1600x900, 2=1920x1080
    pub fullscreen: bool,
    pub vsync: bool,
    pub overscan: u8,        // 0..10
    pub brightness: u8,      // 0..10 (default 5 -> 0.0)
    pub color_bleed: u8,     // 0..10 (default 5 -> 1.0)
    pub filter: u8,          // 0=None, 1=2-Strip, 2=B&W
    pub language: u8,        // 0=EN, 1=ES_LA, 2=ES_EU
    pub bgm_started: bool,
    pub sting_played: bool,
    pub title_fading: bool,
    pub in_pause: bool,
    pub pause_has_retry: bool,
    pub pause_has_map: bool,
    pub action: u8,
    pub active_slot: u8,
    pub pselect_phase: u8,   // PSEL_*
    pub _p0: u8,
    pub _p1: u8,
    pub _p2: u8,
    pub timer: f32,
    pub world_time: f32,
    pub title_fade: f32,
    pub pselect_timer: f32,
    pub slot_noise_timer: f32,
    pub sfx_flags: u32,
    pub slots: [SaveSlot; 3],
}

const _: () = {
    assert!(core::mem::size_of::<MenuInput>() == 8);
    assert!(core::mem::size_of::<SaveSlot>() == 4);
    assert!(core::mem::size_of::<MenuState>() == 68);
};

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn menu_init(state: *mut MenuState, skip_splash: bool) {
    if state.is_null() {
        return;
    }
    let init = MenuState {
        screen: if skip_splash { MENU_SCREEN_TITLE } else { MENU_SCREEN_SPLASH },
        main_cursor: 0,
        slot_cursor: 0,
        player_cursor: 0,
        delete_cursor: 0,
        opt_cursor: 0,
        sub_cursor: 0,
        pause_cursor: 0,
        master_vol: 10,
        music_vol: 10,
        sfx_vol: 10,
        vintage_mode: false,
        resolution: 0,
        fullscreen: false,
        vsync: true,
        overscan: 0,
        brightness: 5,
        color_bleed: 5,
        filter: FILTER_NONE,
        language: LANG_EN,
        bgm_started: skip_splash,
        sting_played: skip_splash,
        title_fading: false,
        in_pause: false,
        pause_has_retry: false,
        pause_has_map: false,
        action: MENU_ACT_NONE,
        active_slot: 0,
        pselect_phase: PSEL_NONE,
        _p0: 0,
        _p1: 0,
        _p2: 0,
        timer: 0.0,
        world_time: 0.0,
        title_fade: 0.0,
        pselect_timer: 0.0,
        slot_noise_timer: 0.0,
        sfx_flags: if skip_splash { MENU_SFX_START_BGM } else { 0 },
        slots: [SaveSlot { used: false, is_mugman: false, percent: 0, world: 1 }; 3],
    };
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn menu_open_pause(state: *mut MenuState, has_retry: bool, has_map: bool) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    s.in_pause = true;
    s.pause_has_retry = has_retry;
    s.pause_has_map = has_map;
    s.screen = MENU_SCREEN_PAUSE;
    s.pause_cursor = 0;
    s.timer = 0.0;
    s.action = MENU_ACT_NONE;
    s.sfx_flags = MENU_SFX_SELECT;
}

fn pause_item_count(s: &MenuState) -> u8 {
    4 + u8::from(s.pause_has_retry) + u8::from(s.pause_has_map)
}

fn pause_item_action(s: &MenuState, idx: u8) -> u8 {
    let mut cur = 0u8;
    if idx == cur { return 0; } // Resume
    cur += 1;
    if s.pause_has_retry {
        if idx == cur { return 1; } // Retry
        cur += 1;
    }
    if idx == cur { return 2; } // Options
    cur += 1;
    if s.pause_has_map {
        if idx == cur { return 3; } // Exit to Map
        cur += 1;
    }
    if idx == cur { return 4; } // Exit to Title
    5 // Quit Game
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn menu_update(state: *mut MenuState, input: *const MenuInput, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let s = unsafe { &mut *state };
    let inp = unsafe { &*input };

    s.action = MENU_ACT_NONE;
    s.sfx_flags = 0;
    s.world_time += dt;
    if s.world_time >= 3600.0 {
        s.world_time -= 3600.0;
    }
    s.timer += dt;
    if s.slot_noise_timer > 0.0 {
        s.slot_noise_timer = (s.slot_noise_timer - dt).max(0.0);
    }

    match s.screen {
        MENU_SCREEN_SPLASH => {
            // StartScreen.cs: espera 1s, reproduce mdhr_logo_sting, fade 1s, logo @24fps, empieza BGM antes del fade-out 0.4s (sin saltar)
            if !s.sting_played && s.timer >= MDHR_PRE_WAIT {
                s.sting_played = true;
                s.sfx_flags |= MENU_SFX_MDHR_STING;
            }
            if !s.bgm_started && s.timer >= MDHR_ANIM_END {
                s.bgm_started = true;
                s.sfx_flags |= MENU_SFX_START_BGM;
            }
            if s.timer >= MDHR_TOTAL_DUR {
                s.screen = MENU_SCREEN_TITLE;
                s.timer = 0.0;
            }
        }
        MENU_SCREEN_TITLE => {
            if !s.bgm_started {
                s.bgm_started = true;
                s.sfx_flags |= MENU_SFX_START_BGM;
            }
            if s.title_fading {
                s.title_fade += dt / TITLE_IRIS_DUR;
                if s.title_fade >= 1.0 {
                    s.title_fade = 0.0;
                    s.title_fading = false;
                    s.screen = MENU_SCREEN_MAIN;
                    s.main_cursor = 0;
                    s.timer = 0.0; // arranca el Fade-In 0.4s y gate 0.75s igual que SlotSelectScreen.cs
                }
            } else if s.timer >= 0.10 && inp.confirm {
                s.title_fading = true;
                s.title_fade = 0.0;
                s.sfx_flags |= MENU_SFX_CONFIRM | MENU_SFX_LEVEL_SELECT;
            }
        }
        MENU_SCREEN_MAIN => {
            if s.timer < 0.75 {
                return;
            }
            if inp.up {
                s.main_cursor = if s.main_cursor == 0 { 2 } else { s.main_cursor - 1 };
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.down {
                s.main_cursor = (s.main_cursor + 1) % 3;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.confirm {
                s.sfx_flags |= MENU_SFX_SELECT;
                match s.main_cursor {
                    0 => {
                        s.screen = MENU_SCREEN_SLOTS;
                        s.timer = 0.0;
                        s.pselect_phase = PSEL_NONE;
                        s.slot_noise_timer = 0.0;
                    }
                    1 => {
                        s.in_pause = false;
                        s.screen = MENU_SCREEN_OPTIONS;
                        s.opt_cursor = 0;
                        s.timer = 0.0;
                    }
                    _ => {
                        s.action = MENU_ACT_QUIT;
                    }
                }
            }
        }
        MENU_SCREEN_SLOTS => {
            if inp.up {
                s.slot_cursor = if s.slot_cursor == 0 { 2 } else { s.slot_cursor - 1 };
                s.sfx_flags |= MENU_SFX_SLOT_MOVE;
            } else if inp.down {
                s.slot_cursor = (s.slot_cursor + 1) % 3;
                s.sfx_flags |= MENU_SFX_SLOT_MOVE;
            } else if inp.back {
                s.screen = MENU_SCREEN_MAIN;
                s.timer = 1.0; // timeSinceStart en Unity no reinicia el gate de 0.75s
                s.sfx_flags |= MENU_SFX_SELECT;
            } else if inp.delete_pressed {
                let idx = (s.slot_cursor as usize) % 3;
                if s.slots[idx].used {
                    s.screen = MENU_SCREEN_CONFIRM_DELETE;
                    s.delete_cursor = 1; // SlotSelectScreen.cs:445 _confirmDeleteSelection = 1 (NO) por seguridad
                    s.timer = 0.0;
                    s.sfx_flags |= MENU_SFX_SELECT;
                } else {
                    s.sfx_flags |= MENU_SFX_LOCKED;
                }
            } else if inp.confirm {
                // SlotSelectScreen.cs:423-435 -> ranuras vacias y usadas entran a PlayerSelect
                let idx = (s.slot_cursor as usize) % 3;
                s.active_slot = s.slot_cursor;
                s.player_cursor = u8::from(s.slots[idx].is_mugman);
                s.screen = MENU_SCREEN_PLAYER_SELECT;
                s.pselect_phase = PSEL_ZOOM_IN;
                s.pselect_timer = 0.0;
                s.slot_noise_timer = 0.0;
                s.sfx_flags |= MENU_SFX_LEVEL_SELECT;
            }
        }
        MENU_SCREEN_PLAYER_SELECT => {
            match s.pselect_phase {
                PSEL_ZOOM_IN => {
                    s.pselect_timer += dt;
                    if s.pselect_timer >= PSEL_ZOOM_DUR {
                        s.pselect_phase = PSEL_ACTIVE;
                        s.pselect_timer = 0.0;
                    }
                }
                PSEL_ZOOM_OUT => {
                    s.pselect_timer += dt;
                    if s.pselect_timer >= PSEL_ZOOM_DUR {
                        s.pselect_phase = PSEL_NONE;
                        s.pselect_timer = 0.0;
                        s.screen = MENU_SCREEN_SLOTS;
                        s.slot_noise_timer = SLOT_NOISE_RESTORE_DUR;
                        s.timer = 0.0;
                    }
                }
                PSEL_CONFIRM => {
                    s.pselect_timer += dt;
                    if s.pselect_timer >= PSEL_CONFIRM_DUR {
                        let idx = (s.slot_cursor as usize) % 3;
                        let was_used = s.slots[idx].used;
                        let saved_world = s.slots[idx].world;
                        let saved_pct = s.slots[idx].percent;
                        s.slots[idx] = SaveSlot {
                            used: true,
                            is_mugman: s.player_cursor == 1,
                            percent: if was_used { saved_pct } else { 0 },
                            world: if was_used { saved_world } else { 0 },
                        };
                        s.active_slot = s.slot_cursor;
                        s.pselect_phase = PSEL_LAUNCH;
                        s.pselect_timer = PSEL_CONFIRM_DUR;
                        s.action = if !was_used || saved_world == 0 {
                            MENU_ACT_START_NEW_GAME
                        } else {
                            MENU_ACT_CONTINUE_GAME
                        };
                    }
                }
                PSEL_LAUNCH => {}
                _ => {
                    if inp.left || inp.right {
                        s.player_cursor = 1 - s.player_cursor;
                        s.sfx_flags |= MENU_SFX_MOVE;
                    } else if inp.back {
                        s.pselect_phase = PSEL_ZOOM_OUT;
                        s.pselect_timer = 0.0;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    } else if inp.confirm {
                        s.pselect_phase = PSEL_CONFIRM;
                        s.pselect_timer = 0.0;
                        s.sfx_flags |= MENU_SFX_PLAYER_OK;
                    }
                }
            }
        }
        MENU_SCREEN_CONFIRM_DELETE => {
            // delete_cursor: 0 = Yes, 1 = No (igual que SlotSelectScreen.ConfirmDeleteItem)
            if inp.up || inp.down || inp.left || inp.right {
                s.delete_cursor = 1 - s.delete_cursor;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.back {
                s.screen = MENU_SCREEN_SLOTS;
                s.timer = 0.0;
                s.sfx_flags |= MENU_SFX_SELECT;
            } else if inp.confirm {
                if s.delete_cursor == 0 {
                    let idx = (s.slot_cursor as usize) % 3;
                    s.slots[idx] = SaveSlot { used: false, is_mugman: false, percent: 0, world: 1 };
                    s.action = MENU_ACT_SAVE_SLOTS;
                }
                s.sfx_flags |= MENU_SFX_SELECT;
                s.screen = MENU_SCREEN_SLOTS;
                s.timer = 0.0;
            }
        }
        MENU_SCREEN_PAUSE => {
            let cnt = pause_item_count(s);
            if inp.up {
                s.pause_cursor = if s.pause_cursor == 0 { cnt - 1 } else { s.pause_cursor - 1 };
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.down {
                s.pause_cursor = (s.pause_cursor + 1) % cnt;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.back {
                s.in_pause = false;
                s.action = MENU_ACT_PAUSE_RESUME;
                s.sfx_flags |= MENU_SFX_SELECT;
            } else if inp.confirm {
                s.sfx_flags |= MENU_SFX_SELECT;
                match pause_item_action(s, s.pause_cursor) {
                    0 => {
                        s.in_pause = false;
                        s.action = MENU_ACT_PAUSE_RESUME;
                    }
                    1 => {
                        s.in_pause = false;
                        s.action = MENU_ACT_PAUSE_RETRY;
                    }
                    2 => {
                        s.screen = MENU_SCREEN_OPTIONS;
                        s.opt_cursor = 0;
                        s.timer = 0.0;
                    }
                    3 => {
                        s.in_pause = false;
                        s.action = MENU_ACT_PAUSE_EXIT_MAP;
                    }
                    4 => {
                        s.in_pause = false;
                        s.action = MENU_ACT_PAUSE_EXIT_TITLE;
                    }
                    _ => {
                        s.action = MENU_ACT_QUIT;
                    }
                }
            }
        }
        MENU_SCREEN_OPTIONS => {
            if inp.up {
                s.opt_cursor = if s.opt_cursor == 0 { 4 } else { s.opt_cursor - 1 };
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.down {
                s.opt_cursor = (s.opt_cursor + 1) % 5;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.confirm {
                s.sfx_flags |= MENU_SFX_SELECT;
                match s.opt_cursor {
                    0 => { s.screen = MENU_SCREEN_OPT_AUDIO; s.sub_cursor = 0; s.timer = 0.0; }
                    1 => { s.screen = MENU_SCREEN_OPT_VISUAL; s.sub_cursor = 0; s.timer = 0.0; }
                    2 => { s.screen = MENU_SCREEN_OPT_CONTROLS; s.sub_cursor = 0; s.timer = 0.0; }
                    3 => { s.screen = MENU_SCREEN_OPT_LANGUAGE; s.sub_cursor = 0; s.timer = 0.0; }
                    _ => { s.screen = if s.in_pause { MENU_SCREEN_PAUSE } else { MENU_SCREEN_MAIN }; s.timer = 1.0; }
                }
            } else if inp.back {
                s.screen = if s.in_pause { MENU_SCREEN_PAUSE } else { MENU_SCREEN_MAIN };
                s.timer = 1.0;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
        }
        MENU_SCREEN_OPT_AUDIO => {
            // 0=Master, 1=SFX, 2=Music, 3=Vintage, 4=Back
            if inp.up {
                s.sub_cursor = if s.sub_cursor == 0 { 4 } else { s.sub_cursor - 1 };
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.down {
                s.sub_cursor = (s.sub_cursor + 1) % 5;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.left || inp.right {
                let dir: i8 = if inp.right { 1 } else { -1 };
                match s.sub_cursor {
                    0 => {
                        let nv = (s.master_vol as i8 + dir).clamp(0, 10) as u8;
                        if nv != s.master_vol { s.master_vol = nv; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                    }
                    1 => {
                        let nv = (s.sfx_vol as i8 + dir).clamp(0, 10) as u8;
                        if nv != s.sfx_vol { s.sfx_vol = nv; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                    }
                    2 => {
                        let nv = (s.music_vol as i8 + dir).clamp(0, 10) as u8;
                        if nv != s.music_vol { s.music_vol = nv; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                    }
                    3 => {
                        s.vintage_mode = !s.vintage_mode;
                        s.action = MENU_ACT_APPLY_OPTIONS;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    }
                    _ => {}
                }
            } else if inp.confirm {
                if s.sub_cursor == 3 {
                    s.vintage_mode = !s.vintage_mode;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                } else if s.sub_cursor == 4 {
                    s.screen = MENU_SCREEN_OPTIONS;
                    s.timer = 0.0;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            } else if inp.back {
                s.screen = MENU_SCREEN_OPTIONS;
                s.timer = 0.0;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
        }
        MENU_SCREEN_OPT_VISUAL => {
            // 0=Resolution, 1=Display, 2=VSync, 3=Overscan, 4=Brightness, 5=Color Bleed, 6=Filter, 7=Back
            if inp.up {
                s.sub_cursor = if s.sub_cursor == 0 { 7 } else { s.sub_cursor - 1 };
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.down {
                s.sub_cursor = (s.sub_cursor + 1) % 8;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if inp.left || inp.right {
                let dir: i8 = if inp.right { 1 } else { -1 };
                match s.sub_cursor {
                    0 => {
                        s.resolution = ((s.resolution as i8 + dir + 3) % 3) as u8;
                        s.action = MENU_ACT_APPLY_OPTIONS;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    }
                    1 => {
                        s.fullscreen = !s.fullscreen;
                        s.action = MENU_ACT_APPLY_OPTIONS;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    }
                    2 => {
                        s.vsync = !s.vsync;
                        s.action = MENU_ACT_APPLY_OPTIONS;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    }
                    3 => {
                        let nv = (s.overscan as i8 + dir).clamp(0, 10) as u8;
                        if nv != s.overscan { s.overscan = nv; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                    }
                    4 => {
                        let nv = (s.brightness as i8 + dir).clamp(0, 10) as u8;
                        if nv != s.brightness { s.brightness = nv; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                    }
                    5 => {
                        let nv = (s.color_bleed as i8 + dir).clamp(0, 10) as u8;
                        if nv != s.color_bleed { s.color_bleed = nv; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                    }
                    6 => {
                        s.filter = ((s.filter as i8 + dir + 3) % 3) as u8;
                        s.action = MENU_ACT_APPLY_OPTIONS;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    }
                    _ => {}
                }
            } else if inp.confirm {
                if s.sub_cursor == 7 {
                    s.screen = MENU_SCREEN_OPTIONS;
                    s.timer = 0.0;
                    s.sfx_flags |= MENU_SFX_SELECT;
                } else {
                    match s.sub_cursor {
                        0 => s.resolution = (s.resolution + 1) % 3,
                        1 => s.fullscreen = !s.fullscreen,
                        2 => s.vsync = !s.vsync,
                        6 => s.filter = (s.filter + 1) % 3,
                        _ => {}
                    }
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            } else if inp.back {
                s.screen = MENU_SCREEN_OPTIONS;
                s.timer = 0.0;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
        }
        MENU_SCREEN_OPT_CONTROLS => {
            if inp.confirm || inp.back {
                s.screen = MENU_SCREEN_OPTIONS;
                s.timer = 0.0;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
        }
        MENU_SCREEN_OPT_LANGUAGE => {
            // 0=Language (EN / ES_LA / ES_EU), 1=Back
            if inp.up || inp.down {
                s.sub_cursor = 1 - s.sub_cursor;
                s.sfx_flags |= MENU_SFX_MOVE;
            } else if (inp.left || inp.right) && s.sub_cursor == 0 {
                let dir: i8 = if inp.right { 1 } else { -1 };
                s.language = ((s.language as i8 + dir + 3) % 3) as u8;
                s.action = MENU_ACT_APPLY_OPTIONS;
                s.sfx_flags |= MENU_SFX_SELECT;
            } else if inp.confirm {
                if s.sub_cursor == 0 {
                    s.language = (s.language + 1) % 3;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                } else {
                    s.screen = MENU_SCREEN_OPTIONS;
                    s.timer = 0.0;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            } else if inp.back {
                s.screen = MENU_SCREEN_OPTIONS;
                s.timer = 0.0;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
        }
        _ => {}
    }
}
