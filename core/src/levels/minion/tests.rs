//! Movimiento, vida y cajas de un esbirro.
use super::*;

const DT: f32 = 1.0 / 60.0;

fn spec(motion: MinionMove) -> MinionSpec {
    MinionSpec { x: 100.0, y: 50.0, half_w: 20.0, half_h: 30.0, hp: 10.0, motion, ..MinionSpec::NONE }
}

fn run(m: &mut Minion, s: &MinionSpec, target: (f32, f32), frames: usize) {
    for _ in 0..frames {
        m.step(s, target, -200.0, DT);
    }
}

#[test]
fn patrol_goes_back_and_forth_between_its_two_ends() {
    let s = spec(MinionMove::Patrol { dx: 200.0, dy: -40.0, secs: 1.0 });
    let mut m = Minion::spawn(&s, 0, (999.0, 999.0));
    for (frames, k) in [(30, 0.5), (30, 1.0), (30, 0.5), (30, 0.0), (60, 1.0)] {
        run(&mut m, &s, (0.0, 0.0), frames);
        assert!((m.x - (100.0 + 200.0 * k)).abs() < 0.1 && (m.y - (50.0 - 40.0 * k)).abs() < 0.1, "{k}: {m:?}");
    }
    let still = spec(MinionMove::Patrol { dx: 200.0, dy: 0.0, secs: 0.0 });
    let mut m = Minion::spawn(&still, 0, (0.0, 0.0));
    run(&mut m, &still, (0.0, 0.0), 60);
    assert_eq!((m.x, m.y), (100.0, 50.0));
}

#[test]
fn chase_closes_in_at_its_speed_and_stops_on_the_player() {
    let fly = spec(MinionMove::Chase { speed: 120.0, fly: true });
    let mut m = Minion::spawn(&fly, 0, (0.0, 0.0));
    run(&mut m, &fly, (-200.0, -350.0), 60); // 3-4-5: 500 px de distancia, 120 recorridos
    assert!((m.x - (100.0 - 72.0)).abs() < 0.1 && (m.y - (50.0 - 96.0)).abs() < 0.1, "{m:?}");
    run(&mut m, &fly, (-200.0, -350.0), 600);
    assert_eq!((m.x, m.y), (-200.0, -350.0), "llega exacto y no tiembla");
    let walk = spec(MinionMove::Chase { speed: 120.0, fly: false });
    let mut m = Minion::spawn(&walk, 0, (0.0, 0.0));
    run(&mut m, &walk, (-500.0, 300.0), 60);
    assert!((m.x + 20.0).abs() < 0.1 && m.y == 50.0, "{m:?}");
}

#[test]
fn fall_lands_on_its_feet_and_keeps_walking() {
    let s = spec(MinionMove::Fall { gravity: 800.0, vx: -60.0 });
    let mut m = Minion::spawn(&s, 0, (0.0, 0.0));
    run(&mut m, &s, (0.0, 0.0), 30);
    assert!((m.y - (50.0 - 100.0)).abs() < 0.1, "media parabola a 0.5 s: {}", m.y);
    run(&mut m, &s, (0.0, 0.0), 90);
    assert_eq!((m.y, m.vy), (-170.0, 0.0), "apoya sus pies (30) en el suelo (-200)");
    assert!((m.x - (100.0 - 120.0)).abs() < 0.1);
}

#[test]
fn damage_reports_what_it_took_and_never_more_than_its_life() {
    let s = spec(MinionSpec::NONE.motion);
    let mut m = Minion::spawn(&s, 7, (0.0, 0.0));
    assert_eq!((m.damage(4.0), m.hp, m.tag), (4.0, 6.0, 7));
    assert!(m.flash > 0.0);
    assert_eq!((m.damage(-3.0), m.damage(f32::NAN), m.hp), (0.0, 0.0, 6.0));
    assert_eq!((m.damage(50.0), m.hp), (6.0, 0.0));
}

