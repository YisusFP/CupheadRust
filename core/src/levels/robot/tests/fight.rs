//! Pelea completa en las tres dificultades y reglas de cada fase.
use super::*;
use crate::levels::robot::hits::{CHEST, HATCH, HEAD, HEART, HELI_BODY, ID_END, INV_CORE};
use crate::levels::robot::inventor::{ATTACK, BLUE, RED};

fn hit(s: &mut GameState, id: u8, dmg: f32) {
    game(s).target = id;
    apply_damage(s, dmg);
}

fn start(difficulty: u8) -> Box<GameState> {
    let mut s = new_fight(difficulty, 7);
    run_until(&mut s, 2.0, "intro", |g| g.frame > INTRO_FRAMES);
    s
}

fn break_parts(s: &mut GameState) {
    for id in [HEAD, CHEST, HATCH] {
        hit(s, id, 9999.0);
    }
    run_until(s, 3.0, "corazon", |g| g.target_box(HEART).is_some());
}

#[test]
fn nothing_is_vulnerable_during_the_intro_and_parts_take_their_own_damage() {
    let mut s = new_fight(DIFF_NORMAL, 1);
    assert!(!vulnerable(&s));
    hit(&mut s, HEAD, 50.0);
    assert_eq!(game_ref(&s).life.hp, 1935.0);
    run_until(&mut s, 2.0, "intro", |g| g.frame > INTRO_FRAMES);
    assert!(vulnerable(&s) && game_ref(&s).target_box(HEART).is_none());
    hit(&mut s, HEAD, 100.0);
    hit(&mut s, HEAD, 100.0);
    // el exceso sobre la vida de la antena no se descuenta del jefe
    assert_eq!(game_ref(&s).life.hp, 1935.0 - 150.0);
    assert!(game_ref(&s).target_box(HEAD).is_none());
}

#[test]
fn full_fight_reaches_knockout_on_every_difficulty() {
    for (diff, total) in [(DIFF_EASY, 1250.0), (DIFF_NORMAL, 1935.0), (DIFF_HARD, 2460.0)] {
        let mut s = start(diff);
        assert_eq!(game_ref(&s).life.max_hp, total);
        for _ in 0..1500 {
            safe_frame(&mut s);
        }
        break_parts(&mut s);
        hit(&mut s, HEART, 9999.0);
        if diff == DIFF_EASY {
            assert!(s.level_won && game_ref(&s).life.dead);
        } else {
            assert_eq!(game_ref(&s).stage, FALLING);
            assert!((game_ref(&s).life.hp - 0.9 * PROPS[diff as usize].total).abs() < 0.01);
            run_until(&mut s, 5.0, "cabeza voladora", |g| g.stage == HELI);
            for _ in 0..600 {
                safe_frame(&mut s);
            }
            let need = 0.1 * PROPS[diff as usize].total;
            let mut done = 0.0;
            while done < need {
                run_until(&mut s, 5.0, "cabeza en pantalla", |g| g.target_box(HELI_BODY).is_some() || g.stage != HELI);
                hit(&mut s, HELI_BODY, 40.0);
                done += 40.0;
            }
            assert_eq!(game_ref(&s).stage, INVENTOR);
            let mut seen = [false; 2];
            run_until(&mut s, 60.0, "gemas azules y rojas", |g| {
                if g.inv.step == ATTACK {
                    seen[g.inv.color as usize] = true;
                }
                seen[BLUE as usize] && seen[RED as usize] && g.inv.blocks.iter().any(|b| b.age != 0)
            });
            while !s.level_won {
                run_until(&mut s, 5.0, "doctor", |g| g.target_box(INV_CORE).is_some());
                hit(&mut s, INV_CORE, 100.0);
            }
        }
        assert!(s.level_won && death_progress(&s) == 1.0);
        // lo que volaba al caer sigue su camino, no sale nada nuevo y se acaba solo (232817: K.O. f5974, ultima gema f6108)
        let live = |g: &RobotState| g.inv.waves.iter().filter(|w| w.age != 0).count();
        let mut left = live(game_ref(&s));
        for _ in 0..460 {
            safe_frame(&mut s);
            let now = live(game_ref(&s));
            assert!(now <= left, "sale una gema tras el K.O.");
            left = now;
        }
        let g = game_ref(&s);
        assert!(g.life.ko_finished() && left == 0);
        assert!((0..ID_END).all(|id| g.target_box(id).is_none() || diff == DIFF_EASY));
    }
}

#[test]
fn long_fight_in_each_phase_stays_in_bounds() {
    let mut s = start(DIFF_HARD);
    for _ in 0..3600 {
        safe_frame(&mut s);
    }
    break_parts(&mut s);
    for _ in 0..1800 {
        safe_frame(&mut s);
    }
    hit(&mut s, HEART, 9999.0);
    run_until(&mut s, 5.0, "cabeza", |g| g.stage == HELI);
    game(&mut s).start_inventor();
    for _ in 0..3600 {
        safe_frame(&mut s);
        let v = view(&s);
        assert!((v.n_pieces as usize) < view::MAX_PIECES && v.heli_y.abs() < 800.0);
    }
}

#[test]
fn idle_plane_gets_hurt_and_the_death_card_shows_progress() {
    let mut s = start(DIFF_NORMAL);
    hit(&mut s, HEAD, 75.0);
    for _ in 0..7200 {
        frame(&mut s, &idle_input());
        if s.hp == 0 {
            break;
        }
    }
    assert_eq!(s.hp, 0);
    assert!(s.death_progress > 0.03 && s.death_progress < 0.5);
}

