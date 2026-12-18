use super::*;

const DT: f32 = 1.0 / 60.0;

#[test]
fn spread_crea_cinco_balas_con_constantes_del_csharp() {
    let mut p = ShotPool::new();
    spread::fire_basic(&mut p, 0.0, 0.0, 0.0);
    let act: Vec<&Shot> = p.shots.iter().filter(|s| s.active).collect();
    assert_eq!(act.len(), 5);
    assert!((act[0].vx.hypot(act[0].vy) - 1125.0).abs() < 0.5);
    assert_eq!(act[0].destroy_distance, 355.0);
    assert!(act[2].large && (act[2].vx.hypot(act[2].vy) - 1687.5).abs() < 0.5);
    assert_eq!(act[2].destroy_distance, 335.0);
    assert_eq!(act[4].destroy_distance, 375.0);
    assert!(!act[0].large && !act[1].large && act[2].large && act[3].large && act[4].large);
    assert!(act[0].vy > 0.0 && act[1].vy < 0.0);
}

#[test]
fn spread_muere_al_pasar_su_distancia() {
    let mut p = ShotPool::new();
    spread::fire_basic(&mut p, 0.0, 0.0, 0.0);
    // central: 37.5 px/cuadro, 375 px -> llega en 10 movimientos; muere en el chequeo siguiente
    for _ in 0..10 {
        p.update(DT);
    }
    assert!(p.shots[4].active);
    p.update(DT);
    assert!(!p.shots[4].active);
}

#[test]
fn spread_expiration_keeps_pose_across_mask_boundary() {
    let mut p = ShotPool::new();
    spread::fire_basic(&mut p, 0.0, 0.0, 0.0);
    let center = p.shots[4];
    p.shots.fill(Shot::default());
    for i in [0, 31, 32, 63] {
        p.shots[i] = center;
    }
    for _ in 0..10 {
        assert_eq!(p.update(DT), [0, 0]);
    }
    assert_eq!(p.update(DT), [0x80000001, 0x80000001]);
    for i in [0, 31, 32, 63] {
        assert!(!p.shots[i].active);
        assert!((p.shots[i].x - spread::DISTANCE).abs() < 0.001);
    }
    assert_eq!(p.update(DT), [0, 0]);
}

#[test]
fn fire_timer_espera_rapid_fire_rate() {
    let mut t = FireTimer::new();
    assert!(t.step(WeaponId::Spread, true, false, DT));
    let mut frames = 0;
    while !t.step(WeaponId::Spread, true, false, DT) {
        frames += 1;
    }
    assert_eq!(frames, 8); // 0.13 s a 60 Hz
    assert!(!FireTimer::new().step(WeaponId::Spread, true, true, DT));
}

#[test]
fn chaser_gira_hacia_el_objetivo() {
    let mut seed = [1u32, 2, 3, 4];
    let tg = [(0i8, 0.0, 600.0)];
    let mut s = homing::fire_basic(0.0, 0.0, 0.0, &tg, &mut seed);
    assert_eq!(s.target, 0);
    assert!(s.speed >= 900.0 && s.speed <= 1100.0);
    for _ in 0..60 {
        homing::update(&mut s, &tg, DT);
    }
    assert!(s.rotation > 60.0);
}

#[test]
fn lobber_angulos_y_rebotes() {
    assert_eq!(bouncer::adjusted_angle(0.0), 22.5);
    assert_eq!(bouncer::adjusted_angle(180.0), 157.5);
    assert_eq!(bouncer::adjusted_angle(315.0), 325.0);
    let mut s = bouncer::fire_basic(0.0, 0.0, 0.0);
    let mut max_b = 0;
    for _ in 0..600 {
        bouncer::update(&mut s, -50.0, DT);
        if s.active {
            max_b = s.bounces;
        } else {
            break;
        }
    }
    assert!(!s.active);
    assert!(max_b <= bouncer::NUM_BOUNCES);
}

#[test]
fn charge_carga_completa_tras_un_segundo() {
    let mut c = charge::ChargeState::new();
    let mut frames = 0;
    while frames < 61 {
        assert_eq!(c.step(true, false, DT), None);
        frames += 1;
    }
    assert_eq!(c.step(false, false, DT), Some(true));
    let mut c = charge::ChargeState::new();
    for _ in 0..10 {
        c.step(true, false, DT);
    }
    assert_eq!(c.step(false, false, DT), Some(false));
}

#[test]
fn roundabout_va_y_regresa() {
    let mut idx = 3;
    let mut s = boomerang::fire_basic(0.0, 0.0, 0.0, 1.0, &mut idx);
    assert_eq!(idx, 0);
    let mut max_x = 0.0f32;
    for _ in 0..120 {
        boomerang::update(&mut s, DT);
        max_x = max_x.max(s.x);
    }
    assert!((max_x - 550.0).abs() < 1.0);
    assert_eq!(s.stage, 2);
    assert!(s.x < 0.0 && (s.y - 100.0).abs() < 0.01);
}
