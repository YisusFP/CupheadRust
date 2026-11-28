// Extraido de menu/mod.rs (sin cambios de logica).
use super::*;

#[allow(unused_variables)]
pub(super) fn update_splash(s: &mut MenuState, inp: &MenuInput, dt: f32) {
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

#[allow(unused_variables)]
pub(super) fn update_title(s: &mut MenuState, inp: &MenuInput, dt: f32) {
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
    } else if inp.confirm || inp.any_key {
        // PlayerManager.SetPlayerCanJoin: cualquier boton une al jugador y abre SlotSelect
        s.title_fading = true;
        s.title_fade = 0.0;
        s.sfx_flags |= MENU_SFX_CONFIRM | MENU_SFX_LEVEL_SELECT;
    }
}

#[allow(unused_variables)]
pub(super) fn update_main(s: &mut MenuState, inp: &MenuInput, dt: f32) {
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

#[allow(unused_variables)]
pub(super) fn update_slots(s: &mut MenuState, inp: &MenuInput, dt: f32) {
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
        }
        // SlotSelectScreen.cs: con la ranura vacia el boton EquipMenu no hace nada (ni suena)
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

#[allow(unused_variables)]
pub(super) fn update_player_select(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    match s.pselect_phase {
        PSEL_ZOOM_IN => {
            s.pselect_timer += dt;
            if s.pselect_timer >= PSEL_ZOOM_DUR {
                s.pselect_phase = PSEL_ACTIVE;
                s.pselect_timer = 0.0;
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
                // SlotSelectScreen.cs: SetState(SlotSelect) al instante; el Zoom_Out sigue
                // en paralelo (ver advance_zoom_out) y el ruido vuelve a los 10 frames.
                s.screen = MENU_SCREEN_SLOTS;
                s.pselect_phase = PSEL_ZOOM_OUT;
                s.pselect_timer = 0.0;
                s.slot_noise_timer = SLOT_NOISE_RESTORE_DUR;
                s.sfx_flags |= MENU_SFX_SELECT;
            } else if inp.confirm {
                s.pselect_phase = PSEL_CONFIRM;
                s.pselect_timer = 0.0;
                s.sfx_flags |= MENU_SFX_PLAYER_OK;
            }
        }
    }
}

#[allow(unused_variables)]
pub(super) fn update_confirm_delete(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    // delete_cursor: 0 = Yes, 1 = No (igual que SlotSelectScreen.ConfirmDeleteItem)
    // SlotSelectScreen.UpdateConfirmDelete solo responde a MenuUp/MenuDown (izq/der no hacen nada)
    if inp.up || inp.down {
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

#[allow(unused_variables)]
pub(super) fn update_pause(s: &mut MenuState, inp: &MenuInput, dt: f32) {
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
