//! Sigue a `steam.rs`: caida del robot, cabeza, Dr. Kahl y lo que frena o no las balas.
use super::steam::{fight, hit, near};
use super::*;
use crate::levels::robot::hits::{HELI_BODY, ID_END, ORB0};
use crate::levels::robot::inventor::{ATTACK, DIVE, REST};

#[test]
fn small_head_can_be_hit_while_the_robot_falls() {
    // 232817: el corazon muere en 2607, la cabeza asoma en 2770 con la caja en (59.1, 161.6) y sale en 2844;
    // la vida del jefe baja de 1260 a 1236 por el camino
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    run_until(&mut s, 4.0, "cabeza", |g| g.target_box(HELI_BODY).is_some());
    assert_eq!(game_ref(&s).t, 163);
    let b = game_ref(&s).target_box(HELI_BODY).unwrap();
    near((b.0, b.1), (59.1, 161.6), 0.1, "caja");
    assert!(game(&mut s).touch_player((60.0, 160.0, 5.0, 5.0)));
    for _ in 0..20 {
        safe_frame(&mut s);
    }
    let b = game_ref(&s).target_box(HELI_BODY).unwrap();
    near((b.0, b.1), (-206.4, 161.6), 2.0, "cuadro 2790");
    // 233027: con el super se la tumba ahi mismo y empieza la fase 3
    hit(&mut s, HELI_BODY, 139.0);
    assert_eq!(game_ref(&s).stage, FALLING);
    hit(&mut s, HELI_BODY, 2.0);
    assert_eq!((game_ref(&s).stage, game_ref(&s).inv.step), (INVENTOR, DIVE));
    // al zambullirse sigue lastimando y recibiendo dano
    safe_frame(&mut s);
    assert!(game_ref(&s).target_box(HELI_BODY).is_some());
}

#[test]
fn kahl_bobs_along_the_same_wave() {
    // 233027: `transform` desde que llega a su sitio (3011); el primer ataque empieza en 3200 y acaba en 3860
    let real = [
        (3071, 120.0, -9.9),
        (3131, 120.0, 78.9),
        (3191, 120.0, 6.1),
        (3251, 125.0, -25.6),
        (3311, 113.5, -65.4),
        (3371, 111.0, -3.6),
        (3431, 143.7, 133.8),
        (3491, 112.0, 187.9),
        (3551, 101.8, 93.5),
        (3611, 143.1, -59.2),
        (3671, 118.9, -130.0),
        (3731, 97.7, -53.5),
        (3791, 139.6, 99.8),
        (3851, 125.9, 188.8),
    ];
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    game(&mut s).start_inventor();
    run_until(&mut s, 3.0, "en su sitio", |g| g.inv.step > 1);
    let first = 3010;
    for f in first + 1..3852 {
        safe_frame(&mut s);
        let g = game(&mut s);
        if g.inv.step == ATTACK {
            g.inv.stretch_for_test(900);
        }
        for r in real.iter().filter(|r| r.0 == f) {
            near((g.inv.x, g.inv.y), (r.1, r.2), 6.0, "Dr. Kahl");
        }
    }
}

#[test]
fn kahl_rests_as_long_as_in_steam() {
    // del fin de un ataque a la carga del siguiente: 118 y 115 cuadros (233027), y nunca mas de 2 s y una vuelta
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    game(&mut s).start_inventor();
    let mut rests = std::vec![];
    let mut since = 0;
    for _ in 0..12000 {
        let before = game_ref(&s).inv.step;
        safe_frame(&mut s);
        let step = game_ref(&s).inv.step;
        since = if step == REST {
            since + 1
        } else {
            0.max(if before == REST {
                rests.push(since);
                0
            } else {
                0
            })
        };
    }
    assert!(rests.len() > 8 && rests.iter().all(|r| (81..=181).contains(r)), "{rests:?}");
}

