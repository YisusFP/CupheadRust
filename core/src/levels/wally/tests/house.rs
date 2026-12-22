use super::*;

#[test]
fn init_uses_the_unity_values_of_each_difficulty() {
    for (diff, hp, states) in [(DIFF_EASY, 2000.0, 4), (DIFF_NORMAL, 2400.0, 5), (DIFF_HARD, 2800.0, 4)] {
        let s = new_fight(diff, 1);
        assert_eq!(s.level_id, LEVEL_WALLY);
        assert_eq!((s.hp, s.enemy.hp, s.enemy.phase), (3, hp, 0));
        assert_eq!(game_ref(&s).props().states.len(), states);
        assert_eq!((s.x, s.y), PLANE_START);
        assert!(s.enemy.alive);
    }
}

#[test]
fn every_text_list_parses() {
    for p in &PROPS {
        for eggs in &p.eggs {
            for line in eggs.lines.iter().chain(p.feathers.lines) {
                let mut out = [(0u8, 0.0f32); 12];
                let n = parse_kv(line, &mut out);
                assert!(n > 0 && out[..n].iter().all(|e| matches!(e.0, b'P' | b'D') && e.1 > 0.0), "{line}");
            }
        }
        assert!(p.states.windows(2).all(|w| w[0].0 > w[1].0 && w[0].1 < w[1].1));
        for (_, id) in p.states {
            assert_eq!(p.patterns[*id].is_empty(), *id == HOUSE_DEATH || p.patterns[*id].is_empty());
        }
    }
}

#[test]
fn eggs_fly_left_and_break_into_shells_by_difficulty() {
    for (diff, shells) in [(DIFF_EASY, 2), (DIFF_NORMAL, 3), (DIFF_HARD, 5)] {
        let mut s = new_fight(diff, 3);
        // la primera casilla de las listas es siempre huevos o laseres: se fuerza el huevo
        game(&mut s).pattern = (game_ref(&s).props().patterns[MAIN].len() - 1) as u8;
        run_until(&mut s, 12.0, "huevo", |s| shots(s, Kind::Egg) > 0);
        assert_eq!(game_ref(&s).house.act, SPITTING);
        let egg = *game_ref(&s).shots.active().iter().find(|p| p.tag == Kind::Egg as u8 && p.kind != 0).unwrap();
        assert!(egg.vx < 0.0 && egg.vy == 0.0);
        assert_eq!(egg.vx, -game_ref(&s).props().feathers.speed);
        game(&mut s).shots.clear();
        game(&mut s).spawn_shot(Kind::Egg, -639.0, 250.0, -500.0, 0.0);
        frame(&mut s, &idle_input());
        assert_eq!(shots(&s, Kind::Egg), 0);
        assert_eq!(shots(&s, Kind::Shell), shells);
    }
}

#[test]
fn lasers_are_a_three_way_fan_and_the_bird_stops_floating() {
    let mut s = new_fight(DIFF_NORMAL, 5);
    game(&mut s).pattern = 0; // la siguiente es la casilla 1: laseres
    run_until(&mut s, 8.0, "laser", |s| game_ref(s).house.act == LASER);
    let y = game_ref(&s).y;
    run_until(&mut s, 2.0, "disparo", |s| shots(s, Kind::Laser) == 3);
    assert_eq!(game_ref(&s).y, y);
    let v: std::vec::Vec<(f32, f32)> =
        game_ref(&s).shots.active().iter().filter(|p| p.tag == Kind::Laser as u8).map(|p| (p.vx, p.vy)).collect();
    assert!(v.iter().all(|v| v.0 < 0.0));
    assert!(v[0].1 > 0.0 && v[1].1 == 0.0 && v[2].1 < 0.0, "{v:?}");
    run_until(&mut s, 4.0, "vuelve", |s| game_ref(s).house.act == IDLE || game_ref(s).house.act == SPITTING);
}

#[test]
fn the_whistle_leads_to_full_circles_of_feathers() {
    for (diff, at, count) in [(DIFF_EASY, 0.49, 8), (DIFF_NORMAL, 0.74, 9), (DIFF_HARD, 0.74, 10)] {
        let mut s = new_fight(diff, 7);
        set_life(&mut s, at);
        frame(&mut s, &idle_input());
        assert_eq!(game_ref(&s).state_id(), WHISTLE);
        assert_eq!(game_ref(&s).house.act, WHISTLING);
        run_until(&mut s, 6.0, "plumas", |s| shots(s, Kind::Feather) > 0);
        assert_eq!(game_ref(&s).house.act, FEATHERING);
        assert_eq!(shots(&s, Kind::Feather), count);
        let speed = game_ref(&s).props().feathers.speed;
        for p in game_ref(&s).shots.active().iter().filter(|p| p.tag == Kind::Feather as u8) {
            assert!((p.vx * p.vx + p.vy * p.vy - speed * speed).abs() < 100.0);
        }
        run_until(&mut s, 20.0, "termina", |s| game_ref(s).house.act == IDLE);
    }
}

#[test]
fn flocks_cross_and_the_last_bird_is_pink() {
    for (diff, at, n) in [(DIFF_EASY, 0.84, 3), (DIFF_NORMAL, 0.89, 4), (DIFF_HARD, 0.99, 4)] {
        let mut s = new_fight(diff, 9);
        set_life(&mut s, at);
        run_until(&mut s, 10.0, "tanda", |s| game_ref(s).birds.active().iter().filter(|b| b.alive).count() == n);
        let birds = game_ref(&s).birds.active();
        assert_eq!(birds.iter().filter(|b| b.tag == flock::PINK).count(), 1);
        assert_eq!(birds[n - 1].tag, flock::PINK);
        assert!(birds[0].x < birds[n - 1].x, "van hacia la izquierda");
        run_until(&mut s, 12.0, "salen", |s| !game_ref(s).birds.all()[0].alive || game_ref(s).birds.all()[0].x > 0.0);
    }
}

#[test]
fn a_bird_dies_after_two_peashots_without_touching_boss_life() {
    let mut s = new_fight(DIFF_NORMAL, 9);
    set_life(&mut s, 0.89);
    run_until(&mut s, 10.0, "pajarito", |s| game_ref(s).birds.active().iter().any(|b| b.alive && b.x < 500.0));
    let hp = game_ref(&s).life.hp;
    let b = *game_ref(&s).birds.active().iter().find(|b| b.alive).unwrap();
    for _ in 0..2 {
        assert!(circle_hits(&mut s, flock::center(&b).0, flock::center(&b).1, 1.0));
        assert!(game_ref(&s).target > 0 && target_damageable(&s));
        apply_damage(&mut s, 4.0);
    }
    assert!(!game_ref(&s).birds.all()[game_ref(&s).target as usize - 1].alive);
    assert_eq!(game_ref(&s).life.hp, hp);
}
