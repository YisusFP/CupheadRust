//! Calibracion contra Steam (GoldenMasterMod, Normal). `A` = `trace_pirate_20261221_223312`,
//! `B` = `trace_pirate_20261221_223119`; los numeros entre parentesis son el cuadro del trace.
use super::*;

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} != {want}");
}

/// A y B `_boss.csv` `B Pirate;Level`: centro (506.08, 181.34) en f0; el barco sube y baja 50 px cada 240.
#[test]
fn the_pirate_box_bobs_like_in_steam() {
    let mut s = start(DIFF_NORMAL, 1);
    near(s.enemy.x, 506.08, 0.1, "x");
    near(s.enemy.half_w, 97.6, 0.1, "semiancho");
    near(s.enemy.half_h, 118.5, 0.1, "semialto");
    near(s.enemy.y, 181.34, 0.2, "f0");
    let mut f = 0;
    // A `A Boat` y = -139.86 + balanceo: (29) -139.86, (140) -90.7, (240) -132.6
    for (frame, boat_y) in [(29, -139.86), (60, -132.5), (140, -90.7), (240, -132.6)] {
        idle(&mut s, frame - f);
        f = frame;
        near(-139.86 + view(&s).bob, boat_y, 0.3, "balanceo");
    }
}

/// A: `gun_shoot` en f281, disparo en f297 y la bala en (227.19, 22.41) en f300; el segundo de la tanda,
/// 40 cuadros despues del primero (B f283 -> f322: 39).
#[test]
fn the_first_shots_leave_the_gun_at_the_steam_frames() {
    // la tanda "D:1, P:N" de Main siempre empieza igual, sea cual sea la semilla
    let mut s = start(DIFF_NORMAL, 1);
    idle(&mut s, 280);
    assert_eq!(game_ref(&s).gunner.clip, gunner::P_GUN);
    idle(&mut s, 1);
    assert_eq!(game_ref(&s).gunner.clip, gunner::P_SHOOT, "FireGun en f281");
    idle(&mut s, 15);
    assert!(view(&s).bullets.iter().all(|b| b.kind == 0));
    // centro del jugador en Steam al disparar (`p_box` f296): (72.8, -16)
    let mut g = *game(&mut s);
    for _ in 297..=300 {
        g.frame += 1;
        g.step_gunner((72.83, -16.0), DT);
    }
    *game(&mut s) = g;
    let b = view(&s).bullets[0];
    assert!(b.kind != 0);
    near((b.x - 253.9).hypot(b.y - (22.92 + view(&s).bob)), 27.5, 0.6, "550 px/s durante 3 cuadros");
    near(b.x, 227.19, 1.5, "x");
    near(b.y, 22.41, 1.5, "y");
}

/// A `bx Level/Barrel`: x = -52 (f112) y se clava en -66.97 al caer; baja 250 -> -225 en 54 cuadros.
#[test]
fn the_barrel_rolls_every_other_frame_and_drops_like_in_steam() {
    let props = &PROPS[1].barrel;
    let mut b = BarrelState::new(props.move_time);
    for _ in 0..112 {
        b.step(props, -600.0, DT);
    }
    near(b.x, -52.0, 0.3, "f112");
    for _ in 112..119 {
        b.step(props, -600.0, DT);
    }
    near(b.x, -66.97, 0.3, "f119");
    let mut frames_down = 0;
    while b.stage != barrel::BARREL_HOLD {
        b.step(props, -66.0, DT);
        frames_down += 1;
        near(b.x, -66.97, 0.3, "no rueda al caer");
    }
    assert!((54..=56).contains(&frames_down), "{frames_down}");
    near(b.y, -225.0, 0.01, "suelo");
}

/// A `B Pirate_Shark`: mordida pedida en f2122; centro x -1058.1 (+3), -643.7 (+28), -470 (+39..45),
/// -474.1 (+46) y -510 (+55). B f1669 y f2791 dan lo mismo.
#[test]
fn the_shark_bite_and_exit_match_steam() {
    let props = &PROPS[1].shark;
    let mut q = Shark::spawn(props);
    let mut spawn_to_bite = 0;
    while q.stage != shark::SHARK_ATTACK {
        q.step(props, DT);
        spawn_to_bite += 1;
    }
    assert_eq!(spawn_to_bite, 210, "A f1911 -> f2122: 211");
    let want = [(3, -1058.1), (13, -892.0), (28, -643.7), (39, -470.0), (45, -470.0), (46, -474.1), (55, -510.0)];
    let mut k = 0;
    assert!(q.body_x().is_none());
    for (at, x) in want {
        while k < at {
            q.step(props, DT);
            k += 1;
        }
        near(q.body_x().unwrap(), x, 1.6, "mordida");
    }
    while !q.gone() {
        q.step(props, DT);
        k += 1;
    }
    near(k as f32, 46.0 + 145.0, 2.0, "A: sonido de salida f2168 -> f2313");
}

