//! Etapas, apuntado, anclaje y golpe de un haz.
use super::*;

const DT: f32 = 1.0 / 60.0;
const BOSS: (f32, f32) = (300.0, 100.0);

fn laser() -> BeamSpec {
    BeamSpec { length: 400.0, width: 40.0, telegraph_secs: 0.5, active_secs: 0.25, ..BeamSpec::NONE }
}

#[test]
fn telegraph_warns_without_hurting_and_active_hurts_until_it_ends() {
    let spec = BeamSpec { angle: 180.0, ..laser() };
    let mut b = Beam::start(&spec, BOSS, (0.0, 0.0));
    let (mut warn, mut hurt) = (0, 0);
    while let Some(p) = b.pose(&spec, BOSS) {
        let hit = p.hits_box(100.0, 100.0, 25.0, 52.5);
        assert_eq!(hit, p.active, "t = {}", b.t);
        if hit {
            hurt += 1
        } else {
            warn += 1
        }
        b.step(&spec, DT);
    }
    // 0.5 s y 0.25 s a 60 Hz; el reloj acumulado puede correr un cuadro
    assert!((30..=31).contains(&warn) && (14..=16).contains(&hurt), "{warn} {hurt}");
    assert!(!b.on && b.pose(&spec, BOSS).is_none());
    // en ceros esta apagado
    assert!(Beam::default().pose(&spec, BOSS).is_none());
}

#[test]
fn the_box_starts_at_the_origin_and_respects_length_width_and_angle() {
    let at = |angle: f32, px: f32, py: f32| {
        let spec = BeamSpec { telegraph_secs: 0.0, angle, ox: 10.0, ..laser() };
        // jugador de 5 x 5 colocado respecto del origen (310, 100)
        Beam::start(&spec, BOSS, (0.0, 0.0)).pose(&spec, BOSS).unwrap().hits_box(310.0 + px, 100.0 + py, 5.0, 5.0)
    };
    // a la derecha: 0..400 de largo, +-20 de ancho
    assert!(at(0.0, 0.0, 0.0) && at(0.0, 404.0, 0.0) && !at(0.0, 406.0, 0.0) && !at(0.0, -6.0, 0.0));
    assert!(at(0.0, 200.0, 24.0) && !at(0.0, 200.0, 26.0));
    // hacia arriba y en diagonal
    assert!(at(90.0, 0.0, 404.0) && !at(90.0, 26.0, 200.0) && !at(90.0, 0.0, -6.0));
    assert!(at(45.0, 200.0, 200.0) && !at(45.0, 200.0, 0.0) && !at(45.0, 200.0, 240.0));
}

#[test]
fn aim_is_locked_when_the_warning_starts_and_the_origin_follows_the_boss() {
    let spec = BeamSpec { aim: true, angle: 10.0, oy: 50.0, ..laser() };
    let mut b = Beam::start(&spec, BOSS, (300.0, -500.0));
    assert!((b.angle - (-90.0 + 10.0)).abs() < 1e-3, "{}", b.angle);
    let locked = b.angle;
    b.step(&spec, DT);
    let p = b.pose(&spec, (0.0, 0.0)).unwrap();
    assert_eq!((p.x, p.y, p.angle), (0.0, 50.0, locked), "sigue al jefe con el mismo angulo");
    // anclado a la arena el jefe no importa
    let fixed = BeamSpec { anchor: BeamAnchor::Arena, ox: -200.0, oy: 360.0, angle: -90.0, ..laser() };
    let b = Beam::start(&fixed, BOSS, (0.0, 0.0));
    for boss in [BOSS, (0.0, 0.0)] {
        let p = b.pose(&fixed, boss).unwrap();
        assert_eq!((p.x, p.y, p.angle), (-200.0, 360.0, -90.0));
    }
}

#[test]
fn spec_is_sanitized() {
    let bad = BeamSpec { width: -3.0, repeat_every: 0.1, active_secs: 0.5, at_time: f32::NAN, ..laser() };
    let s = bad.sanitized();
    assert_eq!((s.width, s.at_time, s.repeat_every), (0.0, 0.0, 1.0), "repetir no corta al haz anterior");
    assert_eq!(BeamSpec { repeat_every: -1.0, ..laser() }.sanitized().repeat_every, 0.0, "una sola vez");
}
