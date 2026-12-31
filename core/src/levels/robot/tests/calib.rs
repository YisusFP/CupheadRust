//! Valores medidos en Steam (Regular). Cada prueba cita traza y cuadro; no lee archivos.
use super::*;
use crate::levels::robot::hits::{HATCH, HEAD};
use crate::levels::robot::inventor::{Block, Wave};

fn near(a: (f32, f32), b: (f32, f32), tol: f32, what: &str) {
    assert!((a.0 - b.0).abs() <= tol && (a.1 - b.1).abs() <= tol, "{what}: {a:?} != {b:?}");
}

/// Simula hasta el cuadro `f` de la pelea (la traza cuenta desde el mismo instante).
fn at(f: u32) -> Box<GameState> {
    let mut s = new_fight(DIFF_NORMAL, 3);
    for _ in 0..f {
        safe_frame(&mut s);
    }
    s
}

#[test]
fn head_and_hatch_boxes_match_the_first_frames() {
    // trace_robot_20261221_232817, cuadro 45: cabeza en (-124.44+265, 301.17) del primer collider activo
    let s = at(45);
    let g = game_ref(&s);
    let h = g.target_box(HEAD).unwrap();
    near((h.0, h.1), (197.5, 316.6), 0.1, "cabeza c45");
    assert_eq!((h.2, h.3), (28.86, 32.08));
    let c = g.target_box(HATCH).unwrap();
    near((c.0, c.1), (263.1, -238.2), 0.1, "abdomen");
}

#[test]
fn first_orb_path_matches() {
    // trace_robot_20261221_232817_boss.csv: orbe en (175.3,-82.3) a los 45 cuadros de salir y -32.6 despues
    let mut s = at(60);
    run_until(&mut s, 10.0, "orbe", |g| g.orbs[0].age == 46);
    let o = game_ref(&s).orbs[0];
    near((o.x, o.y), (175.3, -82.3), 2.5, "orbe");
    run_until(&mut s, 10.0, "orbe arriba", |g| g.orbs[0].age == 155);
    let o = game_ref(&s).orbs[0];
    near((o.x, o.y), (-51.9, -32.6), 2.5, "orbe c400");
}

#[test]
fn laser_triangle_matches_the_polygon_bounds() {
    // trace_robot_20261221_232817_av.jsonl, cuadro 552: medias (345.16, 721.11) con la cabeza en (175,308)
    let mut s = at(45);
    let g = game(&mut s);
    g.giant.head.laser_deg = 66.41;
    let t = g.laser_triangle();
    let xs = t.map(|p| p.0);
    let ys = t.map(|p| p.1);
    let span = |v: [f32; 3]| (v[0].max(v[1]).max(v[2]), v[0].min(v[1]).min(v[2]));
    let ((x1, x0), (y1, y0)) = (span(xs), span(ys));
    near(((x1 - x0) / 2.0, (y1 - y0) / 2.0), (345.16, 721.11), 1.0, "medias del haz");
    let (hx, hy, ..) = g.giant.head_box(45);
    near(((x1 + x0) / 2.0 - hx, (y1 + y0) / 2.0 - hy), (-160.0 - 175.2, -259.0 - 308.2), 2.0, "centro del haz");
}

#[test]
fn cannon_spread_follows_the_shoot_string_angles() {
    // trace_robot_20261221_232817_shots.csv, cuadro 1879: desde (173,145) a 300 px/s; "S300,N5,139-259"
    let mut s = at(45);
    let g = game(&mut s);
    g.giant.head_hp = 0.0;
    assert_eq!(PROPS[1].spreads[4], (5, 139.0, 259.0, 300.0));
    g.head_broke();
    // la antena cae al acabar la vuelta de `walk_head` (1762) y 117 cuadros despues sale la primera salva
    run_until(&mut s, 1.1, "antena fuera", |g| !g.giant.antenna_on(g.frame));
    let off = game_ref(&s).frame;
    assert_eq!(off % 60, 0);
    run_until(&mut s, 2.1, "primera salva", |g| g.shots.used() > 0);
    let st = *game_ref(&s);
    assert!((st.frame - off).abs_diff(117) <= 1, "{}", st.frame - off);
    let shot = st.shots.active()[0];
    near((shot.x, shot.y), (173.0, 145.0), 6.0, "boca");
    let speed = crate::math::sqrtf(shot.vx * shot.vx + shot.vy * shot.vy);
    assert!((speed - 300.0).abs() < 0.1);
}

