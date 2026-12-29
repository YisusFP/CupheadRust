//! Reglas de los Super Arts II (PlayerSuperInvincible.cs) y III (PlayerSuperGhost.cs) que no dependen de una traza. Lo
//! grabado en Steam se compara en golden_supers.rs.
use super::*;
use crate::weapons::loadout::{super_world_paused, ws_ref};

const DT: f32 = 1.0 / 60.0;

fn press() -> InputState {
    InputState { ex_pressed: true, ..empty_input() }
}

fn with_super(art: u8) -> GameState {
    let mut s = fresh_state(1);
    game_set_super(&mut s, art);
    s.super_meter = SUPER_METER_MAX;
    (s.x, s.y, s.grounded) = (-300.0, GROUND_Y, true);
    s
}

fn run(s: &mut GameState, input: &InputState, frames: u32) {
    for _ in 0..frames {
        game_update(s, input, DT);
    }
}

/// Pulsa el super y corre la pausa. Devuelve los cuadros que Steam deja sin filas.
fn cast(s: &mut GameState) -> u32 {
    game_update(s, &press(), DT);
    assert!(super_world_paused(s));
    let mut frames = 0;
    while super_world_paused(s) {
        run(s, &empty_input(), 1);
        frames += 1;
    }
    frames
}

/// Deja al jugador lejos de todo y sin jefe que lo toque.
fn alone(s: &mut GameState) {
    s.invuln_timer = 100.0;
}

#[test]
fn intro_freezes_the_world_and_ends_in_a_hop() {
    for (art, frames, hop, meter) in
        [(SUPER_INVINCIBLE, 79, SUPER_INVINCIBLE_KNOCK_UP, 49.8), (SUPER_GHOST, 157, SUPER_KNOCK_UP, 0.0)]
    {
        let mut s = with_super(art);
        let t = s.fight_time;
        game_update(&mut s, &InputState { move_x: 1, ..press() }, DT);
        assert!(s.x > -300.0, "el cuadro de la pulsacion aun se mueve");
        let (x, clock) = (s.x, s.fight_time);
        assert!(clock - t < 1.5 * DT);
        let mut n = 0;
        while super_world_paused(&s) {
            run(&mut s, &InputState { move_x: 1, ..press() }, 1);
            n += 1;
        }
        assert_eq!(n, frames);
        assert_eq!((s.x, s.fight_time), (x, clock));
        assert_eq!((s.y_norm, s.grounded), (hop, false));
        assert!((s.super_meter - meter).abs() < 0.05, "barra {}", s.super_meter);
        // las pulsaciones de la pausa se pierden
        run(&mut s, &empty_input(), 1);
        assert!(s.ex_timer <= 0.0 && s.y > GROUND_Y);
    }
}

#[test]
fn super_needs_a_full_meter_and_waits_for_the_dash() {
    let mut s = with_super(SUPER_GHOST);
    s.super_meter = SUPER_METER_MAX - 0.1;
    run(&mut s, &press(), 2);
    assert!(s.ex_timer > 0.0 && !super_world_paused(&s), "sin la barra llena es un EX");

    let mut s = with_super(SUPER_GHOST);
    run(&mut s, &InputState { dash_pressed: true, ..empty_input() }, 1);
    while s.dash_timer > 4.0 * DT {
        run(&mut s, &empty_input(), 1);
    }
    run(&mut s, &press(), 1);
    assert!(s.dash_timer > 0.0 && !super_world_paused(&s));
    run(&mut s, &empty_input(), 5);
    assert!(super_world_paused(&s), "BufferInputs guarda la pulsacion hasta que acaba el dash");
}

#[test]
fn invincible_ignores_hits_meter_and_ex() {
    let mut s = with_super(SUPER_INVINCIBLE);
    cast(&mut s);
    assert_eq!(s.super_used, 5);
    crate::combat::apply_player_hit(&mut s, 1);
    assert_eq!((s.hp, s.hit_stun_timer, s.invuln_timer), (3, 0.0, 0.0));
    crate::levels::common::do_parry(&mut s, 0.0, 0.0);
    s.hitstop_timer = 0.0;
    let mut live = 0;
    while crate::player::super_invincible(&s) {
        let before = s.super_meter;
        run(&mut s, &press(), 1);
        assert!(s.super_meter < before || before == 0.0);
        assert!(s.ex_timer <= 0.0, "CanUseEx es falso aunque quede barra");
        live += 1;
    }
    assert_eq!(live, 291);
    assert_eq!(s.super_meter, 0.0);
    crate::combat::apply_player_hit(&mut s, 1);
    assert_eq!(s.hp, 2);
}

