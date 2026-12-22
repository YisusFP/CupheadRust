//! Las cuatro curvas en sus puntos conocidos, sus modos y sus casos borde.
use super::*;

fn near(a: (f32, f32), b: (f32, f32), tol: f32) {
    assert!((a.0 - b.0).abs() <= tol && (a.1 - b.1).abs() <= tol, "{a:?} != {b:?}");
}

#[test]
fn orbit_turns_from_its_phase_and_both_ways() {
    let o = Orbit::ellipse(10.0, 20.0, 100.0, 50.0, 4.0);
    for (t, want) in [(0.0, (110.0, 20.0)), (1.0, (10.0, 70.0)), (2.0, (-90.0, 20.0)), (3.0, (10.0, -30.0))] {
        near(o.at(t), want, 1e-3);
        near(o.at(t + 400.0), want, 1e-2);
        near(o.at(t - 40.0), want, 1e-3);
        // al reves pasa por los mismos puntos en orden contrario
        near(Orbit { period: -4.0, ..o }.at(4.0 - t), want, 1e-3);
        near(o.with_phase(90.0).at(t - 1.0), want, 1e-3);
        near(o.with_phase(-270.0).at(t - 1.0), want, 1e-3);
    }
    assert_eq!((o.duration(), Orbit { period: -4.0, ..o }.duration(), o.done(1e9)), (4.0, 4.0, false));
    assert_eq!(wrap(-1.0e-9, 1.0), 0.0, "una vuelta menos casi nada es el inicio, no 1");
    // quieta en su fase, y con el centro en movimiento
    let still = Orbit::circle(0.0, 0.0, 30.0, 0.0).with_phase(180.0);
    assert_eq!(still.at(0.0), still.at(77.7));
    near(still.around(5.0, 6.0).at(1.0), (-25.0, 6.0), 1e-3);
}

#[test]
fn orbit_shares_the_circle_between_several() {
    let at = |i: usize| Orbit::circle(0.0, 0.0, 80.0, 3.0).with_phase(360.0 * i as f32 / 5.0).at(1.234);
    let (sx, sy) = (0..5).map(at).fold((0.0, 0.0), |s, p| (s.0 + p.0, s.1 + p.1));
    assert!(sx.abs() < 1e-2 && sy.abs() < 1e-2, "repartidos parejo su centro es el de la orbita: {sx} {sy}");
}

#[test]
fn figure_eight_crosses_its_center_and_touches_its_box() {
    let f = Figure8::new(5.0, -5.0, 200.0, 60.0, 8.0);
    for t in [0.0, 4.0, 8.0] {
        near(f.at(t), (5.0, -5.0), 1e-3);
    }
    near(f.at(1.0), (5.0 + 200.0 * 0.5f32.sqrt(), 55.0), 1e-3);
    near(f.at(2.0), (205.0, -5.0), 1e-3);
    near(f.at(3.0), (5.0 + 200.0 * 0.5f32.sqrt(), -65.0), 1e-3);
    near(f.at(6.0), (-195.0, -5.0), 1e-3);
    near(f.upright().at(1.0), (205.0, -5.0 + 60.0 * 0.5f32.sqrt()), 1e-3);
    near(f.with_phase(90.0).at(0.0), f.at(2.0), 1e-3);
    near(f.around(0.0, 0.0).at(2.0), (200.0, 0.0), 1e-3);
    let l = f.waves(3, 4);
    for k in 0..800 {
        let t = k as f32 * 0.01;
        let (x, y) = l.at(t);
        assert!((x - 5.0).abs() <= 200.01 && (y + 5.0).abs() <= 60.01);
        near((x, y), l.at(t + 8.0), 0.02);
    }
}

#[test]
fn arc_goes_from_a_to_b_over_its_peak() {
    let a = Arc::new((-100.0, 10.0), (300.0, 50.0), 120.0, 2.0);
    assert_eq!((a.at(0.0), a.at(-1.0)), ((-100.0, 10.0), (-100.0, 10.0)));
    near(a.at(1.0), (100.0, 150.0), 1e-3); // 30 (mitad de AB) + 120
    assert_eq!((a.at(2.0), a.at(99.0)), ((300.0, 50.0), (300.0, 50.0)), "exacto al llegar");
    assert!(!a.done(1.99) && a.done(2.0) && a.duration() == 2.0);
    // gravedad constante, y la velocidad es la derivada
    let dt = 1.0 / 64.0;
    for k in 1..127 {
        let t = k as f32 * dt;
        let (p, q, r) = (a.at(t - dt), a.at(t), a.at(t + dt));
        assert!(((r.1 - 2.0 * q.1 + p.1) / (dt * dt) + 8.0 * 120.0 / 4.0).abs() < 2.0);
        near(a.velocity(t), ((r.0 - p.0) / (2.0 * dt), (r.1 - p.1) / (2.0 * dt)), 0.05);
    }
    // sin duracion ya esta en B; recta y colgante
    let now = Arc { secs: 0.0, ..a };
    assert_eq!((now.at(0.0), now.done(0.0), now.velocity(0.0)), ((300.0, 50.0), true, (0.0, 0.0)));
    near(Arc { peak: 0.0, ..a }.at(1.0), (100.0, 30.0), 1e-3);
    near(Arc { peak: -20.0, ..a }.at(1.0), (100.0, 10.0), 1e-3);
}

