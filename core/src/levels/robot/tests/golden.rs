//! Cada pieza suelta del Dr. Kahl, cuadro a cuadro contra las trazas de Steam (`trace.rs`).
use super::super::inventor::{ATTACK, BLUE, RED, REST, travel};
use super::steam::{fight, hit};
use super::trace::{Shot, Trace, load};
use super::*;
use crate::levels::robot::hits::{CHEST, HATCH, HEAD, HEART, HELI_BODY, INV_CORE};

const P: &Props = &PROPS[DIFF_NORMAL as usize];
const HOURS: [&str; 3] = ["232745", "232817", "233027"];

/// Los cuadros de un proyectil que no caen en una pausa, contados desde que nace.
fn live<'a>(t: &'a Trace, s: &'a Shot) -> impl Iterator<Item = (f32, &'a (usize, f32, f32, f32))> {
    s.path.iter().filter(|p| !t.paused(p.0)).enumerate().map(|(n, p)| (n as f32, p))
}

fn kind<'a>(t: &'a Trace, name: &'a str) -> impl Iterator<Item = &'a Shot> {
    t.shots.iter().filter(move |s| s.kind == name)
}

#[test]
fn bombs_chase_and_carry_their_circle_ahead() {
    let mut seen = 0;
    for hour in HOURS {
        let Some(t) = load(hour) else { return };
        for s in kind(&t, "Robot_Bomb_Bot") {
            let (born, x0, y0, _) = s.path[0];
            let dir = if s.path[2].1 > x0 { 1.0 } else { -1.0 };
            // `bombInitialMovementDuration` es al azar: vale el que mejor siga la traza
            let mut fly = |straight: u32| {
                let mut st = fight();
                let g = game(&mut st);
                (g.stage, g.giant.hatch_hp) = (HELI, 0.0);
                g.spawn_bomb(x0, y0, dir, straight);
                let mut worst = (0.0f32, 0.0f32);
                for (n, q) in live(&t, s) {
                    let still = s.path.iter().any(|r| r.0 == q.0 + 1 && (r.1, r.2) == (q.1, q.2));
                    if still && n > 2.0 {
                        break; // ya estallo
                    }
                    g.step_foes(t.rows[q.0 - 1].center, DT);
                    let b = g.bombs[0];
                    worst.0 = worst.0.max((b.x - q.1).abs()).max((b.y - q.2).abs());
                    let (x, y) = b.center();
                    for c in t.circles(q.0, "Robot_Bomb_Bot;Robot_Bomb_Bot") {
                        let off = (x - c.0).abs().max((y - c.1).abs());
                        if off < 30.0 {
                            worst.1 = worst.1.max(off); // mas lejos, es de otra bomba
                            seen += 1;
                        }
                    }
                }
                worst
            };
            let best = (0..125).map(&mut fly).min_by(|a, b| a.0.total_cmp(&b.0)).unwrap();
            assert!(best.0 < 1.6 && best.1 < 1.6, "{hour}, bomba de {born}: {best:?}");
        }
    }
    assert!(seen > 1000, "{seen}");
}

#[test]
fn gems_open_on_the_same_spoke_and_keep_their_speed() {
    for (hour, color, first) in [("232817", RED, 4053), ("233027", BLUE, 3201), ("233027", RED, 4002)] {
        let Some(t) = load(hour) else { return };
        let gem = if color == BLUE { P.blue } else { P.red };
        let wave: std::vec::Vec<&Shot> = kind(&t, "Robot_Gem_Projectile").filter(|s| s.path[0].0 == first).collect();
        assert_eq!(wave.len(), gem.points as usize);
        for s in wave {
            // vuela hacia `-transform.right`; la primera de la rueda sale a `robotRotationSpeed` grados
            let turn = (s.path[0].3 + 180.0 - gem.spin).rem_euclid(360.0 / gem.points as f32);
            assert!(turn < 0.1 || turn > 360.0 / gem.points as f32 - 0.1, "{hour} {first}: {turn}");
            let far = |q: &(usize, f32, f32, f32)| (q.1 - s.path[0].1).hypot(q.2 - s.path[0].2);
            // `Random.Range(0.92, 1.08)`
            let off = |k: i32| {
                let var = 0.92 + k as f32 * 0.001;
                live(&t, s).map(|(n, q)| (travel(&gem, var, n) - far(q)).abs()).fold(0.0, f32::max)
            };
            let best = (0..=160).map(off).fold(f32::MAX, f32::min);
            assert!(best < 9.0, "{hour} {first}: {best}");
        }
    }
    // y el port reparte las rosas desde ese mismo rayo, en las tres dificultades
    for p in &PROPS {
        let mut s = fight();
        s.difficulty = DIFF_NORMAL;
        game(&mut s).difficulty = PROPS.iter().position(|q| core::ptr::eq(q, p)).unwrap() as u8;
        game(&mut s).fall(&mut 7);
        game(&mut s).start_inventor();
        run_until(&mut s, 12.0, "primera oleada", |g| g.inv.waves[0].age > 0);
        let w = game_ref(&s).inv.waves[0];
        let spin = if w.color == BLUE { p.blue.spin } else { p.red.spin };
        assert!((w.deg - spin.rem_euclid(360.0)).abs() < 0.1, "{} {spin}", w.deg);
    }
}

