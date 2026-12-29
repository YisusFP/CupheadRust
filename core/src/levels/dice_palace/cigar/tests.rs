//! Pruebas de Mr. Wheezy contra sus tres trazas (Normal, las tres con K.O. y sin golpes): la primera calibra y las otras dos
//! comprueban. Entre parentesis, el cuadro.
use super::super::super::boss::test_state;
use super::super::trace::{self, Trace};
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod fight;
mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Lo que Steam sorteo en cada traza: turno de `attackCount`, el de `rotationDirectionString` y el de `attackDelayString` del
/// fantasma, sacados de cuantas espirales salen por turno, hacia donde giran y cada cuanto suben los fantasmas.
const RUNS: [(&str, [u8; 3]); 3] = [
    ("dicepalacecigar_20261221_235837", [1, 5, 5]),
    ("dicepalacecigar_20261222_000559", [1, 2, 7]),
    ("dicepalacecigar_20261222_001351", [1, 0, 3]),
];

/// Pelea nueva, ya en `WALLOP!`. `setup` corre antes de la introduccion, que es cuando empiezan las esperas.
fn start_with(difficulty: u8, seed: u32, setup: impl Fn(&mut CigarState)) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_CIGAR, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    setup(game(&mut s));
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    start_with(difficulty, seed, |_| {})
}

/// La pelea de una traza en `WALLOP!`, con sus tres turnos.
fn start_run([shots, spin, ghosts]: [u8; 3]) -> Box<GameState> {
    start_with(DIFF_NORMAL, 1, |g| {
        (g.smoker.turn, g.smoker.spin_turn, g.haunt.turn) = (shots, spin, ghosts);
    })
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("cigar_cigar_").unwrap().1 {
        "intro_start" => smoker::INTRO,
        "intro_end" => smoker::WAKE,
        "idle" => smoker::IDLE,
        "attack" => smoker::ATTACK,
        "teleport" => smoker::VANISH,
        "teleport_warning" => smoker::HIDDEN,
        "teleport_end" => smoker::APPEAR,
        "death" => smoker::DEATH,
        "death_loop" => smoker::DEATH_LOOP,
        other => panic!("{other}"),
    }
}

/// Cuadro del K.O.
fn knockout(t: &Trace) -> usize {
    t.rows.iter().position(|r| r.boss <= 0.0).unwrap()
}

/// Cuadros en los que nace cada proyectil de Steam cuyo prefab acaba en `name`, con su sitio y su id.
fn births(t: &Trace, name: &str) -> Vec<(usize, (f32, f32), i64)> {
    t.births.iter().filter(|b| b.name.ends_with(name)).map(|b| (b.frame, b.at, b.id)).collect()
}

/// `update` con el jugador donde dice la fila `k`. Con `copied`, la espera de cada mudanza dura lo que duro en Steam.
fn tick(s: &mut GameState, t: &Trace, k: usize, copied: bool) {
    s.x = t.rows[k].at.0;
    let was = game(s).smoker.x;
    update(s, DT);
    if copied {
        copy_wait(s, t, k, was);
    }
}

/// `WaitForSeconds(1.4)` cae en el limite entre 84 y 85 cuadros: en las nueve mudanzas de las trazas salio 84 cinco veces y 85
/// cuatro. Si el jefe acaba de cambiar de cenicero, le pone la que toco.
fn copy_wait(s: &mut GameState, t: &Trace, k: usize, was: f32) {
    let b = &mut game(s).smoker;
    if (b.x - was).abs() > 300.0 {
        let back = t.clips.iter().find(|c| c.0 > k && c.1 == "Cigar" && clip_of(&c.2) == smoker::APPEAR);
        b.hold_for(back.map_or(85, |c| (c.0 - k - 1) as u16));
    }
}
