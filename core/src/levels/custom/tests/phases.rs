//! Transiciones: una duracion por cambio de fase e invulnerabilidad elegida bit a bit.
use super::*;

/// Cuatro fases (75, 50 y 25 % de 100 de vida) con pausas de 0.5, 1.0 y 2.0 s.
fn spec(invuln: u8) -> LevelSpec {
    let boss = BossSpec {
        max_hp: 100.0,
        thresholds: [0.75, 0.5, 0.25],
        transition_secs: [0.5, 1.0, 2.0],
        n_phases: 4,
        transition_invuln_mask: invuln,
        ..SAMPLE_SPEC.boss
    };
    LevelSpec::new(SAMPLE_SPEC.arena, boss, &[], &[], 1)
}

/// (vida, fase, pausa que queda)
fn look(s: &GameState) -> (f32, u8, f32) {
    let g = game_ref(s);
    (g.life.hp, g.life.phase, g.transition)
}

#[test]
fn each_transition_has_its_own_duration_and_invulnerability_bit() {
    for mask in [0b000u8, 0b101, 0b010, BossSpec::ALL_INVULN] {
        let mut s = setup_with(&spec(mask));
        for (i, secs) in [0.5f32, 1.0, 2.0].into_iter().enumerate() {
            let blocked = (mask >> i) & 1 == 1;
            let hp = look(&s).0;
            apply_damage(&mut s, hp - (75.0 - 25.0 * i as f32)); // justo al umbral
            assert_eq!(look(&s), (75.0 - 25.0 * i as f32, i as u8 + 1, secs));
            assert_eq!(vulnerable(&s), !blocked, "mascara {mask:03b}, transicion {i}");
            apply_damage(&mut s, 5.0);
            assert_eq!(look(&s).0, 75.0 - 25.0 * i as f32 - if blocked { 0.0 } else { 5.0 });
            assert_eq!(look(&s).2, secs, "un golpe que no cruza umbral no reinicia la pausa");
            let mut frames = 0;
            while look(&s).2 > 0.0 {
                assert_eq!(game_ref(&s).phase_t, 0.0, "el reloj de la fase espera");
                frame(&mut s);
                frames += 1;
            }
            assert!((frames - (secs * 60.0) as i32).abs() <= 1, "transicion {i}: {frames} cuadros");
            assert!(vulnerable(&s));
        }
    }
}

#[test]
fn an_open_transition_can_reach_the_next_phase_or_the_knockout() {
    let mut s = setup_with(&spec(0));
    apply_damage(&mut s, 25.0);
    run(&mut s, 10);
    apply_damage(&mut s, 25.0); // cruza el 50 % en plena pausa 0 -> 1
    assert_eq!(look(&s), (50.0, 2, 1.0), "empieza la pausa 1 -> 2 completa");
    apply_damage(&mut s, 50.0);
    assert!(s.level_won && !vulnerable(&s) && game_ref(&s).life.dead);
    let boss = boss_pos(&s);
    assert!(!circle_hits(&mut s, boss.0, boss.1, 5.0));
}

#[test]
fn skipping_phases_uses_the_pause_of_the_phase_reached_and_zero_means_no_pause() {
    let mut s = setup_with(&spec(0b100));
    apply_damage(&mut s, 80.0); // 0 -> 3 de un golpe
    assert_eq!(look(&s), (20.0, 3, 2.0));
    assert!(!vulnerable(&s), "manda el bit de 2 -> 3");
    // sin pausa: la fase nueva arranca en el mismo cuadro, aunque su bit diga invulnerable
    let mut quick = spec(BossSpec::ALL_INVULN);
    quick.boss.transition_secs = [0.0, -4.0, f32::NAN];
    let quick = quick.sanitized();
    assert_eq!(quick.boss.transition_secs, [0.0; 3]);
    let mut s = setup_with(&quick);
    for hp in [75.0, 50.0, 25.0] {
        apply_damage(&mut s, 25.0);
        assert_eq!((look(&s).0, look(&s).2, vulnerable(&s)), (hp, 0.0, true));
        frame(&mut s);
        assert!(game_ref(&s).phase_t > 0.0);
    }
}
