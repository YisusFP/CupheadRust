use super::*;

/// Lleva la pelea hasta que el hijo esta volando.
pub fn to_son(s: &mut GameState) {
    let at = game_ref(s).props().states.iter().find(|st| st.1 == HOUSE_DEATH).unwrap().0;
    set_life(s, at - 0.001);
    run_until(s, 10.0, "hijo", |s| game_ref(s).son.fighting());
}

#[test]
fn the_house_dies_in_place_without_taking_damage_and_releases_the_son() {
    let mut s = new_fight(DIFF_NORMAL, 11);
    set_life(&mut s, 0.519);
    frame(&mut s, &idle_input());
    let g = game_ref(&s);
    assert_eq!((g.state_id(), g.form), (HOUSE_DEATH, FALLING));
    assert!(g.boss_boxes().iter().all(Option::is_none));
    let hp = g.life.hp;
    apply_damage(&mut s, 100.0);
    assert_eq!(game_ref(&s).life.hp, hp);
    to_son(&mut s);
    run_until(&mut s, 1.0, "restos de la casa", |s| game_ref(s).form == GONE);
    assert!(target_damageable_at_son(&mut s));
    assert!(game_ref(&s).life.hp < hp);
}

fn target_damageable_at_son(s: &mut GameState) -> bool {
    let (x, y) = (game_ref(s).son.x - 20.0, game_ref(s).son.y - 22.0);
    let hit = circle_hits(s, x, y, 2.0) && target_damageable(s);
    apply_damage(s, 4.0);
    hit
}

#[test]
fn son_spins_spiked_eggs_and_shoots_a_pink_laser() {
    for (diff, eggs) in [(DIFF_EASY, 4), (DIFF_NORMAL, 5), (DIFF_HARD, 6)] {
        let mut s = new_fight(diff, 13);
        to_son(&mut s);
        run_until(&mut s, 3.0, "huevos", |s| game_ref(s).son.t > 1.8);
        assert_eq!(game_ref(&s).son_eggs().iter().flatten().count(), eggs);
        run_until(&mut s, 12.0, "laser", |s| shots(s, Kind::SonLaser) == 1);
        let p = *game_ref(&s).shots.active().iter().find(|p| p.tag == Kind::SonLaser as u8).unwrap();
        assert_eq!(p.kind, 2, "rosa");
        let speed = game_ref(&s).props().son.shot_speed;
        assert!((p.vx * p.vx + p.vy * p.vy - speed * speed).abs() < 100.0);
    }
}

#[test]
fn son_stays_on_screen_and_crosses_both_ways() {
    let mut s = new_fight(DIFF_HARD, 17);
    to_son(&mut s);
    let (mut left, mut right) = (false, false);
    run_until(&mut s, 12.0, "cruza", |s| {
        let son = &game_ref(s).son;
        assert!(son.x.abs() <= 640.0 && son.y >= -231.0 && son.y <= 261.0);
        left |= son.x < -200.0;
        right |= left && son.x > 450.0;
        right
    });
}

#[test]
fn simple_ends_by_taking_down_the_son() {
    let mut s = new_fight(DIFF_EASY, 19);
    to_son(&mut s);
    set_life(&mut s, 0.001);
    let (x, y) = (game_ref(&s).son.x - 20.0, game_ref(&s).son.y - 22.0);
    assert!(circle_hits(&mut s, x, y, 2.0));
    apply_damage(&mut s, 50.0);
    assert!(s.level_won && !s.enemy.alive);
    assert!(s.sfx_flags & SFX_KNOCKOUT != 0);
    assert_eq!(game_ref(&s).son.st, crate::levels::wally::son::DYING);
    for _ in 0..400 {
        frame(&mut s, &idle_input());
    }
    assert_eq!(game_ref(&s).form, GONE, "no hay BirdRevival");
    assert_eq!(game_ref(&s).shots.used(), 0);
    assert_eq!(death_progress(&s), 1.0);
}
