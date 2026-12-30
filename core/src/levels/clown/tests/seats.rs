//! Los columpios: como caen, avanzan y se enderezan sus varillas, y como se sube y se baja de ellos el jugador.
use super::carousel::{calm, open};
use super::*;

#[test]
fn the_seats_drop_and_glide_like_in_steam() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    while !game(&mut s).swing_open() {
        assert!(pieces(&s, PieceKind::Seat).is_empty());
        update(&mut s, DT);
    }
    // (3588), 61 cuadros despues de abrirse: tapas a 226.9, asientos cada 381 px y cada varilla un grado mas derecha
    for _ in 0..60 {
        update(&mut s, DT);
    }
    let seats = pieces(&s, PieceKind::Seat);
    for (x, rod) in [(429.9, 35.2), (48.9, 36.2), (-332.1, 37.2), (-713.1, 38.2)] {
        let seat = seats.iter().find(|p| close(p.x, x, 8.0)).unwrap_or_else(|| panic!("falta el de {x}: {seats:?}"));
        assert!(close(seat.y + 19.5, 226.9, 3.0) && close(seat.t, rod, 0.5), "{seat:?}");
    }
    // ya estable: alto a los lados, bajo en el centro, y siempre hay tres o cuatro
    for _ in 0..60 * 20 {
        update(&mut s, DT);
        if game(&mut s).t < 9.0 {
            continue;
        }
        let seats = pieces(&s, PieceKind::Seat);
        let shown = seats.iter().filter(|p| p.x.abs() < 640.0 + 73.5).count();
        assert!((3..=4).contains(&shown), "{shown}");
        for p in seats {
            assert!((0.0..=100.0).contains(&p.y) && (10.0..=40.0).contains(&p.t));
            assert!(!(-60.0..=440.0).contains(&p.x) || p.y == 0.0, "{p:?}");
        }
    }
}

#[test]
fn seats_are_one_way_for_the_real_player() {
    let mut s = open();
    s.invuln_timer = 1e6;
    let idle = pad(0, 0, false);
    // delante de un asiento que ya va bajo, para que le pase por debajo mientras sube
    let seat = *pieces(&s, PieceKind::Seat).iter().find(|p| p.y == 0.0 && p.x < 200.0).unwrap();
    (s.x, s.y, s.grounded, s.y_norm) = (seat.x + 190.0, -100.0, false, -1.5);
    let mut crossed = false;
    let mut frames = 0;
    while !(s.grounded && s.y > 0.0) {
        calm(&mut s, 1, &idle);
        crossed |= s.y > 60.0;
        frames += 1;
        assert!(frames < 90, "no aterrizo: {} {}", s.x, s.y);
    }
    assert!(crossed, "la atraviesa subiendo y aterriza al bajar");
    calm(&mut s, 1, &idle);
    assert!(game(&mut s).rider.ride >= 0 && close(s.y, 19.5, 0.01), "{}", s.y);
    // lo lleva a 300 px/s
    let x = s.x;
    calm(&mut s, 30, &idle);
    assert!(close(s.x - x, 150.0, 5.1) && s.grounded, "{}", s.x - x);
    // sigue su altura cuando sube por la derecha
    while s.x < 560.0 {
        calm(&mut s, 1, &idle);
        assert!(s.grounded);
    }
    assert!(s.y > 30.0, "{}", s.y);
    // y al caminar fuera del borde cae hasta el suelo
    let back = pad(-1, 0, false);
    let mut frames = 0;
    while s.y > FLOOR {
        let y = s.y;
        calm(&mut s, 1, &back);
        assert!(y - s.y < 28.0, "cae, no se teletransporta");
        frames += 1;
        assert!(frames < 200);
    }
    assert!(s.grounded && game(&mut s).rider.ride == -1 && s.ground_y == FLOOR);
}

#[test]
fn down_plus_jump_drops_through_a_swing_seat_to_the_floor() {
    let mut s = open();
    // Avanzar para asegurar que al menos un columpio este arriba y estable
    let seat_idx = (0..N_SEATS).find(|&i| game_ref(&s).seat(i).is_some_and(|p| p.top_y() > FLOOR + 40.0)).unwrap();
    let seat = game_ref(&s).seat(seat_idx).unwrap();
    s.intro_state = INTRO_STATE_FIGHT;
    s.x = seat.x;
    s.y = seat.top_y();
    s.ground_y = seat.top_y();
    s.grounded = true;
    game(&mut s).rider.ride = seat_idx as i8;
    assert!(can_drop_through(&s));
    let drop = InputState {
        move_x: 0,
        jump_pressed: true,
        jump_held: true,
        dash_pressed: false,
        move_y: -1,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    };
    crate::game_update(&mut *s, &drop, DT);
    assert!(!s.grounded && game_ref(&s).rider.ignore == seat_idx as i8);
    let down = InputState { jump_pressed: false, jump_held: false, ..drop };
    for _ in 0..80 {
        crate::game_update(&mut *s, &down, DT);
        if s.grounded {
            break;
        }
    }
    crate::game_update(&mut *s, &down, DT);
    assert!(s.grounded && close(s.y, FLOOR, 0.5) && close(s.ground_y, FLOOR, 0.1), "y={} ground_y={}", s.y, s.ground_y);
}

#[test]
fn the_back_row_and_its_rods_match_steam() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    while !game(&mut s).swing_open() {
        update(&mut s, DT);
    }
    // (3570): el centro del sprite queda 225.2 arriba de su punto; (3600) y (3900)
    let mut frame = 3528;
    for (f, x, y) in [(3570, -983.5, 252.2), (3570, 72.5, 252.2), (3600, -429.0, 177.5), (3900, -513.4, 10.0)] {
        while frame < f {
            update(&mut s, DT);
            frame += 1;
        }
        let row = pieces(&s, PieceKind::BackSeat);
        let seat = row.iter().find(|p| close(p.x, x, 12.0)).unwrap_or_else(|| panic!("({f}) falta el de {x}: {row:?}"));
        assert!(close(seat.y, y, 6.0), "({f}) {seat:?}");
        assert!(frame < 3900 || seat.t == 10.0, "ya se enderezo: {seat:?}");
    }
}

/// Al dar su primera vuelta, la varilla que aun no se enderezaba lo hace el doble de rapido; las demas empiezan de nuevo.
#[test]
fn a_rod_that_wraps_half_way_straightens_faster() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    while !game(&mut s).swing_open() {
        update(&mut s, DT);
    }
    let mut frame = 3528;
    // grados que faltan para enderezarse, medidos en el centro de cada varilla de Steam
    for (f, x, rod) in
        [(3660, -745.0, 37.5), (3780, -525.0, 24.1), (3900, 75.0, 10.0), (4200, -340.0, 35.0), (4200, 50.0, 24.1)]
    {
        while frame < f {
            update(&mut s, DT);
            frame += 1;
        }
        let row = pieces(&s, PieceKind::Seat);
        let seat = row.iter().find(|p| close(p.x, x, 22.0)).unwrap_or_else(|| panic!("({f}) falta el de {x}: {row:?}"));
        assert!(close(seat.t, rod, 1.5), "({f}) {seat:?} en vez de {rod}");
    }
}
