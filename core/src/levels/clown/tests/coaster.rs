use super::super::coaster::{FRONT_START_X, N_CARS};
use super::*;

/// La pelea en `stage` con el tren cruzando la pantalla, la locomotora en `x`.
fn with_train(stage: u8, x: f32) -> Box<GameState> {
    let mut s = at_stage(DIFF_NORMAL, stage, 1);
    let g = game(&mut s);
    g.spawn_in = 999.0;
    g.train.call(stage);
    if stage == SWING {
        g.t = 6.0;
    }
    until(&mut s, moving);
    let g = game(&mut s);
    g.mobs.clear();
    g.shots.clear();
    g.gold.clear();
    g.train.x = x;
    s
}

/// Ya arranco por la via de adelante (antes espera a la derecha de la pantalla, con sus cajas puestas).
fn moving(g: &ClownState) -> bool {
    g.train.in_front() && g.train.x < FRONT_START_X
}

/// Cuadros hasta que se cumple `f`.
fn until(s: &mut GameState, f: impl Fn(&ClownState) -> bool) -> u32 {
    for n in 0..60 * 40 {
        if f(game(s)) {
            return n;
        }
        update(s, DT);
        game(s).spawn_in = 999.0;
    }
    panic!("nunca paso");
}

#[test]
fn every_piece_sits_where_steam_recorded_it() {
    // (1446) con el centro de la locomotora en 506.07
    let s = with_train(BALLOON, 506.07);
    let cars = pieces(&s, PieceKind::TrainCar);
    assert_eq!(cars.len(), N_CARS);
    let steam = [791.3, 1051.9, 1316.2, 1580.5, 1844.8, 2109.1, 2373.4, 2637.7, 2902.0, 3166.3];
    for (i, (car, x)) in cars.iter().zip(steam).enumerate() {
        // tapas: -233.52 + 58.7 el enganche; de -233.4 a -238.2 los vagones
        let top = if i == 0 { -174.8 } else { -174.7 - 0.6 * (i as f32 - 1.0) };
        assert!(close(car.x, x, 0.15) && close(car.y, top, 0.05) && car.half_w == 136.3, "{i}: {car:?}");
    }
    let riders = pieces(&s, PieceKind::TrainRider);
    let steam = [(1520.6, -157.5), (1640.0, -157.5), (2577.8, -159.9), (2697.2, -159.9)];
    assert_eq!(riders.len(), steam.len());
    for (r, (x, y)) in riders.iter().zip(steam) {
        assert!(close(r.x, x, 0.15) && close(r.y, y, 0.1) && close(r.half_w, 46.7, 0.1), "{r:?}");
    }
    let nose = pieces(&s, PieceKind::TrainNose)[0];
    assert!(close(nose.x, 432.2, 0.05) && nose.y == -54.0 && nose.pink);
    let engine = pieces(&s, PieceKind::TrainEngine)[0];
    assert!((engine.x, engine.y, engine.half_w) == (506.07, -178.2, 141.5));
}

#[test]
fn it_starts_with_phase_two_and_is_harmless_in_the_back() {
    for (difficulty, first) in [(DIFF_NORMAL, (4.0, 6.0)), (DIFF_HARD, (2.0, 3.0))] {
        for seed in 1..8 {
            let mut s = start(difficulty, seed);
            for _ in 0..600 {
                update(&mut s, DT);
                assert!(!game(&mut s).train.in_front(), "durante la fase 1 no pasa");
            }
            let max = s.enemy.max_hp;
            apply_damage(&mut s, max * 0.17 + 1.0);
            let wait = until(&mut s, moving) as f32 * DT;
            // Steam (Regular): 668 cuadros del umbral a que se mueve, con `first` de 4 a 6 s
            let speed = PROPS[difficulty as usize].coaster[0].as_ref().unwrap().speed;
            let lap = 2351.0 / 0.95335 / speed + 1.0;
            assert!(wait > first.0 + lap - 0.1 && wait < first.1 + lap + 0.15, "{wait}");
            assert!(close(game(&mut s).train.x, FRONT_START_X - speed * DT, 0.01));
        }
    }
    // mientras da la vuelta no hay nada que tocar
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    game(&mut s).train.call(BALLOON);
    for _ in 0..200 {
        game(&mut s).spawn_in = 999.0;
        update(&mut s, DT);
        assert!(!hits_player(&mut s, 0.0, -170.0, 2000.0, 60.0) && pieces(&s, PieceKind::TrainCar).is_empty());
    }
}

#[test]
fn simple_has_no_coaster() {
    let mut s = at_stage(DIFF_EASY, BALLOON, 1);
    game(&mut s).train.call(BALLOON);
    for _ in 0..60 * 30 {
        update(&mut s, DT);
        assert!(!game(&mut s).train.in_front());
    }
}

#[test]
fn the_last_train_waits_for_the_carousel_to_open() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    game(&mut s).train.call(SWING);
    until(&mut s, moving);
    // Steam: se abrio cerca del 3528 y el tren salio en el 3692
    let t = game(&mut s).t - 5.5;
    assert!(close(t, 165.0 / 60.0, 0.12), "{t}");
}

#[test]
fn it_finishes_its_lap_before_changing_speed() {
    let mut s = with_train(BALLOON, 0.0);
    let speed = |s: &mut GameState| {
        let x = game(s).train.x;
        update(s, DT);
        (x - game(s).train.x) / DT
    };
    assert!(close(speed(&mut s), 425.0, 0.5));
    game(&mut s).train.call(HORSE);
    assert!(close(speed(&mut s), 425.0, 0.5), "la vuelta que lleva no cambia");
    until(&mut s, |g| !g.train.in_front());
    until(&mut s, moving);
    assert!(close(speed(&mut s), 475.0, 0.5));
}

