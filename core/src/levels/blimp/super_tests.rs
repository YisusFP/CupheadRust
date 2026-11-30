//! PlaneSuperBomb dentro del nivel de Hilda Berg: pausa del juego durante la intro, cuenta con el juego en
//! marcha y daño de la explosion (38 cada 0.25 s) a la jefa, sin barra (DamageSource.Super).
use super::game::*;
use crate::plane::super_bomb::SuperPhase;
use crate::types::*;

const DT: f32 = 1.0 / 60.0;

fn input(ex: bool) -> InputState {
    InputState {
        move_x: 0,
        move_y: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: false,
        ex_pressed: ex,
    }
}

fn fight() -> GameState {
    let mut state = core::mem::MaybeUninit::<GameState>::uninit();
    crate::game_init_blimp(state.as_mut_ptr(), 0x1234_5678);
    let mut state = unsafe { state.assume_init() };
    state.intro_state = INTRO_STATE_FIGHT;
    state.intro_timer = 0.0;
    preroll_lady(&mut state, (super::LADY_LEAD * 60.0).round() as u32);
    state
}

#[test]
fn super_freezes_the_fight_during_its_intro() {
    let mut s = fight();
    for _ in 0..120 {
        crate::game_update(&mut s, &input(false), DT);
    }
    s.super_meter = SUPER_METER_MAX;
    crate::game_update(&mut s, &input(true), DT);
    assert!(super_paused(&s) && s.super_meter == 0.0);
    let (lx, ly, t) = (game_ref(&s).lady.x, game_ref(&s).lady.y, game_ref(&s).timer);
    let mut n = 1;
    while super_paused(&s) {
        crate::game_update(&mut s, &input(false), DT);
        n += 1;
    }
    assert_eq!(n, 68, "EndIntroAnimation a 1.125 s del clip Start");
    let g = game_ref(&s);
    assert_eq!((g.lady.x, g.lady.y, g.timer), (lx, ly, t), "PauseManager.Pause congela a la jefa");
    assert_eq!(g.plane.sup.phase, SuperPhase::Countdown);
    crate::game_update(&mut s, &input(false), DT);
    assert_ne!((game_ref(&s).lady.x, game_ref(&s).lady.y), (lx, ly), "en la cuenta el juego sigue");
}

#[test]
fn explosion_hits_the_boss_four_times_without_meter() {
    let mut s = fight();
    for _ in 0..120 {
        crate::game_update(&mut s, &input(false), DT);
    }
    s.super_meter = SUPER_METER_MAX;
    crate::game_update(&mut s, &input(true), DT);
    while super_paused(&s) {
        crate::game_update(&mut s, &input(false), DT);
    }
    // Pone el avion junto a la jefa y lo golpea: earlyExplosion en el mismo cuadro.
    let (bx, by, _) = super::hits::boss_circle(game_ref(&s)).expect("collider de la jefa");
    let pl = &mut game(&mut s).plane;
    (pl.motor.x, pl.motor.y, pl.motor.target_x, pl.motor.target_y) = (bx - 150.0, by, bx - 150.0, by);
    assert!(pl.hit());
    assert_eq!(pl.status.health, 3);
    let hp0 = game_ref(&s).hp;
    let meter0 = s.super_meter;
    while game_ref(&s).plane.super_active() {
        crate::game_update(&mut s, &input(false), DT);
    }
    let sup = &game_ref(&s).plane.sup;
    assert_eq!(sup.boss_hits, 4, "collider encendido 0.7917 s: golpes a 0, 0.25, 0.5 y 0.75 s");
    assert_eq!(hp0 - game_ref(&s).hp, 4.0 * crate::plane::super_bomb::DAMAGE);
    assert_eq!(s.super_meter, meter0, "DamageSource.Super no suma barra");
    assert!(!game_ref(&s).plane.paused && !game_ref(&s).plane.weapon_busy());
}
