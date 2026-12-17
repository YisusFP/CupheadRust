// Pruebas de morph.rs (extraidas sin cambios).
use super::*;

#[test]
fn handle_does_not_defer_mouth_event_until_after_slots() {
    let mut m = Morphed::new();
    let mut rng = 3;
    m.enable(false, &mut rng, crate::types::DIFF_NORMAL);
    m.phase = 3;
    m.handle_enabled = true;
    m.trigger_arm = true;
    m.coin_delay = 10.0;
    tick(&mut m, &mut rng, 0.15, 100.0);
    assert_eq!(m.phase, 4);
    assert_eq!(m.coins.iter().filter(|c| c.alive).count(), 1);
    assert!(m.shot_pending < 0.0);
}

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
    m.enable(false, &mut rng, crate::types::DIFF_NORMAL);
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
    m.enable(false, &mut rng, crate::types::DIFF_NORMAL);
    tick(&mut m, &mut rng, 5.5, 100.0);
    m.parry_switch();
    tick(&mut m, &mut rng, 4.0, 100.0);
    assert!(m.slots_visible && m.phase == 4 && !m.damageable);
    for _ in 0..60 {
        m.step(1.0 / 60.0, -300.0, -200.0, &mut rng, 100.0);
        if m.phase == 5 {
            break;
        }
    }
    assert!(m.damageable && m.slots_visible && m.anim == MA_ATTACK);
    tick(&mut m, &mut rng, 0.25, 100.0);
    assert!(m.slots_visible);
    tick(&mut m, &mut rng, 0.1, 100.0);
    assert!(!m.slots_visible);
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
    m.enable(true, &mut rng, crate::types::DIFF_NORMAL);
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
    m.enable(false, &mut rng, crate::types::DIFF_NORMAL);
    tick(&mut m, &mut rng, 1.0, 100.0);
    tick(&mut m, &mut rng, 0.1, 0.0);
    assert!(m.dead && m.anim == MA_DEATH);
}

/// snake_cr cuadro a cuadro: cuadros entre plataformas y velocidad de cada una.
fn snake_run(diff: u8) -> (Vec<u32>, Vec<f32>) {
    let mut m = Morphed::new();
    let mut rng = 1;
    m.enable(false, &mut rng, diff);
    m.mode = MODE_SNAKE;
    (m.atk_t, m.atk_val, m.atk_bd, m.atk_delay) = (0.0, 0.0, 1000.0, 0.0);
    let (mut frames, mut speeds, mut last) = (Vec::new(), Vec::new(), 0u32);
    for f in 0..700u32 {
        let before = m.bullets.iter().filter(|b| b.alive).count();
        if m.attack_step(crate::levels::frogs::sched::UNITY_DT, &mut rng) {
            break;
        }
        if m.bullets.iter().filter(|b| b.alive).count() > before {
            frames.push(f - last);
            last = f;
            speeds.push(m.atk_speed);
        }
        m.step_projectiles(crate::levels::frogs::sched::UNITY_DT, -300.0);
    }
    (frames[1..].to_vec(), speeds)
}

#[test]
fn snake_gap_tightens_like_steam() {
    // Steam 232809 (Normal): plataformas en 5228, 5264, 5298, 5331, 5364, 5396, 5427, 5457, 5486, 5514
    // a 600, 617.5, 634.5 ... 742.5 px/s (snakeSpeed 600-900, snakeDelay 0.6-0.3 en snakeDuration = 10 s).
    let (gaps, sp) = snake_run(crate::types::DIFF_NORMAL);
    assert_eq!(gaps[..9], [36, 34, 33, 33, 32, 31, 30, 29, 28]);
    for (a, b) in sp.iter().zip([600.0, 617.5, 634.5, 651.0, 667.5, 683.5, 699.0, 714.0, 728.5, 742.5]) {
        assert!((a - b).abs() < 0.06, "{sp:?}");
    }
    assert_eq!(sp.len(), 23); // 10 s de snake_cr
    // Steam 002504 (Experto): 4648, 4689, 4728, 4766, 4802, 4837, 4871, 4903, 4934, 4964, ... 5247 (22 en total
    // hasta 5247), de 700 a 1148.5 px/s.
    let (gaps, sp) = snake_run(crate::types::DIFF_HARD);
    assert_eq!(gaps[..21], [41, 39, 38, 36, 35, 34, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 19]);
    assert!((sp[0] - 700.0).abs() < 0.01 && (sp[21] - 1148.5).abs() < 0.1, "{sp:?}");
    // el hueco en px (velocidad x tiempo entre salidas) empieza ancho y se cierra: 478 -> ~360 en Experto
    let px: Vec<f32> = gaps.iter().zip(&sp).map(|(&g, &v)| g as f32 / 60.0 * v).collect();
    assert!(px[0] > 470.0 && px[20] < 365.0, "{px:?}");
}
