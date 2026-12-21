//! Cajas de golpe del jefe dentro de un nivel: cuerpo simple, contacto, cajas animadas del ejemplo y determinismo.
use super::super::super::hitbox::{HitKey, HitRole, Hitbox, Interp, Shape, ShapeKind};
use super::super::super::platform::Ease;
use super::*;

const NO_SHOTS: [TriggerSpec; 0] = [];

/// Jefe del ejemplo (330, -60), semiejes 110 x 170, sin tiros ni cajas propias.
fn plain() -> LevelSpec {
    LevelSpec::new(SAMPLE_SPEC.arena, SAMPLE_SPEC.boss, &NO_SHOTS, &[], 5)
}

fn square(role: HitRole, ox: f32, half: f32) -> Hitbox {
    Hitbox::fixed(role, ox, 0.0, Shape::Box { hw: half, hh: half })
}

/// Avanza hasta el segundo `t` del reloj de la fase.
fn until(s: &mut GameState, t: f32) {
    while game_ref(s).phase_t < t {
        frame(s);
    }
}

#[test]
fn simple_body_takes_bullets_until_the_level_declares_a_hurt_box() {
    // solo una caja que lastima: el cuerpo de `BossSpec` sigue recibiendo las balas
    let mut s = setup_with(&plain().with_box(square(HitRole::Hazard, -200.0, 20.0)));
    assert!(game_ref(&s).uses_simple_body());
    assert!(circle_hits(&mut s, 330.0 + 110.0, -60.0, 5.0));
    assert!(!circle_hits(&mut s, 130.0, -60.0, 5.0), "la caja que lastima no recibe balas");
    assert!(hits_player(&mut s, 130.0, -60.0, 5.0, 5.0) && !hits_player(&mut s, 330.0, -60.0, 5.0, 5.0));
    // con una `Hurt` propia (aunque sea de otra fase) el cuerpo deja de contar
    let mut s = setup_with(&plain().with_box(square(HitRole::Hurt, 0.0, 30.0).phases(0b010)));
    assert!(!game_ref(&s).uses_simple_body());
    assert!(!circle_hits(&mut s, 330.0, -60.0, 5.0));
    force_phase(&mut s, 110.0);
    assert!(circle_hits(&mut s, 330.0, -60.0, 5.0) && !circle_hits(&mut s, 330.0 + 60.0, -60.0, 5.0));
    // `state.enemy` conserva el tamano del cuerpo para la vista
    assert_eq!((s.enemy.half_w, s.enemy.half_h), (110.0, 170.0));
}

#[test]
fn contact_follows_the_moving_boss_consumes_nothing_and_ends_with_the_knockout() {
    let go = MoveSpec { phase_mask: 1, x: -300.0, y: 40.0, secs: 1.0, ease: Ease::InOutSine, ..MoveSpec::NONE };
    let mut s = setup_with(&plain().with_moves(&[go]).with_box(square(HitRole::Both, 0.0, 50.0)));
    assert!(hits_player(&mut s, 330.0, -60.0, 25.0, 50.0) && !hits_player(&mut s, -300.0, 40.0, 25.0, 50.0));
    run(&mut s, 30);
    let (bx, by) = boss_pos(&s);
    assert!(bx > -250.0 && bx < 280.0, "a mitad de camino: {bx}");
    // borde: 50 de la caja + 25 del jugador; tocarlo no lo gasta
    for _ in 0..3 {
        assert!(hits_player(&mut s, bx - 74.9, by, 25.0, 50.0) && !hits_player(&mut s, bx - 75.1, by, 25.0, 50.0));
    }
    assert!(circle_hits(&mut s, bx, by, 5.0));
    // un tiro que toca al jugador se consume aunque ademas haya contacto
    game(&mut s).projs.add(CustomProj { kind: 1, x: bx, y: by, r: 10.0, ttl: 5.0, ..Default::default() });
    assert!(hits_player(&mut s, bx, by, 25.0, 50.0));
    assert_eq!(live(&s), 0);
    apply_damage(&mut s, 10_000.0);
    assert!(!hits_player(&mut s, bx, by, 25.0, 50.0) && !circle_hits(&mut s, bx, by, 5.0));
}

#[test]
fn sample_arm_hurts_only_while_it_is_out() {
    let mut s = setup();
    force_phase(&mut s, 110.0);
    // un jugador a la altura del brazo, 300 px a la izquierda del jefe
    let arm = |s: &mut GameState| {
        let (bx, by) = boss_pos(s);
        game(s).projs.clear(); // solo interesa el contacto
        hits_player(s, bx - 300.0, by - 120.0, 25.0, 50.0)
    };
    for cycle in [0.0, 5.0] {
        for (t, out) in [(0.5, false), (1.95, false), (2.45, true), (3.15, true), (3.65, false), (4.9, false)] {
            until(&mut s, cycle + t);
            assert_eq!(arm(&mut s), out, "t = {}", cycle + t);
        }
    }
    // el cuerpo sigue recibiendo balas y el brazo no
    until(&mut s, 12.6);
    let (bx, by) = boss_pos(&s);
    assert!(arm(&mut s) && circle_hits(&mut s, bx, by, 5.0) && !circle_hits(&mut s, bx - 300.0, by - 120.0, 5.0));
}

