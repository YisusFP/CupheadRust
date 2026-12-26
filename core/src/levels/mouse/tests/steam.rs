//! Calibracion contra Steam (`trace_mouse_20261221_222917`, Regular). Entre parentesis, el cuadro de la traza.
use super::super::attacks;
use super::super::boxes::RISE_UP;
use super::super::broken::{Broken, FlameStep};
use super::super::can::Can;
use super::super::claw::{Debris, Paw};
use super::super::saws::{self, SawStage, Saws};
use super::super::shots::{Cherry, Spring};
use super::*;

const NORMAL: &props::Props = &PROPS[DIFF_NORMAL as usize];

/// Corre la pelea con la lata empezando en `pattern` y devuelve los cuadros en que nacen piezas de `kind`.
fn births(index: u8, kind: PieceKind, until: u16) -> Vec<(u16, Vec<Piece>)> {
    let mut s = start(DIFF_NORMAL, 3);
    game(&mut s).index = index;
    let mut out = Vec::new();
    let mut before = 0;
    for frame in 0..until {
        level_tick(&mut s);
        let now = pieces(&s, kind);
        if now.len() > before {
            out.push((frame, now.clone()));
        }
        before = now.len();
    }
    out
}

#[test]
fn can_body_and_sweep_match() {
    let s = start(DIFF_NORMAL, 1);
    let body = pieces(&s, PieceKind::Can)[0];
    near(body.x, 408.41, 0.05); // (0)
    near(body.y, -123.78, 0.05);
    near(body.half_w, 103.59, 0.05);
    near(body.half_h, 150.22, 0.05);
    // primer vaiven: de 407 a 102.69 a 280 px/s desde el cuadro 62
    let mut can = Can::new();
    can.sweep.on = true;
    can.center(NORMAL.can_speed);
    let mut rng = 1;
    let (from, to) = (407.0, 102.69);
    let secs = (from - to) / NORMAL.can_speed;
    for (frame, x) in [(70, 393.0), (91, 274.0), (106, 169.0), (121, 107.0), (127, 103.0)] {
        let k = (frame - 61) as f32 * DT / secs;
        near(in_out_sine(from, to, k), x, 2.0);
    }
    // y el mismo trayecto corrido por la lata
    can = Can::new();
    can.start_moving(NORMAL, &mut rng);
    for _ in 0..200 {
        can.step(
            NORMAL,
            &mut Pool::default(),
            &mut Pool::default(),
            &mut [Spring::default(); 2],
            &mut Effects::default(),
            &mut rng,
        );
        assert!(can.x <= 500.0 && can.x >= 500.0 - NORMAL.can_range.1 - 0.01 || can.x >= 407.0 - 325.0);
    }
}

#[test]
fn catapult_fires_on_the_traced_frames_with_the_traced_fan() {
    // `Catapult` es el indice 2 de la lista Regular (222917: se elige en el cuadro 61)
    let shots = births(2, PieceKind::CatapultBall, 480);
    assert_eq!(shots.iter().map(|s| s.0).collect::<Vec<_>>(), [270, 450]); // 461 en la traza, con 11 en pausa
    assert_eq!(shots[0].1.len(), 5);
    let mut s = start(DIFF_NORMAL, 3);
    game(&mut s).index = 2;
    for _ in 0..=270 {
        level_tick(&mut s);
    }
    let born = pieces(&s, PieceKind::CatapultBall);
    near(born[0].y, 201.0, 0.01);
    near(born[0].x, game_ref(&s).can.x - 33.0, 0.01);
    level_tick(&mut s);
    let next = pieces(&s, PieceKind::CatapultBall);
    // 240 grados: (-5.583, -9.671) por cuadro (271); 202.5: (-10.317, -4.273)
    near(next[4].x - born[4].x, -5.583, 0.01);
    near(next[4].y - born[4].y, -9.671, 0.01);
    near(next[2].x - born[2].x, -10.317, 0.01);
    near(next[2].y - born[2].y, -4.273, 0.01);
}

