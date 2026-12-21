//! Los cuatro movimientos de un proyectil.
use super::*;

const DT: f32 = 1.0 / 60.0;
const FAR: (f32, f32) = (1000.0, -1000.0);

fn shot(vx: f32, vy: f32, m: &Motion) -> Proj {
    Proj { kind: 1, vx, vy, r: 10.0, ttl: 12.0, bounces: m.bounces(), ..Default::default() }
}

fn speed(p: &Proj) -> f32 {
    sqrtf(p.vx * p.vx + p.vy * p.vy)
}

#[test]
fn linear_ignores_player_and_floor() {
    let mut p = shot(300.0, -120.0, &Motion::Linear);
    for _ in 0..60 {
        p.step(&Motion::Linear, FAR, 0.0, DT);
    }
    assert!((p.x - 300.0).abs() < 0.01 && (p.y + 120.0).abs() < 0.01, "{p:?}");
    assert_eq!((p.vx, p.vy), (300.0, -120.0));
    assert!((p.t - 1.0).abs() < 1e-3 && (p.ttl - 11.0).abs() < 1e-3);
}

#[test]
fn gravity_follows_the_same_parabola_at_any_frame_rate() {
    let m = Motion::Gravity { gravity: 900.0, restitution: 0.5, bounces: 0 };
    for (n, dt) in [(60, DT), (30, 2.0 * DT), (120, 0.5 * DT)] {
        let mut p = shot(100.0, 500.0, &m);
        for _ in 0..n {
            p.step(&m, FAR, -10_000.0, dt);
        }
        assert!((p.x - 100.0).abs() < 0.05 && (p.y - 50.0).abs() < 0.1 && (p.vy + 400.0).abs() < 0.05, "{p:?}");
    }
}

#[test]
fn bounces_lose_height_by_restitution_squared_and_then_cross_the_floor() {
    let m = Motion::Gravity { gravity: 1200.0, restitution: 0.7, bounces: 3 };
    let mut p = shot(80.0, 0.0, &m);
    p.y = 310.0; // cae 300 px hasta apoyar el radio (10) en el suelo (0)
    let (mut apex, mut top, mut left) = (std::vec::Vec::new(), 0.0f32, 3);
    while p.y > -50.0 {
        p.step(&m, FAR, 0.0, DT);
        if p.bounces < left {
            left = p.bounces;
            assert_eq!(p.y, 10.0, "apoya el radio en el suelo");
            assert!(p.vy > 0.0 && p.vx == 80.0);
            apex.push(top);
            top = 0.0;
        }
        top = top.max(p.y - 10.0);
        assert!(p.bounces == 0 || p.y >= 10.0, "no se hunde mientras le queden rebotes");
        assert!(p.t < 10.0);
    }
    apex.push(top);
    // alturas 300, 147, 72, 35.3: cada una 0.49 de la anterior
    for (got, want) in apex.iter().zip([300.0f32, 147.0, 72.03, 35.29]) {
        assert!((got - want).abs() < 1.5, "{apex:?}");
    }
    assert_eq!((apex.len(), p.bounces), (4, 0), "gastados los tres rebotes atraviesa el suelo");
}

#[test]
fn full_restitution_never_gains_height() {
    let m = Motion::Gravity { gravity: 1500.0, restitution: 1.0, bounces: 200 };
    let mut p = shot(0.0, 0.0, &m);
    p.y = 210.0;
    let mut late = 0.0f32;
    for f in 0..3600 {
        p.step(&m, FAR, 0.0, DT);
        assert!(p.y <= 210.05, "cuadro {f}: {}", p.y);
        if f > 3400 {
            late = late.max(p.y);
        }
    }
    assert!(late > 195.0 && p.bounces < 150, "sigue rebotando igual de alto: {late}");
}