#[test]
fn shotbot_snakes_like_in_steam() {
    // trace_robot_20261221_232817, segundo Shotbot: nace dentro del robot en el cuadro 258 (como el tercero, en el 330,
    // que se ve en x = 335) y asoma en (258.6,-240.6) en el 270
    let bot = |age: u16| Shotbot { age, dx: 0.0, hp: 1.0, pace: 1.0, flash: 0.0 }.pos().unwrap();
    near(bot(1), (334.6, -240.6), 1.0, "c258");
    near(bot(12 + 1), (258.6, -240.6), 1.0, "c270");
    near(bot(12 + 17), (180.9, -280.3), 1.5, "c286");
    // entre los cuadros 310 y 334 la traza se detiene 11 cuadros (pausa de un parry)
    near(bot(12 + 113 - 11), (-357.6, -280.3), 7.0, "c382");
    near(bot(12 + 145 - 11), (-527.3, -231.7), 7.0, "c414");
    near(bot(12 + 177 - 11), (-421.7, -121.1), 9.0, "c446");
    // el recorrido es relativo a donde nace, y en Experto va a 430 px/s por el mismo camino
    let far = Shotbot { age: 200, dx: 100.0, hp: 1.0, pace: 1.0, flash: 0.0 }.pos().unwrap();
    assert_eq!(far.0, bot(200).0 + 100.0);
    let fast = Shotbot { age: 191, dx: 0.0, hp: 1.0, pace: 430.0 / 380.0, flash: 0.0 }.pos().unwrap();
    near(fast, bot(216), 0.5, "Experto");
}

#[test]
fn heli_crosses_and_drops_bombs_like_steam() {
    // trace_robot_20261221_232817: a la derecha con caja y = -104 (altura 450) y a la izquierda con y = 312
    let mut s = at(45);
    {
        let g = game(&mut s);
        g.fall(&mut 7);
    }
    run_until(&mut s, 5.0, "cabeza", |g| g.stage == HELI);
    game(&mut s).heli.height = 5; // la de la vuelta siguiente
    game(&mut s).heli.y = -321.0 + 450.0;
    run_until(&mut s, 2.0, "en marcha", |g| g.heli.on() && g.heli.x > -950.0);
    safe_frame(&mut s);
    let a = game_ref(&s).heli.x;
    safe_frame(&mut s);
    let h = game_ref(&s).heli.box_();
    assert!((h.0 - a - 13.333 + 21.2).abs() < 0.01);
    near((h.1, h.2), (-104.3, 104.25), 0.1, "caja");
    run_until(&mut s, 4.0, "vuelta", |g| g.heli.dir < 0.0);
    let h = game_ref(&s).heli.box_();
    // `B Robot_HeliHead` del cuadro 3044: (923.4, 312.3); la x depende de cuanto se paso del borde
    near((h.0, h.1), (923.4, 312.3), 13.0, "cuadro 3044");
    run_until(&mut s, 2.0, "bomba", |g| g.bombs.iter().any(|b| b.age == 2 && b.x > 0.0));
    let b = game_ref(&s).bombs.iter().find(|b| b.age == 2 && b.x > 0.0).copied().unwrap();
    // _shots.csv cuadro 3019: (995, 67)
    near((b.x, b.y), (995.0, 67.0), 13.0, "bomba");
}

#[test]
fn kahl_dives_bobs_and_opens_fire_on_time() {
    // trace_robot_20261221_232817: zambullida en el cuadro 3742, (120, y) desde 3862, primera oleada 4053
    let mut s = at(45);
    {
        let g = game(&mut s);
        g.fall(&mut 7);
        g.heli.x = 636.6;
        g.heli.y = -21.0;
        g.start_inventor();
    }
    for _ in 0..61 {
        safe_frame(&mut s);
    }
    near((game_ref(&s).inv.x, game_ref(&s).inv.y), (320.0, -760.0), 0.1, "fondo");
    for _ in 0..60 {
        safe_frame(&mut s);
    }
    near((game_ref(&s).inv.x, game_ref(&s).inv.y), (120.0, 31.67), 0.1, "casa");
    let mut n = 121;
    while game_ref(&s).inv.waves[0].age == 0 {
        safe_frame(&mut s);
        n += 1;
        assert!(n < 400);
    }
    assert!((n as i32 - (4053 - 3741)).abs() <= 2, "primera oleada en {n}");
}

