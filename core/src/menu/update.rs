// Extraido de menu/mod.rs (sin cambios de logica).
use super::*;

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
        MENU_SCREEN_SPLASH => update_splash(s, inp, dt),
        MENU_SCREEN_TITLE => update_title(s, inp, dt),
        MENU_SCREEN_MAIN => update_main(s, inp, dt),
        MENU_SCREEN_SLOTS => update_slots(s, inp, dt),
        MENU_SCREEN_PLAYER_SELECT => update_player_select(s, inp, dt),
        MENU_SCREEN_CONFIRM_DELETE => update_confirm_delete(s, inp, dt),
        MENU_SCREEN_PAUSE => update_pause(s, inp, dt),
        MENU_SCREEN_OPTIONS => update_options(s, inp, dt),
        MENU_SCREEN_OPT_AUDIO => update_opt_audio(s, inp, dt),
        MENU_SCREEN_OPT_VISUAL => update_opt_visual(s, inp, dt),
        MENU_SCREEN_OPT_CONTROLS => update_opt_controls(s, inp, dt),
        MENU_SCREEN_OPT_LANGUAGE => update_opt_language(s, inp, dt),
        _ => {}
    }
}
