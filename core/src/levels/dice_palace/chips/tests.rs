//! Pruebas de Chips Bettigan contra la traza 20261222_000321 (Normal, de `WALLOP!` al K.O. de f2180).
use super::super::super::boss::test_state;
use super::super::trace;
use super::stack::{N, Step};
use super::*;
use std::boxed::Box;
use std::string::String;
use std::vec::Vec;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };
const TRACE: &str = "dicepalacechips_20261222_000321";
const KO: usize = 2180;

type Caja = [f32; 4];

/// Pelea nueva, ya en `WALLOP!`, con la lista `set` en el primer ciclo.
fn start(difficulty: u8, seed: u32, set: u8) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_CHIPS, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    game(&mut s).stack.set = set;
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("chips_").unwrap().1 {
        "intro" => anim::INTRO,
        "idle" => anim::IDLE,
        "idle_2" => anim::IDLE_2,
        "spread_open" | "open" => anim::OPEN,
        "spread_close" | "close" => anim::CLOSE,
        other => panic!("{other}"),
    }
}

/// `_av.jsonl`: caja de cada objeto cuyo nombre acaba en `suffix`, por cuadro (uno de cada 6). `key` = `bx` o `sp`.
fn sampled(key: &str, suffix: &str) -> Vec<(usize, Caja)> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let text = std::fs::read_to_string(dir.join(std::format!("trace_{TRACE}_av.jsonl"))).unwrap();
    let mut out = Vec::new();
    for line in text.lines() {
        let Some(part) = line.split_once(&std::format!("\"{key}\":[")).map(|p| p.1) else { continue };
        let part = if key == "sp" { part.split("\"bx\":").next().unwrap() } else { part };
        let frame = line[5..].split(',').next().unwrap().parse().unwrap();
        let mark: String = std::format!("{suffix}\"");
        let Some(at) = part.find(&mark) else { continue };
        let nums = part[at..].split_once("\"b\":[").unwrap().1.split(']').next().unwrap();
        let v: Vec<f32> = nums.split(',').map(|n| n.parse().unwrap()).collect();
        out.push((frame, [v[0], v[1], v[2], v[3]]));
    }
    out
}

/// AABB de una caja girada: lo que guarda la traza.
fn aabb((x, y, hw, hh, a): hits::Tilted) -> Caja {
    let (s, c) = (crate::math::sinf(a).abs(), crate::math::cosf(a).abs());
    [x, y, hw * c + hh * s, hw * s + hh * c]
}

fn gap(a: &Caja, b: &Caja) -> f32 {
    a.iter().zip(b).map(|(a, b)| (a - b).abs()).fold(0.0, f32::max)
}

/// Sentido del balanceo de cada ficha en los cuatro ciclos: el de la caja medio segundo despues de abrirse.
fn sways(boxes: &[Vec<(usize, Caja)>], open: usize) -> [f32; N] {
    core::array::from_fn(|i| {
        let (_, b) = boxes[i].iter().find(|b| b.0 >= open + 48).unwrap();
        let (_, home) = boxes[i].iter().rev().find(|b| b.0 < open).unwrap();
        // el centro de la caja se corre en x al girar: -oy * sin(giro)
        if (b[0] - home[0]) * hits::BOXES[i].1 < 0.0 { 5.0 } else { -5.0 }
    })
}

/// Un cuadro de la pelea simulada (fila = cuadro de la traza).
struct Row {
    boxes: [Caja; N],
    stack: stack::Stack,
    clip: u8,
    shoots: u8,
}

/// Toda la pelea con la semilla `seed`.
fn run(seed: u32, clock: anim::Clock, opens: &[usize], sway: &[[f32; N]]) -> Vec<Row> {
    let mut s = start(DIFF_NORMAL, seed, 8);
    game(&mut s).clock = clock;
    let mut cycle = 0;
    let mut out = Vec::new();
    for _ in 0..KO {
        let g = game(&mut s);
        let boxes = core::array::from_fn(|i| aabb(g.body(i)));
        out.push(Row { boxes, stack: g.stack, clip: g.clock.clip, shoots: g.cues[Cue::Shoot as usize] });
        let was = g.stack.step;
        update(&mut s, DT);
        let g = game(&mut s);
        if was != Step::AskOpen && g.stack.step == Step::AskOpen && cycle < opens.len() {
            g.stack.replay_sway(sway[cycle]);
            cycle += 1;
        }
    }
    out
}

