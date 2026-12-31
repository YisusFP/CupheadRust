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

/// Desde el principio, con las tarjetas: el barco se mece, el capitan se rie y la pelea empieza en `WALLOP!`.
#[test]
fn the_ship_is_alive_during_the_cards_and_the_fight_starts_at_wallop() {
    let mut s = test_state(1);
    crate::game_init_pirate(&mut *s, 1);
    crate::game_set_difficulty(&mut *s, DIFF_NORMAL);
    let (mut bobs, mut laughs, mut started) = (std::vec::Vec::new(), 0, 0);
    let mut shot = 0;
    for f in 1..900u32 {
        play(&mut s);
        let v = view(&s);
        if s.intro_state == INTRO_STATE_BATTLE {
            assert_eq!((v.barrel_x, v.barrel_stage), (153.0, 0), "el barril espera");
            bobs.push(v.bob);
            laughs = if v.pirate_clip == u32::from(gunner::P_LAUGH) { laughs + 1 } else { 0 };
            started = f;
        }
        if v.bullets.iter().any(|b| b.kind != 0) {
            shot = f;
            break;
        }
    }
    assert!(bobs.iter().any(|&b| b > 45.0) && bobs.windows(2).all(|w| (w[0] - w[1]).abs() < 1.0), "{bobs:?}");
    // A: la risa va por el cuadro 83 en `Level.Started` y el primer disparo sale en f297
    near_u(laughs, 83, 2, "risa");
    near_u(shot - started, 297, 3, "primer disparo");
}

fn near_u(got: u32, want: u32, tol: u32, what: &str) {
    assert!(got.abs_diff(want) <= tol, "{what}: {got} != {want}");
}

/// `Idle -> Gun_Start` espera a que acabe la vuelta: el disparo sale a su hora y la pistola aparece poco antes.
#[test]
fn the_gun_comes_out_when_the_idle_turn_ends() {
    let mut s = start(DIFF_NORMAL, 1);
    let first = |s: &mut GameState, clip: u8| {
        (0..400).position(|_| {
            idle(s, 1);
            game_ref(s).gunner.clip == clip
        })
    };
    let draw = first(&mut s, gunner::P_GUN_START).unwrap() as u32;
    near_u(draw, 196, 3, "gun_start (A f196, B f197)");
    let shoot = first(&mut s, gunner::P_SHOOT).unwrap() as u32 + draw + 1;
    near_u(shoot, 281, 2, "gun_shoot (A f281)");
}

/// `hit_cr` y `fade_cr`: dos gotas suman aunque la primera aun no se vea entera, y al salir se aclara enseguida.
#[test]
fn ink_adds_up_and_clears_like_the_overlay() {
    let props = &PROPS[1].squid;
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    g.ink.hit(props);
    g.ink.hit(props);
    let mut dark = std::vec::Vec::new();
    for _ in 0..600 {
        g.step_squid(&mut 1, (0.0, 0.0, 1.0, 1.0), DT);
        dark.push(g.ink.dark);
    }
    let held = 24 + 198;
    assert!((dark[24] - 0.8).abs() < 1e-3 && dark[12] > 0.7 && (dark[held] - 0.8).abs() < 0.01);
    assert!(dark[held + 60] < 0.01, "un segundo despues: {}", dark[held + 60]);
    assert_eq!(*dark.last().unwrap(), 0.0);
}

/// `CollisionDeath.OnlyBounds`: la bala que falla revienta en la cubierta (A f2829 y f7366).
#[test]
fn a_gun_bullet_bursts_on_the_deck() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    g.gunner.bullets.add(Proj { kind: 2, x: -300.0, y: -215.0, vy: -300.0, r: 15.0, ttl: 8.0, ..Proj::default() });
    let burst = (0..10).any(|_| {
        g.step_gunner((-600.0, 0.0), DT);
        g.fx.active().iter().any(|f| f.kind == fx::FX_PINK_DIE)
    });
    assert!(burst && g.gunner.bullets.active().iter().all(|b| b.kind == 0));
}

/// A f9326-f9487: la campanilla no se puede danar mientras el barco se transforma.
#[test]
fn the_uvula_opens_when_the_transformation_ends() {
    let props = PROPS[1].boat.as_ref().unwrap();
    let mut b = BoatState::default();
    b.stage = boat::BOAT_PAUSE;
    let mut started = 0;
    let open = (1..600).find(|&f| {
        b.step(props);
        started = if b.fly_t == 1 { f } else { started };
        b.uvula().is_some()
    });
    assert_eq!(open.unwrap() - started, 161);
}

