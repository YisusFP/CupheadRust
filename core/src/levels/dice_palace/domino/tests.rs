//! Pruebas de Pip and Dot: `steam.rs`, contra las trazas; aqui, reglas del C# que ninguna traza llega a tocar.
use super::super::super::boss::test_state;
use super::super::trace;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Pelea nueva, ya en `WALLOP!`. `setup` corre antes de la introduccion, que es cuando empiezan las esperas.
fn start_with(difficulty: u8, seed: u32, setup: impl Fn(&mut DominoState)) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_DOMINO, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    setup(game(&mut s));
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

/// Lo mismo, con el piso ya en marcha y nadie que ataque.
fn on_the_belt(difficulty: u8) -> Box<GameState> {
    let mut s = start_with(difficulty, 3, |_| {});
    while game_ref(&s).floor.speed == 0.0 {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    // lejos de los picos: el siguiente grupo esta a mas de 300 px
    game(&mut s).floor.at = [1600.0, 1600.0 + 2808.0];
    (s.hp, s.x) = (3, 100.0);
    s
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}

/// Un cuadro de juego; devuelve lo que se movio el jugador.
fn step(s: &mut GameState, input: InputState) -> f32 {
    let x = s.x;
    crate::game_update(s, &input, DT);
    s.x - x
}

/// `AddForces` es una fuerza `Ground`: 270, 300 y 360 px/s con los pies en el piso, nada en el aire ni al saltar.
#[test]
fn the_floor_drags_the_player_only_on_the_ground() {
    for (difficulty, speed) in [(DIFF_EASY, 270.0), (DIFF_NORMAL, 300.0), (DIFF_HARD, 360.0)] {
        let mut s = on_the_belt(difficulty);
        near(step(&mut s, IDLE_INPUT), -speed * DT, 1e-3, "quieto");
        near(step(&mut s, InputState { move_x: 1, ..IDLE_INPUT }), (490.0 - speed) * DT, 1e-3, "a la derecha");
        near(step(&mut s, InputState { lock_held: true, ..IDLE_INPUT }), -speed * DT, 1e-3, "con la mira fija");
        near(step(&mut s, InputState { move_y: -1, ..IDLE_INPUT }), -speed * DT, 1e-3, "agachado");
        let jump = InputState { jump_pressed: true, jump_held: true, ..IDLE_INPUT };
        near(step(&mut s, jump), 0.0, 1e-3, "el cuadro del salto");
        while !s.grounded {
            near(step(&mut s, IDLE_INPUT), 0.0, 1e-3, "en el aire");
        }
        near(step(&mut s, IDLE_INPUT), -speed * DT, 1e-3, "al caer");
    }
}

/// `Move` no corre durante un EX y vuelve a sumar la fuerza en el cuadro en que acaba.
#[test]
fn the_floor_does_not_move_a_player_in_the_middle_of_an_ex() {
    let mut s = on_the_belt(DIFF_NORMAL);
    s.super_meter = 20.0;
    // agachado, el EX no tiene retroceso
    let duck = InputState { move_y: -1, ..IDLE_INPUT };
    step(&mut s, duck);
    near(step(&mut s, InputState { ex_pressed: true, ..duck }), -5.0, 1e-3, "el cuadro del boton");
    let mut still = 0;
    loop {
        let dx = step(&mut s, duck);
        if dx < -1.0 {
            near(dx, -5.0, 1e-3, "al acabar");
            break;
        }
        near(dx, 0.0, 1e-3, "durante el EX");
        still += 1;
        assert!(still < 60);
    }
    assert!((31..=33).contains(&still), "{still} cuadros quieto");
}

/// La pared (capa de paredes de `LevelPlayerMotor`) detiene al jugador en su cara y lo lastima al tocarla.
#[test]
fn the_floor_carries_the_player_into_the_wall() {
    let mut s = on_the_belt(DIFF_NORMAL);
    s.x = -400.0;
    let mut frames = 0;
    while s.hp == 3 {
        step(&mut s, IDLE_INPUT);
        frames += 1;
        assert!(frames < 30, "x {}", s.x);
    }
    let edge = curves::wall_x(game_ref(&s).floor.mid_t) + 73.5;
    near(s.x, edge + 25.0, 1.0, "pegado a la pared");
    assert!((-560.0..-535.0).contains(&curves::wall_x(game_ref(&s).floor.mid_t)));
    assert!(!game_ref(&s).floor.hurts(-400.0, -205.0, 25.0, 52.5), "sin tocarla no lastima");
}

/// Doce grupos de picos: lastiman a quien esta en el piso, no al que salta por encima, y dan la vuelta cada 5616.
#[test]
fn the_spikes_hurt_and_come_back_around() {
    let mut s = on_the_belt(DIFF_NORMAL);
    let g = game(&mut s);
    g.floor.at[0] = 1236.0; // el grupo 4 en x = 0
    for (x, y, hurt) in [(0.0, -205.0, true), (-83.0, -205.0, true), (-84.0, -205.0, false), (0.0, -200.0, false)] {
        assert_eq!(g.floor.hurts(x, y, 25.0, 52.5), hurt, "{x} {y}");
    }
    let looks = g.floor.looks;
    g.floor.at[0] = 3.0;
    let mut rng = 9;
    g.floor.step(300.0, &mut rng, DT);
    near(g.floor.at[0], 5614.0, 0.01, "vuelta");
    assert!(
        g.floor.looks[0] != looks[0] && g.floor.looks[1] == looks[1],
        "solo cambia el dibujo de la mitad que salio"
    );
}

/// `checkCollisions_cr`: tras un rebote pasa un segundo sin mirar los bordes y luego sigue por el siguiente. En Experto (650
/// px/s, 76 grados) la bola cruza la arena en 60 cuadros y se pasa del suelo antes de volver a mirar.
#[test]
fn a_fast_ball_overshoots_while_it_is_not_looking() {
    let mut b = Ball::new((300.0, 340.0), 76.0, true, 650.0, ball::BLUE);
    let mut turns = Vec::new();
    let mut vy = b.vy;
    for k in 0..180 {
        b = b.fly(DT);
        if b.vy != vy {
            turns.push((k, b.y));
            vy = b.vy;
        }
    }
    assert_eq!(turns.len(), 3, "{turns:?}");
    assert_eq!(turns[1].0 - turns[0].0, 61, "{turns:?}");
    assert!(turns[1].1 < GROUND_Y - 10.0, "se paso del suelo: {turns:?}");
}

/// La pared del fondo rompe las bolas; el pajaro la atraviesa.
#[test]
fn the_wall_breaks_the_balls() {
    let mut s = on_the_belt(DIFF_NORMAL);
    let g = game(&mut s);
    g.balls.add(Ball::new((-440.0, 0.0), 65.0, true, 575.0, ball::PINK));
    let was = g.cues[Cue::Bounce as usize];
    (0..12).for_each(|_| update(&mut s, DT));
    let g = game_ref(&s);
    assert!(g.balls.active().is_empty() && g.cues[Cue::Bounce as usize] == was + 1);
    assert!(g.fx.active().iter().any(|f| f.kind == fx::BLAST));
}

/// `HP <= 0`: cinco balas de 4. Muerto no estorba, pero su clip «Death» espera a que acabe la vuelta.
#[test]
fn five_shots_kill_the_bird() {
    let mut s = on_the_belt(DIFF_NORMAL);
    game(&mut s).birds.add(Bird::new(200.0, 300.0));
    (0..5).for_each(|_| update(&mut s, DT));
    let (x, y, ..) = game_ref(&s).birds[0].area();
    for left in (0..5).rev() {
        assert!(circle_hits(&mut s, x, y, 5.0) && target_damageable(&s));
        apply_damage(&mut s, 4.0);
        assert_eq!(game_ref(&s).birds[0].alive(), left > 0);
    }
    let g = game_ref(&s);
    assert_eq!((g.life.hp, g.cues[Cue::BirdDeath as usize]), (600.0, 1));
    assert!(!circle_hits(&mut s, x, y, 5.0) && !hits_player(&mut s, x, y, 25.0, 52.5));
    let hidden = |v: &DominoView| v.pieces.iter().find(|p| p.kind == view::PieceKind::Bird).map(|p| p.off);
    assert_eq!(hidden(&DominoView::of(&s)), Some(true));
    let mut frames = 0;
    while !game_ref(&s).birds.active().is_empty() {
        update(&mut s, DT);
        frames += 1;
    }
    // 17,5 cuadros de aleteo menos los 5 que llevaba, y 12,5 de «Death»
    assert!((24..=27).contains(&frames), "{frames}");
}

/// Un golpe del super para el balanceo y la animacion 0,15 s; los demas, no. 600 de vida son 150 balas de 4.
#[test]
fn the_super_freezes_the_pair_and_zero_health_is_enough() {
    let mut s = on_the_belt(DIFF_NORMAL);
    let pose = |s: &GameState| (game_ref(s).pair.at().1, game_ref(s).pair.t);
    apply_damage(&mut s, 4.0);
    let was = pose(&s);
    update(&mut s, DT);
    assert!(pose(&s) != was);
    crate::weapons::loadout::ws(&mut s).super_state = 2;
    apply_damage(&mut s, SUPER_BEAM_DAMAGE);
    crate::weapons::loadout::ws(&mut s).super_state = 0;
    let was = pose(&s);
    let mut still = 0;
    while pose(&s) == was {
        update(&mut s, DT);
        still += 1;
    }
    assert!((9..=11).contains(&still), "{still}");
    let mut s = on_the_belt(DIFF_NORMAL);
    for shot in 1..=150 {
        assert!(!s.level_won && vulnerable(&s), "{shot}");
        apply_damage(&mut s, 4.0);
    }
    assert!(s.level_won && game_ref(&s).pair.clip == pair::DEATH_START && !vulnerable(&s));
}

/// Peleas enteras en las tres dificultades (Simple y Experto salen del C#, sin traza): todo aparece y nada se sale de su sitio.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 600.0), (DIFF_NORMAL, 600.0), (DIFF_HARD, 750.0)] {
        for seed in [1, 5, 99] {
            let mut s = start_with(difficulty, seed, |_| {});
            let (mut frames, mut hurt, mut balls, mut birds, mut pinks, mut groups) = (0, 0, 0, 0, 0, 0);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                (s.hp, s.invuln_timer) = (3, 1.0);
                // se resiste al piso para no acabar en la pared
                let go = InputState { move_x: (s.x < 0.0) as i8, ..IDLE_INPUT };
                crate::game_update(&mut *s, &go, DT);
                let (cy, hw, hh) = player_combat_box(&s);
                let x = s.x;
                hurt += hits_player(&mut s, x, cy, hw, hh) as u32;
                let g = game_ref(&s);
                assert_eq!(g.life.max_hp, hp);
                let live = g.balls.active().iter().filter(|b| b.look != 0).count();
                (balls, birds) = (balls.max(live), birds.max(g.birds.active().iter().filter(|b| b.alive()).count()));
                pinks += g.balls.active().iter().any(|b| b.look == ball::PINK) as u32;
                assert!(live < N_BALLS && g.fx.active().len() < N_FX && g.birds.active().len() < N_BIRDS);
                let v = DominoView::of(&s);
                groups = groups.max(v.n_groups);
                assert!(
                    v.pieces.iter().all(|p| p.x.abs() < 900.0 && p.y.abs() < 420.0 && p.t >= 0.0),
                    "{:?}",
                    v.pieces
                );
                assert!(v.groups[..v.n_groups as usize].iter().all(|g| g.x.abs() < 900.0));
                if frames % 20 == 0 {
                    apply_damage(&mut s, 4.0);
                }
            }
            assert!(hurt > 60 && balls > 0 && birds == 1 && pinks > 0, "{hurt} {balls} {birds} {pinks}");
            assert!((2..=view::MAX_GROUPS as u8).contains(&groups), "{groups}");
        }
    }
}