/// Clips, alturas, giros y vuelos de los cuatro ciclos de la traza (listas 8, 9, 10 y 11). De Steam se copian el reloj con el que
/// cargo la escena y el sentido de cada balanceo; la semilla solo decide cuanto pasa de 2 s la espera entre ciclos. Margen de 2
/// cuadros en las posiciones: Steam alterna 60 y 61 en las esperas de 1 s, y 24 y 25 en la de 0,4 s.
#[test]
fn the_whole_fight_matches_steam() {
    let Some(t) = trace::load(TRACE) else { return };
    let clips: Vec<u8> = t.clips.iter().map(|c| clip_of(&c.2)).collect();
    let boxes: Vec<_> = (1..=N).map(|i| sampled("bx", &std::format!("Chip_{i}"))).collect();
    let opens: Vec<usize> = (1..KO).filter(|&k| clips[k] == anim::OPEN && clips[k - 1] != anim::OPEN).collect();
    let sway: Vec<_> = opens.iter().map(|&o| sways(&boxes, o)).collect();
    let clock = anim::Clock { t: t.clips[0].3 * 0.5, clip: clips[0] };
    let off = |r: &[Row]| (0..KO).filter(|&k| r[k].clip != clips[k]).count();
    let best = (1..100).map(|seed| run(seed, clock, &opens, &sway)).min_by_key(|r| off(r)).unwrap();

    let near = |k: usize, i: usize, want: &Caja, w: usize| {
        (k.saturating_sub(w)..=(k + w).min(KO - 1)).map(|j| gap(&best[j].boxes[i], want)).fold(1e9, f32::min)
    };
    let head = |w: usize| (0..KO).map(|k| near(k, 0, &t.boxes[k].2, w)).collect::<Vec<_>>();
    let (exact, close) = (head(0), head(2));
    let rest: Vec<f32> = (1..N)
        .flat_map(|i| boxes[i].iter().filter(|b| b.0 < KO).map(move |b| (i, b)))
        .map(|(i, b)| near(b.0, i, &b.1, 2))
        .collect();
    let worst = |v: &[f32]| v.iter().copied().fold(0.0, f32::max);
    std::println!(
        "clips fuera de sitio {} de {KO}; cabeza: {} cuadros a mas de 1 px sin margen, {:.2} px con 2 cuadros; fichas: {} \
         muestras, {:.2} px con 2 cuadros",
        off(&best),
        exact.iter().filter(|g| **g > 1.0).count(),
        worst(&close),
        rest.len(),
        worst(&rest)
    );
    assert_eq!(off(&best), 0);
    assert!(worst(&close) < 1.5 && worst(&rest) < 1.5);
    // `chips_shoot` en `_av.jsonl`
    let ours: Vec<usize> = (1..KO).filter(|&k| best[k].shoots != best[k - 1].shoots).collect();
    let theirs = [317, 377, 438, 832, 892, 952, 1347, 1408, 1469, 1814, 1874, 1934];
    assert!(ours.len() == 12 && ours.iter().zip(theirs).all(|(a, b)| a.abs_diff(b) <= 2), "{ours:?}");
    // el jugador de la traza no recibe ningun golpe
    assert!((0..KO).all(|k| {
        let (px, py, hw, hh) = t.rows[k].body;
        best[k].boxes.iter().all(|b| !box_box(b[0], b[1], b[2], b[3], px, py, hw, hh))
    }));
    bullets_die_where_steam_kills_them(&t, &best);
}

