//! Cuadro `f` de la traza = `f` actualizaciones del nivel desde `WALLOP!`.
use super::*;

#[test]
fn the_player_starts_on_the_handcar() {
    // 235541 f0: (-330, -252.9975), tapa = `HandCar.y` - 15
    let s = arena(1, DIFF_NORMAL);
    let g = game_ref(&s);
    assert_eq!((s.x, s.y), (-330.0, g.cart.top()));
    assert!(g.cart.surface().in_reach(s.x));
}

#[test]
fn the_specter_volleys_on_the_steam_frames() {
    // 235541: `attack_start` en f135 y f377; ojos en f155, f185, f215, f245 y f275; `idle` en f291
    let mut s = arena(1, DIFF_NORMAL);
    let (mut starts, mut shots, mut before) = ([0u32; 2], [0u32; 10], (specter::INTRO, 0));
    let (mut n_starts, mut n_shots) = (0, 0);
    for f in 1..=520 {
        update(&mut s, DT);
        let g = game_ref(&s);
        let eyes = g.eyes.active().iter().filter(|e| e.alive).count();
        if g.specter.clip == specter::ATTACK_START && before.0 != specter::ATTACK_START {
            starts[n_starts] = f;
            n_starts += 1;
        }
        // los ojos viven mas de 4 s: en esta ventana el numero solo crece
        if eyes > before.1 && n_shots < 10 && f < 420 {
            shots[n_shots] = f;
            n_shots += 1;
        }
        before = (g.specter.clip, eyes);
    }
    near(starts[0] as f32, 135.0, 2.0, "primer ataque");
    near(starts[1] as f32, 377.0, 4.0, "segundo ataque");
    for (i, want) in [155.0, 185.0, 215.0, 245.0, 275.0].into_iter().enumerate() {
        near(shots[i] as f32, want, 3.0, "ojo");
    }
}

#[test]
fn an_eye_bounces_along_the_steam_path() {
    // 235541, ojo nacido en f186 (`EyeRoot` B): cima 73.5 (f218, f287), fondo -268.1 (f251..f256), x = -4.38 px/cuadro
    let s = arena(1, DIFF_NORMAL);
    let mut cart = game_ref(&s).cart;
    cart.x = -5000.0; // en la traza este ojo no toca el vagon
    let mut eye = specter::Eye::new(specter::EYE_B, 4.336, 0.53, 73.5, 3.5);
    let path = [
        (210, 294.6, 52.2),
        (234, 189.4, -20.4),
        (240, 163.1, -102.2),
        (250, 119.3, -267.8),
        (260, 75.4, -199.4),
        (270, 31.6, -45.7),
    ];
    let mut f = 186;
    for (at, x, y) in path {
        while f < at {
            eye.step(&cart, DT);
            f += 1;
        }
        near(eye.x, x, 6.0, "ojo x");
        near(eye.y, y, 16.0, "ojo y");
    }
}

#[test]
fn the_handcar_moves_and_bumps_like_steam() {
    let s = arena(1, DIFF_NORMAL);
    let mut cart = game_ref(&s).cart;
    let mut clock = 0.0;
    let step = |cart: &mut cart::Cart, clock: &mut f32| {
        *clock += DT;
        cart.step(*clock, DT);
    };
    // 235541 `L HandCar`: botes en f18 (-236.94), f30 (-238), f63 (-236.96)
    for f in 1..=63 {
        step(&mut cart, &mut clock);
        match f {
            18 => near(cart.y, -236.94, 0.4, "bote f18"),
            30 => near(cart.y, -238.0, 0.01, "plano f30"),
            63 => near(cart.y, -236.96, 0.4, "bote f63"),
            _ => {}
        }
    }
    // 235541: valvula derecha en f1231; x en f1232, f1240, f1260, f1280, f1300 y f1323
    cart.activate(cart::RIGHT);
    let mut f = 1231;
    for (at, x) in [(1232, -377.27), (1240, -284.43), (1260, -121.49), (1280, -36.92), (1300, -4.96), (1323, 0.0)] {
        while f < at {
            step(&mut cart, &mut clock);
            f += 1;
        }
        near(cart.x, x, 1.0, "vagon");
    }
    assert!(!cart.moving, "las valvulas vuelven al terminar el viaje");
}

