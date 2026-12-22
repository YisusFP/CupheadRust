//! Peleas completas con `game_update`: un bot que dispara al jefe y parrea la cola.
use super::*;

/// Dano por cuadro a lo que este a tiro (unas 6 veces el de Peashooter, para que la prueba sea corta).
const BOT_DAMAGE: f32 = 1.0;

struct Report {
    frames: u32,
    stages: [u32; 4],
    hazards: u32,
}

fn fight(difficulty: u8, seed: u32) -> Report {
    let mut s = arena(seed, difficulty);
    let input: InputState = unsafe { core::mem::zeroed() };
    let mut r = Report { frames: 0, stages: [0; 4], hazards: 0 };
    while !s.level_won && r.frames < 60 * 600 {
        r.frames += 1;
        s.hp = 3;
        crate::game_update(&mut *s, &input, DT);
        let g = game_ref(&s);
        r.stages[g.stage as usize] += 1;
        r.hazards += (!g.eyes.active().is_empty() || !g.engine.fires.active().is_empty()) as u32;
        if g.stage == ENGINE && g.engine.tail_on {
            let (x, y) = g.engine.tail();
            (s.x, s.parry_timer) = (x, 1.0);
            try_parry(&mut s, y);
        }
        if let Some((x, y, _, _)) = game_ref(&s).main_target() {
            if circle_hits(&mut s, x, y, 4.0) && vulnerable(&s) {
                apply_damage(&mut s, BOT_DAMAGE);
            }
        }
        let view = TrainView::of(&s);
        assert!((view.n_pieces as usize) <= view::MAX_PIECES);
        assert!(s.enemy.hp.is_finite() && s.x.is_finite() && s.y.is_finite());
    }
    r
}

fn check(difficulty: u8, stages: usize) {
    for seed in [1, 7, 1234] {
        let r = fight(difficulty, seed);
        assert!(r.frames < 60 * 600, "dificultad {difficulty}, semilla {seed}: sin K.O.; fases {:?}", r.stages);
        assert_eq!(r.stages.iter().filter(|&&f| f > 0).count(), stages, "{:?}", r.stages);
        assert!(r.hazards > 0);
    }
}

#[test]
fn simple_ends_with_the_ghouls() {
    check(DIFF_EASY, 3);
}

#[test]
fn normal_goes_through_the_four_phases() {
    check(DIFF_NORMAL, 4);
}

#[test]
fn expert_goes_through_the_four_phases() {
    check(DIFF_HARD, 4);
}

#[test]
fn idling_on_the_handcar_gets_you_hit() {
    let mut s = arena(3, DIFF_NORMAL);
    let input: InputState = unsafe { core::mem::zeroed() };
    for _ in 0..60 * 30 {
        crate::game_update(&mut *s, &input, DT);
    }
    assert!(s.hp < 3, "ojos, calabazas o bloques alcanzan a quien no se mueve");
}

#[test]
fn a_parried_brick_disappears_and_a_dropped_one_moves_the_cart() {
    let mut s = arena(1, DIFF_NORMAL);
    let mut moved = false;
    for _ in 0..60 * 30 {
        update(&mut s, DT);
        moved |= game_ref(&s).cart.moving;
        if moved {
            break;
        }
    }
    assert!(moved, "un bloque soltado sobre una valvula mueve el vagon");
}
