//! Suelo de peligro con el motor real del jugador y pelea completa en `HAZARD_SPEC`.
use super::engine::{engine_frame, pad, stand_on};
use super::*;
use crate::combat::apply_player_hit;

/// Las plataformas de `HAZARD_SPEC` sin ataques.
fn calm(hazard: bool) -> std::boxed::Box<GameState> {
    let mut spec = HAZARD_SPEC;
    (spec.n_triggers, spec.n_beams) = (0, 0);
    spec.arena.hazard_floor = hazard;
    let mut s = test_state(11);
    init(&mut s, leak(spec));
    (s.hp, s.invuln_timer) = (3, 0.0);
    s
}

fn go(x: i8) -> InputState {
    pad(x, 0, false, false)
}

#[test]
fn the_player_starts_on_the_first_platform_and_is_safe_there() {
    let mut s = calm(true);
    assert_eq!((s.x, s.y, s.grounded, game_ref(&s).rider.ride), (-400.0, -110.0, true, 0));
    for _ in 0..120 {
        engine_frame(&mut s, &go(0));
        assert!(s.grounded && s.y == -110.0 && s.hp == 3);
    }
}

#[test]
fn falling_in_costs_one_hit_and_the_launch_reaches_the_platforms_again() {
    let mut s = calm(true);
    let mut f = 0;
    while s.hp == 3 {
        engine_frame(&mut s, &go(-1)); // camina fuera del borde izquierdo
        f += 1;
        assert!(f < 90 && (s.grounded == (s.ground_y == -110.0)), "nunca aterriza en el foso");
    }
    // el cuadro del golpe ya sube desde el foso a velocidad maxima (27 px), sin aturdir
    assert!((s.y - (GROUND_Y + 27.0)).abs() < 0.01, "y={}", s.y);
    assert!(s.hit_stun_timer == 0.0 && s.invuln_timer > 1.9 && !s.air_dash_used && s.parry_ready);
    let mut apex = s.y;
    for _ in 0..120 {
        let right = (s.x < -400.0) as i8;
        engine_frame(&mut s, &go(right));
        apex = apex.max(s.y);
        if s.grounded {
            break;
        }
    }
    assert!(s.grounded && game_ref(&s).rider.ride == 0 && s.hp == 2, "x={} y={}", s.x, s.y);
    assert!(apex > 100.0, "sube de sobra para volver: {apex}");
}

#[test]
fn dropping_through_a_platform_ends_in_the_pit_and_invulnerable_bounces_are_free() {
    let mut s = calm(true);
    stand_on(&mut s, 0, 0.0);
    assert!(can_drop_through(&s));
    engine_frame(&mut s, &pad(0, -1, true, true));
    let mut launches = 0;
    let mut prev = s.y_norm;
    while launches < 2 {
        // se queda a la izquierda de la plataforma para volver a caer
        let dir = (s.x < -560.0) as i8 - (s.x > -550.0) as i8;
        engine_frame(&mut s, &go(dir));
        launches += (s.y_norm < -1.0 && prev > 0.0) as i32;
        prev = s.y_norm;
        assert!(!s.grounded && s.y >= GROUND_Y - 28.0);
    }
    assert_eq!(s.hp, 2, "la segunda caida, aun invulnerable, no quita vida");
    // con un solo golpe el foso mata y ya no lo lanza
    (s.hp, s.invuln_timer) = (1, 0.0);
    while s.hp > 0 {
        engine_frame(&mut s, &go(0));
    }
    assert!(s.sfx_flags & SFX_PLAYER_DEATH != 0);
}

#[test]
fn a_normal_floor_is_untouched() {
    let mut s = calm(false);
    assert!(s.x != -400.0 || s.y != -110.0, "sin foso `init` no mueve al jugador");
    stand_on(&mut s, 0, 0.0);
    for _ in 0..90 {
        engine_frame(&mut s, &go(-1));
        assert!(s.ground_y == GROUND_Y || s.ground_y == -110.0);
    }
    assert_eq!((s.y, s.grounded, s.hp), (GROUND_Y, true, 3));
}

#[test]
fn a_pit_without_platforms_only_bounces() {
    let mut spec = HAZARD_SPEC;
    spec.n_plats = 0;
    let mut s = test_state(2);
    init(&mut s, leak(spec));
    (s.y, s.hp, s.invuln_timer) = (GROUND_Y, 3, 0.0);
    for _ in 0..200 {
        engine_frame(&mut s, &go(0));
        assert!(!s.grounded && s.y >= GROUND_Y - 28.0);
    }
    assert!(s.hp < 3);
}

/// Que paso en la pelea, para comprobar que cada ataque participo.
#[derive(Debug, Default, PartialEq)]
struct Seen {
    pit: u32,
    shots: u32,
    warned: u32,
    fired: u32,
    bounced: u32,
    homing: u32,
    wave: u32,
}

/// Jugador guionado sobre el motor real: camina de un lado a otro, salta y recibe todo lo que lo toca.
fn hazard_fight() -> (u64, Seen) {
    let mut s = test_state(11);
    init(&mut s, &HAZARD_SPEC);
    s.hp = 100;
    let (mut h, mut seen) = (0xcbf2_9ce4_8422_2325u64, Seen::default());
    for f in 0..4000 {
        let dir = if (f / 100) % 2 == 0 { 1 } else { -1 };
        let hp = s.hp;
        engine_frame(&mut s, &pad(dir, 0, f % 45 == 0, f % 45 < 15));
        seen.pit += (s.hp < hp) as u32;
        // lo que hace `combat` con un nivel cableado
        s.invuln_timer = (s.invuln_timer - DT).max(0.0);
        let (cy, hw, hh) = player_hurtbox(s.y, s.grounded, s.ducking, s.dash_timer > 0.0);
        let x = s.x;
        if s.invuln_timer <= 0.0 && hits_player(&mut s, x, cy, hw, hh) {
            apply_player_hit(&mut s, 0);
            seen.shots += 1;
        }
        if f % 12 == 0 && f > 600 && vulnerable(&s) {
            apply_damage(&mut s, 1.0);
        }
        let g = game_ref(&s);
        for (_, b) in g.beam_poses() {
            if b.active { seen.fired += 1 } else { seen.warned += 1 }
        }
        for p in g.projs.active().iter().filter(|p| p.kind != 0) {
            match p.tag {
                0 => seen.bounced += (p.bounces < 2) as u32,
                1 => seen.homing += 1,
                _ => seen.wave += 1,
            }
        }
        for v in [s.x.to_bits(), s.y.to_bits(), s.hp as u32] {
            h = (h ^ v as u64).wrapping_mul(0x0100_0000_01b3);
        }
        h ^= digest(&s);
        if s.level_won && game_ref(&s).life.ko_finished() {
            break;
        }
    }
    assert!(s.level_won && s.hp > 0);
    (h, seen)
}

#[test]
fn hazard_level_uses_every_attack_and_is_deterministic() {
    let (h, seen) = hazard_fight();
    let Seen { pit, shots, warned, fired, bounced, homing, wave } = seen;
    assert!([pit, shots, warned, fired, bounced, homing, wave].iter().all(|&n| n > 0), "{seen:?}");
    assert_eq!((h, seen), hazard_fight());
}
