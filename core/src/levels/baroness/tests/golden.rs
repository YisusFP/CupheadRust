//! Cada minijefe y cada disparo dirigido, cuadro a cuadro contra las trazas de Steam (`trace.rs`).
use super::super::anim::scroll_paused;
use super::super::boxes::BoxList;
use super::super::candy_corn::Candy;
use super::super::gumball::Gumball;
use super::super::jawbreaker::Jaw;
use super::super::waffle::{Mode, Waffle};
use super::trace::{Trace, Track, load};
use super::*;

const P: &Props = &PROPS[DIFF_NORMAL as usize];

/// Cuanto se aleja como mucho de `want` lo que devuelve `step` en cada cuadro de `from..to`.
fn worst(t: &Trace, want: &Track, (from, to): (usize, usize), mut step: impl FnMut(usize) -> (f32, f32)) -> f32 {
    let mut most = 0.0f32;
    for (f, _) in t.live(from, to) {
        let (x, y) = step(f);
        if let Some(o) = want.get(&f) {
            most = most.max((x - o.x).abs()).max((y - o.y).abs());
        }
    }
    most
}

#[test]
fn candy_corn_flies_the_steam_path() {
    for (hour, span) in [("212724", (65, 655)), ("212958", (66, 966)), ("213136", (2881, 4622))] {
        let Some(t) = load(hour) else { return };
        let fly = |index: i8| {
            let (mut c, mut minis, mut rng) = (Candy::new(), Pool::default(), 1);
            c.index = index;
            worst(&t, t.object('A', "Baroness_Large_Candy_Corn"), span, |_| {
                c.step(&P.candy, &mut minis, false, &mut rng, DT);
                minis.clear();
                (c.x, c.y)
            })
        };
        // el lugar de `changeLevelString` donde empieza es al azar
        let most = (0..15).map(fly).fold(f32::MAX, f32::min);
        assert!(most < 0.05, "{hour}: {most}");
    }
}

#[test]
fn gumball_rolls_like_steam() {
    for (hour, span) in [("212544", (2773, 3392)), ("212818", (1178, 1758))] {
        let Some(t) = load(hour) else { return };
        let mut rng = 1;
        let (mut g, mut out) = (Gumball::new(&P.gumball, &mut rng), shots::Shots::default());
        let most = worst(&t, t.object('A', "Baroness_Gumball"), span, |_| {
            g.step(&P.gumball, &mut out, false, &mut rng, DT);
            out.clear();
            (g.x, g.y)
        });
        assert!(most < 0.05, "{hour}: {most}");
    }
}

#[test]
fn jawbreaker_and_its_blue_ball_hunt_like_steam() {
    // en 212818 a Steam se le cruzaron `Update` y `FixedUpdate`: la bola azul va a tirones y no se compara
    for (hour, span, ball) in [("212544", (67, 948), 0.7), ("212724", (974, 1480), 5.0), ("212818", (68, 624), 1e9)] {
        let Some(t) = load(hour) else { return };
        let (mut j, mut off) = (Jaw::new(), 0.0f32);
        let most = worst(&t, t.object('A', "Baroness_Large_Jawbreaker"), span, |f| {
            let seen = &t.rows[f - 1];
            j.step(&P.jaw, (seen.x, seen.center), false, DT);
            let blue = t.blue.iter().find(|b| b.0 == f);
            if let (Some((x, y)), Some(b)) = (j.minis().next(), blue) {
                off = off.max((x - b.1).abs()).max((y - b.2).abs());
            }
            (j.x, j.y)
        });
        assert!(most < 1.0, "{hour}: {most}");
        assert!(off < ball, "{hour}, bola azul: {off}");
    }
}