/// Cada bala de la traza muere al tocar una ficha, sigue viva mientras no toca ninguna y solo cuenta como golpe en la cabeza.
fn bullets_die_where_steam_kills_them(t: &trace::Trace, best: &[Row]) {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let text = std::fs::read_to_string(dir.join(std::format!("trace_{TRACE}_shots.csv"))).unwrap();
    let mut s = start(DIFF_NORMAL, 1, 8);
    let mut touch = |k: usize, x: f32, y: f32| {
        game(&mut s).stack = best[k].stack;
        circle_hits(&mut s, x, y, PEASHOT_RADIUS).then(|| game_ref(&s).target)
    };
    let (mut head, mut chip, mut gone) = (0, 0, Vec::new());
    for c in text.lines().map(|l| l.split(',').collect::<Vec<_>>()) {
        if c.len() < 9 || c[1] != "S" || !c[3].starts_with("Level_Weapon_Peashot_Basic") || gone.contains(&c[2]) {
            continue;
        }
        let (k, x, y): (usize, f32, f32) = (c[0].parse().unwrap(), c[4].parse().unwrap(), c[5].parse().unwrap());
        if !(3..KO - 3).contains(&k) {
            continue;
        }
        if c[8] == "0" {
            assert!((k - 3..k + 2).any(|j| touch(j, x, y).is_none()), "f{k}: viva dentro de una ficha");
            continue;
        }
        gone.push(c[2]);
        if y - PEASHOT_RADIUS < FLOOR {
            continue; // se estrello contra el suelo
        }
        // primero contra las cajas del cuadro anterior, que son las que ve en Unity; luego, el margen de 2
        let hit = [k - 1, k - 2, k, k - 3, k + 1].into_iter().find_map(|j| touch(j, x, y));
        let hurt = t.rows[k].boss < t.rows[k - 1].boss;
        assert_eq!(hit, Some(if hurt { hits::Target::Head } else { hits::Target::Chip }), "f{k}: ({x}, {y})");
        (head, chip) = (head + hurt as u32, chip + !hurt as u32);
    }
    std::println!("balas paradas: {head} en la cabeza, {chip} en las otras fichas");
    assert!(head > 80 && chip > 15);
}

/// `Renderer.bounds` de `_av.jsonl`: ningun sprite cambia de tamano, solo de giro. De ahi salen las alturas de la pila.
#[test]
fn sprite_heights_come_from_the_trace() {
    if trace::load(TRACE).is_none() {
        return;
    }
    let mut seen = 0;
    for i in 0..N {
        let name = std::format!("Chip_{}", i + 1);
        let tilt = sampled("bx", "Chip_2");
        for (k, sprite) in sampled("sp", &name).into_iter().filter(|s| s.0 < KO) {
            // el giro sale de la caja de `Chip_2`: todas las fichas se mecen lo mismo, a un lado u otro
            let [_, _, hw, hh] = tilt.iter().find(|b| b.0 == k).unwrap().1;
            let (a, b) = (78.655, 16.35);
            let turn = ((hh * a - hw * b) / (a * a - b * b)).asin().to_degrees();
            let mut c = stack::Chip::default();
            c.turn = turn;
            let size = if i == 0 { stack::HEAD_SPRITE } else { stack::CHIP_SPRITE };
            assert!((c.tall(size) - 2.0 * sprite[3]).abs() < 0.1, "{name} f{k}: {} {}", c.tall(size), sprite[3]);
            seen += 1;
        }
    }
    assert!(seen > 1500, "{seen}");
}

/// Los golpes de la traza, uno a uno: misma vida en cada fila y K.O. en la suya.
#[test]
fn the_same_hits_bring_him_down() {
    let Some(t) = trace::load(TRACE) else { return };
    let mut s = start(DIFF_NORMAL, 1, 8);
    for k in 1..=KO {
        let dmg = t.rows[k - 1].boss - t.rows[k].boss;
        assert!(!s.level_won, "f{k}");
        if dmg > 0.0 {
            // dos golpes en el mismo cuadro bajan lo mismo que uno solo
            apply_damage(&mut s, if k == KO { 4.0 } else { dmg });
        }
        assert!((game_ref(&s).life.hp - t.rows[k].boss).abs() < 0.01, "f{k}");
    }
    assert!(s.level_won);
}