#[test]
fn kahl_flies_the_steam_path_for_two_attacks() {
    // 233027: cargas y finales de ataque por sus sonidos; la zambullida sale de donde estaba la cabeza
    const CHARGES: [usize; 3] = [3177, 3978, 4729];
    const ENDS: [usize; 2] = [3860, 4614];
    let Some(t) = load("233027") else { return };
    let track = t.object("Robot_HeliHead");
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    game(&mut s).start_inventor();
    // llega a su sitio en 3011
    run_until(&mut s, 3.0, "en su sitio", |g| g.inv.step > 1);
    let mut worst = (0.0f32, 0);
    for f in (3012..4720).filter(|&f| !t.paused(f)) {
        let v = &mut game(&mut s).inv;
        let go = |list: &[usize]| if list.contains(&f) { 0 } else { 9999 };
        match v.step {
            2 | REST => v.pace_for_test(go(&CHARGES), 60),
            ATTACK => v.pace_for_test(go(&ENDS), 60),
            _ => {}
        }
        safe_frame(&mut s);
        let (v, Some(b)) = (&game_ref(&s).inv, track.get(&f)) else { continue };
        let off = (v.x - b.x).abs().max((v.y - b.y).abs());
        if off > worst.0 {
            worst = (off, f);
        }
    }
    assert!(worst.0 < 5.0, "{worst:?}");
}

#[test]
fn walls_keep_the_beat_of_steam() {
    // `_av.jsonl`, nacimientos: 4030, 4272, 4514, 5057, 5299 y 5541 (232817)
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    game(&mut s).start_inventor();
    let mut born = std::vec![];
    while born.len() < 6 {
        safe_frame(&mut s);
        let g = game_ref(&s);
        if g.inv.blocks.iter().any(|b| b.age == 1) {
            born.push(g.t);
        }
        assert!(g.t < 4000);
    }
    let gaps: std::vec::Vec<u32> = born.windows(2).map(|w| w[1] - w[0]).collect();
    assert_eq!(gaps, [242, 242, 543, 242, 242]);
}

#[test]
fn heart_peeks_out_when_the_walk_comes_around() {
    // cuadros de pelea sin pausas: la ultima pieza cae en 1725 y el corazon asoma en 1800 (232817)
    for (broke, out) in [(1725, 1800), (1741, 1860), (1739, 1800)] {
        let mut s = fight();
        while game_ref(&s).frame < broke - 1 {
            safe_frame(&mut s);
        }
        for id in [CHEST, HATCH, HEAD] {
            hit(&mut s, id, 9999.0);
        }
        run_until(&mut s, 3.0, "corazon", |g| g.giant.heart_age().is_some());
        assert_eq!(game_ref(&s).frame, out);
        assert_eq!(view(&s).heart_t, 1);
        assert!((game_ref(&s).giant.heart_box().1 + 121.0).abs() < 0.01);
    }
}

/// El brazo secundario ya en marcha, con las tres piezas rotas.
fn arms_out(kind: u8, step: impl Fn(&Arms) -> bool) -> Box<GameState> {
    let mut s = fight();
    for id in [CHEST, HATCH, HEAD] {
        hit(&mut s, id, 9999.0);
    }
    game(&mut s).arms.kind = kind;
    game(&mut s).arms.hold_for_test(1);
    run_until(&mut s, 12.0, "brazos", |g| step(&g.arms));
    s
}

#[test]
fn twisty_arms_leave_at_their_own_pace() {
    // 232817: con las tres piezas rotas salen de -309 en 2095 y sueltan parejas en 2111, 2151, 2192 y 2233
    let mut s = arms_out(arms::TWISTY, |a| a.step == 5);
    let (x, mut frames, mut pairs) = (game_ref(&s).arms.x, 0, 0);
    while game_ref(&s).arms.step == 5 {
        let count = |s: &GameState| game_ref(s).shots.active().iter().filter(|q| q.tag == foes::TWISTY_SHOT).count();
        let before = count(&s);
        safe_frame(&mut s);
        (frames, pairs) = (frames + 1, pairs + (count(&s) > before) as u32);
        if frames == 60 {
            assert!((x - game_ref(&s).arms.x - 350.0).abs() < 1.0);
        }
    }
    assert!((155..=165).contains(&frames) && (3..=4).contains(&pairs), "{frames} {pairs}");
}

