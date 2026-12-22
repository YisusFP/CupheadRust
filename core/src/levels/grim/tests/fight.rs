use super::*;

struct Run {
    frames: u32,
    /// Fases vistas, en orden.
    stages: Vec<u8>,
    end: (u32, u32, u32, u32),
    state: Box<GameState>,
}

/// La pelea entera solo con las balas del jugador: flota a media altura y dispara hacia donde este Grim.
fn fight(difficulty: u8, seed: u32) -> Run {
    let mut s = start(difficulty, seed);
    let mut stages = Vec::from([0]);
    let mut frames = 0;
    while !s.level_won {
        let left = game_ref(&s).stage != DRAGON_STAGE;
        let (x, y) = if left { (-60.0, -90.0) } else { (0.0, -30.0) };
        float_at(&mut s, x, y);
        let dir = if left { -1 } else { 1 };
        s.facing = dir;
        play(&mut s, &pad(dir, 0, false, true));
        let stage = game_ref(&s).stage;
        if stages.last() != Some(&stage) {
            stages.push(stage);
        }
        frames += 1;
        assert!(frames < 60 * 600, "no hay K.O.: fase {stage}, vida {}", game_ref(&s).life.hp);
    }
    let end = (s.rng, s.x.to_bits(), s.y.to_bits(), s.enemy.x.to_bits());
    Run { frames, stages, end, state: s }
}

#[test]
fn the_whole_fight_ends_in_a_knockout_on_every_difficulty() {
    for (difficulty, hp, stages) in
        [(DIFF_EASY, 1200.0, &[0, 1][..]), (DIFF_NORMAL, 1700.0, &[0, 1, 2]), (DIFF_HARD, 1900.0, &[0, 1, 2])]
    {
        let mut r = fight(difficulty, 21);
        assert_eq!(r.stages, stages, "dificultad {difficulty}");
        assert_eq!((r.state.enemy.max_hp, r.state.enemy.hp, r.state.enemy.alive), (hp, 0.0, false));
        assert!(death_progress(&r.state) == 1.0 && r.frames > 600);
        assert!(view(&r.state).dead);
        // K.O.: lo que volaba se va sin que salga nada mas, y las nubes siguen
        for _ in 0..600 {
            float_at(&mut r.state, 0.0, 100.0);
            play(&mut r.state, &pad(0, 0, false, false));
        }
        for kind in [PieceKind::Ring, PieceKind::Meteor, PieceKind::Marcher, PieceKind::Fireball, PieceKind::Spit] {
            assert!(pieces(&r.state, kind).is_empty(), "{kind:?}");
        }
        assert!(!pieces(&r.state, PieceKind::Cloud).is_empty());
    }
}

#[test]
fn the_same_seed_plays_the_same_fight() {
    let (a, b) = (fight(DIFF_NORMAL, 33), fight(DIFF_NORMAL, 33));
    assert_eq!((a.frames, a.end), (b.frames, b.end));
    assert_eq!(view(&a.state).pieces(), view(&b.state).pieces());
}