#[test]
fn gem_wave_matches_position_and_spin() {
    // trace_robot_20261221_232817_shots.csv: oleada roja del cuadro 4053 (bala 0 hacia 89 grados)
    let w = Wave { age: 1, gone: 0, color: 1, deg: 89.0, x: 153.0, y: -84.4, ..Wave::default() };
    let mut later = w;
    later.age = 29;
    let (x, y, deg) = later.bullet(&PROPS[1], 0);
    assert_eq!(deg, 89.0);
    // cuadro 4081: (156.3, 105.2), con +-8 % de velocidad al azar
    near((x, y), (156.3, 105.2), 17.0, "bala");
    // el giro por cuadro: 28 cuadros despues la bala 0 sale 152 grados mas alla
    let spin = crate::math::wrap_degrees(28.0 * PROPS[1].red.spin);
    assert!((spin - 152.0).abs() < 0.01);
}

#[test]
fn blockade_segments_cross_like_steam() {
    // trace_robot_20261221_232817_av.jsonl: cuadro 4068 (462.87,606.28), nacida en 4028
    let p = &PROPS[1];
    near(Block { age: 40, dir: 1 }.pos(p), (462.87, 606.28), 1.0, "techo");
    // cuadro 5100 (537.9,-592.4), nacida en 5078
    near(Block { age: 22, dir: -1 }.pos(p), (537.9, -592.4), 1.0, "suelo");
}

#[test]
fn laser_cycle_and_first_shotbot_keep_steam_timing() {
    // `robot_raygun_shoot` suena 182 o 183 cuadros despues de `IntroEnded` y luego cada 305 o 306, sin contar las pausas
    // de los parrys (trazas 232745, 232817 y 233027). El haz lastima 8 cuadros despues y dura 122.
    let mut s = at(45);
    let mut on = [0u32; 3];
    let (mut n, mut was, mut bot, mut live, mut lit) = (0, false, 0, 0, 0);
    while n < 3 {
        safe_frame(&mut s);
        let g = game_ref(&s);
        if bot == 0 && g.bots[0].age > 0 {
            bot = g.frame;
        }
        let head = &g.giant.head;
        if head.laser_on && !was {
            on[n] = g.frame;
            n += 1;
        }
        if n == 1 {
            lit += head.laser_on as u32;
            live += head.laser_live(g.props()) as u32;
        }
        was = head.laser_on;
        assert!(g.frame < 1200);
    }
    assert!((226..=227).contains(&on[0]), "primer haz {}", on[0]);
    assert!((305..=306).contains(&(on[1] - on[0])) && (305..=306).contains(&(on[2] - on[1])), "{on:?}");
    assert_eq!((lit, live), (122, 114));
    // `initialSpawnDelay` es 1..2.5 s al azar mas el evento de la escotilla (19 cuadros)
    assert!((INTRO_FRAMES + 79..=INTRO_FRAMES + 170).contains(&bot), "shotbot {bot}");
}

#[test]
fn portholes_and_hatch_keep_the_beat_of_the_walk() {
    // Los clips del pecho y del abdomen solo arrancan al dar la vuelta el paso (60 cuadros). Descontando las pausas de
    // los parrys: orbes cada 480 cuadros (trazas 232745, 232817 y 233027) y tandas de Shotbots a 612 y 672.
    let mut s = at(45);
    let (mut orbs, mut waves) = (std::vec![], std::vec![]);
    while waves.len() < 4 || orbs.len() < 4 {
        let before = *game_ref(&s);
        safe_frame(&mut s);
        let g = game_ref(&s);
        if g.orbs.iter().zip(&before.orbs).any(|(o, was)| o.age != 0 && (was.age == 0 || o.age < was.age)) {
            orbs.push(g.frame);
        }
        if g.giant.hatch_opened_at != before.giant.hatch_opened_at {
            assert_eq!(g.giant.hatch_opened_at % 60, 0);
            waves.push(g.frame);
        }
        assert!(g.frame < 9000);
    }
    assert!(orbs.iter().all(|f| f % 60 == 55), "{orbs:?}");
    assert!(orbs.windows(2).all(|w| w[1] - w[0] == 480), "{orbs:?}");
    // 180 entre el primero y el ultimo, 60 + 24 mas, cerrar (60) y `shotbotWaveDelay` de 3 a 5.5 s
    assert!(waves.windows(2).all(|w| (540..=720).contains(&(w[1] - w[0]))), "{waves:?}");
}

