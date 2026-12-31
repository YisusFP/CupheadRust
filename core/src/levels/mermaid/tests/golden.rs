//! Cada proyectil e invocacion de las cuatro partidas de Steam, repetido con el avion donde estaba de verdad.
//! Las trazas no van en git: sin ellas no comprueba nada.
use super::super::shots::{POPPED, shape};
use super::*;
use std::collections::BTreeMap;
use std::string::String;
use std::vec::Vec;

const RUNS: [&str; 4] = ["223940", "224144", "224337", "224505"];

struct Row {
    dt: f32,
    paused: bool,
    /// Centro de la caja del avion y su `transform`.
    plane: (f32, f32),
    at: (f32, f32),
}

struct Run {
    rows: Vec<Row>,
    /// (tipo, id) -> recorrido (cuadro, x, y).
    shots: BTreeMap<(String, String), Vec<(usize, f32, f32)>>,
}

fn num(t: &str) -> f32 {
    t.parse().unwrap_or(0.0)
}

fn load(id: &str) -> Option<Run> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let read =
        |end: &str| std::fs::read_to_string(dir.join(std::format!("trace_flyingmermaid_20261221_{id}{end}"))).ok();
    let (csv, shot) = (read(".csv")?, read("_shots.csv")?);
    let mut plane = (0.0, 0.0);
    let rows = csv
        .lines()
        .filter(|l| l.starts_with(|c: char| c.is_ascii_digit()))
        .map(|l| {
            let c: Vec<&str> = l.split(',').collect();
            let b: Vec<&str> = c[20].split(';').collect();
            if b.len() == 5 {
                plane = (num(b[1]), num(b[2]));
            }
            Row { dt: num(c[1]), paused: c[18] == "1", plane, at: (num(c[11]), num(c[12])) }
        })
        .collect();
    let mut shots: BTreeMap<_, Vec<_>> = BTreeMap::new();
    for l in shot.lines() {
        let c: Vec<&str> = l.split(',').collect();
        if c.len() > 6 && c[1] == "S" && c[3].starts_with("FlyingMermaid") {
            let key = (c[3].trim_end_matches('*').into(), c[2].into());
            shots.entry(key).or_default().push((num(c[0]) as usize, num(c[4]), num(c[5])));
        }
    }
    Some(Run { rows, shots })
}

/// Repite un proyectil ya puesto en `g` y devuelve la mayor distancia a su recorrido de Steam en `frames` cuadros.
fn worst(g: &mut MermaidState, run: &Run, path: &[(usize, f32, f32)], frames: usize) -> f32 {
    let mut worst = 0.0f32;
    let mut at = path[0].0;
    for &(n, x, y) in path.iter().skip(1).take(frames) {
        while at < n {
            at += 1;
            let row = &run.rows[at.min(run.rows.len() - 1)];
            if !row.paused {
                g.step_shots(run.rows[at - 1].plane, row.dt);
            }
        }
        let Some(s) = g.shots.active().iter().find(|s| s.kind != 0) else { break };
        worst = worst.max((s.x - x).hypot(s.y - y));
    }
    worst
}

/// Pone `kind` donde nacio en Steam, con el cuadro de nacer ya gastado.
fn born(run: &Run, kind: Kind, path: &[(usize, f32, f32)], v: (f32, f32), extra: f32) -> Box<GameState> {
    let (f, x, y) = path[0];
    let mut s = calib::idle_queen(1);
    let g = game(&mut s);
    g.shots.clear();
    g.shoot(kind, false, (x, y), v, extra);
    g.step_shots(run.rows[f].plane, run.rows[f].dt);
    let p = &mut g.shots.active_mut()[0];
    (p.x, p.y) = (x, y);
    s
}

/// Mitad de una lista: los tirones de la grabacion dejan alguna repeticion suelta fuera.
fn median(mut v: Vec<f32>) -> f32 {
    v.sort_by(f32::total_cmp);
    v[v.len() / 2]
}

