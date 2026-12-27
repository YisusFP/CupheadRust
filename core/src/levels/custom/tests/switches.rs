//! Interruptores de parry, plataformas por fase y avisos.
use super::super::super::hitbox::{HitRole, Hitbox, Shape};
use super::super::super::platform::Ease;
use super::engine::{engine_frame, pad, stand_on};
use super::minions::duel;
use super::*;

/// Carrito manual de (-200, -120) a (200, -120) en 2 s.
const CART: PlatSpec =
    PlatSpec { x0: -200.0, y0: -120.0, x1: 200.0, y1: -120.0, half_w: 80.0, secs: 2.0, manual: true, ..PlatSpec::NONE };

fn plats(list: &[PlatSpec]) -> LevelSpec {
    let mut spec = duel();
    spec.plats[..list.len()].copy_from_slice(list);
    spec.n_plats = list.len() as u8;
    spec
}

fn send(x: f32, dir: PlatDir) -> SwitchSpec {
    SwitchSpec {
        x,
        y: 200.0,
        radius: 10.0,
        cooldown: 0.5,
        action: SwitchAction::MovePlatform { plat_idx: 0, dir },
        phase_mask: 0b11,
        ..SwitchSpec::NONE
    }
}

/// Parry con el jugador en (`x`, `y`). True si dio en algo.
fn parry(s: &mut GameState, x: f32, y: f32) -> bool {
    let keep = s.x;
    (s.x, s.parry_timer) = (x, 0.1);
    let hit = try_parry(s, y);
    s.x = keep;
    hit
}

fn cart_x(s: &GameState) -> f32 {
    game_ref(s).plats[0].x
}

#[test]
fn move_platform_sends_the_cart_to_each_end_and_carries_the_rider() {
    let mut s = setup_with(&plats(&[CART]).with_switches(&[send(-300.0, PlatDir::Start), send(300.0, PlatDir::End)]));
    stand_on(&mut s, 0, 10.0);
    let still = pad(0, 0, false, false);
    for _ in 0..120 {
        engine_frame(&mut s, &still);
    }
    assert_eq!(cart_x(&s), -200.0, "manual: no patrulla sola");
    let grounded = s.grounded;
    assert!(parry(&mut s, 300.0, 200.0 - PARRY_RADIUS - 9.0));
    assert!(!s.grounded && s.parries_count == 1);
    (s.grounded, s.y_norm) = (grounded, 0.0); // el parry fue de lejos: el jugador sigue en el carrito
    game(&mut s).rider.ride = 0;
    for f in 1..=119 {
        engine_frame(&mut s, &still);
        let p = game_ref(&s).plats[0];
        assert!((s.x - (p.x - p.delta().0) - 10.0).abs() < 0.05 && p.x < 200.0, "cuadro {f}");
    }
    run(&mut s, 3);
    assert_eq!(cart_x(&s), 200.0, "2 s de punta a punta");
    run(&mut s, 60);
    assert_eq!(cart_x(&s), 200.0, "y ahi se queda");
    // pedirle ir a donde ya esta es un parry valido que no la mueve
    assert!(parry(&mut s, 300.0, 200.0) && !game_ref(&s).plats[0].moving());
}

#[test]
fn a_half_way_change_of_mind_takes_only_the_time_that_is_left() {
    let linear = PlatSpec { ease: Ease::Linear, ..CART };
    let mut s = setup_with(&plats(&[linear]).with_switches(&[send(-300.0, PlatDir::Start), send(300.0, PlatDir::End)]));
    assert!(parry(&mut s, 300.0, 200.0));
    run(&mut s, 30); // un cuarto del camino: 100 px
    assert!((cart_x(&s) + 100.0).abs() < 1.0);
    assert!(parry(&mut s, -300.0, 200.0));
    run(&mut s, 15);
    assert!((cart_x(&s) + 150.0).abs() < 1.0, "misma velocidad de regreso: {}", cart_x(&s));
    run(&mut s, 17);
    assert_eq!(cart_x(&s), -200.0);
    // una que patrulla obedece y despues sigue su ronda
    let patrol = PlatSpec { manual: false, ..linear };
    let mut s = setup_with(&plats(&[patrol]).with_switches(&[send(-300.0, PlatDir::Start)]));
    run(&mut s, 60);
    assert!(cart_x(&s).abs() < 5.0 && parry(&mut s, -300.0, 200.0));
    run(&mut s, 62);
    assert!(cart_x(&s) < -190.0);
    run(&mut s, 60);
    assert!(cart_x(&s) > -20.0 && cart_x(&s) < 20.0, "vuelve a salir: {}", cart_x(&s));
}

