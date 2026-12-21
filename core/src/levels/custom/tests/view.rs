//! La vista dice lo mismo que la simulacion.
use super::super::super::beam::BeamSpec;
use super::super::super::hitbox::{HitRole, Hitbox, Shape};
use super::super::super::minion::MinionSpec;
use super::super::view::{BODY_BOX, BoxView};
use super::minions::{bullet, duel};
use super::*;

fn view(s: &GameState) -> CustomView {
    CustomView::of(s)
}

fn boxes(s: &GameState) -> std::vec::Vec<BoxView> {
    view(s).boxes.as_slice().to_vec()
}

#[test]
fn an_empty_buffer_gives_an_empty_view() {
    let v = view(&test_state(1));
    assert_eq!((v.boss.max_hp, v.boss.vulnerable, v.boss.dead), (0.0, false, false));
    assert_eq!([v.plats.n, v.boxes.n, v.projs.n, v.beams.n, v.minions.n, v.switches.n], [0; 6]);
}

#[test]
fn boss_state_and_simple_body() {
    let mut s = setup_with(&duel());
    let v = view(&s);
    assert_eq!((v.boss.x, v.boss.y, v.boss.half_w, v.boss.half_h), (330.0, -60.0, 110.0, 170.0));
    assert_eq!(
        (v.boss.hp, v.boss.max_hp, v.boss.phase, v.boss.vulnerable, v.difficulty),
        (100.0, 100.0, 0, true, Difficulty::Regular)
    );
    let body = boxes(&s);
    assert_eq!(body.len(), 1);
    assert!(body[0].index == BODY_BOX && body[0].hurt && body[0].open && !body[0].hazard && body[0].half_w == 110.0);
    apply_damage(&mut s, 50.0);
    let b = view(&s).boss;
    assert_eq!((b.hp, b.phase, b.vulnerable, b.transition, b.hit_flash), (50.0, 1, false, 1.0, 0.125));
    apply_damage(&mut s, 50.0);
    run(&mut s, 70);
    assert!(view(&s).boss.vulnerable && view(&s).boss.phase_t > 0.0);
    apply_damage(&mut s, 500.0);
    let v = view(&s);
    assert!(v.boss.dead && !v.boss.vulnerable && v.boss.hp == 0.0 && v.boxes.n == 0);
}

#[test]
fn a_gated_box_is_listed_closed_until_a_switch_opens_it() {
    let heart = Hitbox::fixed(HitRole::Hurt, 0.0, 50.0, Shape::Circle { r: 30.0 }).phases(0b01).gated();
    let arm = Hitbox::fixed(HitRole::Hazard, -100.0, 0.0, Shape::Box { hw: 40.0, hh: 10.0 });
    let tail = SwitchSpec {
        x: -300.0,
        y: 200.0,
        radius: 12.0,
        cooldown: 2.0,
        action: SwitchAction::OpenHurtbox { box_idx: 1, secs: 1.0 },
        phase_mask: 0b11,
        ..SwitchSpec::NONE
    };
    let mut s = setup_with(&duel().with_box(arm).with_box(heart).with_switches(&[tail]));
    let look = |s: &GameState| boxes(s).iter().map(|b| (b.index, b.open)).collect::<std::vec::Vec<_>>();
    assert_eq!(look(&s), [(0, true), (1, false)]);
    let b = boxes(&s)[1];
    assert!(b.circle && b.hurt && (b.x, b.y, b.half_w, b.half_h) == (330.0, -10.0, 30.0, 30.0));
    let sw = view(&s).switches.as_slice()[0];
    assert!(sw.ready && (sw.x, sw.y, sw.r, sw.cooldown) == (-300.0, 200.0, 12.0, 0.0));
    (s.x, s.parry_timer) = (-300.0, 0.1);
    assert!(try_parry(&mut s, 200.0));
    assert_eq!(look(&s), [(0, true), (1, true)]);
    let sw = view(&s).switches.as_slice()[0];
    assert!(!sw.ready && sw.cooldown == 2.0);
    // abierta segun la vista = recibe balas
    assert!(circle_hits(&mut s, 330.0, -10.0, 5.0));
    run(&mut s, 62);
    assert_eq!(look(&s), [(0, true), (1, false)]);
    assert!(!circle_hits(&mut s, 330.0, -10.0, 5.0));
    apply_damage(&mut s, 50.0);
    assert_eq!(look(&s), [(0, true)], "la de otra fase no se lista");
}

