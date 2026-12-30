//! Lee las trazas de Steam de la Baronesa (`GoldenMasterMod`, Regular) para `golden.rs`. No van en el repo: sin ellas,
//! las pruebas no comprueban nada.
use std::collections::BTreeMap;
use std::string::{String, ToString};
use std::vec::Vec;

/// El jugador en un cuadro: pies, centro de su caja, si suelta los controles y si el juego esta en la pausa de un parry.
pub struct Row {
    pub x: f32,
    pub y: f32,
    pub center: f32,
    pub idle: bool,
    pub paused: bool,
}

/// Un objeto en un cuadro: donde esta, si su collider esta encendido y su clip.
pub struct Seen {
    pub x: f32,
    pub y: f32,
    pub on: bool,
    pub clip: String,
}

pub type Track = BTreeMap<usize, Seen>;

pub struct Trace {
    pub rows: Vec<Row>,
    /// Filas `A` (transform) y `B` (collider) de `_boss.csv`, por tipo y nombre.
    objects: BTreeMap<(char, String), Track>,
    /// `_shots.csv`: tipo y (cuadro, x, y) de cada proyectil.
    pub shots: Vec<(String, Vec<(usize, f32, f32)>)>,
    /// `_av.jsonl`: (cuadro, x, y) del rompemuelas azul.
    pub blue: Vec<(usize, f32, f32)>,
}

fn num(s: &str) -> f32 {
    s.parse().unwrap_or(0.0)
}

fn cells(text: &str) -> impl Iterator<Item = Vec<&str>> {
    text.lines().filter(|l| l.starts_with(|c: char| c.is_ascii_digit())).map(|l| l.split(',').collect())
}

/// Centro del dibujo `object` en una linea de `_av.jsonl`: `{"o":"...","s":"...","l":"...","fx":0,"b":[x,y,...`.
fn drawn(line: &str, object: &str) -> Option<(f32, f32)> {
    let rest = &line[line.find(object)?..];
    let rest = &rest[rest.find("\"b\":[")? + 5..];
    let mut at = rest.split([',', ']']);
    Some((num(at.next()?), num(at.next()?)))
}

pub fn load(hour: &str) -> Option<Trace> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let read = |end: &str| std::fs::read_to_string(dir.join(std::format!("trace_baroness_20261221_{hour}{end}"))).ok();
    let row = |c: Vec<&str>| Row {
        x: num(c[11]),
        y: num(c[12]),
        center: num(c[20].split(';').nth(2).unwrap_or("")),
        idle: c[2] == "0" && c[6] == "0",
        paused: c[18] == "1",
    };
    let mut objects: BTreeMap<_, Track> = BTreeMap::new();
    for c in cells(&read("_boss.csv")?).filter(|c| matches!(c[1], "A" | "B")) {
        let seen = Seen { x: num(c[3]), y: num(c[4]), on: c[7] == "1", clip: c[8].to_string() };
        let key = (c[1].chars().next()?, c[2].to_string());
        objects.entry(key).or_default().insert(c[0].parse().ok()?, seen);
    }
    let mut shots: BTreeMap<_, Vec<_>> = BTreeMap::new();
    for c in cells(&read("_shots.csv")?).filter(|c| c[1] == "S" && c[3].starts_with("Baroness")) {
        let key = (c[3].trim_end_matches('*').to_string(), c[2].to_string());
        shots.entry(key).or_default().push((c[0].parse().ok()?, num(c[4]), num(c[5])));
    }
    let blue = read("_av.jsonl")?
        .lines()
        .filter_map(|l| {
            let (x, y) = drawn(l, "Baroness_Blue_Jawbreaker(Clone)/Sprite")?;
            Some((l.strip_prefix("{\"f\":")?.split(',').next()?.parse().ok()?, x, y))
        })
        .collect();
    Some(Trace {
        rows: cells(&read(".csv")?).map(row).collect(),
        objects,
        shots: shots.into_iter().map(|((kind, _), v)| (kind, v)).collect(),
        blue,
    })
}

impl Trace {
    pub fn object(&self, kind: char, name: &str) -> &Track {
        &self.objects[&(kind, name.to_string())]
    }

    /// Lo que hay entre cuadro y cuadro sin contar las pausas.
    pub fn live(&self, from: usize, to: usize) -> impl Iterator<Item = (usize, &Row)> {
        self.rows.iter().enumerate().take(to).skip(from).filter(|(_, r)| !r.paused)
    }
}
