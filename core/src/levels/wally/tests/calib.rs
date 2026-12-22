//! Calibracion contra Steam (GoldenMasterMod, Regular). Cada constante cita traza y cuadro; no se abre ningun
//! archivo. A = `trace_flyingbird_20261221_214924`, B = `_215258`, E = `_215448`. Los tiempos no cuentan los cuadros en
//! pausa (parry y super), que la traza marca en la columna `paused`.
use super::*;
use crate::levels::wally::anim::Clip;
use crate::levels::wally::shots::center;

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} en vez de {want}");
}

/// Una pelea que solo sirve para llamar a mano a los pasos del nivel.
fn bench(seed: u32) -> (Box<GameState>, WallyState) {
    let s = new_fight(DIFF_NORMAL, seed);
    let g = *game_ref(&s);
    (s, g)
}

fn pose(clip: Clip, frame: f32) -> BirdAnim {
    let mut a = BirdAnim::default();
    a.play(clip);
    a.t = frame * DT;
    a
}

#[test]
fn house_circle_follows_each_clip() {
    // (clip, cuadro del clip, x, y, radio): A f251, f270, f460, f1532, f1666 y f2150
    let steam = [
        (Clip::Lasers, 67.0, -22.2, 58.5, 130.6),
        (Clip::Lasers, 85.0, -176.2, -77.5, 120.8),
        (Clip::Spit, 16.0, -262.8, -100.0, 75.0),
        (Clip::Whistle, 40.0, -160.0, 40.0, 75.0),
        (Clip::Feathers, 9.0, -264.5, 24.0, 90.0),
        (Clip::Pant, 20.0, -165.6, -138.0, 100.0),
    ];
    for (clip, frame, x, y, r) in steam {
        let got = pose(clip, frame).house_circle();
        near(got[0], x, 3.0, "x");
        near(got[1], y, 3.0, "y");
        near(got[2], r, 3.0, "radio");
    }
}