#[test]
fn inventor_entrance_and_charge_boxes_match_steam() {
    let mut s = new_fight(DIFF_NORMAL, 3);
    let g = game(&mut s);
    g.stage = INVENTOR;
    g.inv.step = inventor::ENTRANCE;
    g.inv.x = 0.0;
    g.inv.y = 0.0;
    // intro_start (232817 f3864): InventorCollider aun apagado
    g.inv.t = 0;
    assert!(g.inv.boxes().unwrap().1.is_none());
    // intro_eye_spin (233027 f3030), pause (232817 f3918), end (232817 f3936)
    g.inv.t = 20;
    let (b, Some(c)) = g.inv.boxes().unwrap() else { panic!("sin core en eye_spin") };
    near((b.2, b.3), (69.7, 95.65), 0.1, "eye_spin body");
    near((c.0, c.1), (213.05, 96.63), 0.1, "eye_spin core");
    near((c.2, c.3), (46.57, 72.5), 0.1, "eye_spin core size");
    g.inv.t = 55;
    let (_, Some(c)) = g.inv.boxes().unwrap() else { panic!("sin core en pause") };
    near((c.2, c.3), (51.8, 62.05), 0.1, "pause core size");
    g.inv.t = 70;
    let (_, Some(c)) = g.inv.boxes().unwrap() else { panic!("sin core en end") };
    near((c.2, c.3), (46.48, 101.2), 0.1, "end core size");
    // CHARGE rojo (232817 f4035, ~t=6) y azul (233027 f3186, ~t=9)
    g.inv.step = inventor::CHARGE;
    g.inv.color = inventor::RED;
    g.inv.t = 6;
    let (_, Some(c)) = g.inv.boxes().unwrap() else { panic!("sin core en red charge") };
    near((c.0, c.1), (190.0, 81.0), 0.5, "red charge center");
    near((c.2, c.3), (71.8, 94.0), 0.5, "red charge size");
    g.inv.color = inventor::BLUE;
    g.inv.t = 12;
    let (_, Some(c)) = g.inv.boxes().unwrap() else { panic!("sin core en blue charge") };
    near((c.0, c.1), (175.0, 84.9), 0.6, "blue charge center");
    near((c.2, c.3), (84.4, 97.2), 0.2, "blue charge size");
}

#[test]
fn orb_gem_offsets_and_easy_props_match_unity() {
    // Robot_Orb.prefab + 232817 f870: m_Offset.y = -2.65 y laseres en +247 / -249
    let o = Orb { age: 200, x: -31.23, y: -29.94, ..Orb::default() };
    let b = o.box_();
    near((b.0, b.1), (-31.23, -32.59), 0.1, "orb box");
    near((b.2, b.3), (38.81, 31.25), 0.1, "orb size");
    let [top, btm] = o.lasers(&PROPS[DIFF_NORMAL as usize]).unwrap();
    near((top.1, top.2), (217.06, 14.2), 0.1, "orb laser top");
    near((btm.1, btm.2), (-278.94, 13.865), 0.1, "orb laser btm");
    // Robot_Gem_Projectile.prefab + 232817 f4068: 1.37 px por delante
    near(inventor::gem_hit(10.0, 20.0, 89.0), (10.02, 21.37), 0.05, "gem hit");
    // LevelProperties.Robot.GetMode(Easy)
    let e = &PROPS[DIFF_EASY as usize];
    assert_eq!(e.twisty_y, &[100.0, 300.0, 500.0, 200.0, 400.0]);
    assert_eq!((e.blue.spin, e.red.spin), (5.0, 5.0));
    assert_eq!((e.blue.wave_amp, e.blue.wave_rate), (100.0, 2.0));
    assert_eq!(e.gem_colors, &[1, 0, 1, 1, 0]);
}
