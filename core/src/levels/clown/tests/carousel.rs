use super::*;

/// El carrusel ya abierto, sin tren ni pinguinos.
fn open() -> Box<GameState> {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    while !game(&mut s).swing_open() || game(&mut s).t < 9.0 {
        update(&mut s, DT);
    }
    quiet(&mut s);
    s
}

fn quiet(s: &mut GameState) {
    let g = game(s);
    g.train = Coaster::default();
    g.mobs.clear();
    g.shots.clear();
    g.script.clear();
}

/// `n` cuadros del juego completo, sin que salga nada mas.
fn calm(s: &mut GameState, n: usize, input: &InputState) {
    for _ in 0..n {
        quiet(s);
        play(s, 1, input);
    }
}

#[test]
fn it_rises_like_in_steam_and_can_be_hit_on_the_way() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    // empezo a subir en el 3197
    let steam = [(3216, -1393.36), (3264, -1240.88), (3324, -870.9), (3396, -356.95), (3468, -30.4), (3516, 1.9)];
    let mut frame = 3197;
    for (f, y) in steam {
        while frame < f {
            update(&mut s, DT);
            frame += 1;
        }
        assert!(close(s.enemy.y, y, 4.0), "({f}) {} en vez de {y}", s.enemy.y);
        let (x, y) = (s.enemy.x, s.enemy.y);
        assert!(circle_hits(&mut s, x, y, 2.0) && vulnerable(&s));
        assert!(!hits_player(&mut s, x, y, 60.0, 60.0), "tocarlo no lastima");
    }
}

#[test]
fn the_seats_drop_and_glide_like_in_steam() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    while !game(&mut s).swing_open() {
        assert!(pieces(&s, PieceKind::Seat).is_empty());
        update(&mut s, DT);
    }
    // (3588), 61 cuadros despues de abrirse: tapas a 226.9 y asientos cada 381 px
    for _ in 0..60 {
        update(&mut s, DT);
    }
    let seats = pieces(&s, PieceKind::Seat);
    for x in [429.9, 48.9, -332.1, -713.1] {
        let seat = seats.iter().find(|p| close(p.x, x, 8.0)).unwrap_or_else(|| panic!("falta el de {x}: {seats:?}"));
        assert!(close(seat.y + 19.5, 226.9, 3.0) && close(seat.t, 38.2, 0.5), "{seat:?}");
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
fn penguins_follow_every_train() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        let p = &PROPS[difficulty as usize].swing;
        let mut s = at_stage(difficulty, SWING, 5);
        game(&mut s).train.call(SWING);
        let (mut waves, mut was_front, mut balls) = (0, false, 0);
        for _ in 0..60 * 60 {
            update(&mut s, DT);
            let g = *game(&mut s);
            if was_front && !g.train.in_front() {
                waves += 1;
                assert_eq!(g.live_mobs().count(), 0, "el tren atropella a los que quedaban");
            }
            was_front = g.train.in_front();
            assert!(g.live_mobs().count() <= 4);
            assert!(g.live_mobs().all(|(_, m)| m.foe.hp == p.enemy_hp && close(m.foe.y, -156.1, 158.1)));
            balls = balls.max(pieces(&s, PieceKind::Baseball).len());
        }
        assert!(waves >= 4 && balls > 0, "{waves} tandas, {balls} pelotas");
    }
}

#[test]
fn a_rolling_penguin_cannot_be_damaged() {
    let mut s = open();
    game(&mut s).spawn_penguin(1150.0);
    let mut rolled = 0;
    let spot = loop {
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, (0.0, FLOOR), DT);
        *game(&mut s) = g;
        let m = game(&mut s).mobs[0];
        assert!(circle_hits(&mut s, m.foe.x, m.foe.y, 2.0) && hurts_at(&mut s, m.foe.x, m.foe.y));
        if target_damageable(&s) {
            break m.foe.x;
        }
        apply_damage(&mut s, 5.0);
        assert_eq!(game(&mut s).mobs[0].foe.hp, 13.0);
        rolled += 1;
        assert!(rolled < 200);
    };
    // Steam: el de 1150 se detiene en 552.2, 49 cuadros despues de tocar el suelo
    assert!(close(spot, 552.2, 0.1), "{spot}");
    let hp = s.enemy.hp;
    assert!(circle_hits(&mut s, spot, -156.1, 2.0));
    apply_damage(&mut s, 20.0);
    assert!(game(&mut s).mobs[0].is_free() && s.enemy.hp == hp);
}

#[test]
fn a_ball_waits_and_then_flies_straight_at_the_player() {
    let mut s = open();
    game(&mut s).spawn_penguin(775.0); // se para en 177.2
    let player = (106.0, 19.5);
    let mut first = None;
    for n in 0..60 * 6 {
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, player, DT);
        g.step_shots(&mut s, player, DT);
        *game(&mut s) = g;
        let Some(b) = pieces(&s, PieceKind::Baseball).first().copied() else { continue };
        let start = *first.get_or_insert((n, b));
        match n - start.0 {
            0..=15 => assert!(close(b.x, 177.2, 0.01) && close(b.y, -8.7, 0.01), "espera quieta"),
            // (4338), 24 cuadros despues de moverse: [128.6, 184.9]
            41 => assert!(close(b.x, 128.6, 6.0) && close(b.y, 184.9, 6.0), "{} {}", b.x, b.y),
            60 => break,
            _ => {}
        }
    }
    // cae y rueda 0.65 s, y la palmada tarda 2.3: rodando no dispara
    assert!((173..=181).contains(&first.unwrap().0), "{first:?}");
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
fn spawning_penguins_never_hit_player_on_center_swing() {
    let mut s = open();
    game(&mut s).spawn_penguin(1150.0);
    // Columpio central en SEAT_TOP = 19.5, justo sobre PENGUIN_X = 42.2.
    let (swing_x, swing_y) = (42.2, 19.5);
    let (py, hw, hh) = player_hurtbox(swing_y, true, false, false);
    for _ in 0..90 {
        assert!(
            !hits_player(&mut s, swing_x, py, hw, hh),
            "un pinguino recien salido no debe tocar al jugador sobre el columpio central"
        );
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, (swing_x, swing_y), DT);
        *game(&mut s) = g;
    }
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

#[test]
fn a_penguin_shows_up_in_the_mouth_and_claps_before_the_ball() {
    let mut s = open();
    let mut g = *game(&mut s);
    g.send_penguins(&mut s.rng);
    *game(&mut s) = g;
    let (mut mouth, mut clap, mut acts) = (0, 0, 0u8);
    for _ in 0..60 * 6 {
        update(&mut s, DT);
        let hidden = game(&mut s).live_mobs().count() == 0;
        for p in pieces(&s, PieceKind::Penguin) {
            assert!(p.t.is_finite() && p.t >= -1e-3);
            acts |= 1 << p.act;
            mouth += (hidden && p.act == 0) as i32;
        }
        clap += pieces(&s, PieceKind::Penguin).iter().any(|p| p.act == 3) as i32;
        if !pieces(&s, PieceKind::Baseball).is_empty() {
            break;
        }
        assert!(view(&s).attack_t >= 0.0 || clap > 0 || acts & 4 != 0, "la cara sigue abierta mientras salen");
    }
    // 11 cuadros de 24 dentro de la boca, y 9 de palmada hasta la pelota
    assert!((26..=29).contains(&mouth) && acts == 0b1111, "{mouth} {acts:b}");
    assert!((21..=25).contains(&clap), "{clap}");
}
