//! Calibracion contra Steam (GoldenMasterMod, Regular, 60 cuadros por segundo). Cada constante cita la traza
//! `trace_baroness_20261221_<hora>` y el cuadro; las pruebas no abren las trazas.
use super::super::cupcake::Cupcake;
use super::super::gumball::Gumball;
use super::super::jellybeans::{Spawner, step_beans};
use super::super::waffle::{Mode as WaffleMode, Waffle};
use super::super::{boxes::BoxList, rides};
use super::*;

/// Centro y tamano de una caja.
fn dims(b: &PlacedBox) -> (f32, f32, f32, f32) {
    match b.shape {
        Shape::Box { hw, hh } => (b.x, b.y, 2.0 * hw, 2.0 * hh),
        Shape::Circle { r } => (b.x, b.y, r, r),
    }
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} != {want} (+-{tol})");
}

/// Cuadros hasta que sale un minijefe.
fn until_boss(s: &mut GameState) -> usize {
    (1..2000)
        .find(|_| {
            play(s, 1);
            game_ref(s).boss.id() != 0
        })
        .unwrap()
}

#[test]
fn first_mini_leaves_the_castle_at_frame_65() {
    // 212544 f66, 212818 f67
    let mut s = start(DIFF_NORMAL, 1);
    near(until_boss(&mut s) as f32, 66.0, 1.0, "primer minijefe");
}

#[test]
fn the_gate_waits_for_the_beaten_mini_then_takes_226_frames() {
    // muerte -> puerta abre: rompemuelas 327-339 (212544 f948->f1275); puerta abre -> sale: 226 (212724 f747->f973)
    let mut s = start(DIFF_NORMAL, 1);
    game(&mut s).castle.order = [mini::JAW, mini::CUPCAKE, mini::GUMBALL];
    until_boss(&mut s);
    hit_main(&mut s, 1000.0);
    near(until_boss(&mut s) as f32, 327.0 + 226.0, 3.0, "relevo tras el rompemuelas");
}

#[test]
fn cupcake_follows_the_steam_boxes_for_two_jumps() {
    // 212544: sale en f1502; (cuadros desde que sale, caja)
    const WANT: [(usize, f32, f32, f32, f32); 6] = [
        (28, 107.0, 343.6, 123.2, 138.6),
        (35, 96.7, 323.7, 133.0, 109.4),
        (82, 121.4, -200.0, 250.0, 110.0),
        (155, 28.4, -116.9, 265.8, 284.4),
        (174, -284.9, 318.8, 200.4, 213.0),
        (235, -308.6, -146.0, 146.2, 214.8),
    ];
    let p = &PROPS[DIFF_NORMAL as usize].cupcake;
    let (mut c, mut shots) = (Cupcake::new(p), shots::Shots::default());
    let mut k = 0;
    for (at, x, y, w, h) in WANT {
        while k < at {
            c.step(p, &mut shots, false, DT);
            k += 1;
        }
        let mut out = BoxList::new();
        c.boxes(&mut out);
        let got = dims(&out.as_slice()[0]);
        near(got.0, x, 2.0, "x");
        near(got.1, y, 2.0, "y");
        near(got.2, w, 1.0, "ancho");
        near(got.3, h, 1.0, "alto");
    }
    // salpicaduras del primer aterrizaje, 212544 f1590: centros -67 y 307, y = -234.2
    let at: Vec<f32> = shots.active().iter().filter(|p| p.tag == shots::SPLASH).map(|p| p.x - 13.0 * p.vx).collect();
    for x in [-67.0, 307.0] {
        assert!(at.iter().any(|a| (a - x).abs() < 2.0), "{x} en {at:?}");
    }
}

#[test]
fn gumball_turns_and_spits_like_steam() {
    // 212544: vueltas en -309.6 y 39.6, 140 cuadros por cruce; un chicle cada 15, nace 19.8 a la izquierda
    let p = &PROPS[DIFF_NORMAL as usize].gumball;
    let mut rng = 5;
    let (mut g, mut shots) = (Gumball::new(p, &mut rng), shots::Shots::default());
    let (mut xs, mut born) = (Vec::new(), Vec::new());
    for k in 1..=600usize {
        let before = shots.active().len();
        g.step(p, &mut shots, false, &mut rng, DT);
        xs.push(g.x);
        if shots.active().len() > before {
            let s = shots.active()[before];
            born.push((k, s.x - g.x, s.y));
        }
    }
    near(xs[139], -310.0, 1.0, "primer tope");
    near(xs[279], 40.0, 1.0, "segundo tope");
    near(born[0].1, -19.8, 0.1, "boca x");
    near(born[0].2, 83.9, 0.1, "boca y");
    assert_eq!(born[1].0 - born[0].0, 15);
}

#[test]
fn a_beaten_gumball_rolls_left_before_leaving() {
    // 212818: muere en f1758 y desaparece en f1927
    let mut s = alone(DIFF_NORMAL, mini::GUMBALL, 2);
    play(&mut s, 30);
    hit_main(&mut s, 1000.0);
    game(&mut s).castle.gate = Gate::Intro;
    game(&mut s).castle.t = -100.0;
    play(&mut s, 60);
    assert!(game_ref(&s).husk.x < 420.0 && game_ref(&s).husk.id == mini::GUMBALL);
    assert_eq!(count(&s, PieceKind::Mini), 0, "sin colliders");
}

