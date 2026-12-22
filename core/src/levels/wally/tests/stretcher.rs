use super::son::to_son;
use super::*;

fn to_stretcher(s: &mut GameState) {
    to_son(s);
    set_life(s, 0.28);
    frame(s, &idle_input());
    assert_eq!(game_ref(s).state_id(), REVIVAL);
    assert_eq!(game_ref(s).son.st, crate::levels::wally::son::DYING);
    run_until(s, 15.0, "camilla", |s| game_ref(s).form == STRETCHER);
}

#[test]
fn wally_comes_back_on_the_stretcher_after_the_son_leaves() {
    for diff in [DIFF_NORMAL, DIFF_HARD] {
        let mut s = new_fight(diff, 23);
        to_stretcher(&mut s);
        assert_eq!(game_ref(&s).son.st, crate::levels::wally::son::OFF);
        assert!((game_ref(&s).y - crate::levels::wally::stretcher::BED_Y).abs() < 0.5);
        let (mut lo, mut hi) = (1000.0f32, -1000.0f32);
        run_until(&mut s, 30.0, "de lado a lado", |s| {
            (lo, hi) = (lo.min(game_ref(s).x), hi.max(game_ref(s).x));
            hi > 280.0 && lo < -230.0
        });
    }
}

#[test]
fn nurses_throw_pills_that_split_in_two() {
    let mut s = new_fight(DIFF_NORMAL, 29);
    to_stretcher(&mut s);
    run_until(&mut s, 3.0, "pildora", |s| shots(s, Kind::Pill) + shots(s, Kind::PinkPill) > 0);
    run_until(&mut s, 3.0, "mitades", |s| shots(s, Kind::HalfA) == 1 && shots(s, Kind::HalfB) == 1);
}

#[test]
fn a_pink_pill_gives_pink_halves() {
    let mut s = new_fight(DIFF_NORMAL, 29);
    to_stretcher(&mut s);
    game(&mut s).shots.clear();
    game(&mut s).spawn_shot(Kind::PinkPill, 0.0, 149.0, 0.0, 450.0);
    run_until(&mut s, 2.0, "mitades", |s| shots(s, Kind::HalfA) == 1);
    let halves = game_ref(&s).shots.active().iter().filter(|p| p.tag == Kind::HalfA as u8);
    assert!(halves.map(|p| p.kind).all(|k| k == 2));
}

#[test]
fn garbage_rises_to_the_top_and_falls_with_gravity() {
    let mut s = new_fight(DIFF_NORMAL, 31);
    to_stretcher(&mut s);
    game(&mut s).shots.clear();
    game(&mut s).spawn_shot(Kind::Boot, 300.0, -80.0, -160.0, 1020.0);
    let boot = |s: &GameState| game_ref(s).shots.active().iter().find(|p| p.tag == Kind::Boot as u8).copied();
    run_until(&mut s, 2.0, "sube", |s| boot(s).is_some_and(|p| p.vy < 0.0));
    assert!(boot(&s).unwrap().y > 190.0);
    run_until(&mut s, 3.0, "cae", |s| boot(s).is_some_and(|p| p.y < -200.0));
}

#[test]
fn garbage_and_heart_alternate_and_the_heart_is_the_only_target_while_out() {
    for diff in [DIFF_NORMAL, DIFF_HARD] {
        let mut s = new_fight(diff, 37);
        to_stretcher(&mut s);
        let (mut garbage, mut heart) = (false, false);
        run_until(&mut s, 40.0, "basura y corazon", |s| {
            garbage |= [Kind::Apple, Kind::Boot, Kind::Fish, Kind::PinkBoot].iter().any(|&k| shots(s, k) > 0);
            heart |= game_ref(s).heart.on;
            garbage && heart
        });
        run_until(&mut s, 40.0, "corazon", |s| game_ref(s).heart.on && game_ref(s).heart.scale >= 1.0);
        assert!(shots(&s, Kind::Heart) >= 3);
        let g = game_ref(&s);
        let body = (g.x + 60.0, g.y - 50.0);
        let (hx, hy, _) = g.heart_circle();
        assert_eq!(g.boss_boxes().iter().flatten().count(), 1);
        if (body.0 - hx).abs() > 100.0 || (body.1 - hy).abs() > 100.0 {
            assert!(!circle_hits(&mut s, body.0, body.1, 1.0), "el cuerpo no recibe dano");
        }
        let hp = game_ref(&s).life.hp;
        assert!(circle_hits(&mut s, hx, hy, 1.0));
        apply_damage(&mut s, 4.0);
        assert_eq!(game_ref(&s).life.hp, hp - 4.0);
        run_until(&mut s, 10.0, "vuelve", |s| !game_ref(s).heart.on);
    }
}
