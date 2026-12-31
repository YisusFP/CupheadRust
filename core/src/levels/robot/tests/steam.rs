//! Lo que hace el nivel comparado, cuadro a cuadro, con las trazas de Steam (`trace_robot_20261221_*`, Regular).
//! Los datos van aqui: no lee archivos.
use super::*;
use crate::levels::robot::hits::{CHEST, HATCH, HEAD, HEART};

pub fn near(a: (f32, f32), b: (f32, f32), tol: f32, what: &str) {
    assert!((a.0 - b.0).abs() <= tol && (a.1 - b.1).abs() <= tol, "{what}: {a:?} != {b:?}");
}

/// Pelea recien empezada, sin nada mas en pantalla.
pub fn fight() -> Box<GameState> {
    let mut s = new_fight(DIFF_NORMAL, 3);
    run_until(&mut s, 2.0, "entrada", |g| g.frame > INTRO_FRAMES);
    s
}

pub fn hit(s: &mut GameState, id: u8, dmg: f32) {
    game(s).target = id;
    apply_damage(s, dmg);
}

pub fn place(s: &mut GameState, x: f32, y: f32) {
    let m = &mut game(s).rig.plane.motor;
    (m.x, m.y, m.target_x, m.target_y) = (x, y, x, y);
}

/// El iman ya arriba, tirando desde este cuadro.
fn pulling(s: &mut GameState) {
    let g = game(s);
    g.giant.chest_hp = 0.0;
    g.giant.hatch_hp = 0.0;
    g.arms = Arms::default();
    (g.arms.kind, g.arms.step) = (arms::MAGNET, 3);
    (g.arms.x, g.arms.y) = (-387.0, -76.0);
    g.arms.hold_for_test(1000);
}

#[test]
fn magnet_pulls_like_in_steam() {
    // 232817, cuadros 1292 a 1342: el jugador solo toca "abajo" entre 1299 y 1306 y entre 1320 y 1326
    let mut s = fight();
    pulling(&mut s);
    place(&mut s, -571.9, -218.83);
    game(&mut s).rig.plane.motor.target_x = -570.0;
    let real = [(1302, -552.7, -207.5), (1312, -532.7, -217.6), (1322, -515.5, -192.3), (1332, -500.8, -197.0)];
    for f in 1293..=1332 {
        let mut input = idle_input();
        input.move_y = -(((1299..=1306).contains(&f) || (1320..=1326).contains(&f)) as i8);
        game(&mut s).rig.plane.status.health = 3;
        frame(&mut s, &input);
        for r in real.iter().filter(|r| r.0 == f) {
            near((s.x, s.y), (r.1, r.2), 1.5, "avion");
        }
    }
}

#[test]
fn the_plane_can_fly_away_from_the_magnet() {
    // 0.5 * 1050 px/s un cuadro si y otro no: 262 px/s contra los 520 del avion
    let mut s = fight();
    pulling(&mut s);
    place(&mut s, -300.0, 0.0);
    let mut input = idle_input();
    input.move_x = 1;
    for _ in 0..60 {
        game(&mut s).rig.plane.status.health = 3;
        frame(&mut s, &input);
    }
    assert!((-85.0..-20.0).contains(&s.x), "{}", s.x);
}

/// Centro del avion cada 12 cuadros desde el 2851 de la 232817.
#[rustfmt::skip]
const DODGE: [(i16, i16); 40] = [
    (-369, -257), (-389, -167), (-389, -63), (-389, 41), (-408, 137), (-488, 117), (-560, 78), (-567, -18), (-499, -100),
    (-416, -160), (-313, -165), (-209, -165), (-106, -165), (-3, -160), (44, -82), (17, 12), (-58, 91), (-147, 134),
    (-251, 136), (-354, 138), (-419, 208), (-464, 296), (-550, 317), (-587, 259), (-580, 230), (-580, 131), (-575, -8),
    (-487, -61), (-384, -63), (-280, -63), (-176, -63), (-72, -63), (32, -63), (125, -29), (132, 73), (50, 174),
    (-28, 252), (-126, 271), (-212, 219), (-244, 126),
];