/// En el estado `Boat` el capitan ya no pierde vida, pero `HitFlash` sigue avisando que la bala llego.
#[test]
fn the_pirate_still_flashes_when_he_stops_losing_health() {
    let mut s = start(DIFF_NORMAL, 4);
    apply_damage(&mut s, 1000.0);
    s.enemy.hit_flash = 0.0;
    let hp = s.enemy.hp;
    apply_damage(&mut s, 4.0);
    assert!(s.enemy.hp == hp && s.enemy.hit_flash > 0.0);
}

/// B: K.O. en f5242 y la burbuja sigue girando hasta f5389, donde revienta.
#[test]
fn shots_keep_flying_after_the_knockout_until_the_level_ends() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    (g.boat.stage, g.boat.fly_t, g.life.hp) = (boat::BOAT_SPIT, 300, 1.0);
    g.boat.shots.add(boat::Orbiter { age: 30 });
    float_at(&mut s, -600.0, 300.0);
    apply_damage(&mut s, 5.0);
    assert!(s.level_won && view(&s).shots[0].kind != 0);
    let paused = (WIN_KO_LEN * 60.0) as u32;
    let gone = (1..400).find(|_| {
        play(&mut s);
        view(&s).shots[0].kind == 0
    });
    near_u(gone.unwrap(), paused + 147, 3, "OnLevelEnd");
    assert!(view(&s).fx.iter().any(|f| f.kind == u32::from(fx::FX_BUBBLE_DIE)));
}

/// Steam `223119`/`223312` y `scene_level_pirate.unity`: el collider del barril nace encendido desde f0.
#[test]
fn the_barrel_collider_is_active_before_the_first_drop() {
    let mut s = start(DIFF_NORMAL, 4);
    assert_eq!(game_ref(&s).barrel.stage, barrel::BARREL_MOVE);
    assert!(circle_hits(&mut s, 153.0, 250.0, 10.0));
    assert!(game_ref(&s).target == Target::Barrel);
    assert!(hits_player(&mut s, 153.0, 250.0, 25.0, 52.5));
}

/// `Pirate_DogFish.prefab` tiene `HitFlash` en `NormalHitBox`; con dano no letal destella y luego se apaga.
#[test]
fn a_dog_flashes_when_hurt_without_dying() {
    let mut s = start(DIFF_NORMAL, 4);
    let mut d = DogFish::spawn(3.0, (700.0, 500.0));
    d.damage(2.0);
    assert_eq!(d.stage, dogfish::DOG_JUMP);
    game(&mut s).dogs.add(d);
    assert_eq!(view(&s).dogs[0].lit, 1);
    for _ in 0..10 {
        game(&mut s).step_dogs(DT);
    }
    assert_eq!(view(&s).dogs[0].lit, 0);
}

/// Steam `223119`/`223312`: las balas de la pistola conservan fija su rotacion de disparo aunque el barco se balancee.
#[test]
fn gun_bullets_keep_their_firing_angle_while_the_boat_bobs() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    g.gunner.bullets.add(Proj { kind: 1, x: 200.0, y: 20.0, vx: -550.0, vy: 110.0, r: 15.0, ttl: 8.0, ..Proj::default() });
    let a0 = view(&s).bullets[0].angle;
    for _ in 0..30 {
        play(&mut s);
    }
    let b = view(&s).bullets[0];
    assert!(b.kind != 0 && (b.angle - a0).abs() < 1e-4, "{a0} != {}", b.angle);
}

/// `PirateLevelBoat.cs` (`DamagesType.OnlyPlayer`) y Steam `223312` f3300..3312: las balas de canon no danan perros.
#[test]
fn cannonballs_do_not_destroy_dogfish() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    let mut d = DogFish::spawn(3.0, (700.0, 500.0));
    (d.stage, d.x, d.y, d.t) = (dogfish::DOG_SLIDE, -500.0, -210.0, 60);
    g.dogs.add(d);
    g.gunner.balls.add(Proj { kind: 1, x: -500.0, y: -226.0, vx: -850.0, r: 42.0, ttl: 8.0, ..Proj::default() });
    for _ in 0..10 {
        play(&mut s);
    }
    assert_eq!(view(&s).dogs[0].stage, u32::from(dogfish::DOG_SLIDE));
}
