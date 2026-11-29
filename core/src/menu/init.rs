// Extraido de menu/mod.rs (sin cambios de logica).
use super::*;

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
        konami_idx: 0,
        konami_done: 0,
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

pub(super) fn pause_item_count(s: &MenuState) -> u8 {
    4 + u8::from(s.pause_has_retry) + u8::from(s.pause_has_map)
}

pub(super) fn pause_item_action(s: &MenuState, idx: u8) -> u8 {
    let mut cur = 0u8;
    if idx == cur {
        return 0;
    } // Resume
    cur += 1;
    if s.pause_has_retry {
        if idx == cur {
            return 1;
        } // Retry
        cur += 1;
    }
    if idx == cur {
        return 2;
    } // Options
    cur += 1;
    if s.pause_has_map {
        if idx == cur {
            return 3;
        } // Exit to Map
        cur += 1;
    }
    if idx == cur {
        return 4;
    } // Exit to Title
    5 // Quit Game
}
