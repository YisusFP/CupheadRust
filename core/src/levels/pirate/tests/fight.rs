//! La pelea de punta a punta en las tres dificultades.
use super::*;

#[derive(Default, Debug, PartialEq)]
struct Seen {
    shark: bool,
    squid: bool,
    dogs: bool,
    barrel_fall: bool,
    bullets: bool,
    balls: bool,
    spit: bool,
    beam: bool,
    transformed: bool,
    frames: u32,
}

/// Dano constante por `apply_damage` (como un jugador que no falla), con el jugador flotando en el centro.
fn fight(difficulty: u8, seed: u32) -> Seen {
    let mut s = start(difficulty, seed);
    let mut seen = Seen::default();
    while !s.level_won {
        assert!(seen.frames < 30_000, "sin K.O.: {:?} hp {}", seen, game_ref(&s).life.hp);
        float_at(&mut s, 0.0, 0.0);
        play(&mut s);
        apply_damage(&mut s, 0.12);
        seen.frames += 1;
        let v = view(&s);
        seen.shark |= v.shark_stage == shark::SHARK_ATTACK as u32;
        seen.squid |= v.squid_stage == squid::SQUID_ATTACK as u32;
        seen.dogs |= v.dogs.iter().any(|d| d.stage == dogfish::DOG_SLIDE as u32);
        seen.barrel_fall |= v.barrel_stage == barrel::BARREL_FALL as u32;
        seen.bullets |= v.bullets.iter().any(|b| b.kind == 2);
        seen.balls |= v.balls.iter().any(|b| b.kind != 0);
        seen.spit |= v.shots.iter().any(|b| b.kind != 0);
        seen.beam |= v.beam_half > 0.0;
        seen.transformed |= v.boat_stage != 0;
    }
    assert!(game_ref(&s).life.dead && s.sfx_flags & SFX_KNOCKOUT != 0);
    for _ in 0..300 {
        play(&mut s);
    }
    let v = view(&s);
    assert_eq!((v.ko, v.beam_half), (1, 0.0));
    assert!(v.bullets.iter().chain(&v.balls).chain(&v.shots).all(|p| p.kind == 0));
    seen
}

#[test]
fn normal_and_expert_go_through_every_attack_and_the_boat() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        let seen = fight(difficulty, 11);
        let all = Seen {
            shark: true,
            squid: true,
            dogs: true,
            barrel_fall: true,
            bullets: true,
            balls: true,
            spit: true,
            beam: true,
            transformed: true,
            frames: seen.frames,
        };
        assert_eq!(seen, all, "dificultad {difficulty}");
    }
}

/// `LevelProperties.Pirate` Easy no tiene estado `Boat`: se gana con el pirata.
#[test]
fn simple_has_every_animal_but_no_boat_phase() {
    let seen = fight(DIFF_EASY, 5);
    assert!(seen.shark && seen.squid && seen.dogs && seen.barrel_fall && seen.balls, "{seen:?}");
    assert!(!seen.transformed && !seen.beam && !seen.spit, "{seen:?}");
}

#[test]
fn many_seeds_reach_the_knockout() {
    for seed in 1..30 {
        fight((seed % 3) as u8, seed);
    }
}

#[test]
fn the_same_seed_plays_the_same_fight() {
    assert_eq!(fight(DIFF_NORMAL, 3), fight(DIFF_NORMAL, 3));
}
