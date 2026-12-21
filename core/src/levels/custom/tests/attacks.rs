//! Proyectiles con movimiento propio y laseres dentro de un nivel.
use super::super::super::beam::{BeamAnchor, BeamSpec};
use super::super::super::platform::Ease;
use super::super::super::proj::{Motion, angle_of};
use super::*;
use crate::math::wrap_degrees;

/// Jefe en (300, 0) con 100 de vida, dos fases y una pausa de 0.5 s.
fn level(triggers: &[TriggerSpec], beams: &[BeamSpec]) -> std::boxed::Box<GameState> {
    let boss = BossSpec {
        x: 300.0,
        y: 0.0,
        max_hp: 100.0,
        thresholds: [0.5, 0.0, 0.0],
        transition_secs: [0.5, 0.0, 0.0],
        n_phases: 2,
        ..SAMPLE_SPEC.boss
    };
    setup_with(&LevelSpec::new(SAMPLE_SPEC.arena, boss, triggers, &[], 4).with_beams(beams))
}

fn aimed(motion: Motion) -> TriggerSpec {
    TriggerSpec { phase_mask: 1, speed: 300.0, radius: 12.0, motion, ..TriggerSpec::NONE }
}

/// Laser horizontal del jefe hacia la izquierda: 0.5 s de aviso y 0.5 s de dano, cada 2 s.
const LASER: BeamSpec = BeamSpec {
    phase_mask: 1,
    at_time: 0.5,
    repeat_every: 2.0,
    angle: 180.0,
    length: 900.0,
    width: 40.0,
    telegraph_secs: 0.5,
    active_secs: 0.5,
    ..BeamSpec::NONE
};

/// Etapa del haz 0: `None` apagado, `Some(false)` aviso, `Some(true)` dana.
fn stage(s: &GameState) -> Option<bool> {
    game_ref(s).beam_poses().next().map(|(_, b)| b.active)
}

fn until(s: &mut GameState, t: f32) {
    while game_ref(s).phase_t < t {
        frame(s);
    }
}

#[test]
fn gravity_trigger_bounces_on_the_arena_floor() {
    let m = Motion::Gravity { gravity: 900.0, restitution: 0.8, bounces: 2 };
    let lob = TriggerSpec { kind: EmitterKind::Fan, angle: 120.0, ..aimed(m) };
    let mut s = level(&[lob, aimed(Motion::Linear)], &[]);
    let (mut bounces, mut gone) = (std::vec::Vec::new(), 0);
    for _ in 0..600 {
        frame(&mut s);
        let Some(p) = game_ref(&s).projs.active().iter().find(|p| p.kind != 0 && p.tag == 0) else { continue };
        if bounces.last() != Some(&p.bounces) {
            bounces.push(p.bounces);
            assert!(p.bounces == 2 || p.y == GROUND_Y + 12.0, "rebota apoyando su radio: {p:?}");
        }
        gone += (p.y < GROUND_Y - 100.0) as u32;
    }
    assert_eq!(bounces, [2, 1, 0]);
    assert!(gone > 0 && live(&s) == 0, "sin rebotes cruza el suelo y se descarta fuera de la arena");
}

#[test]
fn homing_trigger_follows_the_player_where_he_is_now() {
    let mut s = level(&[aimed(Motion::Homing { turn_deg_s: 60.0, homing_secs: 1.0 })], &[]);
    run(&mut s, 2);
    let start = game_ref(&s).projs[0];
    s.x = 300.0; // el jugador pasa a estar justo debajo del jefe
    let mut prev = angle_of(start.vx, start.vy);
    for _ in 0..50 {
        frame(&mut s);
        let p = game_ref(&s).projs[0];
        let turn = wrap_degrees(angle_of(p.vx, p.vy) - prev);
        assert!((turn - 1.0).abs() < 0.02, "gira 1 grado por cuadro hacia abajo: {turn}");
        prev = angle_of(p.vx, p.vy);
    }
    run(&mut s, 15);
    let v = (game_ref(&s).projs[0].vx, game_ref(&s).projs[0].vy);
    run(&mut s, 30);
    assert_eq!((game_ref(&s).projs[0].vx, game_ref(&s).projs[0].vy), v, "pasado 1 s vuela recto");
}

#[test]
fn wave_trigger_swings_around_the_straight_shot() {
    let mut s = level(&[aimed(Motion::Wave { amplitude: 50.0, freq: 1.0 }), aimed(Motion::Linear)], &[]);
    run(&mut s, 2);
    let mut far = 0.0f32;
    for _ in 0..90 {
        frame(&mut s);
        let (w, l) = (game_ref(&s).projs[0], game_ref(&s).projs[1]);
        far = far.max(sqrtf((w.x - l.x) * (w.x - l.x) + (w.y - l.y) * (w.y - l.y)));
    }
    assert!((far - 50.0).abs() < 1.0, "se aparta 50 px de la recta: {far}");
}

#[test]
fn a_shot_without_a_trigger_flies_straight() {
    let mut s = level(&[], &[]);
    game(&mut s).projs.add(CustomProj { kind: 1, tag: 200, vx: 60.0, ttl: 5.0, ..Default::default() });
    run(&mut s, 60);
    assert!((game_ref(&s).projs[0].x - 60.0).abs() < 0.01 && game_ref(&s).projs[0].y == 0.0);
}