#[test]
fn magnet_shows_up_to_leave_even_if_it_was_still_below() {
    // 232817: el corazon cae en 2607 con el iman abajo; en 2629 aparece en (-387, -76) y se va en 108 cuadros
    let mut s = arms_out(arms::MAGNET, |a| a.step == 1 && a.t > 30);
    run_until(&mut s, 4.0, "corazon", |g| g.giant.heart_out());
    hit(&mut s, HEART, 9999.0);
    assert_eq!((game_ref(&s).stage, game_ref(&s).arms.y), (FALLING, -834.0));
    run_until(&mut s, 0.6, "asoma", |g| g.arms.step == 4);
    assert_eq!((game_ref(&s).arms.x, game_ref(&s).arms.y), (-387.0, -76.0));
    let t = game_ref(&s).t;
    run_until(&mut s, 3.0, "se va", |g| g.arms.kind == arms::OFF);
    assert_eq!(game_ref(&s).t - t, 108);
}

#[test]
fn arms_leave_during_the_simple_knockout() {
    // `isPermaDeath`: baja desde donde estuviera
    let mut s = new_fight(DIFF_EASY, 3);
    run_until(&mut s, 2.0, "entrada", |g| g.frame > INTRO_FRAMES);
    for id in [CHEST, HATCH, HEAD] {
        hit(&mut s, id, 9999.0);
    }
    run_until(&mut s, 14.0, "iman a medio subir", |g| g.arms.step == 2 && g.arms.t == 50);
    let y = game_ref(&s).arms.y;
    hit(&mut s, HEART, 9999.0);
    assert!(game_ref(&s).life.dead);
    let mut seen = false;
    for _ in 0..200 {
        update(&mut s, DT);
        let a = game_ref(&s).arms;
        assert!(a.kind == arms::OFF || a.y <= y, "{} {}", a.step, a.y);
        seen |= a.step == 4;
    }
    assert!(seen && game_ref(&s).arms.kind == arms::OFF);
}

#[test]
fn small_head_dives_with_its_own_box() {
    // 233027: el super la tumba a mitad de su primera pasada. Cuadros 2904 (bajando) y 2992 (subiendo)
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    run_until(&mut s, 4.0, "cabeza", |g| g.target_box(HELI_BODY).is_some());
    hit(&mut s, HELI_BODY, 141.0);
    assert_eq!(view(&s).heli_on, 2);
    let g = game(&mut s);
    let at = |g: &RobotState| {
        let b = g.target_box(HELI_BODY).unwrap();
        (b.0 - g.inv.x, b.1 - g.inv.y, b.2, b.3)
    };
    let close = |a: (f32, f32, f32, f32), b: (f32, f32, f32, f32)| {
        (a.0 - b.0).abs() < 0.1 && (a.1 - b.1).abs() < 0.1 && a.2 == b.2 && a.3 == b.3
    };
    assert!(close(at(g), (23.9, 201.6, 97.5, 65.95)), "{:?}", at(g));
    run_until(&mut s, 2.0, "arriba", |g| g.inv.step == 1);
    assert!(close(at(game_ref(&s)), (201.6, -23.9, 65.95, 97.5)));
}

#[test]
fn a_super_stops_the_clips_but_not_the_flight() {
    // 232817: el super da en 4767 y 4782 y sus clips esperan 9 cuadros cada vez; la carga dura 33 y no 24
    let mut s = fight();
    game(&mut s).fall(&mut 7);
    game(&mut s).start_inventor();
    run_until(&mut s, 8.0, "carga", |g| g.inv.step == 3);
    safe_frame(&mut s);
    let (t, clip) = (game_ref(&s).t, view(&s).inv_t);
    crate::levels::robot::hits::super_pause(&mut s, INV_CORE);
    let y = game_ref(&s).inv.y;
    for _ in 0..9 {
        safe_frame(&mut s);
        assert_eq!(view(&s).inv_t, clip);
    }
    assert_ne!(game_ref(&s).inv.y, y);
    run_until(&mut s, 2.0, "ataque", |g| g.inv.step == ATTACK);
    assert_eq!(game_ref(&s).t - t, 22 + 9);
}

#[test]
fn a_part_lost_while_the_hatch_shuts_hurries_the_next_wave() {
    // `primaryAttackDelay` se lee al cerrarse la puerta: romper una pieza antes adelanta 0.4 s la espera
    let next = |lose: bool| {
        let mut s = fight();
        run_until(&mut s, 12.0, "ultimo de la tanda", |g| g.giant.wave_left() == 0);
        if lose {
            game(&mut s).part_broke();
        }
        let from = game_ref(&s).frame;
        run_until(&mut s, 14.0, "otra tanda", |g| g.giant.wave_left() > 0);
        game_ref(&s).frame - from
    };
    let (kept, lost) = (next(false), next(true));
    assert!(lost == kept || lost == kept - 60, "{kept} {lost}"); // siempre con la vuelta del paso
}
