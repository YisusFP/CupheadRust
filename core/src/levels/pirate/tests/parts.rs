//! Cada pieza por separado: vida, balas, parry y contacto.
use super::*;

#[test]
fn hp_and_states_follow_level_properties() {
    for (difficulty, hp) in [(DIFF_EASY, 1000.0), (DIFF_NORMAL, 1200.0), (DIFF_HARD, 1400.0)] {
        let s = start(difficulty, 1);
        assert_eq!((s.enemy.hp, s.enemy.max_hp), (hp, hp));
    }
}

/// El jugador dispara de verdad: agachado no llega, saltando en diagonal si.
#[test]
fn real_bullets_damage_the_pirate() {
    let mut s = start(DIFF_NORMAL, 2);
    for _ in 0..600 {
        float_at(&mut s, 150.0, 120.0);
        crate::game_update(&mut *s, &pad(true), DT);
    }
    assert!(s.enemy.hp < 1150.0, "hp {}", s.enemy.hp);
}

#[test]
fn the_pirate_ignores_damage_between_the_last_threshold_and_the_boat() {
    let mut s = start(DIFF_NORMAL, 4);
    apply_damage(&mut s, 1000.0);
    let hp = game_ref(&s).life.hp;
    apply_damage(&mut s, 100.0);
    assert_eq!(game_ref(&s).life.hp, hp);
}

#[test]
fn a_dog_dies_with_one_peashot_and_the_squid_with_its_hp() {
    let mut d = DogFish::spawn(3.0, (700.0, 500.0));
    d.damage(3.0);
    assert_eq!(d.stage, dogfish::DOG_JUMP);
    d.damage(1.0);
    assert_eq!(d.stage, dogfish::DOG_DEAD);
    let mut rng = 9;
    let mut q = Squid::spawn(&PROPS[1].squid, &mut rng);
    assert!((31.0..=61.0).contains(&q.hp) && (-200.0..=-60.0).contains(&q.x));
    q.damage(q.hp - 0.5);
    assert_eq!(q.stage, squid::SQUID_ENTER);
    q.damage(1.0);
    assert_eq!(q.stage, squid::SQUID_DIE);
}

#[test]
fn ink_darkens_without_taking_health() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    g.blobs.add(Proj { kind: 1, x: -300.0, y: -180.0, r: squid::BLOB_R, ttl: 5.0, ..Proj::default() });
    float_at(&mut s, -300.0, -241.0);
    s.invuln_timer = 0.0;
    for _ in 0..30 {
        play(&mut s);
    }
    assert!((view(&s).ink - 0.4).abs() < 0.01 && s.hp == 3, "{} {}", view(&s).ink, s.hp);
}

#[test]
fn a_pink_bullet_can_be_parried() {
    let mut s = start(DIFF_NORMAL, 4);
    float_at(&mut s, 0.0, 0.0);
    s.parry_timer = 0.2;
    game(&mut s).gunner.bullets.add(Proj { kind: 2, x: 0.0, y: 60.0, r: 15.0, ttl: 1.0, ..Proj::default() });
    let cy = player_combat_box(&s).0;
    assert!(try_parry(&mut s, cy));
    assert_eq!((view(&s).bullets[0].kind, s.parries_count), (0, 1));
}

#[test]
fn ducking_avoids_the_beam_and_parrying_it_gives_a_quarter_card() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    (g.boat.stage, g.boat.beam_t, g.boat.fly_t) = (boat::BOAT_BEAM, 20, 100);
    assert!(hits_player(&mut s, 0.0, -100.0, 25.0, 52.5));
    s.ducking = true;
    assert!(!hits_player(&mut s, 0.0, -100.0, 25.0, 52.5));
    (s.x, s.hp, s.parry_timer, s.super_meter) = (0.0, 3, 0.2, 0.0);
    assert!(try_parry(&mut s, -100.0));
    assert!((s.super_meter - EX_COST * 0.25).abs() < 0.01);
    s.parry_timer = 0.2;
    assert!(!try_parry(&mut s, -100.0), "enfriamiento de 0.4 s");
}

#[test]
fn a_gun_bullet_dies_on_the_player_and_leaves_its_burst() {
    let mut s = start(DIFF_NORMAL, 4);
    game(&mut s).gunner.bullets.add(Proj { kind: 1, x: 0.0, y: -100.0, r: 15.0, ttl: 1.0, ..Proj::default() });
    assert!(hits_player(&mut s, 0.0, -100.0, 25.0, 52.5));
    let v = view(&s);
    assert_eq!((v.bullets[0].kind, v.fx[0].kind), (0, u32::from(fx::FX_BULLET_DIE)));
    assert!(!hits_player(&mut s, 0.0, -100.0, 25.0, 52.5));
}

/// `CupheadLevelCamera.Shake`: el barril (8), la mordida (12), la tinta (4), el despegue (15) y el laser (2 mientras dura).
#[test]
fn the_camera_shakes_with_the_heavy_hits() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    (g.boat.stage, g.boat.fly_t) = (boat::BOAT_LAUNCH, 7);
    play(&mut s);
    assert_eq!(s.shake_amount, 15.0);
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    (g.boat.stage, g.boat.beam_t, g.boat.fly_t) = (boat::BOAT_BEAM, 20, 100);
    for _ in 0..40 {
        play(&mut s);
    }
    assert!(s.shake_amount == 2.0 && s.shake_timer < 0.05, "{} {}", s.shake_amount, s.shake_timer);
}
