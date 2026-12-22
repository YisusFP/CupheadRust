use super::*;

/// El coche en `clip` a los `t` segundos.
fn pose_car(s: &mut GameState, clip: u8, t: f32) {
    let g = game(s);
    (g.car.clip, g.car.anim.t) = (clip, t);
}

fn add_duck(s: &mut GameState, kind: u8, bulb: bool) {
    let mut duck = Duck::default();
    (duck.kind, duck.bulb, duck.x, duck.y) = (kind, bulb, 0.0, 300.0);
    game(s).ducks.add(duck);
}

#[test]
fn the_car_starts_where_steam_does() {
    let s = start(DIFF_NORMAL, 1);
    assert_eq!((s.x, s.y, s.ground_y, s.level_id), (-410.0, -210.0, -210.0, LEVEL_CLOWN));
    // (0): rueda [241, -190.6, 94.04] y cuerpo [355.3, -115.6, 67, 129.5]
    let boxes = pieces(&s, PieceKind::Boss);
    assert_eq!(boxes.len(), 2);
    for (b, (x, y, hw)) in boxes.iter().zip([(355.3, -115.6, 67.0), (241.0, -190.6, 94.04)]) {
        assert!(close(b.x, x, 0.1) && close(b.half_w, hw, 0.1), "{b:?}");
        assert!(b.circle || close(b.y, y, 0.1), "{b:?}");
    }
    assert!(close(s.enemy.x, 355.3, 0.1), "las balas apuntan al cuerpo");
}

#[test]
fn the_boxes_flip_with_the_car() {
    let mut s = start(DIFF_NORMAL, 1);
    pose_car(&mut s, boxes::DASH, 0.0);
    let g = game(&mut s);
    (g.x, g.y) = (0.0, -167.0);
    // embistiendo a la izquierda el cuerpo va 189 px a la derecha de su punto
    assert!(hurts_at(&mut s, 189.0, -100.0) && !hurts_at(&mut s, -189.0, -100.0));
    game(&mut s).scale = -1.0;
    assert!(hurts_at(&mut s, -189.0, -100.0) && !hurts_at(&mut s, 189.0, -100.0));
    assert!(circle_hits(&mut s, -189.0, -100.0, 5.0) && !circle_hits(&mut s, 189.0, -100.0, 5.0));
}

#[test]
fn it_warns_then_dashes_across_and_turns_around() {
    for difficulty in 0..3 {
        let p = &PROPS[difficulty as usize].car;
        for seed in 1..6 {
            let mut s = start(difficulty, seed);
            let (mut warned, mut dashes, mut last) = (0.0, 0, u8::MAX);
            for _ in 0..3600 {
                update(&mut s, DT);
                let g = *game(&mut s);
                assert!(g.x.abs() <= 700.0, "se salio de la arena: {}", g.x);
                if g.car.clip != last {
                    match g.car.clip {
                        boxes::WARN => warned = 0.0,
                        boxes::DASH => assert!(close(warned, p.warning, 0.035), "aviso de {warned}"),
                        boxes::BRAKE => {
                            dashes += 1;
                            assert_eq!(g.x, -430.0 * g.scale, "termina a 250 px de la pared");
                        }
                        _ => {}
                    }
                    last = g.car.clip;
                }
                warned += DT;
            }
            assert!(dashes >= 7, "{dashes} embestidas en un minuto");
        }
    }
}

#[test]
fn it_backs_up_at_half_speed_and_stops_before_the_wall() {
    let mut s = start(DIFF_NORMAL, 1);
    let mut step = |clip, x: f32, scale: f32| {
        let g = game(&mut s);
        (g.t, g.spawn_in, g.x, g.scale) = (1.0, 99.0, x, scale);
        g.car.clip = clip;
        g.car.anim = AnimState::new(AnimClip::hold(24.0, 17));
        update(&mut s, DT);
        game(&mut s).x - x
    };
    // Unity espera dos cuadros por cada avance de reversa
    assert!(close(step(boxes::FORWARD, 100.0, 1.0), -500.0 * DT, 0.01));
    assert!(close(step(boxes::BACK, 100.0, 1.0), 250.0 * DT, 0.01));
    assert!(close(step(boxes::BACK, 100.0, -1.0), -250.0 * DT, 0.01));
    assert_eq!(step(boxes::BACK, 531.0, 1.0), 0.0, "a 150 px de la pared ya no retrocede");
}

#[test]
fn a_duck_bobs_at_the_pace_of_steam() {
    let mut s = start(DIFF_NORMAL, 1);
    game(&mut s).spawn_duck(&mut 5);
    let mut d = game(&mut s).ducks[0];
    let (mut tops, mut last, mut fastest) = (Vec::new(), d.y, 0.0f32);
    for n in 0..600 {
        d.step(DT);
        if d.y == 360.0 {
            tops.push(n);
        }
        if n > 100 {
            fastest = fastest.max((d.y - last).abs() / DT);
        }
        last = d.y;
    }
    // el segundo pato de la grabacion toco el riel cerca del 313 y del 420; baja a 140 px/s y a media altura pasa de 170
    let bob = tops[2] - tops[1];
    assert!((95..=120).contains(&bob), "{bob} cuadros entre subidas");
    assert!((170.0..230.0).contains(&fastest), "{fastest}");
}

