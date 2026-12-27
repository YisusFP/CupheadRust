//! Movimiento del jefe: curvas, caja de dano, origen de los tiros, K.O., fases y determinismo.
use super::super::super::platform::Ease;
use super::*;

/// Jefe en (400, 0) de 100 x 150 semiejes, dos fases, sin plataformas, con esos disparadores y movimientos.
fn spec(triggers: &[TriggerSpec], moves: &[MoveSpec]) -> LevelSpec {
    let boss = BossSpec {
        x: 400.0,
        y: 0.0,
        half_w: 100.0,
        half_h: 150.0,
        max_hp: 100.0,
        thresholds: [0.5, 0.0, 0.0],
        transition_secs: [1.0, 0.0, 0.0],
        n_phases: 2,
        transition_invuln_mask: BossSpec::ALL_INVULN,
    };
    LevelSpec::new(SAMPLE_SPEC.arena, boss, triggers, &[], 9).with_moves(moves)
}

fn mv(at_time: f32, x: f32, y: f32, secs: f32, ease: Ease) -> MoveSpec {
    MoveSpec { phase_mask: 0b01, at_time, x, y, secs, ease, ..MoveSpec::NONE }
}

fn aimed(at_time: f32) -> TriggerSpec {
    TriggerSpec {
        kind: EmitterKind::Aimed,
        phase_mask: 0b01,
        at_time,
        speed: 300.0,
        radius: 10.0,
        spawn_dx: -30.0,
        spawn_dy: 20.0,
        ..TriggerSpec::NONE
    }
}

#[test]
fn boss_travels_along_its_ease_curve_and_lands_exactly() {
    for ease in [Ease::Linear, Ease::InOutSine, Ease::OutSine] {
        let mut s = setup_with(&spec(&[], &[mv(0.0, -200.0, 120.0, 1.0, ease)]));
        assert_eq!(boss_pos(&s), (400.0, 0.0));
        let mut last_x = 400.0f32;
        for n in 1..=70 {
            frame(&mut s);
            let (bx, by) = boss_pos(&s);
            // la orden sale en el cuadro 1 (reloj de fase >= 0) y el tween avanza desde el cuadro 2
            let t = (n as f32 - 1.0) / 60.0;
            let k = if t >= 1.0 { 1.0 } else { ease.apply(t) };
            let (ex, ey) = (400.0 - 600.0 * k, 120.0 * k);
            assert!((bx - ex).abs() < 0.01 && (by - ey).abs() < 0.01, "{ease:?} n={n}: ({bx}, {by}) vs ({ex}, {ey})");
            assert!(bx <= last_x, "{ease:?}: va hacia -200 sin retroceder");
            last_x = bx;
        }
        assert_eq!(boss_pos(&s), (-200.0, 120.0), "{ease:?} llega exacto");
        assert_eq!((s.enemy.x, s.enemy.y), (-200.0, 120.0), "la vista y las balas lo ven ahi");
    }
}

#[test]
fn hitbox_enemy_and_shot_origin_follow_the_moving_boss() {
    let mut s = setup_with(&spec(&[aimed(1.0), aimed(3.0)], &[mv(0.5, 100.0, 150.0, 1.0, Ease::Linear)]));
    // al inicio la caja esta donde dice el spec
    assert!(circle_hits(&mut s, 400.0, 0.0, 5.0) && !circle_hits(&mut s, 100.0, 150.0, 5.0));
    // primer tiro (1.0 s): sale del cuerpo en pleno viaje, ni de su sitio inicial ni del final
    while game_ref(&s).fired == 0 {
        frame(&mut s);
    }
    let (bx, by) = boss_pos(&s);
    assert!(bx < 399.0 && bx > 101.0 && by > 1.0 && by < 149.0, "a mitad de camino: ({bx}, {by})");
    let p = game_ref(&s).projs[0];
    assert_eq!((p.x, p.y), (bx - 30.0, by + 20.0), "el origen del tiro es el cuerpo actual mas su desplazamiento");
    // y apunta al jugador desde ahi, no desde el sitio inicial
    let (py, _, _) = player_hurtbox(s.y, s.grounded, s.ducking, s.dash_timer > 0.0);
    let (dx, dy) = (s.x - p.x, py - p.y);
    let len = sqrtf(dx * dx + dy * dy);
    assert!((p.vx - 300.0 * dx / len).abs() < 0.05 && (p.vy - 300.0 * dy / len).abs() < 0.05, "{p:?}");
    // la caja de dano y el enemigo de las balas del jugador lo siguen
    assert!(circle_hits(&mut s, bx, by, 5.0) && !circle_hits(&mut s, 400.0, 0.0, 5.0));
    assert_eq!((s.enemy.x, s.enemy.y), (bx, by));
    // segundo tiro (3.0 s): ya llego al destino
    while game_ref(&s).fired < 2 {
        frame(&mut s);
    }
    assert_eq!(boss_pos(&s), (100.0, 150.0));
    let g = game_ref(&s);
    let q = g.projs[g.projs.used() - 1];
    assert_eq!((q.x, q.y), (70.0, 170.0));
    assert!(circle_hits(&mut s, 100.0, 150.0, 5.0) && !circle_hits(&mut s, 400.0, 0.0, 5.0));
    assert!(circle_hits(&mut s, 100.0 + 100.0 + 9.0, 150.0, 10.0));
    assert!(!circle_hits(&mut s, 100.0 + 100.0 + 11.0, 150.0, 10.0), "la caja mide 100 de semieje en x");
}

