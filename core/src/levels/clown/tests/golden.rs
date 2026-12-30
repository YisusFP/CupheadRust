//! La pelea entera contra la grabacion de Steam (`trace_clown_20261204_001142`, Regular, del WALLOP! al K.O.). Sin la
//! grabacion no comprueba nada.
//!
//! El jugador y la vida de Beppi son los de la traza, y lo que Steam sorteo (listas, lado del caballo, bajada de cada pato,
//! espera del tren) se copia de ella. Lo demas corre solo: cuando pasa cada cosa y donde esta cada caja.
use super::super::car::{DUCK_LIFT_SPEED, RAIL_Y};
use super::super::coaster::{BACK_DISTANCE, Leg};
use super::*;
use std::string::{String, ToString};

const NAME: &str = "trace_clown_20261204_001142";
/// Cuadros en los que el tren empezo cada vuelta por el fondo.
const LAPS: [usize; 4] = [982, 2230, 3534, 4329];
/// Cuadro del K.O., y en el que ya dieron su primera palmada los tres pinguinos (las demas las sortea cada quien).
const KO: usize = 4398;
const CLAPPED: usize = 4342;

struct Row {
    at: (f32, f32),
    boss: f32,
    paused: bool,
}

/// Una caja de Steam: objeto, si es circulo, centro y semiejes.
struct Box2 {
    name: String,
    round: bool,
    b: [f32; 4],
}

struct Snap {
    f: usize,
    boxes: Vec<Box2>,
}

fn field<'a>(o: &'a str, key: &str) -> Option<&'a str> {
    let key = std::format!("\"{key}\":");
    Some(&o[o.find(&key)? + key.len()..])
}

fn text(o: &str, key: &str) -> String {
    field(o, key).and_then(|v| v.split('"').nth(1)).unwrap_or("").to_string()
}

fn boxes_of(line: &str) -> Vec<Box2> {
    let list = field(line, "bx").and_then(|v| v.split("}]").next()).unwrap_or("");
    let parse = |o: &str| {
        let nums = field(o, "b")?.trim_start_matches('[').split(']').next()?;
        let mut n = nums.split(',').filter_map(|x| x.trim().parse::<f32>().ok());
        let b = [n.next()?, n.next()?, n.next()?, n.next()?];
        Some(Box2 { name: text(o, "o"), round: text(o, "t") == "C", b })
    };
    list.split('{').filter_map(parse).collect()
}

fn load() -> Option<(Vec<Row>, Vec<Snap>)> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let read = |ext: &str| std::fs::read_to_string(dir.join(std::format!("{NAME}{ext}"))).ok();
    let csv = read(".csv")?;
    let row = |l: &str| {
        let c: Vec<&str> = l.split(',').collect();
        let n = |i: usize| c[i].parse::<f32>().unwrap();
        Row { at: (n(11), n(12)), boss: n(16), paused: c[18] == "1" }
    };
    let rows = csv.lines().filter(|l| !l.starts_with('#') && !l.starts_with("frame")).map(row).collect();
    let snap = |l: &str| {
        let f = field(l, "f")?.split([',', '}']).next()?.parse().ok()?;
        l.contains("\"bx\"").then(|| Snap { f, boxes: boxes_of(l) })
    };
    Some((rows, read("_av.jsonl")?.lines().filter_map(snap).collect()))
}

/// A que pieza del port corresponde un collider de Steam.
fn kind_of(name: &str, stage: u8) -> Option<PieceKind> {
    Some(match name.rsplit('/').next()? {
        "ClownSwing" if stage != SWING => return None,
        "Clown" | "HeliumClown_Head_5" | "ClownHorseHead" | "ClownHorseBody" | "ClownSwing" => PieceKind::Boss,
        "Clown_Regular_Duck_Body" => PieceKind::Duck,
        "Clown_Duck_Bulb" => PieceKind::Bulb,
        "Clown_Dog_Balloon_Regular(Clone)" | "Clown_Dog_Balloon_Pink(Clone)" => PieceKind::Dog,
        "Clown_Regular_Horseshoe(Clone)" | "Clown_Pink_Horseshoe(Clone)" => PieceKind::GreenShoe,
        "ClownSwingFront(Clone)" => PieceKind::Seat,
        "Clown_Coaster_Main(Clone)" => PieceKind::TrainEngine,
        "Clown_Coaster_Red(Clone)" | "Clown_Coaster_Blue(Clone)" | "Clown_Coaster_Front" => PieceKind::TrainCar,
        "Clown_Coaster_Dummy_Front(Clone)" => PieceKind::TrainRider,
        "Clown_Enemy(Clone)" => PieceKind::Penguin,
        "Clown_Bullet(Clone)" => PieceKind::Baseball,
        _ => return None,
    })
}

/// Lo que separa la caja que da Steam de lo que da la vista en las piezas que no van por su centro.
fn anchor(kind: PieceKind) -> (f32, f32) {
    match kind {
        PieceKind::TrainCar => (0.0, -58.7), // la vista da su tapa
        PieceKind::Seat => (2.8, -9.1),      // y del columpio, su punto
        _ => (0.0, 0.0),
    }
}

