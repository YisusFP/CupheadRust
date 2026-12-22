//! Calibracion contra Steam (GoldenMasterMod, Regular). Cada constante cita traza y cuadro; no se abre ningun
//! archivo. A = `trace_flyingbird_20261221_214924`.
use super::*;
use crate::levels::wally::house::*;
use crate::levels::wally::shots::center;
use crate::levels::wally::stretcher::{DUMPING, SPITTING_HEART};

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} en vez de {want}");
}

#[test]
fn house_circle_follows_each_clip() {
    // (clip, cuadro del clip, x, y, radio): A f251, f269, f460, f1532, f1711 y f2150
    let steam = [
        (C_LASERS, 66.0, -22.2, 58.5, 130.6),
        (C_LASERS, 85.0, -176.2, -77.5, 120.8),
        (C_SPIT, 16.0, -262.8, -100.0, 75.0),
        (C_WHISTLE, 40.0, -160.0, 40.0, 75.0),
        (C_F_LOOP, 54.0, -264.5, 27.2, 90.0),
        (C_F_WAIT, 20.0, -165.6, -140.2, 100.0),
    ];
    let mut s = new_fight(DIFF_NORMAL, 1);
    for (clip, frame, x, y, r) in steam {
        let g = game(&mut s);
        g.house.play(clip);
        g.house.clip_t = frame * DT;
        let got = g.house_circle();
        near(got[0], x, 2.5, "x");
        near(got[1], y, 2.5, "y");
        near(got[2], r, 2.0, "radio");
    }
}

#[test]
fn stretcher_colliders_follow_each_clip() {
    // (act, paso, cuadro, [Head.x, Head.y, Top.y, Bird.y, Feet.y]): A f6758, f6851, f6906 y f7221
    let steam = [
        (0, 0, 0.0, [165.1, -37.2, -116.0, -130.0, -95.2]),
        (SPITTING_HEART, 0, 30.0, [155.2, -19.1, -103.9, -130.3, -94.0]),
        (SPITTING_HEART, 1, 40.0, [188.2, -29.1, -128.7, -150.0, -96.6]),
        (DUMPING, 0, 25.0, [199.5, -12.7, -117.4, -125.6, -91.8]),
    ];
    let mut s = new_fight(DIFF_NORMAL, 1);
    for (act, step, frame, want) in steam {
        let g = game(&mut s);
        g.form = STRETCHER;
        (g.bed.act, g.bed.step, g.bed.clip_t, g.bed.after_dump) = (act, step, frame * DT, false);
        let got = g.bed_pose();
        for (i, w) in want.into_iter().enumerate() {
            near(got[i + 1], w, 2.0, "camilla");
        }
        assert_eq!(g.boss_boxes().iter().flatten().count(), 4);
    }
}

#[test]
fn laser_and_feather_boxes_turn_with_their_heading() {
    // (tipo, rumbo en grados, transform, centro del collider): A f270 (lasers) y f1680 (plumas, rumbo 180 y 225)
    let steam = [
        (Kind::Laser, 190.0, (-244.76, -28.72), (-243.54, -35.61)),
        (Kind::Laser, 170.0, (-244.76, 313.1), (-245.97, 306.2)),
        (Kind::Laser, 180.0, (-250.0, 136.19), (-250.0, 129.19)),
        (Kind::Feather, 180.0, (0.0, 0.0), (0.0, -5.0)),
        (Kind::Feather, 225.0, (0.0, 0.0), (3.5, -3.5)),
    ];
    for (kind, deg, from, want) in steam {
        let mut s = new_fight(DIFF_NORMAL, 1);
        let rad = f32::to_radians(deg);
        game(&mut s).spawn_shot(kind, from.0, from.1, rad.cos() * 100.0, rad.sin() * 100.0);
        let got = center(&game_ref(&s).shots.active()[0]);
        near(got.0, want.0, 1.0, "x");
        near(got.1, want.1, 1.0, "y");
    }
}

#[test]
fn whistle_to_first_feathers_takes_166_frames() {
    // A: `steamwhistle` f1492 y primer abanico f1658
    let mut s = new_fight(DIFF_NORMAL, 7);
    set_life(&mut s, 0.74);
    let mut frames = 0;
    run_until(&mut s, 6.0, "plumas", |s| {
        frames += 1;
        shots(s, Kind::Feather) > 0
    });
    near(frames as f32, 166.0, 4.0, "cuadros");
    // el primer abanico empieza en 0 grados y va de 40 en 40 (A: giros 180, 220... = rumbos 0, 40...)
    assert!(game_ref(&s).shots.active().iter().any(|p| p.vy.abs() < 1.0 && p.vx > 0.0));
}

#[test]
fn small_birds_bob_like_steam() {
    // A, primer pajarito: a los 29, 53 y 59 cuadros el collider queda 21.2, 41.4 y 44.0 sobre el `transform`
    let mut s = new_fight(DIFF_NORMAL, 9);
    set_life(&mut s, 0.89);
    run_until(&mut s, 10.0, "pajarito", |s| game_ref(s).birds.active().iter().any(|b| b.alive));
    let mut b = game_ref(&s).birds.active()[0];
    assert_eq!(b.y, -200.0, "la primera tanda sale abajo");
    for (age, up) in [(29.0, 21.2), (53.0, 41.4), (59.0, 44.0)] {
        b.t = age * DT;
        let (x, y) = flock::center(&b);
        near(x - b.x, -15.0, 0.1, "x");
        near(y - b.y, up, 1.5, "y");
    }
}