#[test]
fn cooldown_reach_and_phase_decide_if_a_switch_answers() {
    let late = SwitchSpec { phase_mask: 0b10, x: 0.0, ..send(0.0, PlatDir::End) };
    let mut s = setup_with(&plats(&[CART]).with_switches(&[send(300.0, PlatDir::End), late]));
    assert!(!parry(&mut s, 300.0 + PARRY_RADIUS + 11.0, 200.0) && !parry(&mut s, 0.0, 200.0));
    assert_eq!(s.parries_count, 0);
    assert!(parry(&mut s, 300.0, 200.0));
    run(&mut s, 28);
    assert!(!parry(&mut s, 300.0, 200.0), "aun en espera: el parry no se consume");
    assert!(s.parry_timer > 0.0 && s.parries_count == 1);
    run(&mut s, 4);
    assert!(parry(&mut s, 300.0, 200.0));
    apply_damage(&mut s, 50.0);
    let ready: std::vec::Vec<usize> = game_ref(&s).switch_poses().filter(|p| p.3).map(|p| p.0).collect();
    assert_eq!(ready, [1], "el 0 sigue en espera y el 1 aparece con la fase 1");
}

#[test]
fn parry_takes_the_nearest_pink_thing() {
    let mut s = setup_with(&plats(&[CART]).with_switches(&[send(0.0, PlatDir::End)]));
    let shot = |x: f32| CustomProj { kind: 2, x, y: 200.0, r: 10.0, ttl: 5.0, ..Default::default() };
    game(&mut s).projs.add(shot(40.0));
    assert!(parry(&mut s, 30.0, 200.0));
    assert_eq!((live(&s), game_ref(&s).plats[0].moving()), (0, false), "la bala estaba mas cerca");
    game(&mut s).projs.add(shot(40.0));
    assert!(parry(&mut s, 10.0, 200.0));
    assert_eq!((live(&s), game_ref(&s).plats[0].moving()), (1, true), "ahora el interruptor");
}

#[test]
fn open_hurtbox_exposes_a_gated_box_for_a_while() {
    let heart = Hitbox::fixed(HitRole::Hurt, 0.0, 50.0, Shape::Circle { r: 30.0 }).gated();
    let open = |box_idx, x| SwitchSpec {
        action: SwitchAction::OpenHurtbox { box_idx, secs: 1.0 },
        cooldown: 0.25,
        ..send(x, PlatDir::End)
    };
    let spec = duel().with_box(heart).with_switches(&[open(0, 0.0), open(200, -300.0)]);
    let mut s = setup_with(&spec);
    let hit = |s: &mut GameState| circle_hits(s, 330.0, -10.0, 5.0);
    assert!(!hit(&mut s) && !circle_hits(&mut s, 330.0, -60.0, 1.0), "cerrado, el jefe no recibe balas");
    assert!(parry(&mut s, -300.0, 200.0) && !hit(&mut s), "un indice fuera de la tabla no abre nada");
    assert!(parry(&mut s, 0.0, 200.0) && hit(&mut s));
    run(&mut s, 58);
    assert!(hit(&mut s));
    run(&mut s, 4);
    assert!(!hit(&mut s), "se cierra solo");
    // un segundo parry con el corazon abierto lo deja abierto 1 s mas desde ahi
    assert!(parry(&mut s, 0.0, 200.0));
    run(&mut s, 40);
    assert!(parry(&mut s, 0.0, 200.0));
    run(&mut s, 40);
    assert!(hit(&mut s));
    apply_damage(&mut s, 50.0);
    assert!(!hit(&mut s), "el cambio de fase lo cierra");
}