/// A, salto de f1016 (`B NormalHitBox`, y relativa a -210): (+5) 455.2/111.8, (+29) 166.4/-9.1,
/// (+49) -3.3/3.6; resbalando, centro en transform - (40, 16) a 11.6 px por cuadro.
#[test]
fn a_dog_fish_jumps_and_slides_like_in_steam() {
    let props = &PROPS[1].dog;
    let mut d = DogFish::spawn(props.hp, (700.0, 500.0));
    let mut k = 0;
    for (at, x, y, hw, hh) in [
        (5, 455.2, 111.8, 29.4, 56.2),
        (14, 338.1, 226.1, 61.4, 28.0),
        (29, 166.4, -9.1, 60.0, 27.4),
        (49, -3.3, 3.6, 63.7, 28.8),
    ] {
        while k < at {
            d.step(props, false, DT);
            k += 1;
        }
        let b = d.body().unwrap();
        near(b.0, x, 0.3, "x");
        near(b.1 + 210.0, y, 0.3, "y");
        near(b.2, hw, 0.1, "hw");
        near(b.3, hh, 0.1, "hh");
    }
    while k < 59 {
        d.step(props, false, DT);
        k += 1;
    }
    let b = d.body().unwrap();
    near(b.0, -97.5, 1.6, "(+59)");
    near(b.1, -226.0, 0.1, "y resbalando");
    near(b.2, 62.5, 0.1, "hw");
    near(b.3, 20.0, 0.1, "hh");
}

/// A `bx Pirate_Boat_Projectile`, disparo en f9525: cada 6 cuadros desde f9528.
#[test]
fn the_uvula_projectile_loops_like_in_steam() {
    let want = [(346.72, -96.79), (262.95, -156.47), (154.2, -173.14), (51.0, -140.46), (-19.13, -70.94)];
    for (i, (x, y)) in want.into_iter().enumerate() {
        let p = boat::Orbiter { age: 4 + 6 * i as u16 }.pos(300.0, 360.0);
        near(p.0, x, 1.0, "x");
        near(p.1, y, 1.0, "y");
    }
}

/// A: mueca pedida en f9206, `transform_start` f9326, disparos f9525/9645/9765, laser f9988,
/// fin f10168/9 y el siguiente disparo f10428. Aqui el arranque del barco es el cuadro 0 = f9188.
#[test]
fn the_boat_timeline_matches_steam() {
    let props = PROPS[1].boat.as_ref().unwrap();
    let mut b = BoatState::default();
    b.stage = boat::BOAT_PAUSE;
    let (mut launch, mut shots, mut beam_on, mut beam_off) = (0, std::vec::Vec::new(), 0, 0);
    for f in 1..1400u32 {
        let (flying, had, ending, beam) =
            (b.fly_t, b.shots.active().iter().filter(|s| s.age == 1).count(), b.beam_end_t, b.beam_t);
        b.step(props);
        if flying == 0 && b.fly_t > 0 {
            launch = f;
        }
        if had == 0 && b.shots.active().iter().any(|s| s.age == 1) {
            shots.push(f);
            b.shots.clear();
        }
        if beam == 0 && b.beam_t > 0 && beam_on == 0 {
            beam_on = f;
        }
        if ending == 0 && b.beam_end_t > 0 && beam_off == 0 {
            beam_off = f;
        }
    }
    let steam = |f: u32| (f - 9188) as f32;
    near(launch as f32, steam(9326), 1.0, "transform_start");
    for (i, at) in [9525, 9645, 9765].into_iter().enumerate() {
        near(shots[i] as f32, steam(at), 2.0, "disparo");
    }
    near(beam_on as f32, steam(9988), 2.0, "laser");
    near(beam_off as f32, steam(10168), 2.0, "fin del laser");
    near(shots[3] as f32, steam(10428), 2.0, "segunda vuelta");
}

