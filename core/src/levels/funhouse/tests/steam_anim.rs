//! Tiempos de los Animator contra las filas A y B de `trace_platforming_level_2_2_20261221_*_boss.csv`, en cuadros sin
//! contar las pausas de los parries (las cifras estan copiadas: aqui no se abre ningun archivo).

use super::super::enemies::{cannon, fx, jackbox, tuba, wall};
use super::super::pieces::{self, List, Piece};
use super::*;
use tuba::Pose;

/// Camara fija con `x` a la vista; el jugador va aparte, lejos de los golpes.
fn watch(x: f32) -> GameState {
    let mut s = new_level();
    place(&mut s, x - 500.0, -100.0, false);
    s
}

fn frame(s: &mut GameState) {
    s.invuln_timer = 1.0;
    enemies::update(s, 1.0 / 60.0);
}

fn pieces(s: &GameState) -> (std::vec::Vec<Piece>, f32) {
    let g = game_ref(s);
    let mut out = [Piece::default(); pieces::MAX];
    let mut list = List::new(&mut out, g.cam.x);
    pieces::fill(g, 0.0, &mut list);
    let n = list.len;
    (out[..n].to_vec(), g.cam.x)
}

#[test]
fn cannon_fires_every_112_frames() {
    let mut s = watch(6784.0);
    let (mut anti, mut shots) = (None, std::vec::Vec::new());
    let mut face = cannon::FACE_IDLE;
    for f in 1..700 {
        frame(&mut s);
        let c = game_ref(&s).en.cannons.list[0];
        if c.face != face {
            face = c.face;
            match face {
                cannon::FACE_ANTI if anti.is_none() => anti = Some(f),
                cannon::FACE_SHOOT => shots.push(f),
                _ => {}
            }
        }
    }
    // Steam: Shoot_Anti 52 cuadros despues de entrar (mas lo que falte del reposo) y Star_Shoot 55-66 despues.
    let anti = anti.unwrap();
    assert!((52..=76).contains(&anti), "{anti}");
    assert!((40..=66).contains(&(shots[0] - anti)), "{shots:?}");
    // 110, 113, 115, 111... segun donde caiga la vuelta de 5 cuadros
    let mean = (shots[4] - shots[0]) as f32 / 4.0;
    near(mean, 112.6, 2.0);
}

#[test]
fn cannon_barrels_alternate_starting_with_the_diagonal() {
    let mut s = watch(6784.0);
    let mut kinds = std::vec::Vec::new();
    for _ in 0..500 {
        let before = game_ref(&s).en.cannons.list[0].st;
        frame(&mut s);
        let en = &game_ref(&s).en;
        if before == cannon::ST_FIRE && en.cannons.list[0].st == cannon::ST_HOLD {
            let smoke = en.fx.list.iter().find(|f| f.kind == fx::CANNON_SMOKE && f.t == 0.0).unwrap();
            kinds.push(smoke.var);
        }
    }
    assert_eq!(kinds[..4], [1, 0, 1, 0]);
}

#[test]
fn tuba_attack_follows_its_animator() {
    let mut s = watch(16532.8);
    let mut log = std::vec::Vec::new();
    let mut last = Pose::Idle;
    for f in 1..500 {
        frame(&mut s);
        let (pose, _) = game_ref(&s).en.tubas.list[0].pose();
        if pose != last {
            log.push((pose, f));
            last = pose;
        }
    }
    let at = |i: usize| log[i].1;
    assert_eq!([log[0].0, log[1].0, log[2].0, log[3].0], [Pose::Anti, Pose::Attack, Pose::Finish, Pose::Idle]);
    // Steam: 137-144 desde que entra en pantalla; Anti 52-53, Attack 70, Finish 10; el siguiente a 195 (6 vueltas)
    assert!((120..=153).contains(&at(0)), "{log:?}");
    near((at(1) - at(0)) as f32, 52.5, 1.0);
    near((at(2) - at(1)) as f32, 70.0, 1.0);
    near((at(3) - at(2)) as f32, 10.0, 1.0);
    let turns = (at(4) - at(3)) as f32 / 32.5;
    near(turns, crate::math::floorf(turns + 0.5), 0.07);
}