#[test]
fn son_path_matches_steam() {
    // A: aparece en f3450 en (380, -89.36) y baja primero; (cuadro, x, y) en f3690, f3900 y f4350
    let steam = [(240, 0.6, -228.5), (450, -178.3, 70.4)];
    let mut tried = 0;
    loop {
        tried += 1;
        assert!(tried < 40, "ninguna semilla baja primero");
        let mut s = new_fight(DIFF_NORMAL, tried);
        let g = game(&mut s);
        (g.x, g.y, g.form) = (380.0, -89.36, GONE);
        let mut rng = tried;
        g.spawn_son(&mut rng);
        let mut path = std::vec![(380.0, -89.36)];
        for _ in 0..900 {
            g.step_son(&mut crate::levels::boss::test_state(1), (-300.0, 0.0), DT);
            path.push((g.son.x, g.son.y));
        }
        if path[150].1 > -89.36 {
            continue;
        }
        for (f, x, y) in steam {
            near(path[f].0, x, 4.0, "x");
            near(path[f].1, y, 6.0, "y");
        }
        near(path[900].0, -264.6, 5.0, "x tras tres giros");
        // huevos: A f3558, radio 330.6 y uno a 28 grados (mod 72) del centro, 65 bajo el hijo
        let mut s = new_fight(DIFF_NORMAL, tried);
        let g = game(&mut s);
        (g.x, g.y, g.form) = (380.0, -89.36, GONE);
        g.spawn_son(&mut { tried });
        for _ in 0..108 {
            g.step_son(&mut crate::levels::boss::test_state(1), (-300.0, 0.0), DT);
        }
        let eggs = g.son_eggs();
        assert_eq!(eggs.iter().flatten().count(), 5);
        let (ex, ey) = eggs[0].unwrap();
        let (dx, dy) = (ex - g.son.x, ey - (g.son.y - 65.0));
        near((dx * dx + dy * dy).sqrt(), 330.6, 6.0, "radio");
        near(dy.atan2(dx).to_degrees().rem_euclid(72.0), 28.0, 4.0, "angulo");
        return;
    }
}

#[test]
fn pill_and_garbage_trajectories_match_steam() {
    let mut s = new_fight(DIFF_NORMAL, 1);
    // A, pildora: `transform` y a los 7, 30 y 51 cuadros desde que se ve (98.5 en el primero)
    game(&mut s).spawn_shot(Kind::Pill, 0.0, 91.0, 0.0, 450.0);
    for f in 0..=51 {
        game(&mut s).step_shots((0.0, -300.0), DT);
        if let Some(y) = [(7, 151.1), (30, 277.5), (51, 316.0)].iter().find(|w| w.0 == f) {
            near(game_ref(&s).shots.active()[0].y, y.1, 4.0, "pildora");
        }
    }
    // A, pez: sale en (441, -70); a los 20, 40 y 60 cuadros
    game(&mut s).shots.clear();
    game(&mut s).spawn_shot(Kind::Fish, 441.0, -70.0, -160.0, 1020.0);
    let steam = [(20, 414.0, 100.0), (40, 387.0, 263.0), (60, 360.0, 337.0)];
    for f in 1..=60 {
        game(&mut s).step_shots((0.0, -300.0), DT);
        if let Some(w) = steam.iter().find(|w| w.0 == f) {
            let p = game_ref(&s).shots.active()[0];
            near(p.x, w.1, 3.0, "pez x");
            near(p.y, w.2, 5.0, "pez y");
        }
    }
}

#[test]
fn the_heart_fires_once_per_trip_and_late() {
    // A: el corazon sale en f6865 y su unico abanico en f6964 (espera de `shootString` + 0.125 s)
    let mut s = new_fight(DIFF_NORMAL, 3);
    let g = game(&mut s);
    g.form = STRETCHER;
    g.start_heart_attack();
    let (mut out, mut first, mut fans, mut seen) = (None, None, 0, 0);
    for f in 0..600 {
        g.step_regurgitate(&mut crate::levels::boss::test_state(1), (-300.0, 0.0), DT);
        g.step_heart((-300.0, 0.0), DT);
        if g.heart.on {
            out.get_or_insert(f);
        }
        let n = g.shots.active().iter().filter(|p| p.kind != 0).count();
        if n > seen {
            first.get_or_insert(f);
            fans += 1;
        }
        seen = n;
    }
    assert_eq!(fans, 1);
    let delay = (first.unwrap() - out.unwrap()) as f32 * DT;
    assert!((0.6..=1.75).contains(&delay), "{delay}");
}

#[test]
fn the_house_dies_where_it_is_for_150_frames() {
    // A: `bird_death` f3300..f3450 sin moverse; el hijo aparece en el mismo sitio
    let mut s = new_fight(DIFF_NORMAL, 11);
    let mut frames = 0;
    set_life(&mut s, 0.519);
    frame(&mut s, &idle_input());
    let y = game_ref(&s).y;
    run_until(&mut s, 4.0, "hijo", |s| {
        frames += 1;
        assert_eq!(game_ref(s).y, y);
        game_ref(s).son.fighting()
    });
    near(frames as f32, 150.0, 2.0, "cuadros");
}
