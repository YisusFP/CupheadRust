use super::*;
use std::collections::BTreeSet;

/// Escribe el ataque `wave` con el caballo en el lado `scale` y lo corre completo. Devuelve lo que fue saliendo.
fn run_attack(s: &mut GameState, wave: bool, scale: f32) -> (Vec<Proj>, Vec<GoldShoe>) {
    let g = game(s);
    let p = &g.props().horse;
    g.horse.wave = wave;
    g.scale = scale;
    let y = 360.0 - if wave { p.wave_y[0] } else { p.drop_y };
    (g.x, g.y) = (440.0 * scale, y);
    g.horse.arrive(y);
    let (mut green, mut gold) = (Vec::new(), Vec::new());
    for _ in 0..60 * 20 {
        let before = *game(s);
        update(s, DT);
        let g = *game(s);
        green.extend(g.live_shots().filter(|p| {
            p.tag == GREEN
                && !before.live_shots().any(|q| q.t < p.t && q.vx == p.vx && close(q.x, p.x - p.vx * DT, 0.1))
        }));
        gold.extend(
            g.gold.active().iter().zip(before.gold.all()).filter(|(a, b)| !a.is_free() && b.is_free()).map(|(a, _)| *a),
        );
        if g.horse.leaving() {
            break;
        }
    }
    assert!(game(s).horse.leaving(), "el ataque no termino");
    (green, gold)
}

#[test]
fn the_horse_peeks_from_both_sides_and_hides_again() {
    for difficulty in 0..3 {
        let mut s = at_stage(difficulty, HORSE, 2);
        let p = &PROPS[difficulty as usize].horse;
        let (mut sides, mut kinds, mut hidden) = (BTreeSet::new(), BTreeSet::new(), 0);
        for _ in 0..60 * 90 {
            update(&mut s, DT);
            let g = *game(&mut s);
            assert_eq!(g.x, 440.0 * g.scale);
            let rest = 360.0 - if g.horse.wave { p.wave_y[0].max(p.wave_y[p.wave_y.len() - 1]) } else { p.drop_y };
            assert!((rest..=860.0).contains(&g.y));
            hidden += (g.y == 860.0) as u32;
            sides.insert(g.scale as i8);
            kinds.insert(g.horse.wave);
        }
        assert!(sides.len() == 2 && kinds.len() == 2 && hidden >= 8, "{difficulty}: {hidden}");
    }
}

#[test]
fn head_and_body_match_steam_and_only_the_head_takes_shots() {
    let mut s = at_stage(DIFF_NORMAL, HORSE, 2);
    let g = game(&mut s);
    (g.x, g.y, g.scale) = (-440.0, 260.0, -1.0);
    // (1986): cabeza [-472.3, 151.6, 59.8, 149.3], cuerpo [-473.7, 52.1, 178.7, 55.3]
    let b = pieces(&s, PieceKind::Boss);
    let steam = [(-472.3, 151.6, 59.8, 149.3), (-473.7, 52.1, 178.7, 55.3)];
    for (b, (x, y, hw, hh)) in b.iter().zip(steam) {
        assert!(close(b.x, x, 0.1) && close(b.y, y, 0.1) && close(b.half_w, hw, 0.1) && close(b.half_h, hh, 0.1));
    }
    assert!(hurts_at(&mut s, -472.0, 200.0) && hurts_at(&mut s, -320.0, 52.0));
    assert!(circle_hits(&mut s, -472.0, 200.0, 2.0) && !circle_hits(&mut s, -320.0, 52.0, 2.0));
}

#[test]
fn a_green_shoe_waves_like_the_one_in_steam() {
    let mut s = at_stage(DIFF_NORMAL, HORSE, 2);
    let g = game(&mut s);
    (g.x, g.y, g.scale) = (-440.0, 255.0, -1.0);
    g.spit_green(1.0, false);
    let mut p = g.shots[0];
    // salio en el cuadro 1973 por la izquierda
    let steam = [
        (1998, -147.8, -99.0),
        (2010, -83.5, 12.2),
        (2022, -19.7, 186.4),
        (2046, 108.4, 329.0),
        (2070, 236.4, 35.2),
        (2094, 365.0, -89.3),
    ];
    let mut frame = 1973;
    for (f, x, y) in steam {
        while frame < f {
            let m = super::super::horse::green_motion(&p, 4.0);
            p.step(&m, (0.0, 0.0), FLOOR, DT);
            frame += 1;
        }
        assert!(close(p.x, x, 1.0) && close(p.y, y, 1.5), "({f}) {} {} en vez de {x} {y}", p.x, p.y);
    }
}

#[test]
fn a_green_shoe_waves_the_same_from_both_sides() {
    let mut s = at_stage(DIFF_NORMAL, HORSE, 2);
    let g = game(&mut s);
    let mut shoes = [-1.0, 1.0].map(|scale| {
        (g.x, g.y, g.scale) = (440.0 * scale, 255.0, scale);
        g.shots.clear();
        g.spit_green(-1.0, false);
        g.shots[0]
    });
    for _ in 0..150 {
        for p in &mut shoes {
            let m = super::super::horse::green_motion(p, 4.0);
            p.step(&m, (0.0, 0.0), FLOOR, DT);
        }
        assert!(close(shoes[0].y, shoes[1].y, 0.1) && close(shoes[0].x, -shoes[1].x, 0.1));
    }
}

