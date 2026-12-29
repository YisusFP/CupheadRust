//! Pruebas y calibracion contra las trazas de Steam platforming_level_2_2 del 2026-12-21 (las cifras estan
//! copiadas aqui: ninguna prueba abre archivos).

mod shots;
mod steam_anim;

use super::enemies::{self, cannon, ducks, tuba, wall};
use super::game::{self, Funhouse, game, game_ref};
use super::scene_gen::{COINS, EXIT_X, SWITCHES};
use super::{gravity, motor};
use crate::types::*;
use core::mem::MaybeUninit;

fn new_level() -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    crate::game_init_funhouse(s.as_mut_ptr(), 0x1234_5678);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn input(move_x: i8) -> InputState {
    InputState {
        move_x,
        move_y: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    }
}

/// Un cuadro invulnerable y sin enemigos moviles aleatorios: solo terreno.
fn step(s: &mut GameState, move_x: i8) {
    s.invuln_timer = 1.0;
    game(s).en.jacks.timer = [1.0e9; 6];
    crate::game_update(s, &input(move_x), 1.0 / 60.0);
}

/// Deja al jugador apoyado cerca de (x, y) con la gravedad indicada y la camara encima.
fn place(s: &mut GameState, x: f32, y: f32, reversed: bool) {
    s.x = x;
    s.y = y;
    s.grounded = true;
    s.y_norm = 0.0;
    let g = game(s);
    g.reversed = reversed;
    g.cam.x = x;
    game::reset_rays(s);
    let fy = if reversed { -y } else { y };
    let r = motor::raycasts(game_ref(s), x, fy);
    game(s).rays = r;
}

fn near(a: f32, b: f32, eps: f32) {
    assert!((a - b).abs() <= eps, "{a} != {b}");
}

#[test]
fn state_fits_in_level_data() {
    assert!(core::mem::size_of::<Funhouse>() <= crate::levels::LEVEL_WORDS * 8);
    assert!(core::mem::align_of::<Funhouse>() <= 8);
}

#[test]
fn spawn_is_grounded_like_steam() {
    let mut s = new_level();
    assert!(s.grounded);
    near(s.y, -185.9975, 0.05);
    for _ in 0..30 {
        step(&mut s, 0);
    }
    near(s.x, -460.0, 0.001);
    near(s.y, -185.9975, 0.05);
    let (cx, cy) = game::camera_pos(&s);
    near(cx, -86.0, 0.01);
    near(cy, 145.0, 0.01);
}

#[test]
fn gravity_flip_jumps_twice_the_collider_center() {
    let mut s = new_level();
    s.y = 13.68;
    gravity::flip(&mut s);
    near(s.y, 127.68, 0.001);
    assert!(game::gravity_reversed(&s));
    gravity::flip(&mut s);
    near(s.y, 13.68, 0.001);
    assert!(!game::gravity_reversed(&s));
}

#[test]
fn switch_parry_flips_without_meter_or_parry_count() {
    let mut s = new_level();
    let (x, y) = (SWITCHES[0].0, SWITCHES[0].1);
    s.x = x;
    s.parry_timer = 0.1;
    let (meter, count) = (s.super_meter, s.parries_count);
    assert!(enemies::hits::try_parry(&mut s, y));
    assert_eq!((s.super_meter, s.parries_count), (meter, count));
    assert!(game_ref(&s).flip_pending);
}

#[test]
fn reversed_gravity_walks_on_ceilings() {
    // Steam 220056 f3664: techo inclinado de la plataforma con la chevron (espejada con el cuaternion en x).
    let mut s = new_level();
    place(&mut s, 15262.73, 364.0, true);
    step(&mut s, 0);
    assert!(s.grounded);
    near(s.y, 364.0, 0.6);
}

