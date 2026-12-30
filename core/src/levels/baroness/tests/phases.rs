use super::super::head::Pose;
use super::*;

/// Deja la pelea como tras vencer a los tres minijefes.
fn after_minis(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = start(difficulty, seed);
    let g = game(&mut s);
    g.castle.released = 3;
    g.castle.gate = Gate::Shut;
    g.mini_dealt = g.mini_total;
    s
}

#[test]
fn picks_three_different_minis_and_values_per_difficulty() {
    let mut seen = [false; 6];
    for seed in 1..60u32 {
        for (d, castle_hp) in [(DIFF_EASY, 400.0), (DIFF_NORMAL, 430.0), (DIFF_HARD, 530.0)] {
            let s = start(d, seed);
            let g = game_ref(&s);
            let o = g.castle.order;
            assert!(o[0] != o[1] && o[1] != o[2] && o[0] != o[2], "{o:?}");
            assert!(o.iter().all(|&id| (1..=5).contains(&id)));
            if d == DIFF_EASY {
                assert!(!o.contains(&mini::CUPCAKE), "Simple no trae cupcake");
            }
            o.iter().for_each(|&id| seen[id as usize] = true);
            assert_eq!(g.life.max_hp, castle_hp);
            assert_eq!(s.enemy.max_hp, g.mini_total + castle_hp);
        }
    }
    assert!(seen[1..].iter().all(|&v| v), "{seen:?}");
}

#[test]
fn castle_releases_in_order_starts_beans_and_then_the_baroness() {
    let mut s = start(DIFF_NORMAL, 4);
    let order = game_ref(&s).castle.order;
    secs(&mut s, INTRO_SECS - 0.2);
    assert_eq!(game_ref(&s).boss.id(), 0);
    for (n, id) in order.iter().enumerate() {
        for _ in 0..900 {
            if game_ref(&s).boss.id() != 0 {
                break;
            }
            play(&mut s, 1);
        }
        assert_eq!(game_ref(&s).boss.id(), *id);
        while game_ref(&s).castle.gate != Gate::Shut {
            play(&mut s, 1);
        }
        let g = game_ref(&s);
        assert_eq!(g.beans_spawner.on, n >= 1, "gomitas desde el segundo");
        assert_eq!(g.baroness.active, n >= 2, "se asoma desde el tercero");
        // el waffle solo muere girando
        for _ in 0..900 {
            hit_main(&mut s, 1000.0);
            if game_ref(&s).boss.id() == 0 {
                break;
            }
            play(&mut s, 1);
        }
    }
    assert_eq!(game_ref(&s).stage, Stage::Castle);
    secs(&mut s, 2.0);
    assert_eq!(game_ref(&s).stage, Stage::ChaseIntro);
}

#[test]
fn baroness_shoots_one_bunch_a_hit_hides_her_and_pink_can_be_parried() {
    let mut s = alone(DIFF_NORMAL, mini::GUMBALL, 6);
    let g = game(&mut s);
    let p = g.props();
    g.baroness.start(&p.head);
    let mut popped = false;
    for _ in 0..600 {
        play(&mut s, 1);
        if count(&s, PieceKind::Bunch) == 3 {
            popped = true;
            break;
        }
    }
    assert!(popped, "nunca disparo");
    let before = game_ref(&s).mini_dealt;
    assert!(shoot_at(&mut s, 520.0, 300.0, 4.0), "la cabeza recibe la bala");
    assert!(game_ref(&s).baroness.flash > 0.0);
    assert_eq!(game_ref(&s).mini_dealt, before, "no quita vida");
    secs(&mut s, 0.4);
    let pink = view(&s).pieces().iter().find(|p| p.pink).copied().expect("bola rosa");
    assert!(parry_at(&mut s, pink.x, pink.y));
    assert_eq!(count(&s, PieceKind::Bunch), 2);
    let green = game_ref(&s).shots.active().iter().position(|p| p.tag == 0 && p.kind != 0).unwrap();
    let b = shots::shape(&game_ref(&s).shots[green]).unwrap();
    assert!(hurts_at(&mut s, b.x, b.y));
    assert!(shoot_at(&mut s, b.x, b.y, 4.0), "las bolas se rompen");
    assert_eq!(count(&s, PieceKind::Bunch), 1);
    secs(&mut s, 8.0);
    assert_ne!(game_ref(&s).baroness.pose, Pose::Ready);
}