/// A `B Ully;Level` (x - 330) alrededor del disparo de f9525, y `bx Beam Root/Pirate_Boat_Beam`.
#[test]
fn the_uvula_and_the_beam_boxes_match_steam() {
    let mut b = BoatState::default();
    (b.stage, b.fly_t) = (boat::BOAT_SPIT, 100);
    near(b.uvula().unwrap().0 - 330.0, 270.0, 0.1, "quieta");
    near(b.uvula().unwrap().1, -49.9, 0.1, "y");
    // (9507) 300, (9514) 328.5, (9525) 150.7, (9537) 260
    for (k, dx) in [(0, 300.0), (7, 328.5), (18, 150.7), (30, 260.0), (33, 270.0)] {
        b.uvula_t = 1 + k;
        near(b.uvula().unwrap().0 - 330.0, dx, 0.1, "disparando");
    }
    assert_eq!((boat::BEAM_X, boat::BEAM_Y, boat::BEAM_HW), (-510.0, -64.86, 1000.0));
    (b.beam_t, b.beam_end_t) = (3, 0);
    assert_eq!(b.beam_half(), Some(20.0));
    b.beam_t = 60;
    assert_eq!(b.beam_half(), Some(64.0));
    b.beam_end_t = 3;
    assert_eq!(b.beam_half(), Some(50.0));
    b.beam_end_t = 9;
    assert_eq!(b.beam_half(), Some(5.0));
}

/// A `B Pirate_Squid`: sale en f4313 en x = -123.65; la caja (y + 200) esta en -38.91 a los 52 cuadros, en
/// -40 a los 61 (f7689, segundo pulpo) y se enciende con el sonido de tinta (f4352).
#[test]
fn the_squid_bobs_and_opens_like_in_steam() {
    let props = &PROPS[1].squid;
    let mut rng = 3;
    let mut q = Squid::spawn(props, &mut rng);
    let mut s = start(DIFF_NORMAL, 1);
    game(&mut s).squid = q;
    let mut g = *game(&mut s);
    for k in 0..=61 {
        g.step_squid(&mut rng, (-600.0, 0.0, 1.0, 1.0), DT);
        q = g.squid;
        match k {
            38 => assert_eq!(q.stage, squid::SQUID_ENTER),
            39 => assert_eq!(q.stage, squid::SQUID_ATTACK),
            52 => near(q.y() + 200.0, -38.91, 0.05, "(+52)"),
            61 => near(q.y() + 200.0, -40.0, 0.05, "(+61)"),
            _ => {}
        }
    }
    assert!(g.blobs.active().iter().any(|b| b.kind != 0));
}

/// A: `boat_cannon` en f2467 y bala en f2555 desde (205, -244.86 + balanceo + 2), a 850 px/s:
/// `bx` x = 190.83 (+1) y 20.83 (+13).
#[test]
fn the_cannon_fires_and_flies_like_in_steam() {
    let mut s = start(DIFF_NORMAL, 1);
    let mut g = *game(&mut s);
    g.dir.state = 2;
    let mut rng = 1;
    g.gunner.restart_cannon(PROPS[1].states[2].cannon.as_ref(), &mut rng);
    let (mut anim, mut fired) = (None, None);
    for f in 0..600u32 {
        g.frame += 1;
        g.step_gunner((-600.0, 0.0), DT);
        if anim.is_none() && g.gunner.cannon_anim > 0 {
            anim = Some(f);
        }
        if let Some(ball) = g.gunner.balls.active().first().filter(|b| b.kind != 0) {
            let at = *fired.get_or_insert(f);
            if f == at {
                near(ball.x, 205.0, 0.01, "x");
                near(ball.y, -242.86 + g.bob(), 0.01, "y");
            } else if f == at + 13 {
                near(ball.x, 20.83, 0.1, "850 px/s");
                break;
            }
        }
    }
    near((fired.unwrap() - anim.unwrap()) as f32, 88.0, 0.1, "FireCannon");
}

/// A: el ultimo tiro suena en f518 y la pistola se guarda en f530 (B: f491 y f501); el tiro no corta su animacion.
#[test]
fn the_gun_is_put_away_after_the_last_shot_ends() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    g.gunner.fire_gun();
    g.gunner.end_gun();
    let mut fired = 0;
    for f in 1..60 {
        let g = game(&mut s);
        g.step_gunner((0.0, -100.0), DT);
        if fired == 0 && g.gunner.bullets.used() > 0 {
            fired = f;
        }
        if g.gunner.clip == gunner::P_GUN_END {
            assert!((9..=12).contains(&(f - fired)), "disparo en {fired}, guarda en {f}");
            return;
        }
    }
    panic!("no guardo la pistola");
}

/// A: `whistle_start` en f701 y otra vez quieto en f851, en los ocho silbidos.
#[test]
fn a_whistle_lasts_150_frames() {
    let mut s = start(DIFF_NORMAL, 1);
    game(&mut s).gunner.whistle(3);
    let n = (1..400).find(|_| {
        let g = game(&mut s);
        g.step_gunner((0.0, -100.0), DT);
        g.gunner.clip == gunner::P_IDLE
    });
    assert_eq!(n, Some(150));
}