#[test]
fn cannon_timing_and_cherry_flight_match() {
    // lista 0: "D:0.4, P:2,D:1.3,P:2,D:0.6,P:2"; en Steam 1333, 1382, 1511, 1560, 1647, 1696 desde 1217
    let p = attacks::token(NORMAL.cherry[0], 1).unwrap();
    assert_eq!(p, (b'P', 2.0));
    let mut s = start(DIFF_NORMAL, 3);
    let g = game(&mut s);
    g.can.has_moved = true;
    g.can.action = attacks::Action::Cherry { list: 0, token: 0, left: 0, at: 43 };
    let mut fired = Vec::new();
    for frame in 1..=600u16 {
        level_tick(&mut s);
        if game_ref(&s).cherries.active().iter().any(|c| c.kind == shots::BOMB) {
            fired.push(frame);
        }
        game(&mut s).cherries.clear(); // cada disparo se cuenta una sola vez
    }
    for (got, steam) in fired.iter().zip([116, 165, 294, 343, 430, 479]) {
        near(*got as f32, steam as f32, 2.0);
    }
    assert_eq!(fired.len(), 6);
    // la primera bomba (1333 -> 1334) y su caida
    let mut pool: Pool<Cherry, N_CHERRIES> = Pool::default();
    pool.add(Cherry::bomb(-270.34, 155.0, 376.24, 462.0));
    let mut s = start(DIFF_NORMAL, 3);
    game(&mut s).cherries = pool;
    let g = game(&mut s);
    shots::step(g, NORMAL);
    near(g.cherries[0].x, -264.07, 0.05);
    near(g.cherries[0].y, 162.70, 0.05);
    for _ in 0..5 {
        shots::step(g, NORMAL);
    }
    near(g.cherries[0].y, 197.03, 0.1); // (1339)
}

#[test]
fn a_burst_cherry_leaves_two_children_on_the_floor() {
    let mut s = start(DIFF_NORMAL, 3);
    let g = game(&mut s);
    g.cherries.add(Cherry::bomb(275.19, -214.31, 0.0, 0.0)); // (1420)
    for _ in 0..6 {
        shots::step(g, NORMAL);
    }
    let kids: Vec<Cherry> = g.cherries.active().iter().filter(|c| c.kind == shots::CHILD).copied().collect();
    assert_eq!(kids.len(), 2);
    near(kids[0].y, -254.31, 0.01); // (1426)
    shots::step(g, NORMAL);
    let right = g.cherries.active().iter().find(|c| c.kind == shots::CHILD && c.vx > 0.0).unwrap();
    near(right.x, 289.35, 0.05); // (1427)
    let box_right = pieces(&s, PieceKind::CherryChild).into_iter().find(|p| p.x > 230.0 && p.x < 260.0).unwrap();
    near(box_right.x, 289.35 - 50.4, 0.1); // (1458: caja 50.4 px detras)
    near(box_right.y, -257.2, 0.1);
    // el de la izquierda va girado media vuelta respecto al otro: su caja queda mas alta (1458: -251.43)
    let box_left = pieces(&s, PieceKind::CherryChild).into_iter().find(|p| p.x > 300.0).unwrap();
    near(box_left.y, -251.43, 0.1);
    near(box_right.half_w, 53.07, 0.01);
}

#[test]
fn springs_fly_and_land_like_steam() {
    // lanzado en el 664 desde la lata (x 475); el sprite va en (434.38, 171.12) en el 672
    let mut spring = Spring::default();
    spring.launch(474.62, -105.0 + 200.0, -301.8, 621.8);
    let mut s = start(DIFF_NORMAL, 3);
    game(&mut s).springs[0] = spring;
    let g = game(&mut s);
    let at = |g: &mut MouseState, from: u32, to: u32| {
        for _ in from..to {
            shots::step(g, NORMAL);
        }
        (g.springs[0].x, g.springs[0].y)
    };
    for (from, to, x, y) in [(664, 672, 434.38, 171.12), (672, 696, 313.63, 302.91), (696, 744, 72.02, 134.71)] {
        let p = at(g, from, to);
        near(p.0, x, 2.0);
        near(p.1, y, 2.0);
    }
    let landed = at(g, 744, 800);
    near(landed.0, -43.76, 3.0); // (768)
    near(landed.1, -145.0, 0.001);
}

