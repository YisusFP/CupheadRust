//! Pruebas de Phear Lap: `tests/steam.rs` repite la unica traza util (20261222_000749, Normal, hasta el K.O.) y aqui van las
//! reglas que no necesitan traza.
use super::super::super::boss::test_state;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Pelea nueva, ya en `WALLOP!`. `setup` corre antes de la introduccion.
fn start_with(difficulty: u8, seed: u32, setup: impl Fn(&mut HorseState)) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_HORSE, seed), 1);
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

/// Un regalo tras otro, con los sitios que tocan segun el turno sorteado.
fn turns(first: u8, n: usize) -> Vec<u8> {
    core::iter::successors(Some(first), |&i| Some(gifts::next_turn(i))).take(n).collect()
}

/// El original compara el turno con el largo del texto de la entrada. En la traza salen la 8, la 0, la 1 y la 2.
#[test]
fn gifts_only_repeat_the_first_four_entries() {
    assert_eq!(turns(8, 9), [8, 0, 1, 2, 3, 0, 1, 2, 3]);
    assert_eq!(turns(2, 5), [2, 3, 0, 1, 2]);
    for first in 0..14 {
        assert!(turns(first, 40)[1..].iter().all(|&i| i <= 3), "{first}");
    }
}

/// `playerAimRange` 2 a 5 en enteros: 2, 3 o 4 regalos a su sitio y el siguiente al jugador.
#[test]
fn every_few_gifts_one_goes_to_the_player() {
    let mut s = start_with(DIFF_NORMAL, 3, |g| g.boss.replay((0, 0), 2));
    let mut seen = [0; 8];
    let mut run = 0;
    for _ in 0..200 {
        let mut rng = s.rng;
        let g = game(&mut s);
        g.gifts.clear();
        g.throw_gift(&mut rng, (111.0, 22.0), DT);
        let aimed = g.gifts[0].goal == (111.0, 22.0);
        s.rng = rng;
        if aimed {
            seen[run] += 1;
            run = 0;
        } else {
            run += 1;
        }
    }
    assert!(seen[2] > 0 && seen[3] > 0 && seen[4] > 0, "{seen:?}");
    assert_eq!(seen[2] + seen[3] + seen[4], seen.iter().sum::<i32>(), "{seen:?}");
}

/// La vida cae a 0 justo (traza: 15 de vida y golpe de 15), el jinete por debajo de 0, y el caballito no frena balas.
#[test]
fn the_boss_and_the_jockeys_fall_when_they_should() {
    let mut s = start_with(DIFF_NORMAL, 4, |g| g.track.replay((0, 0), (0, 0, 0)));
    let (jx, jy, ..) = game(&mut s).riders[0].jockey().unwrap();
    let (bx, by, _, hh) = game(&mut s).riders[0].body().unwrap();
    for shot in 1..=250 {
        assert!(circle_hits(&mut s, jx, jy, 5.0), "bala {shot}");
        apply_damage(&mut s, 4.0);
        assert_eq!(game(&mut s).riders[0].jockey().is_none(), shot == 250, "999 de vida son 250 balas de 4");
    }
    assert_eq!(game(&mut s).life.hp, 1000.0, "el jinete no es del jefe");
    assert!(!circle_hits(&mut s, bx, by, 5.0), "el caballito no tiene `DamageReceiver`");
    assert!(hits_player(&mut s, bx, by - hh, 37.5, 25.0), "pero lastima");
    let (x, y, ..) = game(&mut s).boss.body();
    for shot in 1..=250 {
        assert!(!s.level_won && circle_hits(&mut s, x, y, 5.0), "bala {shot}");
        apply_damage(&mut s, 4.0);
    }
    assert!(s.level_won && game(&mut s).life.hp == 0.0 && !vulnerable(&s));
    assert_eq!(game(&mut s).boss.clip, gifts::DEATH);
}