#[test]
fn heli_bombs_curve_into_the_plane_like_in_steam() {
    let mut s = fight();
    let g = game(&mut s);
    (g.giant.head_hp, g.giant.chest_hp, g.giant.hatch_hp) = (1.0, 1.0, 1.0);
    g.stage = HELI;
    g.spawn_bomb(-1043.6, 141.0, 1.0, 0);
    let real = [
        (60, -780.1, 126.8),
        (120, -515.0, 44.2),
        (180, -248.5, -97.9),
        (240, -96.0, 94.7),
        (300, -363.6, 261.6),
        (360, -526.9, 52.1),
        (420, -251.8, -83.9),
    ];
    g.step_foes((0.0, 0.0), DT); // el cuadro en que nace
    for n in 1..=420usize {
        let (i, k) = (n / 12, (n % 12) as f32 / 12.0);
        let (a, b) = (DODGE[i], DODGE[(i + 1).min(39)]);
        let at = |a: i16, b: i16| a as f32 + (b - a) as f32 * k;
        g.step_foes((at(a.0, b.0), at(a.1, b.1)), DT);
        for r in real.iter().filter(|r| r.0 == n) {
            near((g.bombs[0].x, g.bombs[0].y), (r.1, r.2), 9.0, "bomba"); // el avion va interpolado
        }
    }
}

#[test]
fn hatch_bombs_keep_their_first_push_then_ease_into_the_chase() {
    let mut s = fight();
    let g = game(&mut s);
    g.giant.hatch_hp = 0.0;
    g.spawn_bomb(250.8, -226.0, -1.0, 60);
    for _ in 0..61 {
        g.step_foes((-300.0, 200.0), DT);
    }
    assert!((g.bombs[0].x - 0.8).abs() < 5.0 && g.bombs[0].y == -226.0);
    for _ in 0..30 {
        g.step_foes((-300.0, 200.0), DT);
    }
    let b = g.bombs[0];
    assert!(b.vy > 20.0 && b.vy < 160.0, "la persecucion entra poco a poco: {}", b.vy);
}

#[test]
fn bombs_blow_up_against_the_heart_and_each_other() {
    let mut s = fight();
    let g = game(&mut s);
    let (x, y, ..) = g.target_box(CHEST).unwrap();
    g.spawn_bomb(x - 8.0, y, -1.0, 60); // el circulo va 42 px por delante
    g.step_foes((0.0, 0.0), DT);
    assert!(g.bombs[0].blast > 0);
    // 232817: la bomba revienta con 25 de dano guardado, pero la vida del corazon no baja
    assert_eq!(g.giant.chest_hp, 150.0);
    g.bombs = [Bomb::default(); N_BOMBS];
    g.spawn_bomb(-400.0, 300.0, 1.0, 60);
    g.spawn_bomb(-340.0, 300.0, -1.0, 60);
    g.step_foes((0.0, 0.0), DT);
    assert!(g.bombs[0].blast > 0 && g.bombs[1].blast > 0);
}

#[test]
fn laser_aims_from_its_own_root() {
    // 232745: del centro de la caja de la cabeza al del avion, dos cuadros antes de `robot_raygun_charge` (453, 758 y
    // 1381), y angulo del poligono que salio. Apuntando desde la caja se iba hasta 8 grados.
    let cases = [((-158.6, -348.5), 73.05), ((-237.2, -280.2), 55.9), ((-733.2, -478.8), 34.55)];
    for (i, (d, real)) in cases.into_iter().enumerate() {
        let mut h = head::Head::default();
        h.aim((0.0, 0.0), d);
        assert!((h.laser_deg - real).abs() < 0.2, "caso {i}: {} != {real}", h.laser_deg);
    }
}