#[test]
fn waffle_orbits_turns_and_splits_like_steam() {
    const PARTS: [&str; 8] = ["LeftEye", "RightEye", "Bottom Left", "Bottom Right", "Up", "Left", "Right", "Down"];
    for (hour, (from, to)) in [("213038", (63, 960)), ("213136", (65, 1190))] {
        let Some(t) = load(hour) else { return };
        let track = t.object('A', "Baroness_Waffle");
        let body = t.object('B', "Baroness_Waffle;Baroness_Waffle");
        let parts = PARTS.map(|n| t.object('B', &std::format!("{n};Baroness_Waffle")));
        let tuck = |f: usize| track.get(&f).is_some_and(|o| o.clip.ends_with("tuck_start"));
        // Steam tarda 184 o 185 cuadros en cada ataque, segun como caen sus esperas; aqui siempre 184
        let still = |f: usize| track.get(&(f + 184)).is_some_and(|o| o.x == track[&f].x);
        let mut late = usize::MAX;
        let (mut rng, mut flips) = (1, 0);
        let mut w = Waffle::new(&mut rng);
        for (f, _) in t.live(from, to) {
            if w.mode == Mode::Move {
                w.wait = 1e9;
                if tuck(f) {
                    w.wait = 0.0;
                    late = if still(f) { f + 60 } else { usize::MAX };
                }
            }
            if f == late {
                continue;
            }
            w.step(&P.waffle, false, &mut rng, DT);
            let (Some(o), Some(b)) = (track.get(&f), body.get(&f)) else { continue };
            assert!((w.x - o.x).abs() < 0.1 && (w.y - o.y).abs() < 0.1, "{hour} f{f}");
            let mut out = BoxList::new();
            w.boxes(&P.waffle, &mut out);
            let whole = out.as_slice().iter().find(|q| matches!(q.shape, Shape::Box { hw, .. } if hw > 75.0));
            assert_eq!(whole.is_some(), b.on, "{hour} f{f}: cuerpo");
            // el espejo se nota en que el cuerpo cambia de lado
            flips += whole.is_some_and(|q| (q.x - b.x).abs() > 1.0) as i32;
            for (i, part) in parts.iter().enumerate() {
                let (Some(p), mine) = (part.get(&f), w.pieces().find(|q| q.0 == i)) else { continue };
                assert_eq!(mine.is_some(), p.on, "{hour} f{f}: trozo {i}");
                if let Some((_, q)) = mine {
                    assert!((q.x - p.x).abs() < 1.5 && (q.y - p.y).abs() < 1.5, "{hour} f{f}: trozo {i}");
                }
            }
        }
        assert!(flips <= 1, "{hour}: {flips} cuadros mirando al otro lado");
    }
}

#[test]
fn bunches_fly_to_the_feet_the_player_had() {
    for hour in ["212544", "212724", "212818", "213136"] {
        let Some(t) = load(hour) else { return };
        for (_, path) in t.shots.iter().filter(|s| s.0 == "Baroness_Baroness_Projectile") {
            let born = path[0].0;
            let (mut out, mut fx) = (shots::Shots::default(), Pool::default());
            let feet = &t.rows[born - 1];
            shots::bunch(&mut out, (286.0, 161.0), (feet.x, feet.y), (186.0, 20.0), P.head.speed);
            for &(f, x, y) in path.iter().filter(|p| !t.rows[p.0].paused).take(150) {
                shots::step(&mut out, &mut fx, 0.0, DT);
                let b = out.active()[0];
                assert!((b.x - x).abs() < 0.1 && (b.y - y).abs() < 0.1, "{hour} f{f}: {} {}, {x} {y}", b.x, b.y);
            }
        }
    }
}

#[test]
fn the_floor_drags_a_still_player_in_pulls() {
    // `castle_chase` empieza en f3893 (212544) y f5053 (213136); hasta el K.O.
    for (hour, start, end) in [("212544", 3893, 5631), ("213136", 5053, 7397)] {
        let Some(t) = load(hour) else { return };
        let (mut clock, mut bad, mut seen) = (0.0, 0, 0);
        for (f, row) in t.live(start + 1, end) {
            clock += DT;
            // solo quieto en el suelo: o lo arrastra o nada
            let was = &t.rows[f - 1];
            let dx = row.x - was.x;
            let dragged = (dx - 190.0 * DT).abs() < 0.02;
            if !(row.idle && was.idle && row.y < -249.0 && was.y < -249.0 && (dragged || dx.abs() < 0.01)) {
                continue;
            }
            seen += 1;
            bad += (dragged == scroll_paused(clock)) as i32;
        }
        assert!(seen > 50 && bad * 50 <= seen, "{hour}: {bad} de {seen}");
    }
}
