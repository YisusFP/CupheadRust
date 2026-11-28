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

    advance_zoom_out(s, dt);
    update_konami(s, inp);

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

/// El Zoom_Out del selector de personaje corre mientras ya se esta en SlotSelect.
fn advance_zoom_out(s: &mut MenuState, dt: f32) {
    if s.pselect_phase == PSEL_ZOOM_OUT && s.screen != MENU_SCREEN_PLAYER_SELECT {
        s.pselect_timer += dt;
        if s.pselect_timer >= PSEL_ZOOM_DUR {
            s.pselect_phase = PSEL_NONE;
            s.pselect_timer = 0.0;
        }
    }
}

const KONAMI: [u8; 10] = [0, 0, 1, 1, 2, 3, 2, 3, 4, 5]; // arriba x2, abajo x2, izq, der, izq, der, Cancel, Accept

/// StartScreenAudio.cs: con cualquier boton, si coincide avanza; si no, reinicia.
fn update_konami(s: &mut MenuState, inp: &MenuInput) {
    if s.konami_done != 0 || s.in_pause {
        return;
    }
    let pressed = [inp.up, inp.down, inp.left, inp.right, inp.back, inp.confirm];
    if !(inp.any_key || pressed.iter().any(|&p| p)) {
        return;
    }
    if pressed[KONAMI[s.konami_idx as usize] as usize] {
        s.konami_idx += 1;
        if s.konami_idx as usize == KONAMI.len() {
            s.konami_done = 1;
            s.sfx_flags |= MENU_SFX_ALT_BGM;
        }
    } else {
        s.konami_idx = 0;
    }
}
