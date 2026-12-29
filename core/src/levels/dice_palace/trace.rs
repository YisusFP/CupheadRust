//! Lectura de las trazas de Steam para las pruebas del palacio (no estan en git: sin ellas esas pruebas no comprueban nada).
use crate::types::InputState;
use std::string::{String, ToString};
use std::vec::Vec;

pub struct Row {
    pub input: InputState,
    pub at: (f32, f32),
    pub grounded: bool,
    pub hp: i32,
    pub boss: f32,
    pub parry: bool,
    pub paused: bool,
    /// `LevelPlayerColliderManager`: centro y semiejes.
    pub body: (f32, f32, f32, f32),
    pub meter: f32,
}

/// Un proyectil o esbirro que aparece: cuadro, nombre del prefab y sitio.
pub struct Birth {
    pub frame: usize,
    pub name: String,
    pub at: (f32, f32),
    pub id: i64,
}

pub struct Trace {
    pub rows: Vec<Row>,
    /// Animacion de cada objeto por cuadro: (cuadro, objeto, clip, vuelta normalizada, x, y).
    pub clips: Vec<(usize, String, String, f32, f32, f32)>,
    /// Colliders: (cuadro, objeto, x, y, semiancho, semialto, encendido).
    pub boxes: Vec<(usize, String, [f32; 4], bool)>,
    pub births: Vec<Birth>,
    /// Sitio de cada proyectil en cada cuadro: (cuadro, id, prefab, x, y, giro).
    pub shots: Vec<(usize, i64, String, f32, f32, f32)>,
}

fn num(s: &str) -> f32 {
    s.parse().unwrap_or(0.0)
}

fn read(name: &str) -> Option<Vec<Vec<String>>> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let text = std::fs::read_to_string(dir.join(std::format!("trace_{name}.csv"))).ok()?;
    let data = text.lines().filter(|l| !l.starts_with('#') && !l.starts_with("frame"));
    Some(data.map(|l| l.split(',').map(ToString::to_string).collect()).collect())
}

/// `trace_<name>.csv` con sus `_boss.csv` y `_shots.csv`.
pub fn load(name: &str) -> Option<Trace> {
    let rows = read(name)?.iter().map(|c| row(c)).collect();
    let mut t = Trace { rows, clips: Vec::new(), boxes: Vec::new(), births: Vec::new(), shots: Vec::new() };
    for c in read(&std::format!("{name}_boss"))? {
        let k = c[0].parse().unwrap_or(0);
        match c[1].as_str() {
            "A" => t.clips.push((k, c[2].clone(), c[8].clone(), num(&c[6]), num(&c[3]), num(&c[4]))),
            "B" => {
                let at = [num(&c[3]), num(&c[4]), num(&c[5]), num(&c[6])];
                t.boxes.push((k, c[2].clone(), at, c[7] == "1"));
            }
            _ => {}
        }
    }
    for c in read(&std::format!("{name}_shots"))? {
        if c[1] != "S" || c.get(11).is_none_or(|o| o != "None") {
            continue;
        }
        let (k, id, at) = (c[0].parse().unwrap_or(0), c[2].parse().unwrap_or(0), (num(&c[4]), num(&c[5])));
        if let Some(prefab) = c[3].strip_suffix('*') {
            t.births.push(Birth { frame: k, name: prefab.to_string(), at, id });
        }
        t.shots.push((k, id, c[3].trim_end_matches('*').to_string(), at.0, at.1, num(&c[6])));
    }
    Some(t)
}

fn row(c: &[String]) -> Row {
    let on = |i: usize| c[i] == "1";
    let input = InputState {
        move_x: c[2].parse().unwrap(),
        move_y: c[3].parse().unwrap(),
        jump_pressed: on(4),
        jump_held: on(5),
        dash_pressed: on(6),
        dash_held: on(7),
        lock_held: on(8),
        shoot_held: on(9),
        ex_pressed: on(10),
    };
    let b: Vec<f32> = c[20].split(';').map(num).collect();
    Row {
        input,
        at: (num(&c[11]), num(&c[12])),
        grounded: on(13),
        hp: c[15].parse().unwrap(),
        boss: num(&c[16]),
        parry: on(17),
        paused: on(18),
        body: (b[1], b[2], b[3], b[4]),
        meter: num(&c[22]),
    }
}