#[test]
fn moving_floor_drags_after_the_second_grounded_frame() {
    // Steam 220056 f3928-3930: +100 px/s sobre lv2-2_large-platform2.
    let mut s = new_level();
    place(&mut s, 16062.55, -157.97, false);
    for _ in 0..3 {
        step(&mut s, 0);
    }
    let x = s.x;
    step(&mut s, 0);
    near(s.x - x, 100.0 / 60.0, 0.01);
    assert!(s.grounded);
}

#[test]
fn closed_mouth_blocks_until_the_wall_is_passed() {
    // Steam 220413 f1125: el jugador se detiene en x = 5797.35 contra el bloqueo de la boca.
    let mut s = new_level();
    place(&mut s, 5700.0, -185.0, false);
    game(&mut s).en.walls.list[0].t = 1.0e9;
    for _ in 0..60 {
        step(&mut s, 1);
    }
    near(s.x, 5797.35, 0.05);
    assert_eq!(game_ref(&s).en.walls.list[0].st, wall::W_LOCKED);
    wall::die(&mut s, 0);
    for _ in 0..30 {
        step(&mut s, 1);
    }
    assert!(s.x > 5900.0);
}

#[test]
fn duck_car_and_tuba_colliders_match_steam() {
    let d = ducks::Duck { on: true, kind: ducks::D_BIG, top: false, x: 813.15, hp: 13.0, dead_t: -1.0, t: 0.0 };
    let c = ducks::circle(&d);
    near(c.0, 728.83, 0.05);
    near(c.1, 129.6, 0.05);
    near(c.2, 86.95, 0.01);
    let small = ducks::circle(&ducks::Duck { kind: ducks::D_SMALL, x: 1685.0, ..d });
    near(small.1, -113.7, 0.05);
    near(small.2, 79.26, 0.01);
    let car = ducks::Car { on: true, flip: false, idx: 0, x: 0.0, y: 541.0, speed: 400.0, t: 0.0 };
    near(car.body().1, 527.4, 0.01);
    near(car.body().2, 172.68, 0.05);
    near(car.body().3, 56.21, 0.05);
    let s = new_level();
    let t = game_ref(&s).en.tubas.list;
    let b = tuba::body(&t[1], 1).unwrap();
    near(b.0, 18845.5, 0.05);
    near(b.1, 378.2, 0.05);
    near(tuba::body(&t[0], 0).unwrap().1, -51.23, 0.05);
}

#[test]
fn star_cannon_path_is_linear_and_starts_downwards() {
    // Steam 220056: StarCannon (5) 148 -> 133 en 90 cuadros y sigue hasta 163.
    let mut c = cannon::init(&mut 1).list[0];
    near(cannon::pos(&c, 0).1, 148.0, 0.01);
    c.osc = 1.0;
    near(cannon::pos(&c, 0).1, 133.0, 0.01);
    c.osc = 0.0;
    near(cannon::pos(&c, 0).1, 163.0, 0.01);
}

#[test]
fn first_wave_spawns_cars_then_ducks() {
    let mut s = new_level();
    let (mut cars, mut birds) = (None, None);
    for f in 0..600 {
        let mx = i8::from(s.x < 100.0);
        step(&mut s, mx);
        let en = &game_ref(&s).en.ducks;
        if cars.is_none() && en.cars.iter().any(|c| c.on) {
            cars = Some(f);
        }
        if birds.is_none() && en.ducks.iter().any(|d| d.on) {
            birds = Some(f);
        }
    }
    // duckDelay 2 s frente a carDelay 0.1 s (Steam: 114 cuadros de diferencia).
    let gap: i32 = birds.unwrap() - cars.unwrap();
    assert!((113..=116).contains(&gap), "{gap}");
}

