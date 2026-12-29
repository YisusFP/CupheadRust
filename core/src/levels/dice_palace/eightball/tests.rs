//! Pruebas de Mangosteen: aqui las reglas y peleas enteras; en `tests/steam.rs`, las dos trazas.
use super::super::super::boss::test_state;
use super::balls::Step;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Pelea nueva, ya en `WALLOP!`. `setup` corre antes de la introduccion.
fn start(difficulty: u8, seed: u32, setup: impl Fn(&mut EightBallState)) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_EIGHT_BALL, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    setup(game(&mut s));
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}

/// Quieta de verdad: ni un pixel mientras despega y mientras gira, de pie y de cabeza.
#[test]
fn a_ball_does_not_move_while_it_takes_off_or_turns() {
    for kind in 0..props::N_KINDS as u8 {
        let p = &PROPS[DIFF_NORMAL as usize].balls[kind as usize];
        let mut b = Ball::new(p, kind, true);
        let mut still = [0; 4];
        for _ in 0..600 {
            let was = b;
            b.think(p, DT);
            b.animate(DT);
            if matches!(b.step, Step::Leap | Step::Turn) && was.step == b.step {
                assert_eq!((b.x, b.y), (was.x, was.y));
                still[(b.step == Step::Turn) as usize * 2 + b.flipped as usize] += 1;
            }
            b.end_of_frame(p, DT);
        }
        assert!(still.iter().all(|&n| n >= 12), "tipo {kind}: {still:?}");
    }
}

/// Las bolas y las balas lastiman donde estan; el cuerpo del jefe no, aunque frene balas.
#[test]
fn what_hurts_and_what_stops_bullets() {
    let mut s = start(DIFF_NORMAL, 1, |_| {});
    let (x, y, r) = hits::BODY;
    // `_boss.csv` de A y B
    near(x, -16.5, 1e-3, "cuerpo x");
    near(y, 179.7, 1e-3, "cuerpo y");
    assert!(circle_hits(&mut s, x - r - 4.0, y, 5.0) && !circle_hits(&mut s, x - r - 6.0, y, 5.0));
    assert!(target_damageable(&s) && !hits_player(&mut s, x, y, 25.0, 52.5));
    let mut b = Ball::new(&PROPS[1].balls[0], 0, true);
    (b.x, b.y) = (100.0, balls::GROUND);
    game(&mut s).balls.add(b);
    assert!(!circle_hits(&mut s, 100.0, balls::GROUND, 5.0), "las bolas no frenan balas");
    assert!(hits_player(&mut s, 169.0, -201.0, 25.0, 52.5) && !hits_player(&mut s, 171.0, -201.0, 25.0, 52.5));
    game(&mut s).balls.clear();
    game(&mut s).fire(-13.0, -263.0);
    assert!(hits_player(&mut s, -13.0, 173.0 - 27.0 - 52.0, 25.0, 52.5));
    assert!(!hits_player(&mut s, -13.0, 173.0 - 32.0 - 52.5, 25.0, 52.5));
}

/// K.O.: las bolas salen volando a 2500 px/s en un angulo entero (A: 9 y 116 grados) y ya nada lastima.
#[test]
fn the_balls_fly_away_when_he_falls() {
    let mut s = start(DIFF_NORMAL, 3, |_| {});
    while game_ref(&s).balls.active().len() < 2 {
        update(&mut s, DT);
    }
    game(&mut s).life.hp = 4.0;
    apply_damage(&mut s, 4.0);
    assert!(s.level_won && !vulnerable(&s), "cae con cero justo");
    assert_eq!((game_ref(&s).mango.clip, game_ref(&s).cues[Cue::Death as usize]), (mango::DEATH, 1));
    let b = game_ref(&s).balls[0];
    assert!(!hits_player(&mut s, b.x, b.y, 25.0, 52.5) && !circle_hits(&mut s, -16.5, 179.7, 5.0));
    // A f1439: de (-640, -208) a (-598,846, -201,482)
    let mut b = Ball::new(&PROPS[1].balls[0], 0, true);
    (b.x, b.y) = (-640.0, -208.0);
    b.fling(9);
    b.think(&PROPS[1].balls[0], DT);
    near(b.x, -598.846, 0.01, "vuela x");
    near(b.y, -201.482, 0.01, "vuela y");
    (0..200).for_each(|_| update(&mut s, DT));
    assert_eq!(game_ref(&s).balls.active().len(), 0);
}

/// Los seis ordenes y los dos lados salen, y cada uno se repite sin volver a barajar.
#[test]
fn the_order_is_shuffled_once() {
    let mut seen = Vec::new();
    for seed in 1..400 {
        let mut rng = seed * 7919;
        let g = EightBallState::new(DIFF_NORMAL, &mut rng);
        let mut sorted = g.order;
        sorted.sort_unstable();
        assert_eq!(sorted, [0, 1, 2]);
        if !seen.contains(&(g.order, g.from_left)) {
            seen.push((g.order, g.from_left));
        }
    }
    assert_eq!(seen.len(), 12);
}

/// Peleas enteras con un jugador quieto en las tres dificultades: siempre hay sitio para la bola nueva, el orden se repite y nada
/// se sale de su sitio.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 600.0), (DIFF_NORMAL, 600.0), (DIFF_HARD, 750.0)] {
        let mut most = 0;
        for seed in 1..=24 {
            let mut s = start(difficulty, seed, |_| {});
            let order = game_ref(&s).order;
            let (mut hits, mut frames, mut kinds, mut fires) = (0, 0, Vec::new(), 0);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                (s.hp, s.invuln_timer) = (3, 1.0);
                let was = *game_ref(&s);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                hits += hits_player(&mut s, -410.0, -201.0, 25.0, 52.5) as u32;
                let g = game_ref(&s);
                assert_eq!(g.life.max_hp, hp);
                if g.turn != was.turn {
                    let new = g.balls.all().iter().zip(was.balls.all()).find(|(a, b)| a.on && !b.on);
                    kinds.push(new.expect("no cupo la bola").0.kind);
                }
                fires = g.cues[Cue::Fire as usize];
                most = most.max(g.balls.active().iter().filter(|b| b.on).count());
                let v = EightBallView::of(&s);
                let sane = |p: &EightBallPiece| p.x.abs() <= 900.0 && p.y.abs() < 1400.0 && p.t >= 0.0;
                assert!(v.pieces.iter().all(sane));
                if frames % 12 == 0 {
                    apply_damage(&mut s, 4.0);
                }
            }
            assert!(kinds.iter().enumerate().all(|(i, &k)| k == order[i % 3]), "{kinds:?}");
            assert!(hits > 20 && fires >= 3 && kinds.len() > 6, "{hits} {fires} {}", kinds.len());
        }
        std::println!("dificultad {difficulty}: {most} bolas a la vez");
        assert!(most < N_BALLS);
    }
}
