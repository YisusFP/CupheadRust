//! Pruebas de Tipsy Troop. `A` = traza 20261222_000203 (Normal, hasta el K.O.) y `B` = 20261222_000517; entre parentesis, el
//! cuadro.
use super::super::super::boss::test_state;
use super::super::trace;
use super::olives::Step;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Pelea nueva, ya en `WALLOP!`.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    start_with(difficulty, seed, |_| {})
}

/// `setup` corre antes de la introduccion, que es cuando empiezan las esperas.
fn start_with(difficulty: u8, seed: u32, setup: impl Fn(&mut BoozeState)) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_BOOZE, seed), 1);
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

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("booze_").unwrap().1.split_once('_').unwrap().1 {
        "intro" => drinks::INTRO,
        "idle" => drinks::IDLE,
        "attack_start" => drinks::START,
        "attack_warning" => drinks::HOLD,
        "attack" => drinks::ATTACK,
        "death" => drinks::DEATH,
        other => panic!("{other}"),
    }
}

/// Cuadros en los que caen los chorros de la licorera en A (`_av.jsonl`; faltan dos, que la captura no alcanzo) y mueren las aceitunas (`_boss.csv`).
const SPRAYS: [u32; 9] = [132, 432, 787, 1090, 1699, 1956, 2221, 2729, 3042];
const OLIVE_DEATHS: [usize; 7] = [586, 633, 1312, 1576, 1766, 2209, 2737];

/// Las tres bebidas en A con los turnos `turn` y lo que Steam sorteo (chorros, golpes). Cuadros fuera de sitio y mayor retraso
/// de cada una.
fn schedule(t: &trace::Trace, turn: u8) -> [(usize, usize); 3] {
    let names = ["Decanter", "Martini", "Tumbler"];
    let theirs: Vec<Vec<u8>> =
        names.iter().map(|n| t.clips.iter().filter(|c| c.1 == *n).map(|c| clip_of(&c.2)).collect()).collect();
    let mut s = start_with(DIFF_NORMAL, 1, |g| {
        (g.drinks[DECANTER].index, g.drinks[TUMBLER].index) = (turn, turn % 7);
    });
    let (mut out, mut streak) = ([(0, 0); 3], [0; 3]);
    let end = theirs[DECANTER].iter().position(|&c| c == drinks::DEATH).unwrap();
    for k in 0..end {
        let g = game(&mut s);
        for who in 0..3 {
            let same = g.drinks[who].clip == theirs[who][k];
            streak[who] = if same { 0 } else { streak[who] + !t.rows[k].paused as usize };
            out[who] = (out[who].0 + (streak[who] > 0) as usize, out[who].1.max(streak[who]));
            if k + 1 < end && theirs[who][k + 1] == drinks::DEATH && !g.drinks[who].dead {
                g.drinks[who].die();
            }
        }
        if OLIVE_DEATHS.contains(&k) {
            if let Some(o) = g.olives.iter_mut().find(|o| o.alive()) {
                o.die();
            }
        }
        if t.rows[k].paused {
            continue;
        }
        let was = g.drinks[DECANTER].step;
        g.olives.iter_mut().for_each(|o| o.hp = 8.0);
        update(&mut s, DT);
        let d = &mut game(&mut s).drinks[DECANTER];
        if d.step == drinks::Step::Warn && was != d.step {
            let wait = SPRAYS.iter().filter_map(|f| f.checked_sub(k as u32)).find(|w| (50..80).contains(w));
            d.hold_for(wait.unwrap_or(62) as u16);
        }
    }
    out
}

/// Esperas, avisos y ataques salen en el cuadro de Steam durante los 54 s de A, tambien cuando cae una bebida y las otras se
/// apuran.
#[test]
fn the_three_drinks_keep_the_steam_clock() {
    let Some(t) = trace::load("dicepalacebooze_20261222_000203") else { return };
    let all: Vec<_> = (0..8).map(|turn| schedule(&t, turn)).collect();
    for who in 0..3 {
        let best = all.iter().map(|o| o[who]).min().unwrap();
        std::println!("bebida {who}: {} cuadros fuera de {}, retraso {}", best.0, t.rows.len(), best.1);
        assert!(best.1 <= 3, "bebida {who}: {best:?}");
    }
}

