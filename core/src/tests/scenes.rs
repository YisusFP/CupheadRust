// Mapa del mundo, casa, tutorial y menu de inicio.
use super::*;

#[test]
fn worldmap_movement_dust_collisions_camera_and_bridge_crossing() {
    use crate::worldmap::{
        MAP_CAM_HALF_H, MAP_CAM_HALF_W, MAP_MOVE_SPEED, MapInput, MapState, map_init, map_update, world1_colliders::*,
    };

    let dt = 1.0 / 60.0;
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init(ms.as_mut_ptr(), 12345);
    let mut ms = unsafe { ms.assume_init() };

    // 1. Spawn en Casa de Elder Kettle y camara dentro de los limites de Inkwell Isle 1
    assert!((ms.x - MAP_SPAWN_X).abs() < 1e-4);
    assert!((ms.y - MAP_SPAWN_Y).abs() < 1e-4);
    assert!(ms.cam_x >= MAP_LEFT + MAP_CAM_HALF_W && ms.cam_x <= MAP_RIGHT - MAP_CAM_HALF_W);
    assert!(ms.cam_y >= MAP_BOTTOM + MAP_CAM_HALF_H && ms.cam_y <= MAP_TOP - MAP_CAM_HALF_H);
    assert_eq!(ms.dir, 4);
    assert!(!ms.walking);

    // 2. Movimiento diagonal normalizado (velocidad total == MAP_MOVE_SPEED), pasos y polvo
    let diag_left_up = MapInput { move_x: -1, move_y: 1 };
    let mut saw_step = false;
    let mut saw_dust = false;
    for _ in 0..35 {
        map_update(&mut ms, &diag_left_up, dt);
        if ms.step_sfx != 0 {
            saw_step = true;
        }
        if ms.dust.iter().any(|d| d.active) {
            saw_dust = true;
        }
    }
    assert!(ms.walking);
    assert_eq!(ms.dir, 1); // DiagUp
    assert!(ms.flip_x);
    let speed = crate::math::sqrtf(ms.vx * ms.vx + ms.vy * ms.vy);
    assert!((speed - MAP_MOVE_SPEED).abs() < 0.05);
    assert!(saw_step && saw_dust);

    // 3. Colision contra la orilla oeste: no puede caer al oceano
    let west = MapInput { move_x: -1, move_y: 0 };
    for _ in 0..300 {
        map_update(&mut ms, &west, dt);
    }
    assert!(ms.x > -19.5, "Cuphead no debe atravesar la orilla oeste: x={}", ms.x);

    // 4. Cruce limpio del Puente 1 desde Island_01 (-6.8, -0.25) hasta Island_02 (> -4.0)
    ms.x = -6.8;
    ms.y = -0.25;
    ms.vx = 0.0;
    ms.vy = 0.0;
    let east = MapInput { move_x: 1, move_y: 0 };
    for _ in 0..100 {
        map_update(&mut ms, &east, dt);
    }
    assert!(ms.x > -4.0, "Bridge 1 debe estar abierto y transitable: x={}", ms.x);
    assert_eq!(ms.dir, 2); // Side
    assert!(!ms.flip_x);
}