/// La lista de Unity que sigue como `want`.
fn cue(lines: &'static [&'static str], want: &[&str]) -> Cue {
    let mut starts = (1..200_000u32).map(|mut seed| Cue::start(lines, &mut seed));
    let same = |c: &Cue| {
        let mut c = *c;
        want.iter().all(|w| c.next(lines) == *w)
    };
    starts.find(same).unwrap_or_else(|| panic!("ninguna lista sigue como {want:?}"))
}

fn launch(d: &mut Duck, start: f32, dip: f32) {
    (d.x, d.y, d.dip, d.lift, d.slowing) = (740.0, RAIL_Y - start, dip, DUCK_LIFT_SPEED, true);
}

/// (altura de salida, bajada) del pato que nacio en `f`: las que mejor siguen a Steam su primer segundo.
fn duck_like_steam(snaps: &[Snap], f: usize) -> (f32, f32) {
    let near: Vec<&Snap> = snaps.iter().filter(|s| (f..f + 60).contains(&s.f)).collect();
    let mut best = (f32::MAX, 0.0, 130.0);
    for start in (0..6).map(|i| i as f32 * 16.0) {
        for dip in (110..=160).map(|d| d as f32) {
            let mut d = Duck::default();
            launch(&mut d, start, dip);
            let (mut err, mut n) = (0.0, 0.0);
            for t in f..f + 60 {
                d.step(DT);
                for b in near.iter().filter(|s| s.f == t).flat_map(|s| &s.boxes) {
                    let y = match b.name.rsplit('/').next() {
                        Some("Clown_Regular_Duck_Body") => b.b[1] + 150.26,
                        Some("Clown_Pink_Duck(Clone)") => b.b[1] + 130.0,
                        _ => continue,
                    };
                    if (b.b[0] - d.x).abs() < 30.0 {
                        err += (y - d.y) * (y - d.y);
                        n += 1.0;
                    }
                }
            }
            if n > 0.0 && err / n < best.0 {
                best = (err / n, start, dip);
            }
        }
    }
    (best.1, best.2)
}

/// Lo que paso y en que cuadro, y a cuantos pixeles quedo cada caja.
#[derive(Default)]
struct Log {
    /// Empieza cada salida y cada fase.
    exits: Vec<usize>,
    stages: Vec<usize>,
    births: Vec<usize>,
    balls: Vec<usize>,
    gaps: Vec<(PieceKind, usize, f32)>,
}

fn replay(rows: &[Row], snaps: &[Snap]) -> Log {
    let p = &PROPS[DIFF_NORMAL as usize];
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    g.car.steps = cue(props::CAR_STEPS, &["F", "B", "B", "F", "B", "F", "B", "B", "F", "B", "F", "F", "B"]);
    g.car.clip = boxes::FORWARD;
    g.car.next_step();
    g.car.delays = cue(p.car.dash_delay, &["3", "1.5", "3.5"]);
    g.car.arm_dash(p.car.dash_delay);
    g.car.dash_in += 1;
    g.kinds = cue(p.duck.kinds, &["R", "R", "B", "R", "P"]);
    g.waves = PatternDeck::new(p.swing.waves.len() as u8, DeckMode::Sequential);
    g.waves.next(&mut 1); // la tanda que sale es la segunda
    assert_eq!(p.swing.waves[1], "1150-775-375-50");
    let mut log = Log { stages: std::vec![0], ..Log::default() };
    let mut snaps_left = snaps.iter().peekable();
    for (f, r) in rows.iter().enumerate().take(KO) {
        if !r.paused {
            frame(&mut s, rows, snaps, f, r, &mut log);
        }
        while let Some(snap) = snaps_left.next_if(|x| x.f == f) {
            compare(&s, snap, &mut log);
        }
    }
    log
}

