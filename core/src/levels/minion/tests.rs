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