#[test]
fn elder_kettle_house_dialogue_potion_prompts_and_transitions() {
    use crate::intro::*;

    let dt = 1.0 / 60.0;
    let mut hs = core::mem::MaybeUninit::<HouseState>::zeroed();
    house_init(hs.as_mut_ptr(), 77, 0);
    let mut hs = unsafe { hs.assume_init() };

    // Inicio de partida nueva: spawn (-460, -240 = playerOneSingle), espera 0.5s, camina hacia Elder Kettle (217.8), dialogo abierto, disparo bloqueado hasta pocion
    assert!((hs.player.x - (-460.0)).abs() < 1e-3);
    assert!(hs.dialogue_active);
    assert!(!hs.can_shoot);

    for _ in 0..240 {
        if hs._h1 == 0 {
            break;
        }
        house_update(&mut hs, &empty_input(), false, dt);
    }
    assert_eq!(hs._h1, 0);
    assert!((hs.player.x - 217.8).abs() < 1e-2);
    assert!(hs.dialogue_active);
    assert_eq!(hs.dialogue_page, 0);

    // Avanzar paginas hasta HOUSE_DLG_POTION_PAGE (pagina 7 = Line8_B) desbloquea disparo con SFX de pocion
    for p in 1..=HOUSE_DLG_POTION_PAGE {
        house_update(&mut hs, &empty_input(), true, dt);
        assert_eq!(hs.dialogue_page, p);
    }
    assert!(hs.can_shoot);
    assert_ne!(hs.house_sfx & HOUSE_SFX_POTION, 0);

    // Resto de las 11 paginas -> cierra dialogo
    for p in (HOUSE_DLG_POTION_PAGE + 1)..HOUSE_DLG_INITIAL_PAGES {
        house_update(&mut hs, &empty_input(), true, dt);
        assert_eq!(hs.dialogue_page, p);
    }
    house_update(&mut hs, &empty_input(), true, dt);
    assert!(!hs.dialogue_active);

    // Mesa del Tutorial (-60): prompt TUTORIAL y entrar con Z/Enter
    hs.player.x = -60.0;
    house_update(&mut hs, &empty_input(), false, dt);
    assert_eq!(hs.prompt, HOUSE_PROMPT_TUTORIAL);
    house_update(&mut hs, &empty_input(), true, dt);
    assert_eq!(hs.action, HOUSE_ACT_ENTER_TUTORIAL);

    // Puerta izquierda (-603.4): prompt EXIT y salir a Inkwell Isle 1
    hs.player.x = -580.0;
    house_update(&mut hs, &empty_input(), false, dt);
    assert_eq!(hs.prompt, HOUSE_PROMPT_EXIT);
    house_update(&mut hs, &empty_input(), true, dt);
    assert_eq!(hs.action, HOUSE_ACT_EXIT_WORLDMAP);
}

#[test]
fn tutorial_platforms_descend_target_parry_spheres_ghost_coin_and_exit() {
    use crate::intro::*;

    let dt = 1.0 / 60.0;
    let mut ts = core::mem::MaybeUninit::<TutorialState>::zeroed();
    tutorial_init(ts.as_mut_ptr(), 99);
    let mut ts = unsafe { ts.assume_init() };

    // 1. Descender por la plataforma one-way (y = 107.4) con Abajo + Z
    ts.player.x = 2020.0;
    ts.player.y = 107.4;
    ts.player.grounded = true;
    let mut down_jump = empty_input();
    down_jump.move_y = -1;
    down_jump.jump_pressed = true;
    tutorial_update(&mut ts, &down_jump, false, dt);
    assert!(!ts.player.grounded);
    for _ in 0..40 {
        tutorial_update(&mut ts, &empty_input(), false, dt);
    }
    assert!(ts.player.y < 0.0, "Cuphead debe descender bajo la plataforma: y={}", ts.player.y);

    // 2. Disparar al target de la piramide (20 HP) -> explota y libera el paso
    assert!(ts.pyramid_alive);
    ts.player.x = 3350.0;
    ts.player.y = TUT_GROUND_Y;
    ts.player.grounded = true;
    ts.player.facing = 1;
    let mut shoot_diag = empty_input();
    shoot_diag.move_x = 1;
    shoot_diag.move_y = 1;
    shoot_diag.lock_held = true;
    shoot_diag.shoot_held = true;
    let mut saw_explode = false;
    for _ in 0..90 {
        tutorial_update(&mut ts, &shoot_diag, false, dt);
        if (ts.tut_sfx & TUT_SFX_EXPLODE) != 0 {
            saw_explode = true;
        }
    }
    assert!(!ts.pyramid_alive && saw_explode, "La piramide debe destruirse tras 20 de dano");

    // 3. Parry Slap encadenado: esfera 0 -> 1 y carga super_meter
    ts.player.x = TUT_SPHERE_POS[0].0;
    ts.player.y = TUT_SPHERE_POS[0].1 - 50.0;
    ts.player.grounded = false;
    ts.player.parry_ready = true;
    ts.player.super_meter = 0.0;
    let mut parry_in = empty_input();
    parry_in.jump_pressed = true;
    tutorial_update(&mut ts, &parry_in, false, dt);
    assert_eq!(ts.active_sphere, 1);
    assert!((ts.player.super_meter - 10.0).abs() < 1e-3);
    assert!(ts.player.hitstop_timer > 0.15);

    // Esperar hitstop y probar Parry al fantasma de resurreccion
    for _ in 0..15 {
        tutorial_update(&mut ts, &empty_input(), false, dt);
    }
    ts.player.x = TUT_GHOST_X;
    ts.player.y = ts.ghost_y;
    ts.player.grounded = false;
    ts.player.parry_ready = true;
    tutorial_update(&mut ts, &parry_in, false, dt);
    assert!(ts.ghost_reviving);
    assert_ne!(ts.tut_sfx & TUT_SFX_REVIVE, 0);

    // 4. Recoger moneda y salir por la puerta final hacia la Casa de Elder Kettle
    for _ in 0..15 {
        tutorial_update(&mut ts, &empty_input(), false, dt);
    }
    ts.player.x = TUT_COIN_X;
    ts.player.y = TUT_COIN_Y - 50.0;
    tutorial_update(&mut ts, &empty_input(), false, dt);
    assert!(ts.coin_collected);
    assert_ne!(ts.tut_sfx & TUT_SFX_COIN, 0);

    ts.player.x = TUT_DOOR_X;
    ts.player.y = TUT_GROUND_Y;
    ts.player.grounded = true;
    tutorial_update(&mut ts, &empty_input(), false, dt);
    assert!(ts.prompt_exit);
    tutorial_update(&mut ts, &empty_input(), true, dt);
    assert_eq!(ts.action, TUT_ACT_EXIT_HOUSE);
}

