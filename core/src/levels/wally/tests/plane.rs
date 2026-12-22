use super::*;

fn place(s: &mut GameState, x: f32, y: f32) {
    let m = &mut game(s).rig.plane.motor;
    (m.x, m.y, m.target_x, m.target_y) = (x, y, x, y);
    (s.x, s.y) = (x, y);
}

#[test]
fn an_enemy_shot_costs_one_life_and_dies() {
    let mut s = new_fight(DIFF_NORMAL, 41);
    let (x, y, ..) = game_ref(&s).rig.plane.hurtbox();
    game(&mut s).spawn_shot(Kind::Shell, x, y, 0.0, 0.0);
    frame(&mut s, &idle_input());
    assert_eq!((s.hp, shots(&s, Kind::Shell)), (2, 0));
    assert!(s.invuln_timer >= 0.0 && game_ref(&s).rig.plane.invulnerable());
}

#[test]
fn pink_objects_are_parried_with_jump() {
    let mut s = new_fight(DIFF_NORMAL, 43);
    let (x, y, ..) = game_ref(&s).rig.plane.hurtbox();
    game(&mut s).spawn_shot(Kind::SonLaser, x + 60.0, y, 0.0, 0.0);
    frame(&mut s, &InputState { jump_pressed: true, ..idle_input() });
    for _ in 0..3 {
        frame(&mut s, &idle_input());
    }
    assert_eq!((s.parries_count, s.hp, shots(&s, Kind::SonLaser)), (1, 3, 0));
    assert!(s.super_meter >= EX_COST);
}

#[test]
fn a_pink_bird_can_be_parried_but_a_plain_shot_cannot() {
    let mut s = new_fight(DIFF_NORMAL, 43);
    let (x, y, ..) = game_ref(&s).rig.plane.hurtbox();
    game(&mut s).spawn_shot(Kind::Boot, x + 80.0, y, 0.0, 0.0);
    assert!(!try_parry(&mut s, 0.0), "sin ventana");
    frame(&mut s, &InputState { jump_pressed: true, ..idle_input() });
    assert_eq!(s.parries_count, 0);
}

#[test]
fn holding_fire_wears_the_boss_down() {
    let mut s = new_fight(DIFF_NORMAL, 47);
    let shoot = InputState { shoot_held: true, ..idle_input() };
    let hp = game_ref(&s).life.hp;
    for _ in 0..180 {
        game(&mut s).rig.plane.status.health = 3;
        game(&mut s).shots.clear();
        let y = game_ref(&s).y - 50.0;
        place(&mut s, -100.0, y);
        frame(&mut s, &shoot);
    }
    assert!(game_ref(&s).life.hp < hp - 50.0);
    assert!(s.super_meter > 0.0);
}

#[test]
fn the_plane_can_lose_and_reports_progress() {
    let mut s = new_fight(DIFF_HARD, 53);
    set_life(&mut s, 0.9);
    for _ in 0..1200 {
        if s.hp == 0 {
            break;
        }
        let (x, y, ..) = game_ref(&s).rig.plane.hurtbox();
        game(&mut s).spawn_shot(Kind::Shell, x, y, 0.0, 0.0);
        frame(&mut s, &idle_input());
    }
    assert_eq!(s.hp, 0);
    assert!(!s.level_won && s.death_progress > 0.05);
    assert!(s.sfx_flags & SFX_PLAYER_DEATH != 0);
}
