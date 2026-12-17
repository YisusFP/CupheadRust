//! Pruebas del armazon del arbol: la escena carga y Cuphead cae sobre el suelo del spawn.
use crate::types::*;

#[test]
fn tree_spawns_on_ground() {
    let mut s = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init_tree(s.as_mut_ptr(), 7);
    let s = unsafe { s.assume_init_mut() };
    assert_eq!(s.level_id, LEVEL_TREE);
    assert!(s.grounded, "y={}", s.y);
    assert!((s.y - -359.77).abs() < 0.5, "y={}", s.y);
}

#[test]
fn dragonfly_death_unlocks_camera_and_allows_exit() {
    let mut s = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init_tree(s.as_mut_ptr(), 7);
    let s = unsafe { s.assume_init_mut() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s.x = 18650.0;
    s.y = 5528.0;
    s.ground_y = 5528.0;
    s.grounded = true;
    super::set_camera(s, 18650.0, 5699.0, 5699.0);

    let idle = InputState {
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
    for _ in 0..10 {
        crate::game_update(s, &idle, 1.0 / 60.0);
    }
    assert!(super::game::game_ref(s).cam.locked, "camera should lock near dragonfly");

    // Matar a la libelula por dano de bala / circle_hits + apply_damage
    let (bx, by, _, _) = super::enemies::dragonfly::bounds(&super::game::game_ref(s).en.dragonfly).unwrap();
    assert!(super::enemies::circle_hits(s, bx, by, 10.0));
    super::enemies::apply_damage(s, 500.0);
    assert!(!super::game::game_ref(s).cam.locked, "camera must unlock on dragonfly death");

    // Colocar en la plataforma final y caminar a la derecha hasta EXIT_X
    s.x = 19450.0;
    s.y = 5528.0;
    s.ground_y = 5528.0;
    s.grounded = true;
    let right = InputState { move_x: 1, ..idle };
    for _ in 0..600 {
        s.hp = 3; // mantener vivo en la prueba de recorrido hasta la meta
        crate::game_update(s, &right, 1.0 / 60.0);
        if super::exit_state(s) == super::EXIT_DONE {
            break;
        }
    }
    assert_eq!(super::exit_state(s), super::EXIT_DONE, "x={}, cam.x={}", s.x, super::camera_pos(s).0);
}

/// TreePlatformingLevelLog.Shoot creates one projectile per animation event.
/// Leave the camera at spawn so unseen shots have to expire by lifetime.
#[test]
fn tree_log_shots_survive_overlapping_offscreen_volleys() {
    use super::enemies::log_anim::STATES;
    let mut s = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init_tree(s.as_mut_ptr(), 12345);
    let s = unsafe { s.assume_init_mut() };
    let pad: InputState = unsafe { core::mem::zeroed() };
    let dt = 1.0 / 60.0;
    let mut count = 0;
    for frame in 0..1500 {
        s.hp = 5;
        crate::game_update(s, &pad, dt);
        let en = super::enemies_ref(s);
        // Logstacker A/B/C clips all emit Shoot at 0.125 seconds.
        let events = en.handlers.iter().flat_map(|h| &h.logs[..h.n as usize]).filter(|l| {
            let (_, _, attack, legs) = STATES[l.ty as usize];
            l.ty < 3 && (l.st == attack || l.st == legs) && l.t >= 0.125 && l.t - dt < 0.125
        }).count();
        let created = en.log_shots.iter().filter(|s| s.active && s.life <= dt).count();
        assert_eq!(created, events, "lost Shoot event at frame {frame}");
        count += created;
    }
    assert!(count > super::enemies::log_shot::LOG_SHOTS);
}
