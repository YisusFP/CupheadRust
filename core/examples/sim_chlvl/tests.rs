//! `cargo test --release --example sim_chlvl -- chlvl_tests` (`cargo test` a secas solo compila los ejemplos).
use crate::bot::Bot;
use crate::levels::custom::{Difficulty, LevelSpec, MAX_PROJS, TRAIN_SPEC, TriggerSpec, decode_level};
use crate::sim::{PLAYER_HP, Run, play};
use crate::{parse, trace};

const TRAIN: &[u8] = include_bytes!("../../src/levels/custom/tests/fixtures/train.chlvl");
const FULL: &[u8] = include_bytes!("../../src/levels/custom/tests/fixtures/full.chlvl");

fn run(level: &[u8], bot: Bot, frames: usize) -> Run {
    play(decode_level(level).unwrap(), Difficulty::Regular, bot, frames, 1)
}

fn args(line: &str) -> Result<crate::Args, String> {
    parse(line.split_whitespace().map(String::from))
}

#[test]
fn the_train_is_won_with_its_switches() {
    let Run { report: r, frames } = run(TRAIN, Bot::Basico, 7200);
    assert_eq!((r.phases.len(), r.n_phases), (2, 2));
    let phase = |k: usize| frames[k].view.boss.phase;
    assert_eq!((phase(r.phases[1] - 1), phase(r.phases[1])), (0, 1), "el cuadro en el que empieza");
    assert!(!frames[r.ko.unwrap() - 1].view.boss.dead && frames[r.ko.unwrap()].view.boss.dead);
    assert!(r.ko.is_some() && r.boss_hp == 0.0, "{}", r.text());
    assert!(r.parries > 2 && r.counts.switches > 5, "{}", r.text());
    assert_eq!((r.counts.lost, r.counts.pink_shots), (0, 0));
    assert!(r.frames < 7200, "se detiene al terminar el K.O.");
}

#[test]
fn the_same_seed_gives_the_same_trace() {
    let once = trace::json(&run(FULL, Bot::Basico, 900));
    assert_eq!(once, trace::json(&run(FULL, Bot::Basico, 900)));
    assert!(!once.contains("NaN") && !once.contains("inf"));
    assert_eq!(once.lines().count(), 900 + 3, "un cuadro por linea");
}

#[test]
fn a_quiet_player_only_watches_and_never_runs_out_of_life() {
    let r = run(FULL, Bot::Quieto, 3600);
    assert_eq!((r.frames.len(), r.report.phases.len(), r.report.parries), (3600, 1, 0));
    assert_eq!(r.report.boss_hp, r.report.boss_max_hp);
    assert!(r.report.hits.len() > PLAYER_HP as usize, "{}", r.report.text());
    assert!(r.frames.iter().all(|f| f.bullets.is_empty()));
    assert_eq!(r.report.hits.len(), r.frames.iter().filter(|f| f.hit).count());
}

/// Un nivel con `per_shot` tiros cada `every` segundos.
fn storm(per_shot: u8, every: f32, parryable: bool) -> LevelSpec {
    let shot = TriggerSpec {
        phase_mask: 0xFF,
        at_time: 0.5,
        repeat_every: every,
        speed: 40.0,
        radius: 5.0,
        kind: crate::levels::custom::EmitterKind::Spiral,
        count: per_shot,
        spin: 7.0,
        parryable,
        ..TriggerSpec::NONE
    };
    let mut boss = TRAIN_SPEC.boss;
    (boss.x, boss.y) = (0.0, 200.0);
    LevelSpec::new(crate::levels::custom::SAMPLE_SPEC.arena, boss, &[shot], &[], 3)
}

#[test]
fn shots_that_do_not_fit_in_the_pool_are_counted() {
    let r = play(storm(50, 0.5, true), Difficulty::Regular, Bot::Quieto, 200, 1).report;
    // 0.5, 1, 1.5, 2, 2.5 y 3 s: entran 50 + 50 + 28 y ninguno se va antes de los 200 cuadros
    assert_eq!((r.counts.fired, r.counts.lost, r.counts.peak), (128, 172, MAX_PROJS), "{}", r.text());
    assert!(r.counts.full_frames > 100 && r.text().contains("ALERTA"));
    assert_eq!(r.counts.pink_shots, 128);
    let calm = play(storm(8, 1.0, false), Difficulty::Regular, Bot::Quieto, 200, 1).report;
    assert_eq!((calm.counts.fired, calm.counts.lost, calm.counts.pink_shots), (24, 0, 0));
    assert!(!calm.text().contains("ALERTA"));
}

#[test]
fn difficulty_reaches_the_simulation() {
    let hp = |d| play(decode_level(FULL).unwrap(), d, Bot::Quieto, 1, 1).report;
    let (simple, regular, expert) = (hp(Difficulty::Simple), hp(Difficulty::Regular), hp(Difficulty::Expert));
    assert!(simple.boss_max_hp < regular.boss_max_hp && regular.boss_max_hp < expert.boss_max_hp);
    assert_eq!((simple.n_phases, regular.n_phases), (3, 4));
}

#[test]
fn the_pilot_wins_the_flight_template_and_dodges_better_than_a_still_one() {
    let level = include_bytes!("../../src/levels/custom/tests/fixtures/flight.chlvl");
    let (pilot, still) = (run(level, Bot::Basico, 7200).report, run(level, Bot::Dispara, 7200).report);
    assert!(pilot.ko.is_some() && pilot.phases.len() == 3, "{}", pilot.text());
    assert!(pilot.hits.len() * 2 < still.hits.len().max(8), "{}\n{}", pilot.text(), still.text());
    assert!(pilot.parries > 0 && pilot.counts.peak_minions >= 4 && pilot.counts.lost == 0, "{}", pilot.text());
}

#[test]
fn arguments() {
    let a = args("n.chlvl --difficulty expert --frames 10 --bot quieto --seed 7 --out t.json").unwrap();
    assert_eq!(
        (a.level.as_str(), a.difficulty, a.frames, a.bot, a.seed),
        ("n.chlvl", Difficulty::Expert, 10, Bot::Quieto, 7)
    );
    assert_eq!(a.out.as_deref(), Some("t.json"));
    assert_eq!(args("n.chlvl").unwrap().frames, 3600);
    for bad in
        ["", "a b", "n --frames 0", "n --frames 99999", "n --frames", "n --difficulty facil", "n --bot x", "n --x 1"]
    {
        assert!(args(bad).is_err(), "{bad}");
    }
}