#[test]
fn phase_platforms_overlap_in_the_pause_and_drop_the_rider_when_they_vanish() {
    let old = PlatSpec { x0: 0.0, y0: -100.0, half_w: 60.0, phase_mask: 0b01, ..PlatSpec::NONE };
    let new = PlatSpec { x0: 300.0, phase_mask: 0b10, ..old };
    let valve = SwitchSpec { anchor: SwitchAnchor::Plat(1), x: 0.0, y: 60.0, ..send(0.0, PlatDir::End) };
    let mut s = setup_with(&plats(&[old, new]).with_switches(&[valve]));
    let on = |s: &GameState| [game_ref(s).plat_on(0), game_ref(s).plat_on(1), game_ref(s).plat_on(2)];
    assert_eq!(on(&s), [true, false, false]);
    assert_eq!(game_ref(&s).switch_poses().count(), 0, "su interruptor tampoco existe");
    // la que no existe no sostiene a nadie: cae hasta el suelo
    (s.x, s.y, s.grounded, s.ground_y) = (300.0, 0.0, false, GROUND_Y);
    for _ in 0..90 {
        engine_frame(&mut s, &pad(0, 0, false, false));
    }
    assert_eq!((s.y, s.grounded), (GROUND_Y, true));
    stand_on(&mut s, 0, 0.0);
    apply_damage(&mut s, 50.0);
    let still = pad(0, 0, false, false);
    while game_ref(&s).transition > 0.0 {
        assert_eq!(on(&s), [true, true, false], "en la pausa estan las dos");
        engine_frame(&mut s, &still);
        assert!(s.grounded && s.y == -100.0);
    }
    assert_eq!((on(&s), game_ref(&s).switch_poses().count()), ([false, true, false], 1));
    engine_frame(&mut s, &still);
    assert!(!s.grounded && s.ground_y == GROUND_Y && s.jump_timer < 0.0, "suelta al jugador con coyote");
    for _ in 0..60 {
        engine_frame(&mut s, &still);
    }
    assert_eq!((s.y, game_ref(&s).rider.ride), (GROUND_Y, -1));
    stand_on(&mut s, 1, 0.0);
}

#[test]
fn over_a_pit_the_player_starts_on_a_platform_that_exists() {
    let hidden = PlatSpec { x0: -400.0, y0: 0.0, half_w: 60.0, phase_mask: 0b10, ..PlatSpec::NONE };
    let mut spec = plats(&[hidden, PlatSpec { x0: 100.0, phase_mask: 0b01, ..hidden }]);
    spec.arena.hazard_floor = true;
    let mut s = test_state(4);
    init(&mut s, leak(spec));
    assert_eq!((s.x, s.y, game_ref(&s).rider.ride), (100.0, 0.0, 1));
}

#[test]
fn cues_shake_and_sound_on_the_phase_clock() {
    let quake =
        CueSpec { phase_mask: 1, at_time: 0.5, repeat_every: 1.0, shake: 9.0, shake_secs: 0.4, sfx: SFX_CARROT_BEAM };
    let beep = CueSpec { phase_mask: 0b10, at_time: 0.1, sfx: SFX_POTATO_GROUND, ..CueSpec::NONE };
    let mut s = setup_with(&duel().with_cues(&[quake, beep]));
    let mut heard = std::vec::Vec::new();
    for f in 1..=100 {
        (s.sfx_flags, s.shake_amount) = (0, 0.0);
        frame(&mut s);
        assert_eq!(s.shake_amount == 9.0, s.sfx_flags & SFX_CARROT_BEAM != 0);
        if s.shake_amount > 0.0 {
            assert_eq!((s.shake_duration, s.shake_timer), (0.4, 0.0));
            heard.push(f);
        }
        assert_eq!(s.sfx_flags & SFX_POTATO_GROUND, 0);
    }
    assert!(heard.len() == 2 && (heard[0] - 30i32).abs() <= 1 && (heard[1] - 90i32).abs() <= 1, "{heard:?}");
    apply_damage(&mut s, 50.0);
    (s.shake_amount, s.sfx_flags) = (0.0, 0);
    run(&mut s, 70); // 1 s de pausa y 0.1 s de fase 1
    assert_eq!(s.sfx_flags, SFX_POTATO_GROUND, "un solo sonido, sin sacudida");
    assert_eq!(s.shake_amount, 0.0);
}

#[test]
fn new_tables_are_clamped() {
    let s = duel().with_switches(&[send(0.0, PlatDir::End); 40]).with_cues(&[CueSpec::NONE; 40]);
    let mut bad = s.with_minions(&[super::super::super::minion::MinionSpec::NONE; 40]);
    assert_eq!((bad.n_switches as usize, bad.n_cues as usize, bad.n_minions as usize), (6, 16, 16));
    (bad.n_switches, bad.n_cues, bad.n_minions) = (255, 255, 255);
    let ok = bad.sanitized();
    assert_eq!((ok.n_switches, ok.n_cues, ok.n_minions), (6, 16, 16));
    let mut s = setup_with(&bad); // sin sanear tampoco se sale de sus tablas
    assert!(parry(&mut s, 0.0, 200.0));
    run(&mut s, 200);
}