#[test]
fn dash_eases_across_and_flips_at_the_far_side() {
    let mut s = start(DIFF_NORMAL, 3);
    let g = game(&mut s);
    g.can.x = 500.0;
    g.can.has_moved = true;
    g.can.action = attacks::Action::DashRun;
    let mut xs = Vec::new();
    for _ in 0..66 {
        level_tick(&mut s);
        xs.push(game_ref(&s).can.x);
    }
    // easeInSine en 1.1 s de 500 a -450 (222917: 999.7 -> ... -> -449.9)
    near(xs[65], -450.0, 0.01);
    near(xs[32], 500.0 - 950.0 * (1.0 - cosf(core::f32::consts::FRAC_PI_4)), 1.0);
    for _ in 0..117 {
        level_tick(&mut s);
    }
    near(game_ref(&s).can.x, -410.0, 0.01); // (1176)
    assert_eq!(game_ref(&s).can.scale, -1.0);
}

#[test]
fn saws_enter_and_strike_on_the_traced_lines() {
    let mut saws = Saws::new(NORMAL, &mut 5);
    let mut rng = 5;
    saws.begin();
    let mut first = 0;
    let (mut min, mut max) = (f32::MAX, f32::MIN);
    let mut started = 0;
    for frame in 1..=900u16 {
        saws.step(NORMAL, 100.0, &mut rng);
        for i in 0..saws::PER_SIDE {
            let Some((x, y)) = saws.center(NORMAL, 0, i) else { continue };
            near(y, saws::ROWS[i], 0.001);
            if first == 0 {
                first = frame;
                near(x, -615.0, 1.0); // (2064: el collider se enciende al 75 %)
            }
            if saws.stage == SawStage::Pattern {
                (min, max) = (min.min(x), max.max(x));
                if started == 0 && (x + 565.0).abs() > 0.01 {
                    started = frame;
                }
            }
        }
    }
    near(first as f32, 200.0, 1.0); // 2064 - 1864
    near(min, -665.0, 0.5); // carrera hacia atras
    near(max, -195.0, 0.5); // alcance
    assert!(started > 267 + 150, "ataca tras la entrada y `delayBeforeNextSaw`");
}

#[test]
fn flames_and_scissor_follow_the_cycle() {
    let mut b = Broken::new(-1.0);
    let mut rng = 2;
    let mut flames = Vec::new();
    let mut was = false;
    for frame in 2173..=2900u16 {
        b.step(NORMAL, &mut rng);
        let on = b.flame.step == FlameStep::On;
        if on != was {
            flames.push(frame);
            was = on;
        }
    }
    // sube en 2176 y 2643, baja en 2406; llama en 2347 y 2584
    for (got, steam) in flames.iter().zip([2347, 2392, 2584, 2629]) {
        near(*got as f32, steam as f32, 2.0);
    }
    near(-105.0 + RISE_UP[30], 167.0, 0.001); // (2207)
}

#[test]
fn the_broken_can_mirrors_with_the_can() {
    let mut s = start(DIFF_NORMAL, 1);
    let mut boxes_for = |scale: f32| {
        let g = game(&mut s);
        g.stage = Stage::Broken;
        g.broken = Broken::new(scale);
        g.broken.flame.step = FlameStep::On;
        g.broken.x = -46.2;
        (pieces(&s, PieceKind::BrokenCan), pieces(&s, PieceKind::Flame))
    };
    // (2352) la lata venia de una embestida: mira a la derecha
    let (body, flames) = boxes_for(-1.0);
    near(body[0].x, -46.2 - 20.0, 0.01);
    for want in [(418.0, 36.0), (296.0, -75.0), (-456.0, 32.0), (-334.0, -83.0)] {
        // las alturas de la traza van desde el centro de la caja grande, 20 px sobre el raton
        let near_it = |p: &Piece| (p.x + 46.2 - want.0).abs() < 1.0 && (p.y + 105.0 - 20.0 - want.1).abs() < 1.0;
        assert!(flames.iter().any(near_it), "{want:?} {flames:?}");
    }
    let (mirrored, _) = boxes_for(1.0);
    near(mirrored[0].x, -46.2 + 20.0, 0.01);
}

