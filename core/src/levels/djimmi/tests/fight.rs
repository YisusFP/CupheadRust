//! Pelea completa con las armas reales del avion, determinista en las tres dificultades.
use super::*;

/// Piloto: se alinea con el primer receptor y dispara sin parar; el avion no puede morir.
fn pilot(state: &mut GameState) -> InputState {
    let (px, py) = (g(state).rig.plane.motor.x, g(state).rig.plane.motor.y);
    let target =
        (0..crate::levels::djimmi::targets::ID_END).find_map(|id| crate::levels::djimmi::targets::target(g(state), id));
    let (tx, ty) = target.map_or((-350.0, 0.0), |t| ((t.0 - 420.0).clamp(-560.0, 300.0), t.1.clamp(-330.0, 330.0)));
    let axis = |d: f32| {
        if d > 8.0 {
            1
        } else if d < -8.0 {
            -1
        } else {
            0
        }
    };
    InputState { move_x: axis(tx - px), move_y: axis(ty - py), shoot_held: true, ..IDLE }
}

/// (cuadros hasta el K.O., etapas visitadas como bits, huella del estado final).
fn fight(difficulty: u8) -> (u32, u16, u64) {
    let mut st = fresh(difficulty);
    let mut stages = 0u16;
    for n in 0..(900.0 / DT) as u32 {
        heal(&mut st);
        let input = pilot(&mut st);
        frame(&mut st, &input);
        stages |= 1 << g(&mut st).stage as u16;
        if st.level_won {
            let d = g(&mut st);
            let mut h = u64::from(d.rng);
            for v in [d.rig.plane.motor.x, d.rig.plane.motor.y, d.bx, d.by, d.life.hp, st.super_meter] {
                h = h.wrapping_mul(1_099_511_628_211) ^ u64::from(v.to_bits());
            }
            return (n, stages, h);
        }
    }
    let d = g(&mut st);
    panic!("sin K.O.: etapa {:?}, hp {}", d.stage, d.life.hp);
}

fn saw(stages: u16, s: Stage) -> bool {
    stages & (1 << s as u16) != 0
}

#[test]
fn full_fight_is_deterministic_in_every_difficulty() {
    for d in [DIFF_EASY, DIFF_NORMAL, DIFF_HARD] {
        let first = fight(d);
        assert_eq!(first, fight(d), "dificultad {}", d);
        let (frames, stages, _) = first;
        std::println!("dificultad {d}: K.O. en {:.1} s, etapas {stages:#b}", frames as f32 * DT);
        for s in [Stage::Treasure, Stage::Pillars, Stage::Coffin, Stage::Marionette] {
            assert!(saw(stages, s), "dificultad {d}: falto {s:?}");
        }
        // Simple termina antes, como en Unity: no hay Djimmi gigante
        assert_eq!(saw(stages, Stage::Giant), d != DIFF_EASY);
    }
}