#[test]
fn boxes_ttl_and_spawn_point() {
    let s = MinionSpec { from_boss: true, ttl: 0.5, ..spec(MinionSpec::NONE.motion) };
    let mut m = Minion::spawn(&s, 0, (300.0, 10.0));
    assert_eq!((m.x, m.y), (400.0, 60.0), "sale desde el jefe");
    assert!(m.touches_circle(&s, 424.0, 60.0, 5.0) && !m.touches_circle(&s, 426.0, 60.0, 5.0));
    assert!(m.touches_box(&s, 444.0, 60.0, 25.0, 50.0) && !m.touches_box(&s, 446.0, 60.0, 25.0, 50.0));
    run(&mut m, &s, (0.0, 0.0), 28);
    assert!(!m.expired(&s));
    run(&mut m, &s, (0.0, 0.0), 4);
    assert!(m.expired(&s));
    m.alive = false;
    assert!(!m.touches_circle(&s, 400.0, 60.0, 5.0) && !m.touches_box(&s, 400.0, 60.0, 5.0, 5.0));
    let bad = MinionSpec { hp: -4.0, half_w: f32::NAN, ttl: -1.0, ..s }.sanitized();
    assert_eq!((bad.hp, bad.half_w, bad.ttl), (1.0, 0.0, 0.0));
}

#[test]
fn a_round_minion_has_no_corners() {
    let round = MinionSpec { hp: 10.0, ..MinionSpec::circle(30.0) };
    let square = MinionSpec { shape: ShapeKind::Box, ..round };
    let (a, b) = (Minion::spawn(&round, 0, (0.0, 0.0)), Minion::spawn(&square, 0, (0.0, 0.0)));
    // de frente alcanzan lo mismo; en la esquina (25, 25) solo hay caja
    assert!(a.touches_circle(&round, 34.0, 0.0, 5.0) && b.touches_circle(&square, 34.0, 0.0, 5.0));
    assert!(!a.touches_circle(&round, 25.0, 25.0, 5.0) && b.touches_circle(&square, 25.0, 25.0, 5.0));
    assert!(!a.touches_box(&round, 26.0, 26.0, 2.0, 2.0) && b.touches_box(&square, 26.0, 26.0, 2.0, 2.0));
    assert!(a.touches_box(&round, 0.0, -31.0, 2.0, 2.0));
    assert_eq!((a.body(&round).shape, a.body(&round).role), (Shape::Circle { r: 30.0 }, HitRole::Both));
    let harmless = MinionSpec { contact: false, ..round };
    assert_eq!(a.body(&harmless).role, HitRole::Hurt);
    // al caer se apoya en su radio, no en `half_h`
    let motion = MinionMove::Fall { gravity: 800.0, vx: 0.0 };
    let ball = MinionSpec { half_h: 99.0, motion, ..round };
    let mut m = Minion::spawn(&ball, 0, (0.0, 0.0));
    run(&mut m, &ball, (0.0, 0.0), 120);
    assert_eq!(m.y, -170.0);
}

#[test]
fn it_follows_a_path_from_the_moment_it_appears() {
    use crate::levels::path::Arc;
    let s = MinionSpec { hp: 10.0, ..MinionSpec::circle(20.0) };
    let mut m = Minion::spawn(&s, 0, (0.0, 0.0));
    m.damage(1.0);
    let path = Arc::new((0.0, 100.0), (200.0, -100.0), 50.0, 1.0);
    let mut frames = 0;
    while !m.follow(&path, DT) {
        frames += 1;
        assert_eq!((m.x, m.y), path.at(m.t));
        assert!(frames < 70);
    }
    assert!((59..=60).contains(&frames) && (m.x, m.y) == (200.0, -100.0) && m.flash == 0.0);
    assert!(m.follow(&path, DT), "ya en su lugar, se queda");
}

#[test]
fn it_flies_like_a_projectile_but_can_be_shot_down() {
    let s = MinionSpec { x: 10.0, y: 20.0, hp: 5.0, ..MinionSpec::circle(12.0) };
    let mut m = Minion::spawn(&s, 0, (0.0, 0.0));
    let mut body = Proj { kind: 1, x: m.x, y: m.y, vx: 120.0, vy: -30.0, r: 12.0, ..Proj::default() };
    let (mut alone, motion) = (body, Motion::Wave { amplitude: 15.0, freq: 2.0 });
    for _ in 0..45 {
        m.fly(&mut body, &motion, (0.0, 0.0), -200.0, DT);
        alone.step(&motion, (0.0, 0.0), -200.0, DT);
        assert_eq!((m.x, m.y), (alone.x, alone.y));
    }
    assert!((m.t - 0.75).abs() < 1e-3 && m.touches_circle(&s, m.x + 13.0, m.y, 2.0));
    assert_eq!((m.damage(9.0), m.hp), (5.0, 0.0));
    m.tick(DT);
    assert_eq!((m.x, m.y), (body.x, body.y), "`tick` no lo mueve");
}