fn frame(s: &mut GameState, rows: &[Row], snaps: &[Snap], f: usize, r: &Row, log: &mut Log) {
    (s.x, s.y, s.hp) = (r.at.0, r.at.1, 3);
    let before = *game(s);
    update(s, DT);
    let mut g = *game(s);
    // lo que Steam sorteo
    if let Some(d) = g.ducks.active_mut().iter_mut().find(|d| d.kind != 0 && d.x > 735.0) {
        let (start, dip) = duck_like_steam(snaps, f);
        launch(d, start, dip);
        d.step(DT);
    }
    let p = g.props();
    if g.stage != before.stage && g.stage == BALLOON {
        g.order = cue(p.balloon.order, &["2", "4", "1", "5"]);
        g.delays = cue(p.balloon.delay, &["2", "1.4", "0.8"]);
        g.kinds = cue(p.balloon.kinds, &["R", "R", "P"]);
    }
    if g.stage == HORSE && g.exit <= 0.0 && g.y > 800.0 {
        (g.horse.wave, g.horse.rest_y, g.scale, g.x) = (true, 260.0, -1.0, -440.0);
    }
    if let (Leg::Away, Some(props), Some(&lap)) = (g.train.leg, g.train_props(), LAPS.iter().find(|&&l| l > f)) {
        let back = BACK_DISTANCE / props.speed;
        if g.train.wait > back + 0.005 {
            let left = rows[f..lap].iter().filter(|r| !r.paused).count();
            g.train.wait = left as f32 * DT + back;
        }
    }
    *game(s) = g;
    // y la vida que llevaba
    let hp = g.life.hp;
    if r.boss < hp {
        if g.life.phase_for(r.boss / g.life.max_hp) > g.life.phase {
            game(s).target = Target::Boss;
            apply_damage(s, hp - r.boss + 0.01);
        } else {
            game(s).life.hp = r.boss;
        }
    }
    let g = *game(s);
    if g.exit > 0.0 && before.exit <= 0.0 {
        log.exits.push(f);
    }
    if g.stage != before.stage {
        log.stages.push(f);
    }
    let penguins = |g: &ClownState| g.live_mobs().filter(|(_, m)| m.foe.tag == PENGUIN).count();
    if penguins(&g) > penguins(&before) {
        log.births.push(f);
    }
    let balls = |g: &ClownState| g.live_shots().filter(|p| p.tag == BALL && p.t < 0.0).count();
    if balls(&g) > balls(&before) {
        log.balls.push(f);
    }
}

fn compare(s: &GameState, snap: &Snap, log: &mut Log) {
    let mine = view(s);
    for b in &snap.boxes {
        let Some(kind) = kind_of(&b.name, mine.stage) else { continue };
        if b.b[0].abs() > 900.0 {
            continue; // fuera de la pantalla: Steam deja ahi los patos que ya se fueron
        }
        let (dx, dy) = anchor(kind);
        let far = |q: &&ClownPiece| (q.x + dx - b.b[0]).hypot(q.y + dy - b.b[1]);
        let same = |q: &&ClownPiece| q.kind == kind && (kind != PieceKind::Boss || q.circle == b.round);
        let gap = mine.pieces().iter().filter(same).map(|q| far(&q)).fold(9999.0, f32::min);
        log.gaps.push((kind, snap.f, gap));
    }
}

/// Mediana y percentil 90 de lo que se aparta `kind` hasta el cuadro `end`, y cuantas veces falto.
fn spread(log: &Log, kind: PieceKind, end: usize) -> (f32, f32, usize) {
    let mine = log.gaps.iter().filter(|g| g.0 == kind && g.1 < end);
    let mut gaps: Vec<f32> = mine.map(|g| g.2).collect();
    gaps.sort_by(f32::total_cmp);
    let missing = gaps.iter().filter(|g| **g > 9000.0).count();
    assert!(!gaps.is_empty(), "{kind:?}");
    (gaps[gaps.len() / 2], gaps[gaps.len() * 9 / 10], missing)
}

#[test]
fn the_whole_fight_follows_steam() {
    let Some((rows, snaps)) = load() else { return };
    let log = replay(&rows, &snaps);
    let near = |got: &[usize], steam: &[usize], margin: usize, what: &str| {
        assert_eq!(got.len(), steam.len(), "{what}: {got:?}");
        assert!(got.iter().zip(steam).all(|(a, b)| a.abs_diff(*b) <= margin), "{what}: {got:?} en vez de {steam:?}");
    };
    near(&log.exits, &[957, 1664, 2422], 2, "se va");
    near(&log.stages, &[0, 1400, 1877, 3197], 2, "fase nueva");
    near(&log.births, &[4031, 4080, 4129, 4177], 2, "nace un pinguino");
    near(&log.balls[..3], &[4263, 4292, 4341], 2, "palmada");
    // (pieza, mediana, percentil 90). Los cuadros de Steam no duran exactamente 1/60: tras las tres embestidas va dos
    // cuadros adelante, y los perros lo arrastran. Un cuadro de diferencia son 5 px de un perro, 7 del tren y 10 de una herradura.
    let limits = [
        (PieceKind::Boss, 1.0, 25.0),
        (PieceKind::Duck, 5.0, 22.0),
        (PieceKind::Bulb, 5.0, 7.0),
        (PieceKind::Dog, 16.0, 25.0),
        (PieceKind::GreenShoe, 8.0, 28.0),
        (PieceKind::Seat, 9.0, 18.0),
        (PieceKind::TrainEngine, 9.0, 9.0),
        (PieceKind::TrainCar, 9.0, 9.0),
        (PieceKind::TrainRider, 9.0, 9.0),
        (PieceKind::Penguin, 2.0, 14.0),
        (PieceKind::Baseball, 9.0, 15.0),
    ];
    for (kind, mid, high) in limits {
        let end = if matches!(kind, PieceKind::Penguin | PieceKind::Baseball) { CLAPPED } else { KO };
        let (m, h, missing) = spread(&log, kind, end);
        std::println!("  {kind:?}: mediana {m:.1} px, p90 {h:.1} px, faltan {missing}");
        assert!(m <= mid && h <= high, "{kind:?}: {m} {h}");
        assert!(missing <= 4, "{kind:?}: falta en {missing} cajas");
    }
}
