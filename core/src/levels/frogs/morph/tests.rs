// Pruebas de morph.rs (extraidas sin cambios).
use super::*;

fn tick(m: &mut Morphed, rng: &mut u32, secs: f32, hp: f32) {
    let mut t = 0.0;
    while t < secs {
        m.step(1.0 / 60.0, -300.0, -200.0, rng, hp);
        t += 1.0 / 60.0;
    }
}

#[test]
fn opens_then_shoots_coins_and_enables_handle_after_delay() {
    let mut m = Morphed::new();
    let mut rng = 3;
    m.enable(false, &mut rng);
    let mut seen = false;
    for _ in 0..(60 * 9 / 2) {
        m.step(1.0 / 60.0, -300.0, -200.0, &mut rng, 100.0);
        seen |= m.coins.iter().any(|c| c.alive);
    }
    assert!(seen && !m.handle_enabled);
    tick(&mut m, &mut rng, 1.0, 100.0);
    assert!(m.handle_enabled && m.anim == MA_ARM_DOWN_LOOP);
}

#[test]
fn parry_runs_slots_then_attack_with_bullets_then_loops() {
    let mut m = Morphed::new();
    let mut rng = 8;
    m.enable(false, &mut rng);
    tick(&mut m, &mut rng, 5.5, 100.0);
    m.parry_switch();
    tick(&mut m, &mut rng, 4.0, 100.0);
    assert!(m.slots_visible && m.phase == 4);
    tick(&mut m, &mut rng, 1.0, 100.0);
    assert!(m.damageable && m.phase == 5);
    tick(&mut m, &mut rng, 3.0, 100.0);
    assert!(m.bullets.iter().any(|b| b.alive));
    let first = m.mode;
    assert!(first <= MODE_BISON);
    tick(&mut m, &mut rng, 11.0, 100.0);
    assert!(!m.damageable && m.phase <= 3);
}

#[test]
fn demon_mode_never_ends_and_fires_all_flames() {
    let mut m = Morphed::new();
    let mut rng = 21;
    m.enable(true, &mut rng);
    tick(&mut m, &mut rng, 5.5, 100.0);
    m.parry_switch();
    let mut kinds = [false; 4];
    for _ in 0..(60 * 60) {
        m.step(1.0 / 60.0, -300.0, -200.0, &mut rng, 100.0);
        for b in m.bullets.iter().filter(|b| b.alive) {
            kinds[b.kind as usize] = true;
        }
    }
    assert!(m.phase == 5 && m.damageable);
    assert!(kinds[MODE_SNAKE as usize] && kinds[MODE_TIGER as usize]);
}

#[test]
fn bison_flame_gets_big_when_player_close_and_bullets_leave_screen() {
    let mut b = SlotBullet::spawn(MODE_BISON, 600.0, true);
    for _ in 0..30 {
        b.step(1.0 / 60.0, 0.0);
    }
    assert!(b.flame_on);
    for _ in 0..200 {
        b.step(1.0 / 60.0, 0.0);
    }
    assert!(b.big);
    for _ in 0..400 {
        b.step(1.0 / 60.0, 0.0);
    }
    assert!(!b.alive);
}

#[test]
fn tiger_ball_goes_up_500_and_back() {
    let mut b = SlotBullet::spawn(MODE_TIGER, 478.0, false);
    let mut max: f32 = 0.0;
    for _ in 0..60 {
        b.step(1.0 / 60.0, -9999.0);
        max = max.max(b.ball_off);
    }
    assert!(max > 480.0 && max <= 500.1);
}

#[test]
fn death_stops_the_machine() {
    let mut m = Morphed::new();
    let mut rng = 1;
    m.enable(false, &mut rng);
    tick(&mut m, &mut rng, 1.0, 100.0);
    tick(&mut m, &mut rng, 0.1, 0.0);
    assert!(m.dead && m.anim == MA_DEATH);
}