/// Tramos de 30, 40 y 50 px (el ultimo, el de regreso).
const L: [(f32, f32); 3] = [(0.0, 0.0), (30.0, 0.0), (30.0, 40.0)];

#[test]
fn waypoints_keep_their_speed_in_every_mode() {
    let w = |mode| Waypoints::<4>::constant(&L, 10.0, mode);
    let (once, back, round) = (w(PathMode::Clamp), w(PathMode::PingPong), w(PathMode::Loop));
    assert_eq!((once.duration(), back.duration(), round.duration()), (7.0, 14.0, 12.0));
    for (t, want) in [(0.0, L[0]), (1.5, (15.0, 0.0)), (3.0, L[1]), (5.0, (30.0, 20.0)), (7.0, L[2])] {
        for p in [&once, &back, &round] {
            near(p.at(t), want, 1e-4);
        }
        near(back.at(14.0 - t), want, 1e-4);
        near(back.at(28.0 + t), want, 1e-4);
        near(round.at(12.0 + t), want, 1e-4);
    }
    near(round.at(9.5), (15.0, 20.0), 1e-4);
    assert_eq!((once.at(-1.0), once.at(1e6)), (L[0], L[2]));
    assert!(once.done(7.0) && !once.done(6.99) && !back.done(1e6) && !round.done(1e6));
    for p in [&once, &back, &round] {
        for k in 0..1200 {
            let (a, b) = (p.at(k as f32 * 0.02), p.at((k + 1) as f32 * 0.02));
            let d = (b.0 - a.0).hypot(b.1 - a.1);
            assert!(d < 0.2 + 1e-3, "nunca da un salto: {d}");
        }
    }
}

#[test]
fn timed_legs_can_wait_and_jump() {
    let pts = [(0.0, 0.0), (10.0, 0.0), (10.0, 0.0), (50.0, 0.0), (90.0, 0.0)];
    let w = Waypoints::<8>::timed(&pts, &[1.0, 2.0, 0.0, 4.0], PathMode::Clamp);
    assert_eq!((w.len(), w.duration()), (5, 7.0));
    for (t, x) in [(0.5, 5.0), (1.0, 10.0), (2.9, 10.0), (3.0, 50.0), (5.0, 70.0), (7.0, 90.0)] {
        near(w.at(t), (x, 0.0), 1e-4);
    }
    // en bucle, el tiempo que falta (el regreso) vale 0: vuelve de golpe
    let l = Waypoints::<8>::timed(&pts, &[1.0, 2.0, 0.0, 4.0], PathMode::Loop);
    near(l.at(6.999), (90.0, 0.0), 0.02);
    assert_eq!(l.at(7.0), (0.0, 0.0));
}

#[test]
fn odd_routes_do_not_panic() {
    for mode in [PathMode::Loop, PathMode::PingPong, PathMode::Clamp] {
        let empty = Waypoints::<2>::constant(&[], 5.0, mode);
        assert!(empty.is_empty() && empty.at(3.0) == (0.0, 0.0));
        assert_eq!(Waypoints::<1>::constant(&[(7.0, 8.0)], 5.0, mode).at(3.0), (7.0, 8.0));
        for speed in [0.0, -3.0, f32::NAN] {
            assert_eq!(Waypoints::<3>::constant(&L, speed, mode).at(3.0), L[0]);
        }
        let two = Waypoints::<2>::constant(&L, 10.0, mode);
        assert_eq!(two.len(), 2, "el tercero no cabe");
        assert!(two.at(2.5).1 == 0.0);
        let bad = Waypoints::<3>::timed(&[(0.0, 0.0), (f32::NAN, 0.0), (5.0, 5.0)], &[f32::NAN, f32::INFINITY], mode);
        let w = Waypoints::<3>::constant(&[(0.0, 0.0), (f32::INFINITY, 0.0), (5.0, 5.0)], 1.0, mode);
        assert!(bad.duration().is_finite() && w.duration().is_finite());
        for t in [0.0, 1.0, -1.0, f32::NAN, f32::INFINITY, f32::MAX] {
            let _ = (bad.at(t), w.at(t), two.at(t), Orbit::circle(0.0, 0.0, 1.0, 2.0).at(t));
        }
    }
}

#[test]
fn same_time_same_place() {
    let paths: [&dyn Path; 4] = [
        &Orbit::circle(1.0, 2.0, 50.0, 2.7),
        &Figure8::new(0.0, 0.0, 80.0, 30.0, 3.3),
        &Arc::new(L[0], L[2], 25.0, 1.9),
        &Waypoints::<3>::constant(&L, 33.0, PathMode::PingPong),
    ];
    for p in paths {
        let bits = |t: f32| (p.at(t).0.to_bits(), p.at(t).1.to_bits());
        let forward: std::vec::Vec<_> = (0..500).map(|k| bits(k as f32 / 60.0)).collect();
        let backward: std::vec::Vec<_> = (0..500).rev().map(|k| bits(k as f32 / 60.0)).collect();
        assert!(forward.iter().eq(backward.iter().rev()), "no guarda estado");
    }
}