#[test]
fn valves_follow_the_cart_and_move_it_one_stop() {
    let s = arena(1, DIFF_NORMAL);
    let mut cart = game_ref(&s).cart;
    // escena: valvulas en (-623, -198) y (-148, -198)
    assert_eq!((cart.valve(cart::LEFT), cart.valve(cart::RIGHT)), ((-623.0, -198.0), (-148.0, -198.0)));
    for (side, pos) in [(cart::LEFT, 0), (cart::RIGHT, 1), (cart::RIGHT, 2), (cart::RIGHT, 2), (cart::LEFT, 1)] {
        cart.activate(side);
        for i in 0..100 {
            cart.step(i as f32 * DT, DT);
        }
        assert_eq!(cart.pos, pos);
        near(cart.x, (pos as f32 - 1.0) * 390.0, 0.01, "parada");
    }
}

#[test]
fn pumpkins_cross_on_the_steam_clock() {
    // 235541: calabazas vistas en f330 (|x| = 736.7) y f666 (|x| = 656.7), centro y = 287.09
    let mut s = arena(1, DIFF_NORMAL);
    for f in 1..=666 {
        update(&mut s, DT);
        if f == 330 || f == 666 {
            let g = game_ref(&s);
            let want = if f == 330 { 736.7 } else { 656.7 };
            let p = g.pumpkins.list.active().iter().filter(|p| p.alive && !p.dying);
            let p = p.min_by_key(|p| p.t as u32 * 100 + (p.t * 100.0) as u32 % 100).expect("calabaza");
            near(p.x.abs(), want, 8.0, "calabaza x");
            near(p.circle().1, 287.09, 0.1, "calabaza y");
        }
    }
}

#[test]
fn the_skeleton_head_follows_its_clips() {
    // 235541: entra en f1516 con la cabeza en x = -14; `B Skeleton/Head` en f1620, f1686 y f1740
    let mut s = arena(1, DIFF_NORMAL);
    let p = &PROPS[1].skeleton;
    let mut k = skeleton::Skeleton::new(p.hp);
    k.start();
    let mut f = 1516;
    for (at, x, y) in [(1590, -24.0, 196.0), (1620, 8.7, 179.3), (1686, -75.3, 183.5), (1740, -144.1, 126.4)] {
        while f < at {
            k.step(p, &mut s, DT);
            f += 1;
        }
        let (hx, hy) = k.head().expect("cabeza");
        near(hx, x, 16.0, "cabeza x");
        near(hy, y, 12.0, "cabeza y");
    }
    while f < 1760 {
        k.step(p, &mut s, DT);
        f += 1;
    }
    // palmada: cajas en x = -459 / 431, y = -144
    assert!(k.slapping());
    assert_eq!(k.hands_x(), (-459.0, 431.0));
}

#[test]
fn the_skeleton_leaves_at_the_end_of_an_idle_loop() {
    // 235541: con la vida llena sale en f1832 (entro en f1516) y deja de verse en f1867; vuelve en f1989
    let mut s = arena(1, DIFF_NORMAL);
    let p = &PROPS[1].skeleton;
    let mut k = skeleton::Skeleton::new(p.hp);
    k.start();
    let (mut left, mut gone, mut back, mut before) = (0, 0, 0, k.clip);
    for f in 1517..=2000 {
        k.step(p, &mut s, DT);
        if k.clip != before {
            match k.clip {
                skeleton::LEAVING if left == 0 => left = f,
                skeleton::HIDDEN if gone == 0 => gone = f,
                skeleton::COMING if back == 0 => back = f,
                _ => {}
            }
            before = k.clip;
        }
    }
    near(left as f32, 1832.0, 11.0, "Out");
    near(gone as f32, 1867.0, 11.0, "se oculta");
    near(back as f32, 1989.0, 11.0, "vuelve");
}

