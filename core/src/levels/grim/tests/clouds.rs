use super::super::clouds::{N_CLOUDS, PIT_Y};
use super::*;

#[test]
fn the_state_fits_and_the_player_rides_the_first_cloud() {
    assert!(core::mem::size_of::<GrimState>() <= crate::levels::LEVEL_WORDS * 8);
    let mut s = start(DIFF_NORMAL, 7);
    assert_eq!((s.level_id, s.enemy.max_hp), (LEVEL_GRIM, 1700.0));
    let (x0, y0) = (s.x, s.y);
    for _ in 0..90 {
        play(&mut s, &pad(0, 0, false, false));
    }
    assert!(s.grounded && s.hp == 3 && (s.y - y0).abs() < 0.01, "y={} hp={}", s.y, s.hp);
    assert!(s.x < x0 - 30.0, "la nube lo lleva: {x0} -> {}", s.x);
    assert!(game_ref(&s).rider.ride >= 0);
}

#[test]
fn clouds_keep_coming_in_three_bands_and_never_fill_the_pool() {
    for difficulty in 0..3 {
        let mut s = start(difficulty, 11);
        let (mut bands, mut most, mut born) = ([0u32; 3], 0, 0);
        let mut before = [false; N_CLOUDS];
        for _ in 0..3600 {
            float_at(&mut s, 0.0, 100.0);
            play(&mut s, &pad(0, 0, false, false));
            let pool = &game_ref(&s).clouds.pool;
            most = most.max(pool.active().iter().filter(|c| c.alive).count());
            for (i, c) in pool.all().iter().enumerate() {
                if c.alive && !before[i] {
                    born += 1;
                    // alta (posiciones 140..250), media (260..450) y baja (460..630)
                    bands[if c.y > 100.0 {
                        0
                    } else if c.y > -95.0 {
                        1
                    } else {
                        2
                    }] += 1;
                }
                before[i] = c.alive;
            }
        }
        assert!(most < N_CLOUDS && born > 40, "dificultad {difficulty}: {most} a la vez, {born} en total");
        assert!(bands.iter().all(|&n| n > 8), "{bands:?}");
    }
}

#[test]
fn falling_into_the_pit_costs_one_hit_and_launches() {
    let mut s = start(DIFF_NORMAL, 3);
    (s.x, s.y, s.y_norm, s.grounded, s.invuln_timer) = (600.0, PIT_Y - 1.0, 0.5, false, 0.0);
    play(&mut s, &pad(0, 0, false, false));
    assert_eq!(s.hp, 2);
    assert!(s.y_norm < 0.0 && s.y >= PIT_Y - 1.0, "sale disparado hacia arriba: {} {}", s.y, s.y_norm);
}

#[test]
fn drop_through_leaves_the_cloud() {
    let mut s = start(DIFF_NORMAL, 3);
    for _ in 0..10 {
        play(&mut s, &pad(0, 0, false, false));
    }
    assert!(can_drop_through(&s));
    let top = s.y;
    drop_through(&mut s);
    assert!(!s.grounded && !can_drop_through(&s));
    for _ in 0..15 {
        play(&mut s, &pad(0, 0, false, false));
    }
    assert!(s.y < top - 30.0 && !s.grounded, "y={} desde {top}", s.y);
}