#[test]
fn pink_orb_can_be_parried_and_loses_its_lasers() {
    let mut s = start(DIFF_NORMAL);
    run_until(&mut s, 12.0, "orbe", |g| g.orbs[0].age > 200);
    let p = &PROPS[1];
    let o = game_ref(&s).orbs[0];
    assert!(o.pink() && o.lasers(p).is_some());
    assert!(game(&mut s).take_parry((o.x, o.y, 10.0)).is_some());
    assert!(!game_ref(&s).orbs[0].pink() && game_ref(&s).orbs[0].lasers(p).is_none());
}

#[test]
fn shooting_from_in_front_damages_the_chest_hatch() {
    let mut s = start(DIFF_NORMAL);
    let mut input = idle_input();
    input.shoot_held = true;
    for _ in 0..600 {
        let g = game(&mut s);
        g.rig.plane.status.health = 3;
        let m = &mut g.rig.plane.motor;
        (m.x, m.y, m.target_x, m.target_y) = (-150.0, -238.0, -150.0, -238.0);
        frame(&mut s, &input);
    }
    let g = game_ref(&s);
    assert!(g.giant.hatch_hp < 150.0, "{}", g.giant.hatch_hp);
}

#[test]
fn ffi_entry_points_init_the_level_and_fill_the_view() {
    let mut s = crate::levels::boss::test_state(1);
    let mut v = view(&new_fight(DIFF_NORMAL, 1));
    assert_eq!(crate::robot_view(&*s, &mut v), 0);
    crate::game_init_robot(&mut *s, 5);
    assert_eq!((s.level_id, s.hp, s.enemy.max_hp), (LEVEL_ROBOT, 3, 1935.0));
    crate::game_set_difficulty(&mut *s, DIFF_HARD);
    assert_eq!(s.enemy.max_hp, 2460.0);
    assert_eq!(crate::robot_view(&*s, &mut v), 1);
    assert_eq!((v.stage, v.head_alive, v.chest_alive, v.hatch_alive), (GIANT, 1, 1, 1));
}

#[test]
fn bomb_blast_grows_and_hurts_until_the_smoke() {
    // `bomb_bot_explode` se ve 37 cuadros (traza 232745: 699 a 735); su collider pasa de 42 a 160 y sigue ahi hasta el 35
    let mut s = start(DIFF_NORMAL);
    let g = game(&mut s);
    g.spawn_bomb(0.0, 0.0, -1.0, 60);
    g.bombs[0].explode();
    assert!(g.touch_player((0.0, 0.0, 10.0, 10.0)));
    assert!(!g.touch_player((120.0, 0.0, 10.0, 10.0)), "al empezar es pequena");
    let mut seen = 0;
    while game_ref(&s).bombs[0].age != 0 {
        safe_frame(&mut s);
        seen += 1;
        let far = game(&mut s).touch_player((140.0, 0.0, 10.0, 10.0));
        let near = game(&mut s).touch_player((0.0, 0.0, 10.0, 10.0));
        assert_eq!((near, seen != 20 || far), (seen < 36, true), "cuadro {seen}");
    }
    assert_eq!(seen, 37);
}

#[test]
fn arms_and_shots_survive_the_fall_of_the_robot() {
    // traza 233027: el corazon cae en 2689 y los brazos aun disparan en 2721, 2762 y 2803 mientras se van
    let mut s = start(DIFF_NORMAL);
    break_parts(&mut s);
    run_until(&mut s, 60.0, "brazos cruzando", |g| g.arms.kind == arms::TWISTY && g.arms.step == 4);
    hit(&mut s, HEART, 9999.0);
    assert_eq!((game_ref(&s).stage, game_ref(&s).arms.step), (FALLING, 5));
    run_until(&mut s, 3.0, "bala durante la caida", |g| g.shots.active().iter().any(|b| b.kind != 0 && b.tag == 2));
    assert_eq!(game_ref(&s).stage, FALLING);
    run_until(&mut s, 5.0, "se van y no vuelven", |g| g.arms.kind == arms::OFF);
    run_until(&mut s, 5.0, "cabeza", |g| g.stage == HELI);
    for _ in 0..600 {
        safe_frame(&mut s);
        assert_eq!(game_ref(&s).arms.kind, arms::OFF);
    }
}

/// Con `WALLOP!` (`INTRO_STATE_SPAWN`) ya corre la pelea y el avion se mueve y dispara: es el cuadro 0 de las trazas, y en
/// `232817` el avion ya sube en f3.
#[test]
fn the_fight_starts_with_the_wallop_card() {
    let mut s = new_fight(DIFF_NORMAL, 3);
    s.intro_state = INTRO_STATE_SPAWN;
    let y = game_ref(&s).rig.plane.motor.y;
    let up = InputState { move_y: 1, shoot_held: true, ..idle_input() };
    for _ in 0..20 {
        begin_frame(&mut s);
        step_plane(&mut s, &up, DT);
        update_intro(&mut s, DT);
        end_frame(&mut s, DT);
    }
    let g = game_ref(&s);
    assert_eq!(g.frame, 20);
    assert!(g.rig.plane.motor.y > y + 20.0 && s.is_shooting && s.bullets.iter().any(|b| b.active));
    // con `READY?` todavia no
    let mut s = new_fight(DIFF_NORMAL, 3);
    s.intro_state = INTRO_STATE_BATTLE;
    step_plane(&mut s, &up, DT);
    update_intro(&mut s, DT);
    assert!(game_ref(&s).frame == 0 && !s.is_shooting);
}
