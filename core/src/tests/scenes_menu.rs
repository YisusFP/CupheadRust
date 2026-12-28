// Escenas: menu de inicio, ranuras, seleccion de jugador y opciones
// Extraido de tests/scenes.rs (sin cambios).

#[test]
fn startup_menu_splash_title_slots_player_select_delete_and_options() {
    use crate::menu::*;

    let dt = 1.0 / 60.0;
    let empty = MenuInput {
        up: false,
        down: false,
        left: false,
        right: false,
        confirm: false,
        back: false,
        delete_pressed: false,
        any_key: false,
    };

    let mut ms = core::mem::MaybeUninit::<MenuState>::zeroed();
    menu_init(ms.as_mut_ptr(), false);
    let mut ms = unsafe { ms.assume_init() };

    // 1. Studio MDHR splash espera 1.0s para sting, no se salta y arranca BGM a los 6.167s
    assert_eq!(ms.screen, MENU_SCREEN_SPLASH);
    let mut press_any = empty;
    press_any.any_key = true;
    let mut confirm = empty;
    confirm.confirm = true;
    let mut saw_sting = false;
    let mut saw_bgm = false;
    for step in 0..410 {
        // Confirmar en mitad del splash no debe saltarlo
        let cur = if step == 30 { &confirm } else { &empty };
        menu_update(&mut ms, cur, dt);
        if (ms.sfx_flags & MENU_SFX_MDHR_STING) != 0 {
            assert!(ms.timer >= MDHR_PRE_WAIT);
            saw_sting = true;
        }
        if (ms.sfx_flags & MENU_SFX_START_BGM) != 0 {
            assert_eq!(ms.screen, MENU_SCREEN_SPLASH);
            saw_bgm = true;
        }
        if ms.screen == MENU_SCREEN_TITLE {
            break;
        }
    }
    assert!(saw_sting && saw_bgm);
    assert_eq!(ms.screen, MENU_SCREEN_TITLE);

    // 2. Title Screen: cualquier boton inicia Iris de salida (0.667s) con ui_playerconfirm + level_select
    for _ in 0..10 {
        menu_update(&mut ms, &empty, dt);
    }
    menu_update(&mut ms, &press_any, dt); // cualquier boton entra (PlayerManager join)
    assert!(ms.title_fading);
    assert_ne!(ms.sfx_flags & (MENU_SFX_CONFIRM | MENU_SFX_LEVEL_SELECT), 0);
    for _ in 0..42 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.screen, MENU_SCREEN_MAIN);
    // Gate inicial de 0.75s de SlotSelectScreen.cs
    for _ in 0..46 {
        menu_update(&mut ms, &empty, dt);
    }

    // 3. Main Menu -> Options (Audio/Visual/Language) -> ajustar y volver
    let mut down = empty;
    down.down = true;
    let mut left = empty;
    left.left = true;
    let mut back = empty;
    back.back = true;

    menu_update(&mut ms, &down, dt);
    assert_eq!(ms.main_cursor, 1);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPTIONS);
    // Audio (cursor 0) -> MasterVol + Vintage
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPT_AUDIO);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.master_vol, 9);
    assert_eq!(ms.action, MENU_ACT_APPLY_OPTIONS);
    menu_update(&mut ms, &back, dt);
    // Visual (cursor 1) -> Resolution / Filter
    ms.opt_cursor = 1;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPT_VISUAL);
    ms.sub_cursor = 6; // Filter (primero bloqueados, luego desbloqueados)
    crate::menu::menu_set_unlocked_filters(0);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_NONE);
    crate::menu::menu_set_unlocked_filters(1);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_2STRIP);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_NONE);
    crate::menu::menu_set_unlocked_filters(2);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_BW);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_NONE);
    crate::menu::menu_set_unlocked_filters(3);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_BW);
    menu_update(&mut ms, &back, dt);
    // Language (cursor 3) -> EN -> ES_EU -> ES_LA
    ms.opt_cursor = 3;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPT_LANGUAGE);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.language, LANG_ES_EU);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.language, LANG_ES_LA);
    menu_update(&mut ms, &back, dt);
    menu_update(&mut ms, &back, dt);
    assert_eq!(ms.screen, MENU_SCREEN_MAIN);

    // 3b. Probar Pause Menu en partida y salida a Options / Mapa
    menu_open_pause(&mut ms, true, true);
    assert_eq!(ms.screen, MENU_SCREEN_PAUSE);
    menu_update(&mut ms, &down, dt); // Retry
    menu_update(&mut ms, &down, dt); // Options
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPTIONS);
    menu_update(&mut ms, &back, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PAUSE);
    menu_update(&mut ms, &down, dt); // Exit to Map
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.action, MENU_ACT_PAUSE_EXIT_MAP);
    ms.screen = MENU_SCREEN_MAIN;
    ms.main_cursor = 1;
    ms.timer = 1.0;

    // 4. Main Menu -> Slot Select -> Player Select (Zoom In + 45f confirm) -> Start New Game -> Re-enter used slot -> Delete
    let mut up = empty;
    up.up = true;
    menu_update(&mut ms, &up, dt);
    assert_eq!(ms.main_cursor, 0);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_SLOTS);
    menu_update(&mut ms, &down, dt);
    assert_ne!(ms.sfx_flags & MENU_SFX_SLOT_MOVE, 0);
    menu_update(&mut ms, &up, dt);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PLAYER_SELECT);
    assert_eq!(ms.pselect_phase, PSEL_ZOOM_IN);
    for _ in 0..9 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.pselect_phase, PSEL_ACTIVE);
    menu_update(&mut ms, &left, dt); // Cuphead -> Mugman
    assert_eq!(ms.player_cursor, 1);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.pselect_phase, PSEL_CONFIRM);
    assert_ne!(ms.sfx_flags & MENU_SFX_PLAYER_OK, 0);
    for _ in 0..46 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.action, MENU_ACT_START_NEW_GAME);
    assert!(ms.slots[0].used && ms.slots[0].is_mugman);
    assert_eq!(ms.slots[0].world, 0);
    assert_eq!(ms.pselect_phase, PSEL_LAUNCH);
    menu_update(&mut ms, &empty, dt);
    assert_eq!(ms.action, MENU_ACT_NONE);
    assert_eq!(ms.pselect_phase, PSEL_LAUNCH);
    assert_eq!(ms.pselect_timer, PSEL_CONFIRM_DUR);

    // Ranura usada en la casa (world=0) o en el mapa tambien entra a Player Select y continua sin repetir intro
    ms.slots[0].world = 0;
    ms.screen = MENU_SCREEN_SLOTS;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PLAYER_SELECT);
    assert_eq!(ms.player_cursor, 1);
    assert_eq!(ms._p2, 0);
    // Responder izq/der de inmediato durante PSEL_ZOOM_IN (1:1 SlotSelectScreen)
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.player_cursor, 0);
    assert_eq!(ms._p2, 1);
    for _ in 0..9 {
        menu_update(&mut ms, &empty, dt);
    }
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.pselect_phase, PSEL_CONFIRM);
    for _ in 0..46 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.action, MENU_ACT_CONTINUE_GAME);

    // Reentrar y probar Zoom Out
    ms.slots[0].world = 1;
    ms.screen = MENU_SCREEN_SLOTS;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PLAYER_SELECT);
    for _ in 0..9 {
        menu_update(&mut ms, &empty, dt);
    }
    menu_update(&mut ms, &back, dt);
    assert_eq!(ms.pselect_phase, PSEL_ZOOM_OUT);
    for _ in 0..9 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.screen, MENU_SCREEN_SLOTS);
    assert!(ms.slot_noise_timer > 0.0);

    // Probar borrado con confirmacion YES (0)
    let mut del = empty;
    del.delete_pressed = true;
    menu_update(&mut ms, &del, dt);
    assert_eq!(ms.screen, MENU_SCREEN_CONFIRM_DELETE);
    assert_eq!(ms.delete_cursor, 1); // NO por defecto
    menu_update(&mut ms, &up, dt); // YES (0)
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_SLOTS);
    assert!(!ms.slots[0].used);
    assert_eq!(ms.action, MENU_ACT_SAVE_SLOTS);
}