#[test]
fn the_broken_can_goes_home_before_being_eaten() {
    // (3031) cambia de fase a mitad de un trayecto; (3036) lo acaba en 25.7; (3052-3067) vuelve; (3087) aparece el gato
    let mut b = Broken::new(-1.0);
    let mut rng = 4;
    for _ in 0..400 {
        b.step(NORMAL, &mut rng);
    }
    b.leave();
    let mut x = Vec::new();
    while !b.ready_to_be_eaten() {
        b.step_leave(NORMAL, &mut rng);
        x.push(b.x);
        assert!(x.len() < 200);
    }
    assert_eq!(b.x, 0.0);
    assert!(x.len() >= 15 + 15 + 12, "se fue sin esperar: {}", x.len());
    assert!(x[x.len() - 14..].iter().all(|v| *v == 0.0), "espera 0.25 s parada");
}

#[test]
fn cat_appears_then_its_paw_hits_three_marks_and_planks_fall() {
    let mut s = start(DIFF_NORMAL, 8);
    let g = game(&mut s);
    g.stage = Stage::Cat;
    g.cat.start();
    for _ in 0..89 {
        level_tick(&mut s);
    }
    assert!(pieces(&s, PieceKind::CatHead).is_empty() && platforms::shelf(game_ref(&s)));
    level_tick(&mut s);
    let head = pieces(&s, PieceKind::CatHead)[0]; // (3178)
    assert_eq!((head.x, head.y, head.half_w), (0.0, 200.0, 200.0));
    for _ in 90..cat::WALL_GONE {
        level_tick(&mut s);
    }
    assert!(!platforms::shelf(game_ref(&s))); // (3315)
    let mut paw = Paw::default();
    let mut debris: Pool<Debris, N_DEBRIS> = Pool::default();
    let mut born = Vec::new();
    let mut hits = Vec::new();
    let (mut rng, mut slams) = (1, 0);
    paw.attack(true);
    for t in 1..=300u16 {
        let before = debris.used();
        slams += paw.step(NORMAL, &mut debris, 1, &mut rng) as u32;
        if let Some(d) = debris.active().get(before) {
            born.push((t, d.x, d.y));
        }
        if [15, 30, 46].contains(&t) {
            hits.push(paw.hitbox().unwrap());
        }
    }
    for (hit, x) in hits.iter().zip([-835.0, -584.5, -334.0]) {
        near(hit.0, x, 0.6); // (3588, 3603, 3619)
        near(hit.1, -270.0, 0.01);
    }
    assert_eq!((born.len(), slams), (7, 3));
    // La raiz en la traza `222917`: 3576, 3594, 3600, 3612, 3618, 3630, 3642 y 3648, con el zarpazo desde 3573
    let mut paw = Paw { on: true, ..Paw::default() };
    for (t, x) in [(3, 0.086), (21, 0.457), (27, 0.628), (39, 0.8), (45, 0.972), (57, 0.996), (69, 0.964), (75, 0.936)]
    {
        paw.t = t;
        near((paw.reach() + 1150.0) / 876.0, x, 0.002);
    }
    assert_eq!(born[0].0, 17); // (3590 = 3573 + 17)
    near(born[0].2, 549.29, 0.01);
    near((born[6].0 - born[0].0) as f32, 237.0, 1.0); // (3827 - 3590)
    for (b, x) in born.iter().zip([600.0, 400.0, 200.0, 0.0, -200.0, -400.0, -600.0]) {
        near(b.1, x, 0.001);
    }
}

#[test]
fn pink_ball_and_ghost_boxes_match() {
    let mut s = start(DIFF_NORMAL, 6);
    let mut rng = 3;
    let g = game(&mut s);
    g.stage = Stage::Cat;
    g.cat.start();
    g.ghosts.spawn(NORMAL, &mut rng);
    let heights = g.ghosts.list.map(|g| g.y);
    for _ in 0..90 {
        level_tick(&mut s);
    }
    // la altura sale al azar y no cambia: 198.9 y 196.1 (3948), 258.5 y 248.4 (4950), 209.2 y 215.8 en 222756
    let y = game_ref(&s).ghosts.list[0].y;
    assert!(y == heights[0] && (196.0..=266.0).contains(&y));
    let ghosts = pieces(&s, PieceKind::Ghost);
    let left = ghosts.iter().find(|p| p.x < 0.0).unwrap();
    near(left.x, -315.0, 0.1); // (3948)
    near(left.y, y + 14.4, 0.1);
    assert_eq!((left.half_w, left.half_h), (64.0, 125.6));
}