#[test]
fn beams_minions_projectiles_and_platforms() {
    let laser = BeamSpec {
        phase_mask: 1,
        at_time: 0.5,
        angle: 180.0,
        length: 700.0,
        width: 30.0,
        telegraph_secs: 1.0,
        active_secs: 0.5,
        ..BeamSpec::NONE
    };
    let ghost = MinionSpec {
        phase_mask: 1,
        y: 100.0,
        half_w: 20.0,
        half_h: 25.0,
        hp: 10.0,
        parryable: true,
        ..MinionSpec::NONE
    };
    let pink = TriggerSpec { phase_mask: 1, speed: 100.0, radius: 7.0, parryable: true, ..TriggerSpec::NONE };
    let ledge = PlatSpec { x0: -500.0, y0: -100.0, half_w: 60.0, phase_mask: 0b10, ..PlatSpec::NONE };
    let floor = PlatSpec { x0: 0.0, phase_mask: 0b01, ..ledge };
    let d = duel();
    let spec = LevelSpec::new(d.arena, d.boss, &[TriggerSpec::NONE, pink], &[ledge, floor], 1);
    let mut s = setup_with(&spec.with_beams(&[BeamSpec::NONE, laser]).with_minions(&[ghost]));
    s.hp = 3;
    super::engine::stand_on(&mut s, 1, 0.0);
    run(&mut s, 60);
    let v = view(&s);
    let (p, b, m) = (v.projs.as_slice(), v.beams.as_slice(), v.minions.as_slice());
    assert!(p.len() == 1 && p[0].kind == 2 && p[0].index == 1 && p[0].r == 7.0 && p[0].vx < 0.0 && p[0].t > 0.9);
    assert!(b.len() == 1 && b[0].index == 1 && !b[0].active && (b[0].progress - 0.5).abs() < 0.05, "{b:?}");
    assert_eq!((b[0].x, b[0].y, b[0].length, b[0].width), (330.0, -60.0, 700.0, 30.0));
    assert!(m.len() == 1 && (m[0].hp, m[0].max_hp, m[0].half_h, m[0].parryable) == (10.0, 10.0, 25.0, true));
    let on: std::vec::Vec<_> = v.plats.as_slice().iter().map(|p| (p.index, p.ridden, p.x, p.top_y)).collect();
    assert_eq!(on, [(1, true, 0.0, -100.0)]);
    assert!(bullet(&mut s, 0.0, 100.0, 4.0));
    run(&mut s, 45);
    let v = view(&s);
    assert_eq!(v.minions.as_slice()[0].hp, 6.0);
    let b = v.beams.as_slice()[0];
    assert!(b.active && (b.progress - 0.5).abs() < 0.1, "{b:?}");
    // en la pausa se ven las plataformas de las dos fases
    apply_damage(&mut s, 50.0);
    let v = view(&s);
    assert_eq!((v.plats.n, v.projs.n, v.beams.n, v.minions.n), (2, 0, 0, 0));
}

#[test]
fn the_view_follows_a_whole_fight_without_touching_it() {
    let mut a = setup_with(&TRAIN_SPEC);
    let mut b = setup_with(&TRAIN_SPEC);
    for f in 0..2400 {
        for s in [&mut a, &mut b] {
            if f % 20 == 0 && f > 300 {
                apply_damage(s, 1.0);
            }
            frame(s);
        }
        let v = view(&a);
        let g = game_ref(&a);
        assert_eq!((v.boss.x, v.boss.y), g.boss_pos());
        assert_eq!(v.projs.n as usize, live(&a));
        assert_eq!(v.minions.n as usize, g.live_minions().count());
        assert_eq!(
            v.boxes.as_slice().iter().filter(|b| b.open).count(),
            if v.boss.dead { 0 } else { g.hit_pose().iter().count() }
        );
    }
    assert_eq!(digest(&a), digest(&b));
}