#[test]
fn waffle_mirrors_after_crossing_and_rests_after_exploding() {
    // 213136: cruza la altura del pivote en f212 y se espeja en f235; 212724/213038: 39 cuadros quieto al juntarse
    let p = &PROPS[DIFF_NORMAL as usize].waffle;
    let mut rng = 3;
    let mut w = Waffle::new(&mut rng);
    let (mut side, mut crossed, mut flipped) = (false, 0, 0);
    let (mut attack, mut whole, mut moved) = (0, 0, 0);
    for k in 1..2000usize {
        let face = w.face;
        w.step(p, false, &mut rng, DT);
        if w.mode == WaffleMode::Move && attack == 0 {
            let below = w.y < PIVOT.1;
            if k > 100 && below != side && crossed == 0 {
                crossed = k;
            }
            side = below;
        }
        if crossed > 0 && flipped == 0 && w.face != face {
            flipped = k;
        }
        if w.mode == WaffleMode::Attack && attack == 0 {
            attack = k;
        }
        let mut out = BoxList::new();
        w.boxes(p, &mut out);
        let body = out.as_slice().iter().map(dims).find(|b| b.2 > 150.0);
        if let Some(b) = body {
            near((b.0 - w.x).abs(), 10.3, 0.01, "cuerpo descentrado");
        }
        if attack > 0 && whole == 0 && k > attack + 1 && body.is_some() {
            whole = k;
        }
        if attack > 0 && w.mode == WaffleMode::Move {
            moved = k;
            break;
        }
    }
    assert!(attack > 0 && moved > 0);
    assert!(flipped > 0, "nunca se espejo");
    near((flipped - crossed) as f32, 23.0, 1.0, "espejo");
    near((moved - whole) as f32, 39.0, 1.0, "quieto");
}

#[test]
fn jawbreaker_minis_trail_86_frames_behind() {
    // 212544: la bola azul repite el camino del rompemuelas con 84-87 cuadros de retraso
    let mut s = alone(DIFF_NORMAL, mini::JAW, 4);
    let mut path = Vec::new();
    for _ in 0..200 {
        play(&mut s, 1);
        path.push(game_ref(&s).boss.pos());
    }
    let (x, y) = game_ref(&s).jaw_minis().next().unwrap();
    let d = |p: &(f32, f32)| (p.0 - x) * (p.0 - x) + (p.1 - y) * (p.1 - y);
    let at = (0..path.len()).min_by(|&a, &b| d(&path[a]).total_cmp(&d(&path[b]))).unwrap();
    near((path.len() - 1 - at) as f32, 86.0, 2.0, "retraso");
}

#[test]
fn jellybeans_are_born_where_steam_has_them() {
    // 212544 f1591: (476.7, -149.7); 5 px por cuadro y bajan hasta -188
    let p = &PROPS[DIFF_NORMAL as usize].beans;
    let mut rng = 1;
    let (mut spawner, mut beans) = (Spawner::new(p, &mut rng), Pool::default());
    spawner.on = true;
    spawner.step(p, &mut beans, true, &mut rng, DT);
    step_beans(&mut beans, p.speed, DT);
    near(beans[0].x, 476.7, 0.1, "x");
    near(beans[0].y, -149.7, 0.1, "y");
}

#[test]
fn platform_starts_and_bounces_like_the_original() {
    // 212544: f0 x=-18.1; se hunde a -34 (f84->f108) y al bajarse queda en -26: -28.4 a los 11 y -27.67 a los 17
    let mut s = start(DIFF_NORMAL, 1);
    s.x = -600.0;
    play(&mut s, 1);
    let p = game_ref(&s).platform;
    near(p.x, -18.1, 0.1, "x inicial");
    assert_eq!(p.top_y(), rides::TOP);
    let mut sag = rides::Sag::default();
    let mut y = rides::TOP;
    for _ in 0..24 {
        y = sag.step(true, y, DT);
    }
    near(y - 22.0, -34.0, 0.05, "pisada");
    for k in 1..=36 {
        y = sag.step(false, y, DT);
        match k {
            11 => near(y - 22.0, -28.4, 0.1, "rebote 11"),
            17 => near(y - 22.0, -27.67, 0.1, "rebote 17"),
            _ => {}
        }
    }
    near(y - 22.0, -26.0, 0.05, "libre");
}

#[test]
fn camera_scrolls_60_px_across_the_arena() {
    // `_boss.csv` K: -43.6 al empezar, con el jugador en -410
    let s = start(DIFF_NORMAL, 1);
    near(camera_target(&s), -43.63, 0.05, "camara");
}

#[test]
fn the_castle_takes_damage_while_it_transforms() {
    // 212544 H desde f3541, 213136 desde f4722: antes de `castle_chase` (f3893, f5053)
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    g.castle.released = 3;
    g.castle.gate = Gate::Shut;
    play(&mut s, 2);
    assert_eq!(game_ref(&s).stage, Stage::ChaseIntro);
    let hp = game_ref(&s).life.hp;
    assert!(shoot_at(&mut s, 436.0, 168.0, 8.33));
    near(game_ref(&s).life.hp, hp - 8.33, 0.01, "vida");
}