#[test]
fn laser_hurts_only_after_its_warning_and_repeats() {
    let mut s = level(&[], &[LASER]);
    // el jugador esta dentro del haz todo el tiempo
    for cycle in [0.0, 2.0] {
        for (t, want) in
            [(0.45, None), (0.55, Some(false)), (0.95, Some(false)), (1.05, Some(true)), (1.45, Some(true))]
        {
            until(&mut s, cycle + t);
            assert_eq!(stage(&s), want, "t = {}", cycle + t);
            assert_eq!(hits_player(&mut s, -200.0, 0.0, 25.0, 52.5), want == Some(true));
        }
        assert!(hits_player(&mut s, -200.0, 0.0, 25.0, 52.5), "golpear no lo gasta");
        assert!(!hits_player(&mut s, -200.0, 80.0, 25.0, 52.5) && !hits_player(&mut s, 400.0, 0.0, 25.0, 52.5));
        until(&mut s, cycle + 1.55);
        assert_eq!(stage(&s), None);
        assert!(!hits_player(&mut s, -200.0, 0.0, 25.0, 52.5));
    }
}

#[test]
fn aimed_laser_locks_the_player_but_its_origin_rides_the_boss() {
    let go =
        MoveSpec { phase_mask: 1, at_time: 0.5, x: 300.0, y: 200.0, secs: 0.5, ease: Ease::Linear, ..MoveSpec::NONE };
    let fixed = BeamSpec { anchor: BeamAnchor::Arena, ox: 0.0, oy: 360.0, angle: -90.0, aim: false, ..LASER };
    let mut spec = *game_ref(&level(&[], &[BeamSpec { aim: true, angle: 0.0, ..LASER }, fixed])).spec();
    spec = spec.with_moves(&[go]);
    let mut s = setup_with(&spec);
    until(&mut s, 0.5);
    let pose = |s: &GameState, i: usize| game_ref(s).beam_poses().nth(i).unwrap().1;
    let first = pose(&s, 0);
    let (cy, _, _) = player_hurtbox(s.y, true, false, false);
    assert!((first.angle - angle_of(s.x - 300.0, cy)).abs() < 0.01, "{first:?}");
    s.x = 500.0; // moverse despues del aviso no lo desvia
    run(&mut s, 32);
    let p = pose(&s, 0);
    assert_eq!((p.angle, (p.x, p.y)), (first.angle, boss_pos(&s)));
    assert!(p.y > 150.0);
    assert_eq!((pose(&s, 1).x, pose(&s, 1).y), (0.0, 360.0), "el de la arena no se mueve");
}

#[test]
fn phase_change_and_knockout_clear_every_attack() {
    let shots = aimed(Motion::Homing { turn_deg_s: 90.0, homing_secs: 5.0 });
    let next = BeamSpec { phase_mask: 0b10, at_time: 0.25, ..LASER };
    // cambio de fase en pleno aviso (0.75 s) y en pleno disparo (1.25 s)
    for (t, active) in [(0.75, false), (1.25, true)] {
        let mut s = level(&[shots], &[LASER, next]);
        until(&mut s, t);
        assert!(stage(&s) == Some(active) && live(&s) == 1);
        apply_damage(&mut s, 50.0);
        assert!(stage(&s).is_none() && live(&s) == 0);
        assert!(!hits_player(&mut s, -200.0, 0.0, 25.0, 52.5));
        while game_ref(&s).transition > 0.0 {
            assert!(stage(&s).is_none(), "nada empieza durante la pausa");
            frame(&mut s);
        }
        // el de la fase 0 (repetia a los 2.5 s) no vuelve; el de la fase 1 usa su propio reloj
        until(&mut s, 0.3);
        let on: std::vec::Vec<usize> = game_ref(&s).beam_poses().map(|(i, _)| i).collect();
        assert_eq!(on, [1]);
        until(&mut s, 0.8);
        assert_eq!(stage(&s), Some(true));
        apply_damage(&mut s, 1000.0);
        assert!(s.level_won && stage(&s).is_none() && !hits_player(&mut s, -200.0, 0.0, 25.0, 52.5));
        run(&mut s, 200);
        assert!(stage(&s).is_none(), "tras el K.O. no vuelve ninguno");
    }
}

#[test]
fn beam_table_is_clamped_and_sanitized() {
    let s = SAMPLE_SPEC.with_beams(&[BeamSpec { width: -1.0, repeat_every: 0.1, ..LASER }; 20]);
    assert_eq!(s.n_beams as usize, MAX_BEAMS);
    let ok = s.sanitized();
    assert_eq!((ok.beams[7].width, ok.beams[7].repeat_every), (0.0, 1.0));
    // cuenta danada, sin sanear: no se sale de la tabla
    let mut bad = s;
    bad.n_beams = 255;
    let mut s = setup_with(&bad);
    run(&mut s, 300);
    assert!(game_ref(&s).beam_poses().count() <= MAX_BEAMS);
}