/// Una herradura de cada ocho es rosa: se parrea, da una carta y no toca a las demas.
#[test]
fn one_shoe_in_eight_is_pink_and_can_be_parried() {
    let mut s = start_with(DIFF_NORMAL, 9, |_| {});
    let g = game(&mut s);
    g.riders.clear();
    g.gifts.clear();
    let mut rng = 5;
    g.burst(&mut rng, 0.0, 0.0);
    assert_eq!(g.shoes.active().iter().filter(|p| p.kind == gifts::SHOE_PINK).count(), 1);
    for _ in 0..60 {
        g.step_shoes(DT);
    }
    let pink = *g.shoes.active().iter().find(|p| p.kind == gifts::SHOE_PINK).unwrap();
    near(crate::math::sqrtf(pink.x * pink.x + pink.y * pink.y), 200.0, 0.1, "un segundo a 200");
    let m = &mut g.rig.plane.motor;
    (m.x, m.y, m.target_x, m.target_y) = (pink.x, pink.y, pink.x, pink.y);
    let meter = s.super_meter;
    s.invuln_timer = 1.0;
    crate::game_update(&mut *s, &InputState { jump_pressed: true, jump_held: true, ..IDLE_INPUT }, DT);
    assert_eq!((s.parries_count, s.super_meter), (1, meter + EX_COST));
    assert_eq!(game(&mut s).shoes.active().iter().filter(|p| p.kind != 0).count(), 7);
}

/// `Hub`: la vida y las cartas del tablero llegan al avion y vuelven.
#[test]
fn the_plane_keeps_the_health_and_cards_of_the_board() {
    let mut hub = Hub { hp: 5, bonus_hp: 2, super_meter: 21.0, entered: true, ..Hub::new(&mut 1) };
    let mut s = test_state(1);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_HORSE, 1), 1);
    crate::game_set_difficulty(&mut *s, DIFF_NORMAL);
    crate::game_set_charm(&mut *s, CHARM_NONE);
    crate::dice_hub_enter(&mut *s, &hub);
    for _ in 0..200 {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    assert_eq!((s.intro_state, s.hp, s.super_meter), (INTRO_STATE_FIGHT, 5, 21.0));
    // un caballito encima
    let g = game(&mut s);
    let (x, y, ..) = g.rig.plane.hurtbox();
    let r = &mut g.riders.active_mut()[0];
    (r.x, r.y) = (x, y);
    crate::game_update(&mut *s, &IDLE_INPUT, DT);
    assert_eq!(s.hp, 4);
    crate::dice_hub_leave(&*s, &mut hub);
    assert_eq!((hub.hp, hub.bonus_hp, hub.super_meter), (4, 1, 21.0));
}

/// En cuanto acaba `WALLOP!` el avion responde y ya hay un caballito en la pista.
#[test]
fn the_plane_is_free_from_the_first_frame() {
    let mut s = start_with(DIFF_NORMAL, 2, |_| {});
    assert_eq!(game(&mut s).riders.used(), 1);
    let x = s.x;
    crate::game_update(&mut *s, &InputState { move_x: 1, ..IDLE_INPUT }, DT);
    assert!(s.x > x && crate::game_plane_weapon(&*s) >= 0);
}

/// Peleas enteras: nada se sale de su reserva, todo lo que lastima aparece y la vista cabe.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 1000.0), (DIFF_NORMAL, 1000.0), (DIFF_HARD, 1200.0)] {
        for seed in 1..=12 {
            let mut s = start_with(difficulty, seed, |_| {});
            let (mut frames, mut touched, mut leaps, mut riders, mut shoes) = (0, 0, 0, 0, 0);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                game(&mut s).rig.set_health(3);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                let g = game(&mut s);
                assert_eq!(g.life.max_hp, hp);
                touched += g.touches_player(g.rig.plane.hurtbox()) as u32;
                leaps += g.riders.active().iter().any(|r| r.act == riders::LEAP) as u32;
                riders = riders.max(g.riders.used());
                shoes = shoes.max(g.shoes.used());
                let v = HorseView::of(&s);
                let live = &v.pieces[..v.n_pieces as usize];
                assert!(
                    live.iter().all(|p| p.kind != view::PieceKind::None && p.x.abs() < 800.0 && p.y.abs() < 1000.0)
                );
                if frames % 24 == 0 {
                    apply_damage(&mut s, 4.0);
                }
            }
            assert!(touched > 0 && leaps > 0, "{difficulty} {seed}: {touched} {leaps}");
            assert!(riders < MAX_RIDERS && shoes < MAX_SHOES, "{difficulty} {seed}: {riders} {shoes}");
        }
    }
}