/// Todos los `name` de las cuatro partidas: distancia peor de cada uno en sus primeros `frames` cuadros.
fn replay(name: &str, frames: usize, make: impl Fn(&Run, &[(usize, f32, f32)]) -> Box<GameState>) -> Vec<f32> {
    let mut out = Vec::new();
    for run in RUNS.iter().filter_map(|id| load(id)) {
        for path in run.shots.iter().filter(|((n, _), p)| n == name && p.len() > 25).map(|(_, p)| p) {
            out.push(worst(game(&mut make(&run, path)), &run, path, frames));
        }
    }
    std::println!(
        "{name}: {} repetidos, mediana {:?}, peor {:?}",
        out.len(),
        (!out.is_empty()).then(|| median(out.clone())),
        out.iter().copied().reduce(f32::max)
    );
    out
}

/// Los fantasmas frenan 25 cuadros, apuntan a los 31 y aceleran: antes iban siempre 5.2 px por delante.
#[test]
fn ghosts_follow_the_steam_paths() {
    let off = replay("FlyingMermaid_Yell_Projectile", 140, |run, path| {
        let (dx, dy) = (path[3].1 - path[0].1, path[3].2 - path[0].2);
        let fit = |deg: f32| {
            let (x, y) = rotate(1.0, 0.0, deg);
            x * dx + y * dy
        };
        let deg = [140.0f32, 190.0, 240.0].into_iter().max_by(|a, b| fit(*a).total_cmp(&fit(*b))).unwrap();
        born(run, Kind::Yell, path, rotate(1.0, 0.0, deg), 0.0)
    });
    if !off.is_empty() {
        let good = off.iter().filter(|&&d| d < 0.5).count();
        assert!(good * 10 >= off.len() * 8, "{good} de {}", off.len());
    }
}

/// Los craneos apuntan al `transform` del avion: apuntando al centro de su caja se iban 13 px o mas.
#[test]
fn skulls_follow_the_steam_paths() {
    let off = replay("FlyingMermaid_Bubble_Skull", 30, |run, path| {
        let (f, x, y) = path[0];
        let (px, py) = run.rows[f].at;
        // `SnakeRoot` - cabeza = (-286, 16)
        let deg = crate::math::atan2f(py - (y - 16.0), px - (x + 286.0)).to_degrees();
        born(run, Kind::Skull, path, rotate(1.0, 0.0, deg), -x / y)
    });
    if !off.is_empty() {
        assert!(median(off) < 0.5);
    }
}

/// Los teledirigidos salen con 15 grados de azar: se busca el angulo y con el tiene que salir toda la persecucion.
#[test]
fn homers_follow_the_steam_paths() {
    let off = replay("FlyingMermaid_Fish_Homer_Bullet", 200, |run, path| {
        let guess = crate::math::atan2f(path[2].2 - path[0].2, path[2].1 - path[0].1).to_degrees();
        let make = |deg: f32| born(run, Kind::Homer, path, rotate(1.0, 0.0, deg), deg);
        let best = (-60..=60)
            .map(|k| guess + k as f32 * 0.1)
            .min_by(|a, b| {
                let d = |deg: f32| worst(game(&mut make(deg)), run, path, 40);
                d(*a).total_cmp(&d(*b))
            })
            .unwrap();
        make(best)
    });
    assert!(off.iter().all(|&d| d < 3.0), "{off:?}");
}

/// `224505` f4643: el craneo toca al avion, sigue su onda 13 cuadros y cae. No vuelve a lastimar.
#[test]
fn a_popped_skull_falls_like_in_steam() {
    let Some(run) = load("224505") else { return };
    let path = run.shots.values().find(|p| p[0].0 == 4613).expect("craneo de f4613");
    let (_, x, y) = path[0];
    let (px, py) = run.rows[4613].at;
    let deg = crate::math::atan2f(py - (y - 16.0), px - (x + 286.0)).to_degrees();
    let mut s = born(&run, Kind::Skull, path, rotate(1.0, 0.0, deg), -x / y);
    let g = game(&mut s);
    assert!(worst(g, &run, &path[..31], 30) < 1.0);
    let at = {
        let p = shape(&g.shots.active()[0]);
        let Probe::Circle(x, y, _) = p else { panic!() };
        (x, y)
    };
    let m = &mut g.rig.plane.motor;
    (m.x, m.y) = (at.0 + 10.0, at.1 - 15.0);
    assert!(g.touch_player(), "no lo toco");
    assert_eq!(g.shots.active()[0].bounces, POPPED);
    assert!(!g.touch_player(), "ya reventado sigue lastimando");
    let off = worst(g, &run, &path[30..], 47);
    std::println!("caida: {off:.1} px");
    assert!(off < 5.0, "cae a {off} px");
}