#[test]
fn knockout_freezes_the_boss_and_the_explosions_come_out_around_it() {
    let mut s = setup_with(&spec(&[], &[mv(0.0, -400.0, 0.0, 2.0, Ease::InOutSine)]));
    run(&mut s, 60); // 1.0 s de 2.0: va a media curva, x ~ 0
    let ko = boss_pos(&s);
    assert!(ko.0 < 100.0 && ko.0 > -100.0, "{ko:?}");
    apply_damage(&mut s, 10_000.0);
    assert!(s.level_won && !game_ref(&s).body.moving());
    assert!(!circle_hits(&mut s, ko.0, ko.1, 20.0), "caido ya no es blanco");
    run(&mut s, 240);
    assert_eq!(boss_pos(&s), ko, "el K.O. lo detiene donde esta");
    assert!(game_ref(&s).life.ko_finished());
    let booms: std::vec::Vec<_> = s.vfx.iter().filter(|v| v.active && v.kind == VFX_BOSS_EXPLO).collect();
    assert_eq!(booms.len(), 9);
    // KO_SPREAD = 150 alrededor de su posicion actual (y no de la inicial, 400 px a la derecha)
    assert!(booms.iter().all(|v| (v.x - ko.0).abs() <= 150.0 + 0.01 && (v.y - ko.1).abs() <= 150.0 + 0.01));
    assert!(booms.iter().all(|v| v.x < 300.0));
}

#[test]
fn moves_are_phase_local_and_a_tween_in_progress_survives_the_phase_change() {
    let mut s = setup(); // fase 0: vaiven vertical (0.5 s sube a -20 en 1.5 s, 2.0 s baja a -100)
    assert_eq!(boss_pos(&s), (330.0, -60.0));
    run(&mut s, 61); // 1.0 s: la subida lleva medio segundo
    let (x, y) = boss_pos(&s);
    assert!(x == 330.0 && y > -60.0 && y < -20.0, "({x}, {y})");
    // cruza el umbral en pleno viaje: el tween sigue durante la pausa y llega a su destino
    apply_damage(&mut s, 110.0);
    assert!(game_ref(&s).body.moving() && !vulnerable(&s));
    run(&mut s, 70);
    assert_eq!(boss_pos(&s), (330.0, -20.0));
    assert!(game_ref(&s).transition > 0.0, "sigue la pausa y el vaiven de la fase 0 ya no se repite");
    while game_ref(&s).transition > 0.0 {
        frame(&mut s);
    }
    // fase 1: barre hacia el centro a 0.0 s (2 s, OutSine) y regresa a 3.0 s (2 s)
    run(&mut s, 125);
    assert_eq!(boss_pos(&s), (130.0, -60.0));
    while game_ref(&s).phase_t < 5.2 {
        frame(&mut s);
    }
    assert_eq!(boss_pos(&s), (330.0, -60.0));
    // y a los 6.0 s del reloj de la fase el barrido se repite
    while game_ref(&s).phase_t < 7.0 {
        frame(&mut s);
    }
    assert!(boss_pos(&s).0 < 330.0);
}

#[test]
fn the_moving_boss_is_deterministic_and_stays_inside_the_arena() {
    let path = || {
        let mut s = setup();
        let mut v = std::vec::Vec::new();
        for f in 0..900 {
            if f == 300 || f == 600 {
                apply_damage(&mut s, 110.0);
            }
            frame(&mut s);
            v.push(boss_pos(&s));
        }
        (v, digest(&s))
    };
    let (a, da) = path();
    let (b, db) = path();
    assert_eq!(a, b);
    assert_eq!(da, db);
    let mut ys: std::vec::Vec<u32> = a.iter().map(|p| p.1.to_bits()).collect();
    ys.sort_unstable();
    ys.dedup();
    assert!(ys.len() > 50, "se mueve de verdad: {} alturas distintas", ys.len());
    assert!(a.iter().all(|&(x, y)| (-615.0..=615.0).contains(&x) && (-250.0..=360.0).contains(&y)));
}

#[test]
fn move_table_is_clamped_sanitized_and_has_a_stable_size() {
    assert_eq!(core::mem::size_of::<MoveSpec>(), 24);
    assert_eq!(core::mem::size_of::<LevelSpec>(), 10988);
    let s = SAMPLE_SPEC.with_moves(&[MoveSpec::NONE; 20]);
    assert_eq!(s.n_moves as usize, MAX_MOVES);
    assert_eq!(SAMPLE_SPEC.n_moves, 7, "el ejemplo trae un vaiven, un barrido y un zigzag");
    let mut bad = SAMPLE_SPEC;
    bad.n_moves = 250;
    bad.moves[0].at_time = -3.0;
    bad.moves[0].secs = -1.0;
    bad.moves[0].repeat_every = 0.0001;
    let g = CustomState::new(leak(bad.sanitized()));
    assert_eq!(g.spec().n_moves as usize, MAX_MOVES);
    let m = g.spec().moves[0];
    assert_eq!((m.at_time, m.secs, m.repeat_every), (0.0, 0.0, MIN_REPEAT));
    // sin movimientos el jefe se queda donde empezo
    let mut s = setup_with(&spec(&[], &[]));
    run(&mut s, 300);
    assert_eq!(boss_pos(&s), (400.0, 0.0));
    // un movimiento de 0 s lo coloca de golpe
    let mut s = setup_with(&spec(&[], &[mv(0.5, -300.0, 77.0, 0.0, Ease::Linear)]));
    run(&mut s, 29);
    assert_eq!(boss_pos(&s), (400.0, 0.0));
    run(&mut s, 3);
    assert_eq!(boss_pos(&s), (-300.0, 77.0));
}