#[test]
fn green_volleys_cross_the_arena_in_a_row() {
    for (difficulty, count, repeat) in [(DIFF_EASY, 1, 3), (DIFF_NORMAL, 2, 2), (DIFF_HARD, 3, 2)] {
        let mut pinks = 0;
        for seed in 1..9 {
            let mut s = at_stage(difficulty, HORSE, seed);
            let scale = if seed % 2 == 0 { 1.0 } else { -1.0 };
            let (green, gold) = run_attack(&mut s, true, scale);
            assert_eq!((green.len(), gold.len()), (count * repeat, 0), "{difficulty} {seed}");
            assert!(green.iter().all(|p| p.vx * scale < 0.0), "salen hacia el otro lado");
            pinks += green.iter().filter(|p| p.kind == 2).count();
        }
        assert!(pinks > 0 && pinks < 8 * count * repeat);
    }
}

#[test]
fn gold_shoes_fall_on_their_columns_and_leave_the_gap() {
    for difficulty in 0..3 {
        let p = &PROPS[difficulty as usize].horse;
        for seed in 1..12 {
            let mut s = at_stage(difficulty, HORSE, seed);
            let scale = if seed % 2 == 0 { 1.0 } else { -1.0 };
            let (green, gold) = run_attack(&mut s, false, scale);
            let cols: Vec<i32> = gold.iter().map(|g| (640.0 - g.col * scale) as i32).collect();
            let known =
                p.drop_cols.iter().any(|c| c.split('-').map(|n| n.parse::<i32>().unwrap()).eq(cols.iter().copied()));
            assert!(green.is_empty() && known, "{cols:?}");
            // cada una sigue su camino: baja recta sobre su columna y llega al suelo
            let mut landings = Vec::new();
            let mut holds: Vec<f32> = gold.iter().map(|g| g.hold).collect();
            holds.sort_by(f32::total_cmp);
            holds.dedup();
            assert_eq!(holds.len(), cols.len() - (cols.len() + 1) / 3, "de dos, de una, de dos...");
            for shoe in gold {
                let path = shoe.path(p);
                assert!(path.at(0.0) == shoe.from && path.at(1e3) == (shoe.col, FLOOR));
                assert!((path.at(0.2).0 - shoe.from.0) * scale < 0.0, "sale hacia el lado contrario");
                let lands = path.duration();
                let falling = lands - 0.9 * 470.0 / p.drop_fall;
                assert_eq!(path.at(falling).0, shoe.col);
                landings.push(lands);
            }
            // no caen todas juntas ni en orden
            let in_order = landings.windows(2).all(|w| w[0] <= w[1]);
            let spread =
                landings.iter().cloned().fold(0.0, f32::max) - landings.iter().cloned().fold(f32::MAX, f32::min);
            assert!(!in_order && spread > 0.25, "{landings:?}");
        }
    }
}

#[test]
fn a_gold_shoe_is_safe_offscreen_and_hurts_while_falling() {
    let mut s = at_stage(DIFF_NORMAL, HORSE, 2);
    let g = game(&mut s);
    g.script.clear();
    (g.x, g.y, g.scale) = (440.0, 285.0, 1.0);
    g.spit_gold(900.0, 1.2); // columna -260
    let (mut offscreen, mut hurt_col) = (0, 0);
    for _ in 0..60 * 8 {
        let mut g = *game(&mut s);
        g.step_gold(DT);
        *game(&mut s) = g;
        let Some(shoe) = pieces(&s, PieceKind::GoldShoe).first().copied() else { break };
        offscreen += (shoe.x.abs() > 720.0) as u32;
        assert!(shoe.x != -160.0, "nunca pisa el hueco de al lado al caer");
        hurt_col += (shoe.y < 0.0 && hurts_at(&mut s, -260.0, shoe.y)) as u32;
        assert!(shoe.y > 0.0 || !hurts_at(&mut s, -160.0, shoe.y));
    }
    assert!(game(&mut s).gold.used() == 0 && offscreen > 60 && hurt_col > 8, "{offscreen} {hurt_col}");
}

#[test]
fn a_pink_shoe_is_parried_and_a_green_one_is_not() {
    let mut s = at_stage(DIFF_NORMAL, HORSE, 2);
    game(&mut s).spit_green(1.0, false);
    let p = game(&mut s).shots[0];
    assert!(!parry_at(&mut s, p.x, p.y) && hurts_at(&mut s, p.x, p.y));
    assert!(!circle_hits(&mut s, p.x, p.y, 1.0) || game(&mut s).target == Target::Boss, "no detiene balas");
    game(&mut s).shots[0].kind = 2;
    assert!(parry_at(&mut s, p.x, p.y) && game(&mut s).shots[0].is_free());
}

#[test]
fn lists_start_anywhere_and_volleys_at_their_first_shoe() {
    let list = ["0,1,2,3,4,5,6,7"];
    let (mut any, mut pairs) = (BTreeSet::new(), BTreeSet::new());
    for mut rng in 1..200u32 {
        any.insert(Cue::start(&list, &mut rng).next_num(&list) as i32);
        let mut cue = Cue::start_every(&list, 2, &mut rng);
        let first = cue.next_num(&list);
        pairs.insert(first as i32);
        for i in 1..20 {
            assert_eq!(cue.next_num(&list), (first + i as f32) % 8.0, "sigue en orden y da la vuelta");
        }
    }
    assert!(any.len() == 8 && pairs.into_iter().eq([0, 2, 4, 6]));
}
