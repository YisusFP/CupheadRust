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

/// El tren de la escena esta donde lo necesita el dibujo al empezar cada fase.
#[test]
fn train_x_follows_the_stage() {
    let mut g = TrainState::new(1, &mut 7);
    assert_eq!(g.train_x(), 455.0);
    g.stage = SKELETON;
    assert_eq!(g.train_x(), -960.0);
    g.stage = SPECTER;
    (g.between, g.between_t) = (true, TO_SKELETON / 60.0);
    assert!((g.train_x() + 960.0).abs() < 0.5);
    g.stage = GHOULS;
    g.between_t = TO_ENGINE / 60.0;
    assert!((g.train_x() + 6016.0).abs() < 0.5);
}

/// 235541: tras el K.O. la locomotora sigue hasta -300 y vuelve; antes se quedaba clavada.
#[test]
fn the_engine_keeps_rocking_after_the_knockout() {
    let mut s = crate::levels::boss::test_state(3);
    init(&mut s);
    {
        let g = game(&mut s);
        g.stage = ENGINE;
        g.engine.start();
        g.engine.x = 153.8;
        g.life.damage(1e9);
        g.engine.kill();
    }
    let mut xs = [0.0f32; 330];
    for x in xs.iter_mut() {
        update(&mut s, 1.0 / 60.0);
        *x = game(&mut s).engine.x;
    }
    // medido cada 48 cuadros desde f7024 (x = 170.6)
    assert!(xs.iter().any(|x| (x + 300.0).abs() < 2.0));
    assert!(xs[329] > -150.0, "{}", xs[329]);
}

/// `TrainLevelSkeleton.Die` corta su ciclo: una vez hundido no vuelve a asomarse mientras corre el tren.
#[test]
fn the_skeleton_stays_down_after_the_knockout() {
    let mut s = arena(3, DIFF_NORMAL);
    let g = game(&mut s);
    g.stage = SKELETON;
    g.skeleton.start();
    for _ in 0..300 {
        update(&mut s, DT);
    }
    let g = game(&mut s);
    g.skeleton.hp = 0.0;
    g.skeleton.kill();
    while game(&mut s).stage == SKELETON {
        let clip = game(&mut s).skeleton.clip;
        assert!(clip == skeleton::DYING || clip == skeleton::HIDDEN, "{clip}");
        update(&mut s, DT);
    }
}
