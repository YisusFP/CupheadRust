//! Pruebas de Pirouletta. Los numeros entre parentesis son filas de la traza 20261222_000041 (Normal, hasta el K.O.).
use super::super::super::boss::test_state;
use super::super::trace;
use super::wheel::Step;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Pelea nueva, ya en `WALLOP!`, que empieza por las canicas (`marbles`) o por los giros.
fn start(difficulty: u8, seed: u32, marbles: bool) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_ROULETTE, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    game(&mut s).wheel.marbles = !marbles;
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}

/// Pone al jugador a tiro de la ficha `i` y la parrea.
fn parry(s: &mut GameState, i: usize) -> bool {
    (s.x, s.y, s.grounded, s.parry_timer) = (platforms::PLACES[i].0, 60.0, false, 0.2);
    let done = try_parry(s, 117.0);
    s.hitstop_timer = 0.0;
    done
}

/// Un parry voltea la ficha sin dar cartas; volteada no se puede repetir, y al cerrarse tarda 20 cuadros en volver a ser boton
/// (`_av.jsonl`: cerrada en f156, sin circulo en f174 y con el en f180).
#[test]
fn a_parry_turns_a_chip_into_a_platform_for_a_while() {
    for (difficulty, open) in [(DIFF_EASY, 132), (DIFF_NORMAL, 132), (DIFF_HARD, 108)] {
        let mut s = start(difficulty, 3, true);
        s.super_meter = 5.0;
        assert!(parry(&mut s, 1));
        assert_eq!(s.super_meter, 5.0, "f13: la barra sigue en 9,5");
        assert!(!parry(&mut s, 1), "volteada");
        assert!(parry(&mut s, 2), "las demas siguen siendo boton");
        s.x = -600.0;
        let mut frames = 0;
        while game(&mut s).chips[1].open {
            update(&mut s, DT);
            frames += 1;
        }
        near(frames as f32, open as f32, 1.0, "cuadros abierta");
        for f in 0..30 {
            assert_eq!(parry(&mut s, 1), f > 20, "cuadro {f} desde que se cerro");
            if f > 20 {
                break;
            }
            update(&mut s, DT);
        }
    }
}

/// Se cae sobre la ficha, se baja con abajo + salto, y cuando se cierra suelta al jugador.
#[test]
fn a_flipped_chip_carries_the_player_and_lets_go() {
    let mut s = start(DIFF_NORMAL, 3, true);
    near(camera_target(&s), -29.7101, 0.001, "camara (f0)");
    for drop in [false, true] {
        while !game(&mut s).chips[0].armed {
            update(&mut s, DT);
        }
        assert!(parry(&mut s, 0));
        (s.y, s.y_norm, s.jump_holding) = (140.0, 0.0, false);
        while !s.grounded {
            s.invuln_timer = 1.0;
            crate::game_update(&mut *s, &IDLE_INPUT, DT);
        }
        for _ in 0..25 {
            crate::game_update(&mut *s, &IDLE_INPUT, DT);
        }
        near(s.y, 26.0025, 0.001, "de pie sobre la ficha (f51)");
        assert!(crate::levels::dice_palace::can_drop_through(&s));
        if drop {
            let down = InputState { move_y: -1, jump_pressed: true, jump_held: true, ..IDLE_INPUT };
            crate::game_update(&mut *s, &down, DT);
            assert!(game(&mut s).chips[0].open);
        }
        while s.grounded {
            s.invuln_timer = 1.0;
            crate::game_update(&mut *s, &IDLE_INPUT, DT);
        }
        assert_eq!(game(&mut s).chips[0].open, drop, "sin abajo + salto solo cae al cerrarse");
        while !s.grounded {
            s.invuln_timer = 1.0;
            crate::game_update(&mut *s, &IDLE_INPUT, DT);
        }
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
        near(s.y, FLOOR, 0.01, "suelo");
    }
}

