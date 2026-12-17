// Ribby & Croaks conectadas al GameState.
use super::*;
use crate::levels::frogs::*;
use core::mem::MaybeUninit;

fn fresh(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_frogs(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn run(s: &mut GameState, frames: usize) {
    let inp = empty_input();
    for _ in 0..frames {
        game_update(s, &inp, 1.0 / 60.0);
    }
}

#[test]
fn frogs_initial_state() {
    let s = fresh(3);
    assert_eq!(s.level_id, LEVEL_FROGS);
    assert_eq!(s.enemy.hp, 1700.0);
    assert!(game_ref(&s).sim.state == State::Main);
}

#[test]
fn player_shot_hurts_the_short_frog_and_not_the_tall_one_in_main() {
    let mut s = fresh(3);
    let sb = short_box(game_ref(&s));
    assert!(circle_hits(&mut s, sb.0, sb.1, 10.0));
    apply_damage(&mut s, 5.0);
    assert_eq!(game_ref(&s).sim.hp, 1695.0);
    assert!(circle_hits(&mut s, 560.0, 200.0, 5.0)); // zona solo de la rana alta
    apply_damage(&mut s, 5.0);
    assert_eq!(game_ref(&s).sim.hp, 1695.0); // la alta no recibe dano en Main
}

#[test]
fn fireball_hits_player_and_pink_one_can_be_parried() {
    let mut s = fresh(5);
    s.x = -300.0;
    s.y = FROGS_GROUND_Y;
    game(&mut s).sim.fireballs[0] = Fireball { alive: true, parry: true, x: -335.0, y: -150.0, vx: -900.0 };
    s.parry_timer = 0.2;
    assert!(try_parry(&mut s, -150.0));
    assert!(!game_ref(&s).sim.fireballs[0].alive);
    assert_eq!(s.parries_count, 1);
    game(&mut s).sim.fireballs[1] = Fireball { alive: true, parry: false, x: -300.0, y: -150.0, vx: -900.0 };
    let hp0 = s.hp;
    run(&mut s, 30);
    assert!(s.hp < hp0 || s.invuln_timer > 0.0);
}

#[test]
fn fan_pushes_player_during_roll_phase() {
    let mut s = fresh(11);
    game(&mut s).sim.damage_short(1700.0 * 0.25);
    s.x = 300.0;
    let mut min_x: f32 = 300.0;
    for _ in 0..(60 * 40) {
        run(&mut s, 1);
        min_x = min_x.min(s.x);
        if s.hp <= 0 {
            break;
        }
    }
    assert!(min_x < 300.0 || s.hp <= 0);
}

#[test]
fn machine_dies_into_knockout() {
    let mut s = fresh(9);
    {
        let g = game(&mut s);
        g.sim.hp = 3.0;
        g.sim.state = State::Morph;
        g.sim.final_form = true;
        g.sim.morphed.active = true;
        g.sim.morphed.damageable = true;
        g.sim.morphed.slots_visible = true;
        g.sim.morphed.mouth_t = 0.2;
        g.sim.short.hidden = true; // las ranas ya se transformaron
        g.sim.tall_hidden = true;
    }
    let b = morph_box();
    assert!(circle_hits(&mut s, b.0, b.1, 10.0));
    apply_damage(&mut s, 5.0);
    assert!(s.level_won);
    assert_eq!(s.enemy.hp, 0.0);
    let m0 = game_ref(&s).sim.morphed;
    assert!(m0.dead);
    assert_eq!(m0.anim, MA_DEATH);
    assert!(!m0.slots_visible);
    assert_eq!(m0.mouth_t, 0.0);
    run(&mut s, 200);
    assert!(game_ref(&s).ko_burst > 0);
    assert!(game_ref(&s).morph_anim_t > 1.0);
}

#[test]
fn full_fight_runs_two_minutes_without_panics() {
    let mut s = fresh(77);
    s.hp = 100;
    run(&mut s, 60 * 120);
    assert!(game_ref(&s).sim.time > 100.0);
}

#[test]
fn player_lands_on_snake_platform_and_rides_it() {
    let mut s = fresh(7);
    let mut b = SlotBullet::default();
    b.alive = true;
    b.kind = MODE_SNAKE;
    b.x = 0.0;
    b.y = FROGS_GROUND_Y + 50.0;
    b.speed = 300.0;
    b.big_t = -1.0;
    game(&mut s).sim.morphed.bullets[0] = b;
    s.x = -500.0;
    run(&mut s, 40); // la bala termina de caer (easeOutBounce 0.45 s)
    s.x = game_ref(&s).sim.morphed.bullets[0].x;
    s.y = FROGS_GROUND_Y + 200.0;
    s.grounded = false;
    s.y_norm = 0.0;
    let hp0 = s.hp;
    // la bala sigue moviendose sola (sin maquina activa); el jugador cae sobre ella
    for _ in 0..40 {
        run(&mut s, 1);
        if s.grounded {
            break;
        }
    }
    assert!(s.grounded);
    run(&mut s, 1); // HandleRaycasts aterriza a menos de 20 px; el Move() siguiente lo pone sobre la tapa
    let top = game_ref(&s).sim.morphed.bullets[0].y + 35.0;
    assert!((s.y - top).abs() < 1.0, "y={} top={}", s.y, top);
    let x0 = s.x;
    run(&mut s, 10);
    assert!(s.x < x0 - 20.0, "la plataforma lo arrastra a la izquierda");
    assert_eq!(s.hp, hp0, "parado sobre la plataforma no recibe dano");
}

#[test]
fn machine_handle_is_reachable_and_bullets_hit_closed_machine_without_damage() {
    let mut s = fresh(9);
    {
        let g = game(&mut s);
        g.sim.state = State::Morph;
        g.sim.final_form = true;
        g.sim.short.hidden = true;
        g.sim.tall_hidden = true;
        g.sim.morphed.active = true;
        g.sim.morphed.handle_enabled = true;
    }
    // con el brazo abajo la palanca queda a poca altura: un parry desde un salto normal la alcanza
    assert!(SWITCH_POS.1 < 100.0);
    s.x = SWITCH_POS.0;
    s.parry_timer = 0.2;
    assert!(try_parry(&mut s, SWITCH_POS.1 - 40.0));
    let hp0 = game_ref(&s).sim.hp;
    let b = morph_box();
    assert!(circle_hits(&mut s, b.0, b.1, 10.0)); // la bala choca con la maquina cerrada...
    apply_damage(&mut s, 5.0);
    assert_eq!(game_ref(&s).sim.hp, hp0); // ...pero no le hace dano
    assert!(!target_damageable(&s));

    // Peashot y EX contra la maquina cerrada: no cargan cartas ni detonan el EX
    s.bullets[0].active = true;
    s.bullets[0].x = b.0;
    s.bullets[0].y = b.1;
    s.bullets[0].vx = 0.0;
    s.bullets[0].vy = 0.0;
    s.ex_bullets[0].active = true;
    s.ex_bullets[0].x = b.0 - 120.0;
    s.ex_bullets[0].y = b.1;
    s.ex_bullets[0].vx = EX_SPEED;
    s.ex_bullets[0].vy = 0.0;
    s.super_meter = 0.0;
    crate::weapons::update_player_bullets(&mut s, 1.0 / 60.0);
    crate::weapons::update_ex_bullets(&mut s, 1.0 / 60.0);
    assert!(!s.bullets[0].active); // peashot choca con el collider
    assert_eq!(s.super_meter, 0.0); // sin DamageReceiver no carga super
    assert_eq!(s.sfx_flags & SFX_EX_HIT, 0); // EX atraviesa sin explotar ni congelarse
    assert_eq!(s.ex_bullets[0].freeze_timer, 0.0);
    assert_eq!(game_ref(&s).sim.hp, hp0);
}

#[test]
fn intro_plays_tall_then_short_and_ends_in_idle() {
    let mut s = fresh(4);
    for _ in 0..60 {
        update_intro(&mut s, 1.0 / 60.0);
    }
    assert_eq!(game_ref(&s).sim.tall.anim, TA_INTRO);
    assert_eq!(game_ref(&s).sim.short.anim, SA_INTRO_INIT);
    for _ in 0..60 * 4 {
        update_intro(&mut s, 1.0 / 60.0);
    }
    let g = game_ref(&s);
    assert_eq!(resolve_short(g.sim.short.anim, g.sim.short.anim_t).0, SA_IDLE);
    assert_eq!(resolve_tall(g.sim.tall.anim, g.sim.tall.anim_t).0, TA_IDLE);
}