#[test]
fn cannon_fires_every_two_seconds_and_only_rests_after_the_whole_list() {
    // 233027: antena fuera en 1983 y salvas en 2099, 2224, 2350, 2475 y 2631 (sin pausas): S1 S2 S4 S5 S1
    let mut s = fight();
    (game(&mut s).giant.head_hp, game(&mut s).giant.chest_hp) = (0.0, 9999.0);
    game(&mut s).head_broke();
    game(&mut s).giant.head.string_for_test(0, 0);
    let off = game_ref(&s).giant.head.off_at;
    let mut at = std::vec![];
    while at.len() < 14 {
        safe_frame(&mut s);
        let g = game_ref(&s);
        if g.giant.head.cannon_at == g.frame {
            at.push(g.frame - off);
        }
        assert!(g.frame < 6000);
    }
    let real = [116, 241, 367, 492, 648];
    for (i, r) in real.iter().enumerate() {
        assert!(at[i].abs_diff(*r) <= 2, "salva {i}: {} != {r}", at[i]);
    }
    let gaps: std::vec::Vec<u32> = at.windows(2).map(|w| w[1] - w[0]).collect();
    // cinco grupos de dos salvas: solo tras pedir la decima toca `attackDelayRange` (3 a 5.5 s)
    assert!(gaps[..9].iter().all(|g| *g <= 160), "{gaps:?}");
    assert!((180..=370).contains(&gaps[9]), "{gaps:?}");
    assert!(gaps[10..].iter().all(|g| *g <= 160), "{gaps:?}");
}

#[test]
fn twisty_arms_only_hurt_when_they_cross() {
    // 232817: aparecen en 1824, el collider se enciende en 1940, se paran en x = -309 y se van en 2095
    let mut s = fight();
    let g = game(&mut s);
    g.giant.chest_hp = 0.0;
    g.arms.kind = arms::TWISTY;
    g.arms.hold_for_test(1);
    let (mut solid_at, mut back_at) = (0u32, 0u32);
    for n in 0..300 {
        safe_frame(&mut s);
        let a = game_ref(&s).arms;
        if a.hurt_box().is_some() && solid_at == 0 {
            solid_at = n;
            assert!((a.x + 1035.0).abs() < 4.0);
        }
        if a.step == 5 && back_at == 0 {
            back_at = n;
            assert!((a.x + 309.0).abs() < 0.5);
        }
    }
    assert!(solid_at.abs_diff(116) <= 2, "{solid_at}");
    assert!((back_at - solid_at).abs_diff(155) <= 2, "{back_at}");
}

#[test]
fn first_arms_come_four_seconds_after_the_chest_breaks() {
    // `robot_magnet_arms_start` 299, 300 y 301 cuadros despues del pecho (el iman lleva 60 abajo) y sube a los 430
    for seed in 1..12 {
        let mut s = new_fight(DIFF_NORMAL, seed);
        run_until(&mut s, 2.0, "entrada", |g| g.frame > INTRO_FRAMES);
        hit(&mut s, CHEST, 9999.0);
        let broke = game_ref(&s).frame;
        run_until(&mut s, 6.0, "brazos", |g| g.arms.step == 1);
        assert_eq!(game_ref(&s).frame - broke, 240);
        if game_ref(&s).arms.kind == arms::MAGNET {
            run_until(&mut s, 6.0, "sube", |g| g.arms.step == 2);
            assert!((game_ref(&s).frame - broke).abs_diff(430) <= 2);
        }
    }
}

#[test]
fn heart_waits_for_the_head_to_finish_its_turn() {
    // ultima pieza sin vida en 1747 y 2008; el collider del corazon se enciende en 1808 y 2069
    let mut s = fight();
    for id in [CHEST, HATCH, HEAD] {
        hit(&mut s, id, 9999.0);
    }
    let broke = game_ref(&s).frame;
    run_until(&mut s, 3.0, "corazon", |g| g.target_box(HEART).is_some());
    assert_eq!(game_ref(&s).frame - broke, 61);
}

#[test]
fn the_head_without_antenna_leaves_room_above() {
    let mut s = fight();
    let above = (290.0, 300.0, 37.5, 25.0);
    assert!(game(&mut s).touch_player(above));
    game(&mut s).giant.head_hp = 0.0;
    game(&mut s).head_broke();
    run_until(&mut s, 6.0, "canon", |g| g.giant.head.cannon_at > 0);
    for _ in 0..20 {
        safe_frame(&mut s);
    }
    let g = game(&mut s);
    g.shots.clear();
    assert!(!g.touch_player(above));
    // y por delante sobresale: `Body/Head` va de 106 a 371
    assert!(g.touch_player((120.0, 100.0, 37.5, 25.0)));
}
