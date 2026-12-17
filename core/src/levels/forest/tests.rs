//! Pruebas de la capa base de Forest Follies. Aun no hay traza Golden Master de este nivel: estas pruebas
//! solo fijan lo que sale directo del C# y de la escena (alturas, paredes, camara, pozo, salida).
use super::camera;
use super::game::{self, game, game_ref};
use super::geom::{Col, Dir, GROUND, box_cast};
use super::motor;
use super::movers;
use super::scene_gen::*;
use crate::types::*;
use core::mem::MaybeUninit;

const DT: f32 = 1.0 / 60.0;

fn input(mx: i8) -> InputState {
    InputState {
        move_x: mx,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        move_y: 0,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    }
}

fn fresh() -> Box<GameState> {
    let mut s: Box<MaybeUninit<GameState>> = Box::new_uninit();
    crate::game_init_forest(s.as_mut_ptr(), 7);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn run(s: &mut GameState, inp: InputState, frames: usize) {
    for _ in 0..frames {
        crate::game_update(s, &inp, DT);
    }
}

#[test]
fn platforming_start_level_and_card_follow_unity_events() {
    for init in [crate::game_init_forest, crate::game_init_tree] {
        let mut s = Box::<GameState>::new_uninit();
        init(s.as_mut_ptr(), 7);
        let mut s = unsafe { s.assume_init() };
        let x = s.x;
        let right = input(1);
        // Level.startPlatforming_cr + eventos de anim_level_platforming_intro_intro.
        run(&mut s, right, 59);
        assert_eq!(crate::platforming_intro_frame(&*s), -1);
        assert_eq!(s.anim_id, 0);
        run(&mut s, right, 1);
        assert_eq!(crate::platforming_intro_frame(&*s), 0);
        run(&mut s, right, 9);
        assert_eq!(s.intro_state, INTRO_STATE_BATTLE);
        run(&mut s, right, 1);
        assert_eq!(s.intro_state, INTRO_STATE_FIGHT);
        assert_eq!(crate::platforming_intro_frame(&*s), 4);
        assert_eq!(s.x, x);
        run(&mut s, right, 1);
        assert!(s.x > x);
        if s.level_id == LEVEL_TREE {
            // Primer paso de trace_platforming_level_1_2_20261210_144823.csv.
            assert!((s.x + 511.833344).abs() < 0.001);
        }
        run(&mut s, right, 56);
        assert_eq!(crate::platforming_intro_frame(&*s), 26);
        run(&mut s, right, 1);
        assert_eq!(crate::platforming_intro_frame(&*s), -1);
    }
}

fn flat(cx: f32, cy: f32, hw: f32, hh: f32, rot: f32) -> Col {
    Col { kind: GROUND, platform: false, fall_through: false, cx, cy, hw, hh, rot, sx: 1.0, mover: -1, sag: 0.0 }
}

#[test]
fn box_cast_flat_and_rotated() {
    // caja plana: tapa en y = 10
    let c = flat(0.0, 0.0, 100.0, 10.0, 0.0);
    let h = box_cast(&c, 0.0, 0.0, Dir::Down, (0.0, 100.0), 25.0, 0.5, 1000.0).unwrap();
    assert!((h.point - 10.0).abs() < 1e-3);
    assert!((h.distance - 89.5).abs() < 1e-3);
    // girada 45: la tapa mas alta dentro de [-25, 25] esta en x = -25 (lado izquierdo sube)
    let c = flat(0.0, 0.0, 100.0, 10.0, -45.0);
    let h = box_cast(&c, 0.0, 0.0, Dir::Down, (0.0, 200.0), 25.0, 0.5, 1000.0).unwrap();
    let expect = 25.0 + 10.0 * core::f32::consts::SQRT_2;
    assert!((h.point - expect).abs() < 1e-2, "{} vs {}", h.point, expect);
    // fuera de la franja lateral: no toca
    assert!(box_cast(&c, 0.0, 0.0, Dir::Down, (500.0, 200.0), 25.0, 0.5, 1000.0).is_none());
    // pared a la derecha
    let w = flat(100.0, 0.0, 10.0, 100.0, 0.0);
    let h = box_cast(&w, 0.0, 0.0, Dir::Right, (0.0, 0.0), 52.5, 0.5, 2000.0).unwrap();
    assert!((h.point - 90.0).abs() < 1e-3);
}

#[test]
fn spawn_lands_on_ground_004() {
    let mut s = fresh();
    // Ground_004: Solid 8000x500 en (1514, -346): tapa en -96; spawns.playerOneSingle = (-520, -93)
    assert!(s.grounded);
    assert!((s.y - -96.0).abs() < 0.01, "y = {}", s.y);
    run(&mut s, input(0), 30);
    assert!(s.grounded);
    assert!((s.y - -96.0).abs() < 0.01);
    assert_eq!(s.hp, 3);
}

#[test]
fn camera_starts_on_path_and_follows_forward() {
    let mut s = fresh();
    assert_eq!(game::camera_pos(&s), CAMERA_PATH[0]);
    run(&mut s, input(1), 240);
    let (cx, cy) = game::camera_pos(&s);
    // moveX: la camara sigue la x del jugador sobre el primer tramo (y = 185 constante)
    assert!((cy - 185.0).abs() < 0.01);
    assert!((cx - s.x).abs() < 40.0, "cam {} jugador {}", cx, s.x);
    assert_eq!(s.cam_x, cx);
}

#[test]
fn camera_left_wall_blocks_player() {
    let mut s = fresh();
    run(&mut s, input(1), 300); // avanza ~2450 px
    let cam_x = game::camera_pos(&s).0;
    run(&mut s, input(-1), 240);
    let wall = game::camera_pos(&s).0 - camera::HALF_W;
    // ClampToBounds: x >= left.pos.x + Width/2
    assert!(s.x >= wall + 25.0 - 0.01, "x {} pared {}", s.x, wall);
    assert!(s.x < cam_x, "el jugador deberia haber retrocedido");
}

#[test]
fn level_left_bound_clamps() {
    let mut s = fresh();
    run(&mut s, input(-1), 120);
    // la pared izquierda de la camara (-86 - 789) queda antes que Level.Left (-840)
    let wall = game::camera_pos(&s).0 - camera::HALF_W;
    assert!((s.x - (wall + 25.0).max(LEVEL_LEFT + 25.0)).abs() < 0.5, "x = {}", s.x);
}

#[test]
fn jump_lands_back_on_flat_ground() {
    let mut s = fresh();
    let mut j = input(0);
    j.jump_pressed = true;
    j.jump_held = true;
    crate::game_update(&mut *s, &j, DT);
    assert!(!s.grounded);
    j.jump_pressed = false;
    run(&mut s, j, 20);
    assert!(s.y > -96.0 + 50.0);
    run(&mut s, input(0), 90);
    assert!(s.grounded);
    assert!((s.y - -96.0).abs() < 0.01);
}

#[test]
fn pit_knocks_up_and_hurts() {
    let mut s = fresh();
    let pit = camera::pit_y(&game_ref(&s).cam);
    s.grounded = false;
    s.y = pit - 1.0;
    game(&mut s).rays = motor::raycasts(game_ref(&s), s.x, s.y);
    run(&mut s, input(0), 1);
    assert_eq!(s.hp, 2);
    assert_eq!(game_ref(&s).knock_t >= 0.0, true);
    assert!(s.y > pit - 1.0, "lo lanza hacia arriba");
    // platformingPitKnockUpPower * 1.3 = -1.95 (el cuadro ya aplico gravedad o no, segun el orden)
    assert!(s.y_norm < -1.5);
    // invulnerable: un segundo pozo seguido no quita vida
    s.y = pit - 1.0;
    s.grounded = false;
    run(&mut s, input(0), 1);
    assert_eq!(s.hp, 2);
}

#[test]
fn moving_platform_pingpong() {
    // Platform_Floating_001: path (200,0) -> (-200,0) a 200 px/s, goingUp = false (va de 1 a 0)
    let i = MOVERS.iter().position(|m| m.speed == 200.0 && m.p0.0 == 200.0).unwrap();
    let m = MOVERS[i];
    let mut st = movers::init_movers()[i];
    movers::step_mover(&m, &mut st, DT);
    assert!((st.x - (m.ox - 200.0)).abs() < 0.01, "arranca en path.Lerp(1)");
    for _ in 0..121 {
        movers::step_mover(&m, &mut st, DT);
    }
    assert!((st.x - (m.ox + 200.0)).abs() < 8.0, "x = {}", st.x);
    for _ in 0..125 {
        movers::step_mover(&m, &mut st, DT);
    }
    assert!((st.x - (m.ox - 200.0)).abs() < 8.0, "vuelve, x = {}", st.x);
}

#[test]
fn coins_collect_within_range() {
    let mut s = fresh();
    let (cx, cy) = COINS[0];
    s.x = cx;
    s.y = cy - 62.0;
    s.grounded = true;
    game(&mut s).rays = motor::raycasts(game_ref(&s), s.x, s.y);
    super::game::update(&mut s, DT);
    let (c, ev) = super::coins(&s);
    assert_eq!(c & 1, 1);
    assert_eq!(ev & 1, 1);
}

#[test]
fn exit_walks_and_completes() {
    let mut s = fresh();
    s.x = EXIT_X + 1.0;
    // pone el jugador sobre el suelo bajo la salida
    s.y = 400.0;
    s.grounded = false;
    game(&mut s).cam.x = EXIT_X;
    game(&mut s).cam.y = -36.0;
    game(&mut s).rays = motor::raycasts(game_ref(&s), s.x, s.y);
    run(&mut s, input(0), 2);
    assert_eq!(super::exit_state(&s), super::EXIT_WALKING);
    let x0 = s.x;
    run(&mut s, input(-1), 30);
    assert!(s.x > x0, "platformingExit_cr camina a la derecha sin entrada");
    run(&mut s, input(0), 120);
    assert_eq!(super::exit_state(&s), super::EXIT_DONE);
    assert!(s.level_won && s.win_timer >= 3.425 && s.win_timer < 6.425);
    let fade = s.win_timer;
    run(&mut s, input(0), 12);
    assert!((s.win_timer - fade - 0.2).abs() < 0.001);
}

#[test]
fn walks_the_whole_first_stretch_without_falling() {
    // De la salida hasta x ~ 2000 el suelo es Ground_004 (plano) con un tocon solido (low_stump_0002)
    let mut s = fresh();
    super::enemies::clear(&mut game(&mut s).en); // solo geometria: sin enemigos
    run(&mut s, input(1), 400);
    assert_eq!(s.hp, 3);
    // el tocon en x 2086 tapa el paso andando: el jugador queda frenado contra su pared
    let stump_left = 2086.0 + 14.53 - 162.42 * 0.5;
    assert!(s.x <= stump_left - 25.0 + 0.5, "x = {}", s.x);
    assert!(s.x > 1900.0, "x = {}", s.x);
    assert!(s.grounded);
}

#[test]
fn death_progress_grows_along_path() {
    let mut s = fresh();
    let p0 = game::death_progress(&s);
    run(&mut s, input(1), 200);
    let p1 = game::death_progress(&s);
    assert!(p1 > p0 && p1 < 0.2, "{} -> {}", p0, p1);
}

/// Bot tonto: camina y salta. Con la maquina de bellotas apagada (aun no hay enemigos) debe llegar a la salida.
#[test]
fn bot_reaches_exit_when_acorn_maker_is_gone() {
    let mut s = fresh();
    for &i in ACORN_MAKER_COLS.iter() {
        game(&mut s).set_col_enabled(i, false);
    }
    let mut done = false;
    let mut last_x = s.x;
    let mut stuck = 0;
    let mut hold = 0;
    for f in 0..60 * 120 {
        let mut i = input(1);
        if hold > 0 {
            i.jump_held = true;
            hold -= 1;
        }
        if s.grounded && (stuck > 3 || f % 50 == 0) {
            i.jump_pressed = true;
            i.jump_held = true;
            hold = 12;
        }
        let pits = game_ref(&s).pit_hits;
        crate::game_update(&mut *s, &i, DT);
        if game_ref(&s).pit_hits != pits {
            println!("f{} PIT x={:.0} y={:.0} hp={}", f, s.x, s.y, s.hp);
        }
        if (s.x - last_x).abs() < 0.5 {
            stuck += 1
        } else {
            stuck = 0
        }
        if stuck == 120 {
            println!("f{} STUCK x={:.0} y={:.0} g={}", f, s.x, s.y, s.grounded);
        }
        last_x = s.x;
        if f % 300 == 0 {
            println!(
                "f{} x={:.0} y={:.0} g={} cam=({:.0},{:.0}) hp={}",
                f,
                s.x,
                s.y,
                s.grounded,
                game_ref(&s).cam.x,
                game_ref(&s).cam.y,
                s.hp
            );
        }
        if s.hp <= 0 {
            s.hp = 3;
        }
        if super::exit_state(&s) == super::EXIT_DONE {
            println!("f{} EXIT", f);
            done = true;
            break;
        }
    }
    assert!(done, "no llego a la salida: x = {}", s.x);
}

#[test]
fn acorn_maker_blocks_until_disabled() {
    let mut s = fresh();
    let c = COLLIDERS[ACORN_MAKER_COLS[1] as usize];
    s.x = c.cx - 200.0;
    s.y = 200.0;
    s.grounded = false;
    game(&mut s).cam.x = s.x;
    game(&mut s).cam.y = 59.0;
    game(&mut s).rays = motor::raycasts(game_ref(&s), s.x, s.y);
    run(&mut s, input(1), 120);
    assert!(s.x < c.cx - c.hw - 24.0, "la maquina frena: x = {}", s.x);
    for &i in ACORN_MAKER_COLS.iter() {
        game(&mut s).set_col_enabled(i, false);
    }
    run(&mut s, input(1), 60);
    assert!(s.x > c.cx + 50.0, "sin collider pasa: x = {}", s.x);
}