/// K.O. en f2180, con la pila cerrada a la derecha: la cabeza cae a 800 px/s y se para en f2202, el sombrero lo bajan tres
/// corrutinas a la vez y cada ficha se aleja 41,67 px por cuadro.
#[test]
fn he_falls_apart_like_in_steam() {
    let Some(t) = trace::load(TRACE) else { return };
    let hat = sampled("sp", "Hat");
    let flung = sampled("sp", "Chip_8");
    let mut s = start(DIFF_NORMAL, 1, 8);
    game(&mut s).stack.chips.iter_mut().for_each(|c| (c.x, c.turn) = (540.0, 0.0));
    apply_damage(&mut s, 450.0);
    // rumbo de `Chip_8` en la traza
    let at = |k: usize| flung.iter().find(|b| b.0 == k).unwrap().1;
    let (dx, dy) = (at(2202)[0] - at(2184)[0], at(2202)[1] - at(2184)[1]);
    let far = crate::math::sqrtf(dx * dx + dy * dy);
    assert!((far / 18.0 - 41.667).abs() < 0.05, "{far}");
    game(&mut s).death.dirs[7] = (dx / far, dy / far);
    for k in KO..2310 {
        update(&mut s, DT);
        let v = ChipsView::of(&s);
        let g = game_ref(&s);
        let (_, y, ..) = g.body(0);
        assert!((y - t.boxes[k].2[1]).abs() < 1.0, "f{k}: cabeza {y} (Steam {})", t.boxes[k].2[1]);
        if let Some((_, b)) = flung.iter().find(|b| b.0 == k && b.1[0].abs() < 8000.0) {
            assert!((v.chips[7].x - b[0]).abs() < 1.0 && (v.chips[7].y - b[1]).abs() < 1.0, "f{k}: ficha 8");
        }
        if let Some((_, b)) = hat.iter().find(|b| b.0 == k) {
            assert!((v.hat_x - b[0]).abs() < 0.1 && (v.hat_y - b[1]).abs() < 1.5, "f{k}: {},{} {b:?}", v.hat_x, v.hat_y);
        }
        assert_eq!(v.head_clip == death::FALL, k < 2202, "f{k}");
        assert!(!hits_player(&mut s, 527.0, y, 25.0, 52.5));
    }
    assert_eq!(game_ref(&s).death.hats, 3);
}

/// Solo la cabeza pierde vida; las ocho lastiman; y la pausa de la super detiene vuelos y animacion, pero no las esperas.
#[test]
fn only_the_head_takes_damage_and_the_beam_freezes_the_stack() {
    let mut s = start(DIFF_NORMAL, 1, 0);
    for i in 0..N {
        let (x, y, ..) = game(&mut s).body(i);
        assert!(circle_hits(&mut s, x, y, 5.0) && vulnerable(&s));
        assert_eq!(target_damageable(&s), i == 0);
        assert!(hits_player(&mut s, x, y, 25.0, 52.5));
    }
    assert!(!circle_hits(&mut s, 0.0, 0.0, 5.0) && !hits_player(&mut s, 0.0, 0.0, 25.0, 52.5));
    assert!(!try_parry(&mut s, 0.0));
    while !game(&mut s).stack.chips[0].flying {
        update(&mut s, DT);
    }
    (0..5).for_each(|_| update(&mut s, DT));
    crate::weapons::loadout::ws(&mut s).super_state = 2;
    apply_damage(&mut s, SUPER_BEAM_DAMAGE);
    crate::weapons::loadout::ws(&mut s).super_state = 0;
    let mut still = 0;
    let mut before = (game(&mut s).stack.chips[0].x, game(&mut s).clock.t);
    for _ in 0..30 {
        update(&mut s, DT);
        let now = (game(&mut s).stack.chips[0].x, game(&mut s).clock.t);
        still += (now.1 == before.1) as u16;
        before = now;
    }
    assert_eq!(still, wait_frames(HIT_PAUSE));
    apply_damage(&mut s, 4.0);
    assert_eq!(game(&mut s).held, 0, "una bala no detiene nada");
}

/// Peleas enteras en las tres dificultades: cada lista usa las ocho fichas una vez y todas llegan al otro lado.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 450.0), (DIFF_NORMAL, 450.0), (DIFF_HARD, 575.0)] {
        let sets = PROPS[difficulty as usize].waves;
        for set in 0..sets.len() {
            let mut all: Vec<usize> = sets[set].iter().flat_map(|&w| props::members(w)).collect();
            all.sort_unstable();
            assert_eq!(all, (0..N).collect::<Vec<_>>(), "{difficulty} {set}");
            let mut s = start(difficulty, 7 + set as u32, set as u8);
            assert_eq!(game(&mut s).life.max_hp, hp);
            let mut sides = Vec::new();
            for _ in 0..60 * 30 {
                (s.hp, s.invuln_timer) = (3, 1.0);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                let g = game_ref(&s);
                if g.stack.step == Step::Drop {
                    let x = g.stack.chips[0].x;
                    assert!(x.abs() == 540.0 && g.stack.chips.iter().all(|c| c.x == x && !c.flying));
                    if sides.last() != Some(&x) {
                        sides.push(x);
                    }
                }
            }
            assert!(sides.starts_with(&[-540.0, 540.0, -540.0]), "{sides:?}");
            assert!(s.enemy.alive && !s.level_won);
        }
    }
}