#[test]
fn jackbox_picks_on_the_spin_and_shows_its_head_for_100_frames() {
    let mut s = watch(14421.0);
    let (mut eye, mut out, mut back) = (0, 0, 0);
    for f in 1..300 {
        frame(&mut s);
        let b = game_ref(&s).en.boxes.list[0];
        if eye == 0 && b.eye != 0 {
            eye = f;
        }
        let head = jackbox::head(&b, 0).is_some();
        if out == 0 && head {
            out = f;
        }
        if out != 0 && back == 0 && !head {
            back = f;
        }
    }
    // Steam: Eye_* solo al cerrar la vuelta de 40 cuadros, cabeza 20 despues y 100 cuadros fuera
    near(eye as f32, 40.0, 1.0);
    near((out - eye) as f32, 20.0, 1.0);
    near((back - out) as f32, 100.0, 1.0);
}

#[test]
fn the_hat_hides_behind_the_head_and_slides_back() {
    let mut s = watch(14421.0);
    let hats = |s: &GameState| pieces(s).0.iter().filter(|p| p.kind == pieces::K_BOX_HAT).count();
    assert_eq!(hats(&s), 4);
    while jackbox::head(&game_ref(&s).en.boxes.list[0], 0).is_none() {
        frame(&mut s);
    }
    assert_eq!(hats(&s), 3);
    let dir = game_ref(&s).en.boxes.list[0].dir();
    while jackbox::head(&game_ref(&s).en.boxes.list[0], 0).is_some() {
        frame(&mut s);
    }
    let inset = |s: &GameState| game_ref(s).en.boxes.list[0].hat_inset(dir).unwrap();
    near(inset(&s), 100.0, 3.0);
    for _ in 0..61 {
        frame(&mut s);
    }
    near(inset(&s), 0.0, 0.001);
}

#[test]
fn second_wall_warns_then_sticks_its_tongue_out() {
    let mut s = watch(23402.8);
    let w = &mut game(&mut s).en.walls.list[1];
    (w.st, w.t) = (wall::W_LOCKED, 0.0);
    let mut log = std::vec::Vec::new();
    let mut last = 0;
    for f in 1..420 {
        frame(&mut s);
        let (all, _) = pieces(&s);
        let act = all.iter().find(|p| p.kind == pieces::K_WALL).unwrap().act;
        let sign = all.iter().any(|p| p.kind == pieces::K_WALL_SIGN);
        let now = if sign { 100 } else { act };
        if now != last {
            log.push((now, f));
            last = now;
        }
    }
    // Steam 220413: aviso f3207, Top_Open_Start f3297, Top_Open f3317, Top_Close f3520, Both_Closed f3540
    let gaps: std::vec::Vec<i32> = log.windows(2).map(|w| w[1].1 - w[0].1).collect();
    assert_eq!(log[0].0, 100);
    for (gap, steam) in gaps.iter().zip([90.0, 20.0, 203.0, 20.0]) {
        near(*gap as f32, steam, 3.0);
    }
}

#[test]
fn a_dead_rocket_blows_up_in_steps_and_leaves_nothing() {
    let mut s = watch(9000.0);
    game(&mut s).en.fx.rocket(9000.0, 0.0);
    let mut seen = [0u32; 12];
    for _ in 0..120 {
        frame(&mut s);
        for f in game_ref(&s).en.fx.list.iter().filter(|f| f.t < 0.02) {
            seen[f.kind as usize] += (f.kind != fx::NONE) as u32;
        }
    }
    assert!(seen[fx::ROCKET_SMOKE as usize] >= 1 && seen[fx::ROCKET_MINI as usize] >= 3, "{seen:?}");
    assert!(game_ref(&s).en.fx.list.iter().all(|f| !(5..=8).contains(&f.kind)));
}