#[test]
fn homing_turns_at_most_its_rate_then_flies_straight() {
    let m = Motion::Homing { turn_deg_s: 90.0, homing_secs: 0.5 };
    // sale a la derecha con el jugador justo arriba: 90 grados por girar a 1.5 por cuadro
    let mut p = shot(240.0, 0.0, &m);
    let mut prev = 0.0;
    for f in 1..=30 {
        p.step(&m, (0.0, 100_000.0), 0.0, DT);
        let a = angle_of(p.vx, p.vy);
        assert!((a - prev - 1.5).abs() < 0.01, "cuadro {f}: {prev} -> {a}");
        prev = a;
    }
    assert!((prev - 45.0).abs() < 0.1 && (speed(&p) - 240.0).abs() < 0.01, "{prev}");
    let v = (p.vx, p.vy);
    for _ in 0..60 {
        p.step(&m, (0.0, 100_000.0), 0.0, DT);
    }
    // el reloj acumulado puede dar un cuadro de mas, nunca dos
    assert!(angle_of(p.vx, p.vy) - 45.0 < 1.6, "tras `homing_secs` ya no gira: {v:?} -> {p:?}");
}

#[test]
fn homing_takes_the_short_side_and_never_overshoots() {
    let m = Motion::Homing { turn_deg_s: 120.0, homing_secs: 10.0 };
    // a la izquierda y un poco hacia abajo con el jugador a la izquierda y arriba: cruza 180 grados, no da la vuelta
    let mut p = shot(-200.0, -20.0, &m);
    let a0 = angle_of(p.vx, p.vy);
    assert!(a0 < 0.0);
    p.step(&m, (-1000.0, 100.0), 0.0, DT);
    assert!(p.vy > -20.0 && p.vx < 0.0);
    // con giro de sobra apunta exacto y se queda ahi
    let fast = Motion::Homing { turn_deg_s: 36_000.0, homing_secs: 10.0 };
    let mut p = shot(0.0, -200.0, &fast);
    for _ in 0..20 {
        p.step(&fast, (3000.0, 4000.0), 0.0, DT);
        let (ux, uy) = unit_to(p.x, p.y, 3000.0, 4000.0);
        assert!((p.vx - 200.0 * ux).abs() < 0.1 && (p.vy - 200.0 * uy).abs() < 0.1, "{p:?}");
    }
    // encima del jugador, o quieta, no hay hacia donde girar
    let mut p = shot(0.0, 0.0, &fast);
    p.step(&fast, (50.0, 50.0), 0.0, DT);
    assert!(p.x == 0.0 && p.y == 0.0 && p.vx == 0.0);
}

#[test]
fn wave_oscillates_across_its_direction_without_drifting() {
    let m = Motion::Wave { amplitude: 40.0, freq: 2.0 };
    // en diagonal: avance = proyeccion sobre la direccion, desvio = sobre la normal
    let (ux, uy) = rotate(1.0, 0.0, -30.0);
    let mut p = shot(300.0 * ux, 300.0 * uy, &m);
    let (mut lo, mut hi) = (0.0f32, 0.0f32);
    for f in 1..=300 {
        p.step(&m, FAR, 0.0, DT);
        let (along, side) = (p.x * ux + p.y * uy, -p.x * uy + p.y * ux);
        let t = f as f32 * DT;
        assert!((along - 300.0 * t).abs() < 0.1, "avanza a velocidad constante");
        assert!((side - 40.0 * sinf(2.0 * PI * 2.0 * t)).abs() < 0.3, "cuadro {f}: {side}");
        (lo, hi) = (lo.min(side), hi.max(side));
    }
    assert!((hi - 40.0).abs() < 0.5 && (lo + 40.0).abs() < 0.5, "{lo} {hi}");
    assert!((speed(&p) - 300.0).abs() < 1e-3, "la direccion base no cambia");
}

#[test]
fn motion_is_sanitized() {
    let g = |restitution| Motion::Gravity { gravity: 9.0, restitution, bounces: 2 };
    assert_eq!((g(3.0).sanitized(), g(-1.0).sanitized(), g(f32::NAN).sanitized()), (g(1.0), g(0.0), g(0.0)));
    let h = Motion::Homing { turn_deg_s: -5.0, homing_secs: f32::NAN }.sanitized();
    assert_eq!(h, Motion::Homing { turn_deg_s: 0.0, homing_secs: 0.0 });
    assert_eq!((g(0.5).bounces(), h.bounces()), (2, 0));
}