/// El cambio de pez: 84 cuadros bajo el agua y 84 con el pez hasta el primer ataque (`224337` f965, f1049 y f1133).
#[test]
fn the_fish_swap_takes_as_long_as_in_steam() {
    let mut s = calib::idle_queen(4);
    game(&mut s).queen.want = queen::FISH;
    run_until(&mut s, 5.0, "baja", |s| game_ref(s).queen.phase == 1);
    let under = run_until(&mut s, 5.0, "asoma", |s| game_ref(s).queen.phase == 3);
    let held = run_until(&mut s, 5.0, "ataca", |s| game_ref(s).queen.phase == 4);
    calib::near(under as f32, 84.0, 1.0, "bajo el agua");
    calib::near(held as f32, 84.0, 1.0, "con el pez");
}

/// `224337` f2875..2980: con la transformacion ya pedida, el lanzamiento pasa directo a ella. Tras invocar (`223940`
/// f2636..2716) hay una vuelta de reposo de por medio.
#[test]
fn the_launch_goes_straight_to_the_transformation() {
    for (act, idle) in [(queen::FISH, 0), (queen::YELL, 0), (queen::SUMMON, 80)] {
        let mut s = calib::idle_queen(5);
        game(&mut s).queen.want = act;
        run_until(&mut s, 5.0, "ataque", |s| game_ref(s).queen.act == act);
        game(&mut s).start_transform();
        // la invocacion dura menos que el paso atras: se da por hecho
        game(&mut s).queen.shift = 1.7;
        let mut waited = 0;
        run_until(&mut s, 20.0, "transformacion", |s| {
            waited += (game_ref(s).queen.act == queen::IDLE) as i32;
            game_ref(s).queen.act == queen::TRANSFORM
        });
        assert!((waited - idle).abs() <= 1, "ataque {act}: {waited} cuadros en reposo");
    }
}

/// Las anguilas atacan y se van al acabar una vuelta de reposo: en Steam, 80, 120, 160 o 200 cuadros.
#[test]
fn eels_rest_whole_turns() {
    let mut s = calib::idle_queen(6);
    let mut g = *game(&mut s);
    g.start_merdusa(375.0, 120.0);
    *game(&mut s) = g;
    let (mut rest, mut seen) = ([0u32; 8], Vec::new());
    for _ in 0..3600 {
        heal(&mut s);
        frame(&mut s, &idle_input());
        for (n, e) in rest.iter_mut().zip(&game_ref(&s).eels) {
            if e.st == merdusa::E_IDLE {
                *n += 1;
            } else if *n > 0 {
                seen.push(core::mem::take(n));
            }
        }
    }
    assert!(seen.len() > 20);
    for n in seen {
        let turns = (n as f32 / 40.0).round();
        assert!((n as f32 - turns * 40.0).abs() <= 1.0 && (2.0..=5.0).contains(&turns), "{n} cuadros");
    }
}

/// La cabeza late desde el cuadro 0, asi que el primer ataque cae entre 105 y 146 cuadros despues de partirse (124, 136 y
/// 146 en Steam) y no siempre en el mismo.
#[test]
fn the_first_head_attack_depends_on_the_beat() {
    let waits: Vec<usize> = (0..4)
        .map(|k| {
            let mut s = calib::idle_queen(7);
            for _ in 0..k * 10 {
                frame(&mut s, &idle_input());
            }
            let mut g = *game(&mut s);
            g.start_merdusa(375.0, 120.0);
            g.queen.act = queen::GONE;
            g.start_head(&mut s);
            g.stage = 2;
            g.seq = Sequencer::default();
            *game(&mut s) = g;
            run_until(&mut s, 5.0, "ataque", |s| game_ref(s).head.act == head::ATTACK)
        })
        .collect();
    std::println!("primer ataque: {waits:?}");
    assert!(waits.iter().all(|w| (105..=147).contains(w)), "{waits:?}");
    assert!(waits.iter().any(|w| *w != waits[0]));
}