/// Un foso lanza al jugador aunque sea invencible (LevelPlayerController.OnPitKnockUp), sin quitarle vida.
#[test]
fn invincible_still_bounces_off_pits() {
    let mut s = with_super(SUPER_INVINCIBLE);
    cast(&mut s);
    (s.y, s.y_norm) = (-500.0, 0.5);
    assert!(crate::levels::pit::before_player(&mut s, -400.0));
    assert_eq!((s.hp, s.y, s.y_norm), (3, -400.0, crate::levels::pit::PIT_KNOCK_UP));
}

/// CanUseEx solo pide 10 de barra: durante el fantasma se puede ganar y gastar.
#[test]
fn ghost_leaves_the_player_free_to_use_an_ex() {
    let mut s = with_super(SUPER_GHOST);
    cast(&mut s);
    alone(&mut s);
    run(&mut s, &empty_input(), 60);
    s.super_meter = EX_COST;
    run(&mut s, &press(), 2);
    assert!(s.ex_timer > 0.0 && ws_ref(&s).arts.ghost.active());
}

#[test]
fn ghost_explodes_and_leaves_one_heart() {
    let mut s = with_super(SUPER_GHOST);
    cast(&mut s);
    alone(&mut s);
    // de un lado a otro para que no se salga de la pantalla
    let mut frames = 0;
    while ws_ref(&s).arts.ghost.active() {
        let x = if ws_ref(&s).arts.ghost.x > 0.0 { -1 } else { 1 };
        run(&mut s, &InputState { move_x: x, ..empty_input() }, 1);
        s.x = -300.0;
        frames += 1;
    }
    assert_eq!(frames, 404, "explota a los 341 cuadros y tarda 63 mas en irse");
    let heart = ws_ref(&s).arts.heart;
    assert!(heart.active);

    // el parry da una carta, pero no cuenta en la nota ni suena como los demas
    (s.x, s.y, s.grounded) = (heart.x, heart.y - 57.0, false);
    (s.super_meter, s.parry_timer, s.parry_ready) = (0.0, PARRY_DURATION, false);
    run(&mut s, &empty_input(), 1);
    assert!(!ws_ref(&s).arts.heart.active);
    assert_eq!((s.super_meter, s.parries_count), (EX_COST, 0));
    assert!(s.hitstop_timer > 0.0);
    assert_eq!(s.sfx_flags & (SFX_PARRY | SFX_PARRY_POWER | SFX_PARRY_FULL), SFX_PARRY);
}

/// Object.Destroy en FixedUpdate: fuera de la pantalla no hay explosion ni corazon.
#[test]
fn ghost_vanishes_off_screen() {
    let mut s = with_super(SUPER_GHOST);
    cast(&mut s);
    alone(&mut s);
    let mut last = 0.0;
    while ws_ref(&s).arts.ghost.active() {
        last = ws_ref(&s).arts.ghost.x;
        run(&mut s, &InputState { move_x: -1, ..empty_input() }, 1);
        assert!(ws_ref(&s).arts.ghost.anim != crate::player::GHOST_DIE);
    }
    assert!((-880.0..-800.0).contains(&last), "se fue en x = {last}");
    run(&mut s, &empty_input(), 120);
    assert!(!ws_ref(&s).arts.heart.active);
}

/// 5.1 de dano cada 0.22 s (14 cuadros), sin llenar la barra; el uso del super se anota una vez, al primer golpe.
#[test]
fn ghost_damage_ticks_every_14_frames() {
    let mut s = with_super(SUPER_GHOST);
    s.x = s.enemy.x - 60.0;
    alone(&mut s);
    cast(&mut s);
    assert_eq!(s.super_used, 0);
    let mut hits = Vec::new();
    for f in 0..200 {
        let hp = s.enemy.hp;
        // da vueltas sobre la Papa, con el jugador lejos
        let x = if ws_ref(&s).arts.ghost.x > s.enemy.x { -1 } else { 1 };
        s.x = -300.0;
        run(&mut s, &InputState { move_x: x, ..empty_input() }, 1);
        if s.enemy.hp < hp {
            assert!((hp - s.enemy.hp - SUPER_GHOST_DAMAGE).abs() < 1e-3);
            hits.push(f);
        }
    }
    assert!(hits.len() >= 8, "{hits:?}");
    assert!(hits.windows(2).all(|w| w[1] - w[0] == 14), "{hits:?}");
    assert_eq!((s.super_used, s.super_meter), (5, 0.0));
}

/// Con el jugador muerto acaba el nivel: LevelEnd.lose_cr desactiva al fantasma donde este.
#[test]
fn ghost_stops_when_the_player_dies() {
    let mut s = with_super(SUPER_GHOST);
    cast(&mut s);
    alone(&mut s);
    run(&mut s, &empty_input(), 30);
    s.hp = 0;
    let at = |s: &GameState| (ws_ref(s).arts.ghost.x, ws_ref(s).arts.ghost.y);
    let stopped = at(&s);
    run(&mut s, &empty_input(), 30);
    assert_eq!(at(&s), stopped);
}