#[test]
fn world_map_entries_follow_original_loaders() {
    use crate::worldmap::*;
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init(ms.as_mut_ptr(), 1);
    let mut ms = unsafe { ms.assume_init() };
    unsafe {
        assert_eq!(map_entry_at(&ms), 0);
        for id in [1u8, 2u8, 3u8, 4u8, 5u8, 6u8] {
            let (mut rx, mut ry) = (0.0f32, 0.0f32);
            assert!(map_entry_return_pos(id, &mut rx, &mut ry));
            // Al volver de un nivel el jugador queda justo fuera de la zona (evita reentrar al instante)
            map_place_player(&mut ms, rx, ry);
            assert_eq!((ms.x, ms.y), (rx, ry));
            assert_eq!(map_entry_at(&ms), 0, "entrada {id}");
        }
        map_place_player(&mut ms, -3.28, -4.99);
        assert_eq!(map_entry_at(&ms), 1);
        map_place_player(&mut ms, 0.57, 3.10);
        assert_eq!(map_entry_at(&ms), 2);
        map_place_player(&mut ms, 0.45, -8.71);
        assert_eq!(map_entry_at(&ms), 3);
        map_place_player(&mut ms, 12.06, 8.25);
        assert_eq!(map_entry_at(&ms), 4);
        map_place_player(&mut ms, 14.98, 2.04);
        assert_eq!(map_entry_at(&ms), 5);
        map_place_player(&mut ms, -13.75, 3.12);
        assert_eq!(map_entry_at(&ms), 6);
        for (id, x, y) in [(9u8, 0.85f32, -1.26f32), (10, 10.72, -6.33), (11, 6.71, 7.91), (12, 17.25, -2.72)] {
            let (mut rx, mut ry) = (0.0f32, 0.0f32);
            assert!(map_entry_return_pos(id, &mut rx, &mut ry));
            map_place_player(&mut ms, x, y);
            assert_eq!(map_entry_at(&ms), id, "entrada {id}");
        }
        assert!(!map_entry_return_pos(99, core::ptr::null_mut(), core::ptr::null_mut()));

        // Progression gates: Bridge 2 bloqueado sin MAP_GATE_FOREST, transitable al desbloquear
        map_place_player(&mut ms, 1.0, 1.35);
        let east = MapInput { move_x: 1, move_y: 0 };
        for _ in 0..120 {
            map_update_gated(&mut ms, &east, 1.0 / 60.0, 0);
        }
        assert!(ms.x < 2.2, "Bridge 2 debe bloquear sin Forest Follies: x={}", ms.x);
        for _ in 0..120 {
            map_update_gated(&mut ms, &east, 1.0 / 60.0, MAP_GATE_FOREST);
        }
        assert!(ms.x > 3.2, "Bridge 2 debe abrirse tras Forest Follies: x={}", ms.x);
    }
}