#[test]
fn ghouls_attack_and_sweep_like_steam() {
    // 235541: entran en f3550, `attack_start` en f3686, rayo en f3853; caja del rayo en f3900..f4008
    let s = arena(1, DIFF_NORMAL);
    drop(s);
    let p = &PROPS[1].ghouls;
    let mut rng = 1;
    let mut g = ghouls::Ghouls::new(p.hp, &mut rng);
    g.start(p);
    let (mut start, mut beam, mut left) = (0, 0, 0);
    for f in 3551..=3855 {
        g.step(p, DT);
        for i in 0..2 {
            if g.list[i].clip == ghouls::STARTING && start == 0 {
                (start, left) = (f, i);
            }
        }
        if g.list[left].clip == ghouls::BEAM && beam == 0 {
            beam = f;
            break;
        }
    }
    near(start as f32, 3686.0, 4.0, "attack_start");
    // 234937: start->loop = 67 f (60 warning + 5 charge_end); 235541 incluye ~11 f de hitstop (3853)
    near(beam as f32, 3842.0, 4.0, "rayo");
    let side = if left == 0 { 1.0 } else { -1.0 };
    let mut f = 0;
    for (at, x) in [(47, -292.3), (95, 28.6), (155, 267.7), (215, 61.9), (275, -329.4)] {
        while f < at {
            g.step(p, DT);
            f += 1;
        }
        let (bx, by, hw, hh) = g.bolt(left, p).expect("rayo");
        near(bx * side, x, 16.0, "rayo x");
        assert_eq!((by, hw, hh), (-26.0, 115.0, 265.0));
    }
}

#[test]
fn a_cannon_ghost_drops_in_like_steam() {
    // 235541: fantasma en x = 169, `y` 492.5 (f4014) -> 442.5 (f4026): 250 px/s hacia abajo
    let p = &PROPS[1].ghouls;
    let mut ghost = cannons::Cannons::new(&mut 1);
    let mut cart = cart::Cart::new();
    let mut spawned = 0;
    let mut ys = [0.0; 100];
    for f in 0..500 {
        ghost.step(p, true, DT);
        ghost.step_shots(p, (-300.0, -200.0), &mut cart, &mut super::super::fx::Effects::new(), DT);
        if let Some(g) = ghost.ghosts.active().iter().find(|g| g.alive) {
            if spawned == 0 {
                spawned = f;
            }
            if f - spawned < 100 {
                ys[f - spawned] = g.y;
            }
        }
    }
    // el primero: `init_delay` + `cannon_delay` + 27 cuadros tras entrar (235541: f3550 -> f3928)
    near(spawned as f32, 351.0, 3.0, "nace");
    near(ys[0], 85.0, 18.0, "cannonRoot");
    near(ys[30], 500.0, 0.5, "arriba");
    let speed = (ys[92] - ys[98]) / 6.0 * 60.0;
    near(speed, 250.0, 6.0, "velocidad");
}

#[test]
fn the_engine_drives_in_like_steam() {
    // 235541 `A Engine_Boss`: arranca en f5500 desde -1200; x en f5530, f5600, f5650 y f5690
    let p = &PROPS[1].engine;
    let mut e = engine::Engine::new(p.hp);
    e.start();
    let mut rng = 1;
    let mut f = 5500;
    for (at, x) in [(5530, -954.33), (5600, -440.0), (5690, -423.87)] {
        while f < at {
            e.step(p, &mut rng, &mut super::super::fx::Effects::new(), DT);
            f += 1;
        }
        // las muestras salen cada 30 cuadros con un desfase de hasta uno
        if at == 5690 {
            near(e.x, x, 4.0, "locomotora");
        }
    }
}

#[test]
fn colliders_match_the_scene() {
    let s = arena(1, DIFF_NORMAL);
    let g = game_ref(&s);
    // 235541 `B BlindSpecter`: (397, -76) 230 x 220
    assert_eq!(g.main_target(), Some((397.0, -76.0, 230.0, 220.0)));
    // barra total: 425 + 325 + 2 x 200 + 200 (235541 `boss_hp` f0 = 1350)
    assert_eq!((g.life.max_hp, s.enemy.max_hp), (1350.0, 1350.0));
}
