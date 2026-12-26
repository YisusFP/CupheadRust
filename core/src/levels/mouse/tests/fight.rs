//! Peleas completas por el ciclo real del juego, en las tres dificultades.
use super::*;

/// Lo que se vio pasar.
#[derive(Default)]
struct Seen {
    stages: u8,
    kinds: u32,
    claws: [bool; 2],
    ko_frame: u32,
}

/// Dano por segundo: bajo a proposito, para que cada fase recorra toda su lista de patrones.
const DPS: f32 = 10.0;

fn hurt_boss(s: &mut GameState) {
    let kind = |k: PieceKind| matches!(k, PieceKind::Can | PieceKind::BrokenCan | PieceKind::CatHead);
    let mut target = None;
    super::super::pieces::visit(game_ref(s), &mut |p| target = target.or(kind(p.kind).then_some(p)));
    if let Some(p) = target
        && circle_hits(s, p.x, p.y, 1.0)
        && vulnerable(s)
    {
        apply_damage(s, DPS * DT);
    }
}

fn fight(difficulty: u8, seed: u32) -> Seen {
    let mut s = start(difficulty, seed);
    let mut seen = Seen::default();
    for frame in 0..60 * 600 {
        tick(&mut s);
        let v = MouseView::of(&s);
        seen.stages |= 1 << v.stage;
        super::super::pieces::visit(game_ref(&s), &mut |p| {
            seen.kinds |= 1 << p.kind as u32;
            assert!(p.x.is_finite() && p.y.is_finite(), "{p:?} en {frame}");
        });
        if let cat::CatAction::Claw { left } = game_ref(&s).cat.action {
            seen.claws[left as usize] = true;
        }
        if s.level_won {
            seen.ko_frame = frame;
            break;
        }
        hurt_boss(&mut s);
    }
    assert!(s.level_won, "sin K.O. en {difficulty}");
    assert_eq!(s.hp, 3);
    near(death_progress(&s), 1.0, 0.0001);
    // tras el K.O. nada lastima, lo que estaba en el aire se va y las explosiones terminan
    assert!(!hits_player(&mut s, 0.0, 0.0, 700.0, 500.0));
    for _ in 0..600 {
        tick(&mut s);
    }
    let v = MouseView::of(&s);
    // (un resorte que la lata no alcanzo a aplastar se queda donde cayo)
    let left = v.sprites[..v.n_sprites as usize].iter().filter(|p| p.kind != SpriteKind::Spring).count();
    assert!(v.dead && left == 0);
    assert!(game_ref(&s).life.ko_finished());
    seen
}

fn had(seen: &Seen, kinds: &[PieceKind]) {
    for &k in kinds {
        assert!(seen.kinds & (1 << k as u32) != 0, "falta {k:?}");
    }
}

use PieceKind::{BrokenCan, Can, CanTop, CatHead, CatapultBall, Cherry, CherryChild, Flame, Ghost, Paw, Saw, Spring};

#[test]
fn simple_ends_with_the_broken_can() {
    for seed in [1, 2, 3] {
        let seen = fight(DIFF_EASY, seed);
        assert_eq!(seen.stages, 0b0_0111, "lata, explosion y lata rota");
        had(&seen, &[Can, CanTop, Spring, Cherry, CherryChild, CatapultBall, BrokenCan, Flame, Saw]);
        assert_eq!(seen.kinds & (1 << CatHead as u32), 0);
    }
}

#[test]
fn regular_and_expert_reach_the_cat_and_fall() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        for seed in [1, 2, 3] {
            let seen = fight(difficulty, seed);
            assert_eq!(seen.stages, 0b1_1111);
            assert_eq!(seen.claws, [true, true], "zarpazo a los dos lados");
            had(&seen, &[Can, CanTop, Spring, Cherry, CherryChild, CatapultBall, BrokenCan, Flame, Saw]);
            had(&seen, &[CatHead, Paw, Ghost, PieceKind::Debris, PieceKind::GhostBall]);
        }
    }
}

#[test]
fn expert_brings_four_ghosts_and_regular_two() {
    for (difficulty, n) in [(DIFF_NORMAL, 2), (DIFF_HARD, 4)] {
        let mut s = start(difficulty, 4);
        let g = game(&mut s);
        g.stage = Stage::Cat;
        g.cat.start();
        let most = (0..2000).map(|_| {
            level_tick(&mut s);
            pieces(&s, PieceKind::Ghost).len()
        });
        assert_eq!(most.max(), Some(n));
    }
}

#[test]
fn contact_damages_and_pink_things_can_be_parried() {
    let mut s = start(DIFF_NORMAL, 5);
    // la lata lastima al tocarla
    assert!(hits_player(&mut s, 407.0, -200.0, 15.0, 30.0));
    assert!(!hits_player(&mut s, -400.0, -200.0, 15.0, 30.0));
    // un resorte posado lanza al parrearlo y queda en `coolDown`
    game(&mut s).springs[0].launch(0.0, shots::SPRING_FLOOR, 0.0, -1.0);
    let (x, y) = (shots::SPRING_BOX.0, shots::SPRING_FLOOR + shots::SPRING_BOX.1);
    (s.x, s.parry_timer, s.grounded) = (x, 0.1, false);
    assert!(try_parry(&mut s, y));
    assert_eq!(s.y_norm, -1.5);
    s.parry_timer = 0.1;
    assert!(!try_parry(&mut s, y));
    // una bola rosa desaparece
    let ball = Proj { kind: 2, tag: shots::CATAPULT, x: 100.0, y: 0.0, r: 20.0, ..Proj::default() };
    game(&mut s).shots.add(ball);
    (s.x, s.parry_timer) = (100.0, 0.1);
    assert!(try_parry(&mut s, 0.0));
    assert!(pieces(&s, PieceKind::CatapultBall).is_empty());
}

#[test]
fn a_dead_ghost_does_not_hurt_the_cat() {
    let mut s = start(DIFF_NORMAL, 6);
    let p = &PROPS[DIFF_NORMAL as usize];
    let mut rng = 9;
    let g = game(&mut s);
    g.stage = Stage::Cat;
    g.cat.start();
    g.ghosts.spawn(p, &mut rng);
    for _ in 0..100 {
        level_tick(&mut s);
    }
    let ghost = pieces(&s, PieceKind::Ghost)[0];
    assert_eq!(pieces(&s, PieceKind::Ghost).len(), 2);
    let hp = game_ref(&s).life.hp;
    assert!(circle_hits(&mut s, ghost.x, ghost.y, 2.0));
    apply_damage(&mut s, 100.0);
    assert_eq!(game_ref(&s).life.hp, hp);
    assert!(pieces(&s, PieceKind::Ghost).iter().all(|p| p.id != ghost.id));
}