#[test]
fn sample_weak_point_is_exposed_in_the_stun_and_then_opens_and_closes() {
    let mut s = setup();
    force_phase(&mut s, 110.0);
    apply_damage(&mut s, 100.0); // 1 -> 2: aturdido 0.75 s, recibe dano
    assert_eq!((game_ref(&s).life.phase, game_ref(&s).transition), (2, 0.75));
    let weak = |s: &mut GameState, dy: f32| {
        let (bx, by) = boss_pos(s);
        circle_hits(s, bx, by + 90.0 + dy, 5.0)
    };
    assert!(vulnerable(&s) && weak(&mut s, 0.0));
    let hp = game_ref(&s).life.hp;
    apply_damage(&mut s, 5.0);
    assert_eq!(game_ref(&s).life.hp, hp - 5.0);
    while game_ref(&s).transition > 0.0 {
        frame(&mut s);
    }
    for (t, open) in [(0.5, true), (1.45, false), (2.35, false), (2.45, true), (3.0, true), (4.3, true), (4.7, false)] {
        until(&mut s, t);
        assert_eq!(weak(&mut s, 0.0), open, "t = {t}");
        let (bx, by) = boss_pos(&s);
        assert!(!circle_hits(&mut s, bx, by - 100.0, 5.0), "el cuerpo ya no recibe balas");
    }
    // al cerrarse se encoge: a 50 px del centro toca con radio 60, ya no con el de media curva
    until(&mut s, 6.5);
    assert!(weak(&mut s, 50.0));
    until(&mut s, 7.6);
    assert!(weak(&mut s, 0.0) && !weak(&mut s, 50.0));
}

/// Pelea en la que solo cuentan los golpes que de verdad tocan: balas a la cabeza y contacto con el jugador.
fn contact_fight() -> (u64, u32, u32, u32) {
    let mut s = setup();
    let (mut h, mut hits, mut misses, mut touched) = (0xcbf2_9ce4_8422_2325u64, 0, 0, 0);
    for f in 0..8000 {
        let (bx, by) = boss_pos(&s);
        if f % 6 == 0 && vulnerable(&s) {
            if circle_hits(&mut s, bx, by + 90.0, 8.0) {
                hits += 1;
                apply_damage(&mut s, 1.0);
            } else {
                misses += 1;
            }
        }
        touched += hits_player(&mut s, -200.0, GROUND_Y + 62.0, 25.0, 52.5) as u32;
        frame(&mut s);
        for (i, b) in game_ref(&s).hit_pose().iter() {
            for v in [i as u32, b.x.to_bits(), b.y.to_bits()] {
                h = (h ^ v as u64).wrapping_mul(0x0100_0000_01b3);
            }
        }
        if game_ref(&s).life.ko_finished() {
            break;
        }
    }
    assert!(s.level_won, "la pelea se termina solo con golpes que tocan");
    (h ^ digest(&s), hits, misses, touched)
}

#[test]
fn fight_with_real_boxes_ends_and_is_deterministic() {
    let a = contact_fight();
    assert_eq!(a.1, 300, "un punto de vida por golpe");
    assert!(a.2 > 20, "el punto debil cerrado deja pasar balas: {}", a.2);
    assert!(a.3 > 0, "algo toco al jugador");
    assert_eq!(a, contact_fight());
}

#[test]
fn a_corrupt_level_never_leaves_its_tables() {
    let mut bad = SAMPLE_SPEC;
    (bad.n_triggers, bad.n_plats, bad.n_moves) = (255, 255, 255);
    (bad.hit.n_boxes, bad.hit.n_keys, bad.boss.n_phases) = (255, 255, 200);
    bad.hit.boxes[2].first_key = 63;
    bad.boss.transition_secs = [f32::NAN, -1.0, 0.1];
    for spec in [bad, bad.sanitized()] {
        let mut s = setup_with(&spec);
        for f in 0..600 {
            if f % 100 == 50 {
                apply_damage(&mut s, 70.0);
            }
            let (bx, by) = boss_pos(&s);
            circle_hits(&mut s, bx, by, 5.0);
            hits_player(&mut s, bx, by, 25.0, 50.0);
            frame(&mut s);
        }
        assert!(s.level_won);
    }
    // sin nivel (buffer en ceros) nada toca a nadie
    let mut s = test_state(1);
    assert!(!hits_player(&mut s, 0.0, 0.0, 1000.0, 1000.0) && !circle_hits(&mut s, 0.0, 0.0, 1000.0));
    assert_eq!((boss_pos(&s), x_bounds(&s), vulnerable(&s)), ((0.0, 0.0), (0.0, 0.0), false));
}

#[test]
fn boxes_past_the_limit_are_dropped_whole() {
    let clip = [HitKey { enabled: true, hw_or_r: 5.0, interp: Interp::Step, ..HitKey::NONE }; 30];
    let anim = Hitbox::animated(HitRole::Hurt, ShapeKind::Circle);
    let spec = plain().with_clip(anim, &clip).with_clip(anim, &clip).with_clip(anim, &clip).with_clip(anim, &clip[..4]);
    assert_eq!((spec.hit.n_boxes, spec.hit.n_keys as usize), (3, MAX_HIT_KEYS));
    let full = (0..40).fold(plain(), |s, _| s.with_box(square(HitRole::Hurt, 0.0, 1.0)));
    assert_eq!(full.hit.n_boxes as usize, MAX_HITBOXES);
}
