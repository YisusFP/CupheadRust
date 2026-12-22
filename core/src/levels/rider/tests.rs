//! Reglas de `Rider` sin motor del jugador. Con el motor real las prueban `custom/tests/engine.rs` y los columpios y
//! vagones de `clown/tests`.
use super::super::boss::test_state;
use super::super::platform::{Ease, LAND_REACH};
use super::*;

const FLOOR: f32 = -250.0;

/// Dos tapas de 100 px: la 0 en (0, -100) y la 1 en (400, 50).
fn two() -> [MovingPlatform; 2] {
    [MovingPlatform::new(0.0, -100.0, 50.0), MovingPlatform::new(400.0, 50.0, 50.0)]
}

fn put(s: &mut GameState, x: f32, y: f32, grounded: bool) {
    (s.x, s.y, s.ground_y, s.grounded, s.y_norm, s.jump_timer) = (x, y, y, grounded, 0.0, 0.0);
}

#[test]
fn in_the_air_the_highest_reachable_top_is_the_ground() {
    let mut s = test_state(1);
    let stack = [MovingPlatform::new(0.0, -100.0, 50.0), MovingPlatform::new(0.0, 0.0, 50.0)];
    let mut r = Rider::NONE;
    for (x, y, want) in [
        (0.0, 80.0, 0.0),
        (0.0, -19.0, 0.0),    // hasta 20 px bajo la tapa todavia cuenta
        (0.0, -21.0, -100.0), // de ahi para abajo la atraviesa
        (0.0, -130.0, FLOOR),
        (50.0 + LAND_REACH - 0.02, 80.0, 0.0),
        (50.0 + LAND_REACH + 0.02, 80.0, FLOOR),
    ] {
        put(&mut s, x, y, false);
        r.before_player(&mut s, 2, FLOOR, |i| Some(stack[i]));
        assert_eq!(s.ground_y, want, "en ({x}, {y})");
        r.before_player(&mut s, 2, FLOOR, |i| Some(stack[1 - i]));
        assert_eq!(s.ground_y, want, "sin importar el orden");
    }
    // la que no existe ahora no sostiene
    put(&mut s, 0.0, 80.0, false);
    r.before_player(&mut s, 2, FLOOR, |i| (i == 0).then_some(stack[i]));
    assert_eq!(s.ground_y, -100.0);
}

#[test]
fn it_notes_the_surface_and_travels_with_it() {
    let (mut s, mut p, mut r) = (test_state(1), two(), Rider::NONE);
    put(&mut s, 30.0, -100.0, true);
    r.after_player(&mut s, 2, FLOOR, |i| Some(p[i]));
    assert_eq!((r.ride, r.riding(2)), (0, Some(0)));
    p[0].move_to(60.0, -40.0, 1.0, Ease::Linear);
    for _ in 0..30 {
        p[0].step(1.0 / 60.0);
        r.before_player(&mut s, 2, FLOOR, |i| Some(p[i]));
        r.after_player(&mut s, 2, FLOOR, |i| Some(p[i]));
    }
    assert!((s.x - 60.0).abs() < 0.01 && (s.y + 70.0).abs() < 0.01 && s.grounded && r.ride == 0);
    // parado en el suelo no va sobre nadie, y ahi lo deja
    put(&mut s, 30.0, FLOOR, true);
    r.after_player(&mut s, 2, FLOOR, |i| Some(p[i]));
    r.before_player(&mut s, 2, FLOOR, |i| Some(p[i]));
    assert_eq!((r.ride, s.ground_y, s.grounded), (-1, FLOOR, true));
}

#[test]
fn leaving_the_edge_or_losing_the_surface_drops_the_player_with_coyote() {
    let (mut s, p) = (test_state(1), two());
    let falling = |s: &GameState| !s.grounded && s.ground_y == FLOOR && s.jump_timer == -crate::player::COYOTE_TIME;
    // camino fuera del borde
    let mut r = Rider { ride: 0, ignore: -1 };
    put(&mut s, 50.0 + LAND_REACH + 1.0, -100.0, true);
    r.after_player(&mut s, 2, FLOOR, |i| Some(p[i]));
    assert!(r == Rider::NONE && falling(&s));
    // la superficie desaparecio debajo de el
    let mut r = Rider { ride: 0, ignore: -1 };
    put(&mut s, 0.0, -100.0, true);
    r.before_player(&mut s, 2, FLOOR, |_| None);
    assert!(r == Rider::NONE && falling(&s) && s.y == -100.0);
}

#[test]
fn it_prefers_the_one_it_was_riding() {
    let mut s = test_state(1);
    let pair = [MovingPlatform::new(0.0, 0.0, 50.0), MovingPlatform::new(100.0, 0.0, 50.0)];
    for ride in [0, 1] {
        put(&mut s, 50.0, 0.0, true);
        let mut r = Rider { ride, ignore: -1 };
        r.after_player(&mut s, 2, FLOOR, |i| Some(pair[i]));
        assert_eq!(r.ride, ride, "las dos lo sostienen: se queda en la suya");
    }
}

#[test]
fn dropping_through_ignores_that_surface_until_it_is_behind() {
    let (mut s, p) = (test_state(1), two());
    let all = |i: usize| Some(p[i]);
    let mut r = Rider { ride: 1, ignore: -1 };
    put(&mut s, 400.0, 50.0, true);
    assert!(r.can_drop_through(&s, 2, all));
    assert!(!r.can_drop_through(&s, 1, all), "solo las primeras `n` se atraviesan");
    assert!(!r.can_drop_through(&s, 2, |_| None));
    s.grounded = false;
    assert!(!r.can_drop_through(&s, 2, all), "en el aire no");
    s.grounded = true;
    r.drop_through(&mut s, 2, FLOOR);
    assert_eq!((r, s.grounded, s.ground_y, s.y_norm), (Rider { ride: -1, ignore: 1 }, false, FLOOR, 0.0));
    assert!(!r.can_drop_through(&s, 2, all));
    for (y, ignore) in [(45.0, 1), (30.0, 1), (29.9, -1)] {
        s.y = y;
        r.before_player(&mut s, 2, FLOOR, all);
        assert_eq!((r.ignore, s.ground_y), (ignore, FLOOR), "en y = {y}");
    }
    // tambien se olvida al salir por un lado o al aterrizar
    for (x, grounded) in [(500.0, false), (400.0, true)] {
        put(&mut s, x, 45.0, grounded);
        let mut r = Rider { ride: -1, ignore: 1 };
        r.before_player(&mut s, 2, FLOOR, all);
        assert_eq!(r.ignore, -1);
    }
    // sin superficie debajo no hace nada
    let mut none = Rider::NONE;
    put(&mut s, 0.0, FLOOR, true);
    none.drop_through(&mut s, 2, FLOOR);
    assert!(s.grounded && none == Rider::NONE);
}

#[test]
fn an_index_out_of_range_carries_nobody() {
    // un buffer en ceros dice "voy sobre la 0" aunque el nivel no tenga superficies
    let mut s = test_state(1);
    for ride in [0, 5, i8::MAX, i8::MIN] {
        put(&mut s, 0.0, FLOOR, true);
        let mut r = Rider { ride, ignore: ride };
        r.before_player(&mut s, 0, FLOOR, |_| panic!("no hay superficies"));
        assert!(s.grounded && r.riding(0).is_none());
        r.after_player(&mut s, 0, FLOOR, |_| panic!("no hay superficies"));
        assert_eq!(r, Rider::NONE);
    }
}