#[test]
fn killing_an_enemy_breaks_pacifist() {
    let mut s = new_level();
    assert!(game::is_pacifist(&s));
    let en = &mut game(&mut s).en;
    en.ducks.ducks[0] =
        ducks::Duck { on: true, kind: ducks::D_SMALL, top: false, x: 0.0, hp: ducks::SMALL_HP, dead_t: -1.0, t: 0.0 };
    let c = ducks::circle(&en.ducks.ducks[0]);
    assert!(enemies::hits::circle_hits(&mut s, c.0, c.1, 5.0));
    assert!(enemies::hits::target_damageable(&s));
    enemies::hits::apply_damage(&mut s, ducks::SMALL_HP);
    assert!(!game::is_pacifist(&s));
    assert!(!game_ref(&s).en.ducks.ducks[0].on);
}

#[test]
fn coins_and_exit() {
    let mut s = new_level();
    let (x, y) = COINS[0];
    place(&mut s, x, y - 62.0, false);
    s.grounded = false; // la moneda flota: se toca saltando
    step(&mut s, 0);
    assert_eq!(game::coins(&s).0 & 1, 1);
    s.x = EXIT_X + 1.0;
    for _ in 0..200 {
        step(&mut s, 0);
    }
    assert!(s.level_won);
    assert_eq!(game::exit_state(&s), game::EXIT_DONE);
}

#[test]
fn views_and_long_run_do_not_break() {
    let mut s = new_level();
    let mut v = super::view::FunhouseView::default();
    let mut shapes = [[0.0f32; 6]; 256];
    for (k, x) in [0.0f32, 5500.0, 9000.0, 14500.0, 16800.0, 20500.0, 23100.0].into_iter().enumerate() {
        place(&mut s, x, -100.0, k % 2 == 1);
        for f in 0..600 {
            step(&mut s, if f % 200 < 100 { 1 } else { -1 });
            s.hp = 3;
        }
        assert_eq!(super::view::funhouse_view(&s, &mut v), 1);
        assert!(super::view::funhouse_debug_shapes(&s, shapes.as_mut_ptr(), 256) > 0);
        assert!(s.x.is_finite() && s.y.is_finite());
    }
}

#[test]
fn falling_up_hits_a_pit_above_the_camera() {
    let mut s = new_level();
    place(&mut s, 16500.0, 300.0, true);
    s.grounded = false;
    let mut top = 0.0f32;
    let hp = s.hp;
    for _ in 0..120 {
        s.invuln_timer = 0.0;
        motor::before_player(&mut s, &input(0), 1.0 / 60.0);
        s.y = -s.y; // before_player lo dejo en el marco reflejado
        if s.hp < hp {
            break;
        }
        s.y += 15.0;
        top = top.max(s.y);
    }
    assert_eq!(s.hp, hp - 1);
    // 500 sobre la camara, y el impulso devuelve hacia abajo (y_norm < 0 es "arriba" en el marco reflejado)
    near(s.y, game_ref(&s).cam.y + 500.0, 0.5);
    assert!(s.y_norm < 0.0 && game_ref(&s).reversed);
}

/// AbstractPlayerSuper copia localScale.y y el fantasma niega LookDirection.y: colgado del techo sale hacia abajo y sigue
/// la direccion pulsada, no la reflejada.
#[test]
fn ghost_super_hangs_with_reversed_gravity() {
    let mut s = new_level();
    crate::game_set_super(&mut s, SUPER_GHOST);
    while !game::gravity_reversed(&s) {
        gravity::flip(&mut s);
    }
    s.super_meter = SUPER_METER_MAX;
    crate::game_update(&mut s, &InputState { ex_pressed: true, ..input(0) }, 1.0 / 60.0);
    while crate::weapons::loadout::super_world_paused(&s) {
        crate::game_update(&mut s, &input(0), 1.0 / 60.0);
    }
    let ghost = |s: &GameState| crate::weapons::loadout::ws_ref(s).arts.ghost;
    let start = ghost(&s);
    near(start.center().1, start.y - 175.0, 0.01);
    for _ in 0..40 {
        crate::game_update(&mut s, &InputState { move_y: 1, ..input(0) }, 1.0 / 60.0);
    }
    assert!(ghost(&s).y > start.y + 5.0, "arriba en el mando es arriba en el mundo");
}