#[test]
fn ducks_hang_between_the_rail_and_their_dip_and_leave() {
    for difficulty in 0..3 {
        let mut s = start(difficulty, 9);
        s.x = 10_000.0; // lejos: ningun foco cae
        let (_, max_dip) = PROPS[difficulty as usize].duck.dip;
        let (mut pink, mut bulbs, mut turns) = (false, false, 0);
        for _ in 0..60 * 40 {
            update(&mut s, DT);
            for d in pieces(&s, PieceKind::Duck) {
                let y = d.y + 150.26;
                assert!(y <= 360.01 && y >= 360.0 - max_dip - 0.01, "pato en {y}");
                pink |= d.pink;
                turns += (y == 360.0) as u32;
            }
            bulbs |= !pieces(&s, PieceKind::Bulb).is_empty();
            assert!(game(&mut s).ducks.used() <= 4);
        }
        assert!(pink && turns > 3);
        assert_eq!(bulbs, difficulty != DIFF_EASY, "en Simple no hay patos con foco");
    }
}

#[test]
fn shooting_a_duck_makes_it_spin_and_drop_its_bulb() {
    let mut s = start(DIFF_NORMAL, 1);
    add_duck(&mut s, 1, true);
    let hp = s.enemy.hp;
    // cuerpo, cabeza y foco lastiman
    let spots = [(-1.9, 149.7), (-33.6, 187.5), (5.0, 78.6)];
    assert!(spots.iter().all(|(x, y)| hurts_at(&mut s, *x, *y)));
    assert!(circle_hits(&mut s, 5.0, 78.6, 2.0) && vulnerable(&s) && target_damageable(&s));
    apply_damage(&mut s, 4.0);
    assert_eq!(s.enemy.hp, hp, "el pato no le quita vida a Beppi");
    let g = game(&mut s);
    assert!(g.ducks[0].spin == 12.0 && !g.ducks[0].bulb && g.shots[0].tag == BULB);
    assert!(!hurts_at(&mut s, -1.9, 149.7) && !circle_hits(&mut s, -1.9, 149.7, 2.0), "girando no se le toca");
    assert!(hurts_at(&mut s, 5.0, 78.6), "el foco lastima mientras cae");
    // el foco detiene la bala sin contar como golpe
    assert!(circle_hits(&mut s, 5.0, 78.6, 2.0) && !target_damageable(&s));
    apply_damage(&mut s, 4.0);
    assert_eq!((s.enemy.hp, game(&mut s).shots[0].kind), (hp, 1));
    // al parar de girar vuelve a lastimar
    game(&mut s).ducks[0].spin = 0.001;
    game(&mut s).step_ducks((9999.0, 0.0), DT);
    let d = game(&mut s).ducks[0];
    assert!(hurts_at(&mut s, d.x - 1.9, d.y - 150.26));
}

#[test]
fn a_bulb_falls_when_the_player_walks_under_it() {
    let mut s = start(DIFF_NORMAL, 1);
    add_duck(&mut s, 1, true);
    game(&mut s).step_ducks((40.0, FLOOR), DT);
    assert!(game(&mut s).ducks[0].bulb, "a 40 px todavia no");
    let x = game(&mut s).ducks[0].x;
    game(&mut s).step_ducks((x, FLOOR), DT);
    assert!(!game(&mut s).ducks[0].bulb);
    let mut frames = 0;
    while game(&mut s).shots.used() > 0 {
        let mut g = *game(&mut s);
        g.step_shots(&mut s, (0.0, 0.0), DT);
        *game(&mut s) = g;
        frames += 1;
    }
    // 288 px a 350 px/s, 5 mas por cuadro: Steam tarda unos 36 cuadros en 260 px (456 -> 480: 12.9 -> -161.9)
    assert!((35..=45).contains(&frames), "{frames}");
}

#[test]
fn a_pink_duck_can_be_parried_once() {
    let mut s = start(DIFF_NORMAL, 1);
    add_duck(&mut s, 1, false);
    assert!(!parry_at(&mut s, 0.0, 150.0), "uno normal no se parrea");
    assert!(!hurts_at(&mut s, 5.0, 78.6), "sin foco no hay nada colgando");
    game(&mut s).ducks[0].kind = 2;
    s.super_meter = 0.0;
    assert!(!parry_at(&mut s, 200.0, 150.0), "demasiado lejos");
    assert!(parry_at(&mut s, 0.0, 150.0));
    assert_eq!((s.parries_count, s.super_meter), (1, EX_COST));
    assert!(s.y_norm < 0.0 && s.hitstop_timer > 0.0, "rebota");
    game(&mut s).step_ducks((9999.0, 0.0), 100.0 * DT);
    let d = game(&mut s).ducks[0];
    assert!(d.pose().is_none() && !parry_at(&mut s, d.x, d.y - 150.0), "ya no recupera sus cajas");
}

#[test]
fn the_car_finishes_its_dash_before_leaving() {
    let mut s = start(DIFF_NORMAL, 3);
    let (x, y) = (s.enemy.x, s.enemy.y);
    assert!(circle_hits(&mut s, x, y, 5.0));
    apply_damage(&mut s, 1550.0 * 0.17 + 1.0);
    let g = game(&mut s);
    assert!(g.leaving && g.stage == CAR && g.life.phase == 1);
    // Steam: umbral en el 722 y sigue recibiendo dano hasta el 936
    let hp = s.enemy.hp;
    assert!(vulnerable(&s));
    apply_damage(&mut s, 10.0);
    assert_eq!(s.enemy.hp, hp - 10.0);
    let mut frames = 0;
    while game(&mut s).exit <= 0.0 {
        update(&mut s, DT);
        frames += 1;
        assert!(frames < 60 * 8, "nunca embistio");
    }
    let g = *game(&mut s);
    assert_eq!((g.car.clip, g.x.abs()), (boxes::DASH, 430.0));
    assert!(!vulnerable(&s) && pieces(&s, PieceKind::Boss).is_empty());
    let mut frames = 0;
    while game(&mut s).stage == CAR {
        update(&mut s, DT);
        frames += 1;
    }
    assert!((445..=447).contains(&frames), "{frames}: de la embestida a la cabeza inflada");
}