#[test]
fn stretcher_colliders_follow_each_clip() {
    // (clip, cuadro, [Head.x, Head.y, Top.y, Bird.y, Feet.y]): A f6758, f6851, f6906 y f7221
    let steam = [
        (Clip::BedIdle, 0.0, [165.1, -37.2, -116.0, -130.0, -95.2]),
        (Clip::HeartIn, 30.0, [155.2, -19.1, -103.9, -130.3, -94.0]),
        (Clip::HeartLoop, 0.0, [188.2, -29.1, -128.7, -150.0, -96.6]),
        (Clip::Dump, 5.0, [199.5, -12.7, -117.4, -125.6, -91.8]),
    ];
    let (_s, mut g) = bench(1);
    for (clip, frame, want) in steam {
        g.form = STRETCHER;
        g.anim = pose(clip, frame);
        for (got, want) in g.anim.bed_pose().into_iter().zip(want) {
            near(got, want, 2.0, "camilla");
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
        let (_s, mut g) = bench(1);
        let rad = f32::to_radians(deg);
        g.spawn_shot(kind, from.0, from.1, rad.cos() * 100.0, rad.sin() * 100.0);
        let got = center(&g.shots.active()[0]);
        near(got.0, want.0, 1.0, "x");
        near(got.1, want.1, 1.0, "y");
    }
}

#[test]
fn whistle_to_first_feathers_takes_156_frames() {
    // B: `steamwhistle` f3010 y `feathers_loop` f3165; E: f1366 y f1521. El primer abanico sale un cuadro despues.
    let mut s = new_fight(DIFF_NORMAL, 7);
    set_life(&mut s, 0.74);
    let mut frames = 0;
    run_until(&mut s, 6.0, "plumas", |s| {
        frames += 1;
        shots(s, Kind::Feather) > 0
    });
    near(frames as f32, 156.0, 2.0, "cuadros");
    // empieza en 0 grados y va de 40 en 40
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
fn the_house_dies_in_place_and_the_son_shows_up_at_113_frames() {
    // B: `bird_death` f4174 y `SmallBird` activo 114 a 116 cuadros despues (`OnDeathExploded`, 1.875 s), en el mismo sitio
    let mut s = new_fight(DIFF_NORMAL, 11);
    set_life(&mut s, 0.519);
    frame(&mut s, &idle_input());
    let y = game_ref(&s).y;
    let mut frames = 1;
    run_until(&mut s, 4.0, "hijo", |s| {
        frames += 1;
        assert_eq!(game_ref(s).y, y);
        game_ref(s).son.fighting()
    });
    near(frames as f32, 114.0, 2.0, "cuadros");
    assert_eq!((game_ref(&s).son.x, game_ref(&s).son.y), (380.0, y));
    // la casa sigue estallando detras hasta el final de su clip (2.375 s)
    run_until(&mut s, 1.0, "fuera", |s| {
        frames += 1;
        game_ref(s).form == GONE
    });
    near(frames as f32, 143.0, 2.0, "clip de muerte");
}

#[test]
fn son_path_turns_and_shots_match_steam() {
    // A, contado desde que aparece (f3425): baja primero, gira en 391, dispara en 589 y otra vez en 1027
    let (mut s, mut g) = bench(1);
    (g.x, g.y, g.form) = (380.0, -89.36, GONE);
    let mut rng = 1;
    loop {
        g.spawn_son(&mut rng);
        let mut probe = g;
        (0..200).for_each(|_| probe.step_son(&mut s, (0.0, 0.0), DT));
        if probe.son.y < -89.36 {
            break;
        }
    }
    let mut fired = std::vec::Vec::new();
    for f in 1..=1100 {
        // el avion queda detras del hijo cuando le toca disparar, como en la traza
        let player = if g.son.x > 0.0 { -600.0 } else { 600.0 };
        let before = g.shots.active().iter().filter(|p| p.kind != 0).count();
        g.step_son(&mut s, (player, 0.0), DT);
        if g.shots.active().iter().filter(|p| p.kind != 0).count() > before {
            fired.push(f);
        }
        match f {
            200 | 265 | 475 => {
                let want = [(200, 243.1, -163.0), (265, 0.6, -228.5), (475, -178.3, 70.4)];
                let (_, x, y) = want.into_iter().find(|w| w.0 == f).unwrap();
                near(g.son.x, x, 4.0, "x");
                near(g.son.y, y, 6.0, "y"); // un cuadro son 5.5 px
            }
            388 => assert_eq!((g.son.clip, g.son.dir), (crate::levels::wally::son::FLY, 1.0)),
            393 => assert_eq!((g.son.clip, g.son.dir), (crate::levels::wally::son::TURN, -1.0)),
            _ => {}
        }
    }
    near(fired[0] as f32, 589.0, 18.0, "primer laser");
    near((fired[1] - fired[0]) as f32, 437.0, 18.0, "entre lasers");
}

#[test]
fn son_eggs_open_like_steam() {
    // A, contado desde que aparece: a los 133 cuadros radio 330.6 y un huevo a 28 grados (mod 72), 65 bajo el hijo
    let (mut s, mut g) = bench(1);
    g.spawn_son(&mut 1);
    for _ in 0..133 {
        g.step_son(&mut s, (-300.0, 0.0), DT);
    }
    let eggs = g.son_eggs();
    assert_eq!(eggs.iter().flatten().count(), 5);
    let (ex, ey) = eggs[0].unwrap();
    let (dx, dy) = (ex - g.son.x, ey - (g.son.y - 65.0));
    near((dx * dx + dy * dy).sqrt(), 330.6, 6.0, "radio");
    near(dy.atan2(dx).to_degrees().rem_euclid(72.0), 28.0, 4.0, "angulo");
}

#[test]
fn pill_and_garbage_trajectories_match_steam() {
    // A, pildora: 98.5 en el primer cuadro que se ve; luego a los 7, 30 y 51
    let (_s, mut g) = bench(1);
    g.spawn_shot(Kind::Pill, 0.0, 91.0, 0.0, 450.0);
    for f in 0..=51 {
        g.step_shots((0.0, -300.0), DT);
        if let Some(y) = [(7, 151.1), (30, 277.5), (51, 316.0)].iter().find(|w| w.0 == f) {
            near(g.shots.active()[0].y, y.1, 4.0, "pildora");
        }
    }
    // A, pez: sale en (441, -70); a los 20, 40 y 60 cuadros
    g.shots.clear();
    g.spawn_shot(Kind::Fish, 441.0, -70.0, -160.0, 1020.0);
    let steam = [(20, 414.0, 100.0), (40, 387.0, 263.0), (60, 360.0, 337.0)];
    for f in 1..=60 {
        g.step_shots((0.0, -300.0), DT);
        if let Some(w) = steam.iter().find(|w| w.0 == f) {
            let p = g.shots.active()[0];
            near(p.x, w.1, 3.0, "pez x");
            near(p.y, w.2, 5.0, "pez y");
        }
    }
}

/// Corre la camilla desde que vuelve y anota el cuadro de cada cosa que nace.
fn stretcher_log(g: &mut WallyState, s: &mut GameState, frames: i32, mut seen: impl FnMut(i32, &WallyState)) {
    g.stage = 4;
    g.start_revival();
    for f in 1..=frames {
        g.shots.clear();
        g.step_stretcher(s, (-300.0, 0.0), DT);
        seen(f, g);
        g.step_heart((-300.0, 0.0), DT);
    }
}

#[test]
fn nurses_throw_on_the_same_frames_as_steam() {
    // A, desde que asoma la camilla (f6598): tandas de 2, 4 y 2, empezando por la izquierda
    let steam = [213, 373, 628, 828, 1003, 1163, 1418, 1578];
    let (mut s, mut g) = bench(1);
    g.stage = 4;
    g.start_revival();
    let mut got = std::vec::Vec::new();
    for f in 1..=1600 {
        g.shots.clear();
        let arriving = g.form == REVIVING;
        g.step_stretcher(&mut s, (-300.0, 0.0), DT);
        if arriving && g.form == STRETCHER {
            g.bed.set_nurse_turn(1, false);
        }
        if g.shots.active().iter().any(|p| p.kind != 0 && matches!(Kind::from_tag(p.tag), Kind::Pill | Kind::PinkPill))
        {
            got.push(f);
        }
        g.step_heart((-300.0, 0.0), DT);
    }
    assert_eq!(got.len(), steam.len(), "{got:?}");
    for (g, w) in got.iter().zip(steam) {
        near(*g as f32, w as f32, 3.0, "pildora");
    }
}

#[test]
fn garbage_leaves_every_40_frames_and_the_heart_waits_for_its_clips() {
    let (mut s, mut g) = bench(3);
    let (mut dumps, mut opened, mut closed, mut fans) = (std::vec::Vec::new(), None, None, 0);
    let mut was = Clip::BedIdle;
    stretcher_log(&mut g, &mut s, 2400, |f, g| {
        let garbage = g.shots.active().iter().any(|p| p.kind != 0 && Kind::from_tag(p.tag).garbage());
        if garbage {
            dumps.push(f);
        }
        if g.anim.clip == Clip::HeartLoop && was != Clip::HeartLoop && opened.is_none() {
            opened = Some(f);
        }
        if g.anim.clip == Clip::HeartOut && was == Clip::HeartLoop && closed.is_none() {
            closed = Some(f);
        }
        fans += u32::from(opened.is_some() && closed.is_none() && g.heart.mouth_t == 0.0 && g.heart.on);
        was = g.anim.clip;
    });
    // A: tiros en 637, 677, 717 y 757; corazon de f6866 a f7026 (8 vueltas del clip) con un solo abanico
    assert!(dumps.len() >= 4);
    assert!(dumps[..4].windows(2).all(|w| (39..=41).contains(&(w[1] - w[0]))), "{dumps:?}");
    near((closed.unwrap() - opened.unwrap()) as f32, 160.0, 1.0, "corazon fuera");
    assert_eq!(fans, 1);
}