#[test]
fn engine_and_riders_hurt_but_an_empty_car_does_not() {
    let mut s = with_train(BALLOON, 0.0);
    assert!(hurts_at(&mut s, 0.0, -178.0), "locomotora");
    // el tercer vagon va lleno, el segundo vacio
    assert!(hurts_at(&mut s, 1014.5, -150.0) && hurts_at(&mut s, 1133.9, -150.0));
    assert!(!hurts_at(&mut s, 810.1, -170.0), "vacio");
    assert!(!hurts_at(&mut s, -73.9, -54.0), "la nariz no lastima");
    // ninguna pieza detiene balas
    assert!(!circle_hits(&mut s, 0.0, -178.0, 5.0));
}

#[test]
fn the_nose_is_parried_once_per_lap_for_a_quarter_card() {
    let mut s = with_train(BALLOON, 100.0);
    s.super_meter = 0.0;
    assert!(parry_at(&mut s, 26.0, -20.0));
    assert_eq!((s.super_meter, s.parries_count), (EX_COST * 0.25, 1));
    assert!(s.sfx_flags & SFX_PARRY != 0 && s.sfx_flags & SFX_PARRY_FULL == 0);
    assert!(!parry_at(&mut s, 26.0, -20.0) && pieces(&s, PieceKind::TrainNose).is_empty(), "una vez por vuelta");
    until(&mut s, |g| !g.train.in_front());
    until(&mut s, moving);
    let x = game(&mut s).train.x - 73.87;
    s.super_meter = SUPER_METER_MAX - 1.0;
    assert!(parry_at(&mut s, x, -20.0));
    assert!(s.super_meter == SUPER_METER_MAX && s.sfx_flags & SFX_PARRY_FULL != 0);
}

#[test]
fn the_engine_throws_the_player_up() {
    let mut s = with_train(BALLOON, 160.0);
    (s.x, s.y, s.grounded, s.hp) = (0.0, FLOOR, true, 3);
    let mut top = f32::MIN;
    for _ in 0..40 {
        play(&mut s, 1, &pad(0, 0, false));
        top = top.max(s.y);
    }
    assert_eq!(s.hp, 2, "un solo golpe");
    assert!(top > FLOOR + 250.0, "sale disparado: {top}");
    // `OnPitKnockUp(y, 0.85)`: sale a 0.85 del impulso normal del foso
    let mut s = with_train(BALLOON, 0.0);
    (s.x, s.hp) = (0.0, 3);
    game(&mut s).knock = true;
    platforms_before_player(&mut s);
    assert!(close(s.y_norm, super::super::super::pit::PIT_KNOCK_UP * 0.85, 1e-6) && !s.grounded);
    // invulnerable tambien lo lanza, sin quitarle vida
    let mut s = with_train(BALLOON, 160.0);
    (s.x, s.y, s.grounded, s.hp, s.invuln_timer) = (0.0, FLOOR, true, 3, 5.0);
    let mut top = f32::MIN;
    for _ in 0..40 {
        play(&mut s, 1, &pad(0, 0, false));
        top = top.max(s.y);
    }
    assert!(s.hp == 3 && top > FLOOR + 250.0);
}

/// `Clown_Coaster_Head` (1464: 44.2 px delante del centro de la locomotora, 217.2 de semiancho, tapa a -166.5) asoma por
/// delante de lo que lastima: ahi se puede ir parado.
#[test]
fn the_snout_carries_the_player_without_hurting() {
    let mut s = with_train(BALLOON, 400.0);
    (s.x, s.y, s.y_norm, s.grounded, s.hp) = (400.0 - 210.0, -120.0, 0.0, false, 3);
    let idle = pad(0, 0, false);
    while !s.grounded {
        play(&mut s, 1, &idle);
        s.x = game(&mut s).train.x - 210.0;
    }
    let x = s.x;
    play(&mut s, 30, &idle);
    assert!(close(s.y, -166.5, 0.01) && close(s.x - x, -425.0 * 0.5, 7.2) && s.hp == 3, "{} {}", s.x - x, s.y);
    assert!(!can_drop_through(&s));
}

/// El enganche si se atraviesa con abajo + salto (`canFallThrough`).
#[test]
fn only_the_coupling_lets_the_player_drop() {
    for (i, loose) in [(0usize, true), (1, false), (2, false)] {
        let mut s = with_train(BALLOON, 0.0);
        let car = game(&mut s).train.car(i).unwrap();
        (s.x, s.y, s.ground_y, s.grounded) = (car.x, car.top_y(), car.top_y(), true);
        game(&mut s).rider.ride = (N_SEATS + i) as i8;
        assert_eq!(can_drop_through(&s), loose, "vagon {i}");
    }
}

#[test]
fn a_player_rides_an_empty_car() {
    let mut s = with_train(BALLOON, -545.8 - 264.3);
    (s.x, s.y, s.y_norm, s.grounded, s.hp) = (40.0, -100.0, 0.0, false, 3);
    let idle = pad(0, 0, false);
    while !s.grounded {
        play(&mut s, 1, &idle);
    }
    play(&mut s, 1, &idle);
    assert!(close(s.y, -175.3, 0.01), "sobre el segundo vagon: {}", s.y);
    assert!(!can_drop_through(&s), "de un vagon no se baja con abajo + salto");
    let x = s.x;
    play(&mut s, 30, &idle);
    assert!(close(s.x - x, -425.0 * 0.5, 7.2) && s.grounded && s.hp == 3, "viaja con el tren: {}", s.x - x);
    // el tren se va y lo deja caer al suelo de Beppi, no al comun
    let g = game(&mut s);
    g.train = Coaster::default();
    play(&mut s, 30, &idle);
    assert_eq!((s.y, s.grounded), (FLOOR, true));
}
