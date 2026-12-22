//! La pelea entera con `game_update`: las balas se sustituyen por impactos sobre la caja golpeable.
use super::*;

/// Pelea hasta el K.O. Devuelve (cuadros, minijefes vistos, fases vistas, parries).
fn fight(difficulty: u8, seed: u32) -> (usize, Vec<u8>, Vec<Stage>, u32) {
    let mut s = start(difficulty, seed);
    let (mut minis, mut stages, mut progress) = (Vec::new(), Vec::new(), 0.0);
    for frame in 0..60 * 300 {
        s.hp = 3;
        let jump = frame % 90 < 20;
        let mx = if s.x < -450.0 {
            1
        } else if s.x > -250.0 {
            -1
        } else {
            0
        };
        crate::game_update(&mut *s, &pad(mx, jump, false), DT);
        let pink = view(&s).pieces().iter().find(|p| p.pink).copied();
        if let Some(p) = pink.filter(|_| frame % 10 == 0 && s.hitstop_timer <= 0.0) {
            let (x, y) = (s.x, s.y);
            parry_at(&mut s, p.x, p.y);
            (s.x, s.y) = (x, y);
        }
        if frame % 6 == 0
            && let Some(b) = game_ref(&s).main_box()
        {
            // unas 30 de dano por segundo
            shoot_at(&mut s, b.x, b.y, 3.0);
        }
        let g = game_ref(&s);
        if g.boss.id() != 0 && minis.last() != Some(&g.boss.id()) {
            minis.push(g.boss.id());
        }
        if stages.last() != Some(&g.stage) {
            stages.push(g.stage);
        }
        let now = death_progress(&s);
        assert!(now >= progress, "el progreso no retrocede");
        progress = now;
        assert!(s.x >= X_BOUNDS.0 - 0.1 && s.x <= X_BOUNDS.1 + 0.1, "{}", s.x);
        if s.level_won {
            assert_eq!(death_progress(&s), 1.0);
            assert!(game_ref(&s).life.dead);
            assert_eq!(game_ref(&s).castle.order.as_slice(), minis.as_slice());
            secs(&mut s, 5.0);
            assert!(s.level_won && game_ref(&s).shots.active().is_empty());
            return (frame, minis, stages, s.parries_count as u32);
        }
    }
    panic!("sin K.O.: {minis:?} {stages:?} {}", death_progress(&s));
}

#[test]
fn simple_fight_reaches_the_knockout_without_a_chase() {
    let (frames, minis, stages, _) = fight(DIFF_EASY, 21);
    assert_eq!(minis.len(), 3);
    assert_eq!(stages, [Stage::Castle, Stage::LastStand]);
    assert!(frames > 600);
}

#[test]
fn regular_and_expert_fights_end_after_the_chase() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        let mut total = 0;
        for seed in [22, 23, 24] {
            let (_, minis, stages, parries) = fight(difficulty, seed);
            assert_eq!(minis.len(), 3);
            assert_eq!(stages, [Stage::Castle, Stage::ChaseIntro, Stage::Chase]);
            total += parries;
        }
        assert!(total > 0, "nunca hubo parry");
    }
}

#[test]
fn the_same_seed_gives_the_same_fight() {
    assert_eq!(fight(DIFF_HARD, 31), fight(DIFF_HARD, 31));
}

#[test]
fn real_bullets_damage_the_boss_and_the_player_can_lose() {
    let mut s = alone(DIFF_NORMAL, mini::GUMBALL, 41);
    for _ in 0..600 {
        s.hp = 3;
        crate::game_update(&mut *s, &pad(0, false, true), DT);
    }
    assert!(game_ref(&s).mini_dealt > 20.0, "{}", game_ref(&s).mini_dealt);
    let mut lost = start(DIFF_HARD, 42);
    for _ in 0..60 * 180 {
        crate::game_update(&mut *lost, &pad(0, false, false), DT);
    }
    assert!(lost.hp <= 0 && !lost.level_won);
}