#[test]
fn jellybeans_run_left_and_the_pink_ones_can_be_parried() {
    let mut s = alone(DIFF_HARD, mini::CANDY, 8);
    game(&mut s).beans_spawner.on = true;
    let (mut pink, mut green) = (false, false);
    for _ in 0..2400 {
        play(&mut s, 1);
        let beans: Vec<Bean> = game_ref(&s).beans.active().iter().filter(|b| b.alive && b.t > 1.0).copied().collect();
        for b in beans {
            let at = b.shape();
            assert_eq!(b.y, -188.0);
            if b.pink && !pink {
                pink = parry_at(&mut s, at.x, at.y);
            } else if !b.pink && !green {
                (s.x, s.parry_timer) = (at.x, 0.1);
                green = hurts_at(&mut s, at.x, at.y);
            }
        }
        if pink && green {
            break;
        }
    }
    assert!(pink && green);
    let at = game_ref(&s).beans.active().iter().position(|b| b.alive).unwrap_or(0);
    game(&mut s).beans[at] = Bean { alive: true, hp: 7.0, x: 0.0, y: -188.0, ..Bean::default() };
    assert!(shoot_at(&mut s, -55.6, -234.0, 7.0));
    assert!(game_ref(&s).beans[at].alive, "con 0 sigue");
    assert!(shoot_at(&mut s, -55.6, -234.0, 1.0));
    assert!(!game_ref(&s).beans[at].alive);
}

#[test]
fn simple_ends_with_the_baroness_on_top() {
    let mut s = after_minis(DIFF_EASY, 2);
    secs(&mut s, 3.0);
    assert_eq!(game_ref(&s).stage, Stage::LastStand);
    assert!(game_ref(&s).baroness.hittable());
    assert!(count(&s, PieceKind::Bunch) > 0);
    assert!(shoot_at(&mut s, 520.0, 300.0, 100.0));
    assert_eq!(game_ref(&s).life.hp, 300.0);
    assert!(shoot_at(&mut s, 520.0, 300.0, 300.0));
    assert!(s.level_won);
    assert_eq!(death_progress(&s), 1.0);
    let left =
        view(&s).pieces().iter().find(|p| p.kind == PieceKind::Bunch).copied().expect("las bolas siguen volando");
    assert!(!hurts_at(&mut s, left.x, left.y), "pero ya no lastiman");
}

#[test]
fn chase_drags_the_player_rolls_peppermint_and_tosses_heads() {
    for d in [DIFF_NORMAL, DIFF_HARD] {
        let mut s = after_minis(d, 12);
        secs(&mut s, chase::INTRO_SECS + 0.1);
        assert_eq!(game_ref(&s).stage, Stage::Chase);
        // el suelo corre a 190 px/s y se detiene un momento en cada paso de los brazos
        let mut still = 0;
        for _ in 0..115 {
            s.x = -400.0;
            play(&mut s, 1);
            let dx = s.x + 400.0;
            assert!(dx == 0.0 || (dx - 190.0 * DT).abs() < 0.01, "{dx}");
            still += (dx == 0.0) as i32;
        }
        assert_eq!(still, 20, "10 cuadros parado en cada una de las dos vueltas");
        assert!(hurts_at(&mut s, 500.0, -200.0), "el frente del castillo lastima");
        let (mut mint, mut head, mut most) = (false, false, 0);
        for _ in 0..1200 {
            play(&mut s, 1);
            if let Some(b) = game_ref(&s).chase.mint()
                && !mint
                && b.x < 200.0
            {
                s.super_meter = 0.0;
                assert!(parry_at(&mut s, b.x, b.y));
                assert_eq!(s.super_meter, EX_COST * 0.25);
                assert!(game_ref(&s).chase.mint().is_some(), "la menta sigue");
                assert!(!parry_at(&mut s, b.x, b.y), "0.4 s de espera");
                mint = true;
            }
            most = most.max(count(&s, PieceKind::TossedHead));
            head |= most > 0;
        }
        assert!(mint && head, "{mint} {head}");
        assert!(shoot_at(&mut s, 436.0, 168.0, 10.0));
        assert_eq!(game_ref(&s).life.hp, game_ref(&s).life.max_hp - 10.0);
    }
}

#[test]
fn rider_stays_on_the_moving_platform() {
    let mut s = start(DIFF_NORMAL, 13);
    let p = game_ref(&s).platform;
    (s.x, s.y, s.grounded, s.y_norm) = (p.x, p.top_y() + 40.0, false, 0.0);
    let (mut lo, mut hi) = (f32::MAX, f32::MIN);
    for _ in 0..400 {
        play(&mut s, 1);
        let p = game_ref(&s).platform;
        (lo, hi) = (lo.min(p.x), hi.max(p.x));
    }
    let p = game_ref(&s).platform;
    assert!(s.grounded && (s.y - p.top_y()).abs() < 1.0, "{} {}", s.y, p.top_y());
    assert!((s.x - p.x).abs() <= rides::HALF_W + 25.01, "viaja con ella: {} {}", s.x, p.x);
    assert_eq!((lo, hi), (rides::LEFT_END, rides::RIGHT_END));
    assert!(can_drop_through(&s));
    drop_through(&mut s);
    secs(&mut s, 1.5);
    assert_eq!(s.y, FLOOR);
}