#[test]
fn lasers_and_walls_stop_the_bullets() {
    // 232817: `player_weapon_peashot_miss` a lo largo del haz (552 a 665) y contra las paredes (4137 en adelante);
    // 232745: las bombas de 552, 582, 620 y 657 estallan en el haz
    let mut s = fight();
    let probe = Probe::Box(-200.0, 200.0, 18.0, 9.5);
    assert!(!game_ref(&s).blocks(probe));
    run_until(&mut s, 5.0, "haz", |g| g.giant.head.laser_live(g.props()));
    let g = game(&mut s);
    g.orbs = Default::default();
    let t = g.laser_triangle();
    let mid = ((t[0].0 + t[1].0 + t[2].0) / 3.0, (t[0].1 + t[1].1 + t[2].1) / 3.0);
    assert!(g.blocks(Probe::Box(mid.0, mid.1, 18.0, 9.5)) && g.blocks(Probe::Circle(mid.0, mid.1, 6.0)));
    g.giant.head.laser_off();
    assert!(!g.blocks(Probe::Box(mid.0, mid.1, 18.0, 9.5)));
    g.inv.blocks[0] = inventor::Block { age: 120, dir: 1 };
    let (x, _) = g.inv.blocks[0].pos(g.props());
    assert!(g.blocks(Probe::Box(x, 250.0, 18.0, 9.5)));
}

#[test]
fn only_the_rays_of_the_orb_hurt() {
    // `Robot_Orb.prefab`: `DamagesType.Player` 0. En las tres trazas el avion atraviesa siete veces un orbe, hasta 56 px
    // dentro, sin perder vida; y las balas le suenan a golpe (`H Robot_Orb`, 4 de dano)
    let mut s = fight();
    run_until(&mut s, 12.0, "orbe", |g| g.orbs[0].age == 100);
    let o = game_ref(&s).orbs[0];
    let on_it = (o.x, o.y, 37.5, 25.0);
    assert!(game_ref(&s).target_box(ORB0).is_some() && !game(&mut s).touch_player(on_it));
    // los rayos salen 60 + 72 cuadros despues que el (`robot_orb_spark_start` y `robot_orb_spark_loop`)
    let (born, p) = (game_ref(&s).frame - 98, &PROPS[1]);
    run_until(&mut s, 3.0, "rayos", |g| g.orbs[0].lasers(p).is_some());
    assert!((132..=133).contains(&(game_ref(&s).frame - born)), "{}", game_ref(&s).frame - born);
    let o = game_ref(&s).orbs[0];
    assert!(game(&mut s).touch_player((o.x, o.y + 200.0, 37.5, 25.0)));
}

#[test]
fn kahl_takes_each_hit_once() {
    // la maquina y el doctor comparten `DamageReceiver`: cada mordisco del EX quita 15 (233027, 3989 a 4080)
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    game(&mut s).start_inventor();
    run_until(&mut s, 4.0, "Dr. Kahl", |g| g.inv.boxes().is_some_and(|(_, c)| c.is_some()));
    let g = game_ref(&s);
    let (a, Some(b)) = g.inv.boxes().unwrap() else { unreachable!() };
    let both = Probe::Box(a.0, (a.1 + b.1) / 2.0, 60.0, 60.0);
    assert!(both.hits_box(a.0, a.1, a.2, a.3) && both.hits_box(b.0, b.1, b.2, b.3));
    assert_eq!((0..ID_END).filter(|&id| g.touches(id, both)).count(), 1);
}

#[test]
fn gems_are_spent_on_the_plane_and_shots_fly_on() {
    // `CollisionDeath.Player`: 1 en `Robot_Gem_Projectile`, 0 en las balas del canon y de los brazos
    let mut s = fight();
    let g = game(&mut s);
    g.spawn_shot(foes::NUT, 0.0, 300.0, 180.0, 300.0);
    assert!(g.touch_player((0.0, 300.0, 10.0, 10.0)) && g.touch_player((0.0, 300.0, 10.0, 10.0)));
    g.stage = INVENTOR;
    g.inv.waves[0] = inventor::Wave { age: 20, color: 1, ..Default::default() };
    let (x, y, _) = g.inv.waves[0].bullet(&PROPS[1], 3);
    assert!(g.touch_player((x, y, 2.0, 2.0)) && !g.touch_player((x, y, 2.0, 2.0)));
    assert_eq!(g.inv.waves[0].gone, 1 << 3);
}