/// B: la primera aceituna sale en f177, vuela a (-340, 162), espera 1 s, sigue a (-140, 237) y escupe al tercer vuelo.
#[test]
fn an_olive_flies_from_point_to_point() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    let mut o = Olive::new(g.props(), &mut 1, (1, 1));
    o.replay((2, 0), 1, 3);
    (g.olives, g.pink) = ([o; MAX_OLIVES], 0);
    g.launch_olive();
    let mut seen = Vec::new();
    for f in 177..=600 {
        let g = game(&mut s);
        g.step_olives((0.0, -200.0), DT);
        let o = g.olives[0];
        seen.push((f, o.center(), o.step));
    }
    let at = |f: usize| seen[f - 177].1;
    // caja del collider en `_boss.csv` B
    for (f, x, y) in [(191, 92.63, 251.19), (209, -53.6, 219.2), (240, -306.27, 163.96), (317, -245.35, 192.21)] {
        near(at(f).0, x, 9.0, "x");
        near(at(f).1, y, 9.0, "y");
    }
    let stops: Vec<_> = seen.windows(2).filter(|w| w[0].2 != w[1].2).map(|w| (w[1].0, w[1].2)).collect();
    std::println!("{stops:?}");
    near(stops[0].0 as f32, 245.0, 2.0, "llega");
    near(stops[1].0 as f32, 306.0, 2.0, "arranca");
}

/// `_av.jsonl` de A: caja del chorro que cae y del que barre la mesa.
#[test]
fn the_sprays_cover_what_steam_covers() {
    // el chorro de f432 cae sobre x = -138,3
    for (f, want) in [
        (444, [-149.43, 339.0, 25.7, 135.47]),
        (468, [-149.43, 100.59, 25.7, 413.43]),
        (486, [-149.43, -244.4, 25.7, 70.55]),
    ] {
        let spray = Spray { x: -138.33, tick: f - 432, on: true };
        let (x, y, hw, hh) = spray.area().unwrap();
        [x, y, hw, hh].iter().zip(want).for_each(|(g, w)| near(*g, w, 12.0, "chorro"));
    }
    assert!(Spray { x: 0.0, tick: 55, on: true }.area().is_none());
    // el vaso empieza a volcarse en f255
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    g.drinks[TUMBLER].clip = drinks::ATTACK;
    for (f, want) in [
        (276, [-19.46, -272.38, 190.89, 42.6]),
        (294, [-440.1, -301.0, 281.98, 50.0]),
        (312, [-647.0, -286.5, 157.74, 50.0]),
    ] {
        g.drinks[TUMBLER].t = (f - 255) as f32 / 60.0;
        let (x, y, hw, hh) = g.wave().unwrap();
        [x, y, hw, hh].iter().zip(want).for_each(|(g, w)| near(*g, w, 40.0, "ola"));
    }
    g.drinks[TUMBLER].t = 0.2;
    assert!(g.wave().is_none());
}

/// `health < 0`: 215 de vida son 54 balas de 4, no 53,75; la barra no baja mas que lo que quedaba.
#[test]
fn a_drink_falls_below_zero_and_the_last_one_ends_the_fight() {
    let mut s = start(DIFF_NORMAL, 4);
    let (x, y, ..) = game(&mut s).body(TUMBLER);
    let mut shots = 0;
    while !game(&mut s).drinks[TUMBLER].dead {
        assert!(circle_hits(&mut s, x, y, 5.0) && vulnerable(&s) && target_damageable(&s));
        apply_damage(&mut s, 4.0);
        shots += 1;
    }
    assert_eq!(shots, 54);
    assert_eq!(game(&mut s).life.hp, 430.0, "A f1935: 430 menos lo que ya habia perdido la licorera");
    assert!(circle_hits(&mut s, x, y, 5.0) && !target_damageable(&s), "el vaso caido sigue frenando balas");
    for who in [MARTINI, DECANTER] {
        assert!(!s.level_won);
        let (x, y, ..) = game(&mut s).body(who);
        while !game(&mut s).drinks[who].dead {
            circle_hits(&mut s, x, y, 5.0);
            apply_damage(&mut s, 25.0);
        }
    }
    assert!(s.level_won && game(&mut s).life.hp == 0.0);
}

/// Peleas enteras con un jugador quieto: todo lo que puede tocarlo aparece, y nadie se sale de su sitio.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 645.0), (DIFF_NORMAL, 645.0), (DIFF_HARD, 795.0)] {
        for seed in [1, 5, 99] {
            let mut s = start(difficulty, seed);
            let (mut hits, mut pinks, mut spits, mut frames) = (0, 0, 0, 0);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                (s.hp, s.invuln_timer) = (3, 1.0);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                hits += hits_player(&mut s, -390.0, -251.0, 25.0, 52.5) as u32;
                let g = game(&mut s);
                assert_eq!(g.life.max_hp, hp);
                pinks += g.shots.active().iter().any(|p| p.kind == PIMENTO_PINK) as u32;
                spits += g.olives.iter().any(|o| o.step == Step::Spit) as u32;
                let v = BoozeView::of(&s);
                assert!(v.pieces.iter().all(|p| p.x.is_finite() && p.t >= 0.0 && p.x.abs() < 1000.0));
                if frames % 20 == 0 {
                    let who = game(&mut s).main_target() as u8;
                    game(&mut s).target = hits::Target::Drink(who);
                    apply_damage(&mut s, 4.0);
                }
            }
            assert!(hits > 60 && pinks > 0 && spits > 0, "{hits} {pinks} {spits}");
        }
    }
}