/// `CurrentHealth <= 0`: 650 son 162 balas de 4 y otra de 2; cae en ese golpe y ya no frena balas ni lastima.
#[test]
fn it_falls_at_zero_and_stops_touching() {
    let mut s = start(DIFF_NORMAL, 4, false);
    while game(&mut s).wheel.step != Step::Twirl {
        update(&mut s, DT);
    }
    let (x, y, ..) = hits::body(game(&mut s).wheel.x);
    (0..162).for_each(|_| apply_damage(&mut s, 4.0));
    assert!(!s.level_won && circle_hits(&mut s, x, y, 5.0) && hits_player(&mut s, x, y, 25.0, 52.5));
    // la bala de f974 pasa a 204,88 por encima de la caja
    assert!(circle_hits(&mut s, x, 202.3, 5.0) && !circle_hits(&mut s, x, 204.88, 5.0));
    apply_damage(&mut s, 2.0);
    assert!(s.level_won && !vulnerable(&s) && !circle_hits(&mut s, x, y, 5.0));
    assert!(!hits_player(&mut s, x, y, 25.0, 52.5));
    let w = game(&mut s).wheel;
    assert_eq!((w.clip, w.varying), (wheel::DEATH, 0), "StopAllCoroutines");
    (0..120).for_each(|_| update(&mut s, DT));
    assert_eq!(game(&mut s).wheel.x, w.x);
}

/// `hitPauseCoefficient`: el golpe de una super la deja quieta 0,15 s, pero su velocidad sigue cambiando. Sale del C#: la traza
/// no trae ninguna super.
#[test]
fn a_super_holds_it_still_but_not_its_speed() {
    let mut s = start(DIFF_NORMAL, 4, false);
    while game(&mut s).wheel.speed < 300.0 {
        update(&mut s, DT);
    }
    let before = game(&mut s).wheel;
    crate::weapons::loadout::ws(&mut s).super_state = 2;
    apply_damage(&mut s, 14.5);
    crate::weapons::loadout::ws(&mut s).super_state = 0;
    let mut still = 0;
    while game(&mut s).wheel.x == before.x {
        update(&mut s, DT);
        still += 1;
    }
    let now = game(&mut s).wheel;
    assert!((9..=10).contains(&still), "{still}");
    assert_eq!(now.speed, before.speed + 16.0 * still as f32);
}

/// Peleas enteras: los turnos se alternan, las cuentas son las de cada dificultad y cada serie de giros deja otra corrutina.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 650.0), (DIFF_NORMAL, 650.0), (DIFF_HARD, 800.0)] {
        for seed in [1, 5, 99] {
            let mut s = start(difficulty, seed, seed == 5);
            let (mut twirls, mut storms, mut most, mut frames, mut last) = (0u8, 0, 0, 0, Step::Wait);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                (s.hp, s.invuln_timer) = (3, 1.0);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                let g = game(&mut s);
                assert_eq!(g.life.max_hp, hp);
                let w = g.wheel;
                if w.step != last {
                    match w.step {
                        Step::Twirl => {
                            twirls += 1;
                            let want = if difficulty == DIFF_NORMAL { 4..=5 } else { 5..=5 };
                            assert!(want.contains(&w.crosses), "{}", w.crosses);
                            assert_eq!(w.varying, twirls, "StopCoroutine no para nada");
                        }
                        Step::Rise => storms += 1,
                        _ => {}
                    }
                    last = w.step;
                }
                assert!((wheel::LEFT..=wheel::RIGHT).contains(&w.x));
                assert!((0.0..=950.0).contains(&w.speed), "{}", w.speed);
                most = most.max(g.marbles.active().iter().filter(|m| m.kind != 0).count());
                assert!(g.marbles.used() < N_MARBLES, "sobra lugar para otra canica");
                let v = RouletteView::of(&s);
                assert!(v.pieces.iter().all(|p| p.x.is_finite() && p.t >= 0.0 && p.x.abs() < 1000.0));
                if frames % 28 == 0 {
                    apply_damage(&mut s, 4.0);
                }
            }
            assert!(twirls >= 2 && storms >= 2 && most >= 8, "{twirls} {storms} {most}");
        }
    }
}
