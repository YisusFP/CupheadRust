//! Simple, Regular y Expert sobre el mismo nivel.
use super::*;
use crate::types::{DIFF_EASY, DIFF_HARD, DIFF_NORMAL};

/// 400 de vida y cuatro fases que empiezan en 300, 200 y 100; un tiro por segundo.
fn level(simple: DifficultySpec, expert: DifficultySpec) -> LevelSpec {
    let boss = BossSpec {
        max_hp: 400.0,
        thresholds: [0.75, 0.5, 0.25],
        transition_secs: [0.0; 3],
        n_phases: 4,
        ..SAMPLE_SPEC.boss
    };
    let shot = TriggerSpec { phase_mask: 0xFF, repeat_every: 1.0, speed: 200.0, radius: 9.0, ..TriggerSpec::NONE };
    LevelSpec::new(SAMPLE_SPEC.arena, boss, &[shot], &[], 3).with_difficulty(simple, expert)
}

fn play(spec: &LevelSpec, d: Difficulty) -> std::boxed::Box<GameState> {
    let mut s = setup_with(spec);
    init_with_difficulty(&mut s, leak(*spec), d);
    s
}

/// Golpes de 1 que aguanta cada fase, hasta el K.O.
fn hits_per_phase(s: &mut GameState) -> std::vec::Vec<u32> {
    let mut out = std::vec![0];
    while !s.level_won {
        let ph = game_ref(s).life.phase as usize;
        out.resize(ph + 1, 0);
        out[ph] += 1;
        apply_damage(s, 1.0);
        assert!(out[ph] < 10_000);
    }
    out
}

const EASY: DifficultySpec = DifficultySpec { hp_scale: 0.5, speed_scale: 0.75, max_phase: 2 };
const HARD: DifficultySpec = DifficultySpec { hp_scale: 1.5, speed_scale: 1.25, ..DifficultySpec::SAME };

#[test]
fn simple_ends_one_phase_early_and_the_other_phases_keep_their_length() {
    let spec = level(DifficultySpec { hp_scale: 1.0, ..EASY }, HARD);
    assert_eq!(hits_per_phase(&mut play(&spec, Difficulty::Regular)), [100, 100, 100, 100]);
    let mut s = play(&spec, Difficulty::Simple);
    assert_eq!((game_ref(&s).life.max_hp, game_ref(&s).life.n_phases), (300.0, 3));
    apply_damage(&mut s, 150.0);
    assert_eq!((death_progress(&s), s.enemy.hp, s.enemy.max_hp), (0.5, 150.0, 300.0), "la barra mide lo que se juega");
    assert_eq!(hits_per_phase(&mut play(&spec, Difficulty::Simple)), [100, 100, 100]);
    assert_eq!(hits_per_phase(&mut play(&spec, Difficulty::Expert)), [150, 150, 150, 150]);
    assert_eq!(hits_per_phase(&mut play(&level(EASY, HARD), Difficulty::Simple)), [50, 50, 50], "con la mitad de vida");
}

#[test]
fn max_phase_covers_every_cut_and_ignores_what_the_level_does_not_have() {
    for (max_phase, want) in [(0, 1), (1, 2), (2, 3), (3, 4), (200, 4)] {
        let spec = level(DifficultySpec { max_phase, ..DifficultySpec::SAME }, HARD);
        assert_eq!(hits_per_phase(&mut play(&spec, Difficulty::Simple)), std::vec![100; want]);
    }
    // con los umbrales en 1.0 no queda barra que repartir: el jefe cae al primer golpe, sin dividir entre cero
    for max_phase in 0..3 {
        let mut odd = level(DifficultySpec { max_phase, ..DifficultySpec::SAME }, HARD);
        odd.boss.thresholds = [1.0; 3];
        let mut s = play(&odd, Difficulty::Simple);
        let life = game_ref(&s).life;
        assert!(life.max_hp > 0.0 && life.thresholds.iter().all(|t| t.is_finite()), "{life:?}");
        apply_damage(&mut s, 1.0);
        assert!(s.level_won);
    }
}

#[test]
fn projectile_speed_scales_and_regular_is_the_level_as_written() {
    let spec = level(EASY, HARD);
    for (d, want) in [(Difficulty::Simple, 150.0), (Difficulty::Regular, 200.0), (Difficulty::Expert, 250.0)] {
        let mut s = play(&spec, d);
        run(&mut s, 2);
        let p = game_ref(&s).projs[0];
        assert!((sqrtf(p.vx * p.vx + p.vy * p.vy) - want).abs() < 0.01, "{d:?}: {p:?}");
        assert_eq!(game_ref(&s).difficulty, d);
    }
    // `init` es Regular y no nota los ajustes: misma pelea que el nivel sin ellos
    let same = |spec: &LevelSpec, d: Option<Difficulty>| {
        let mut s = setup_with(spec);
        if let Some(d) = d {
            init_with_difficulty(&mut s, leak(*spec), d);
        }
        run(&mut s, 400);
        apply_damage(&mut s, 120.0);
        run(&mut s, 100);
        digest(&s)
    };
    let plain = level(DifficultySpec::SAME, DifficultySpec::SAME);
    let base = same(&plain, None);
    assert_eq!(base, same(&spec, None));
    assert_eq!(base, same(&spec, Some(Difficulty::Regular)));
    assert_eq!(base, same(&plain, Some(Difficulty::Simple)), "sin ajustes, Simple es igual");
    assert_ne!(base, same(&spec, Some(Difficulty::Expert)));
}

#[test]
fn indices_match_the_game_and_bad_scales_are_neutral() {
    let of = Difficulty::from_index;
    assert_eq!(
        (of(DIFF_EASY), of(DIFF_NORMAL), of(DIFF_HARD)),
        (Difficulty::Simple, Difficulty::Regular, Difficulty::Expert)
    );
    assert_eq!((of(7), Difficulty::Expert as u8), (Difficulty::Regular, DIFF_HARD));
    let bad = DifficultySpec { hp_scale: 0.0, speed_scale: -2.0, max_phase: 9 }.sanitized();
    assert_eq!((bad.hp_scale, bad.speed_scale), (1.0, 0.0));
}
