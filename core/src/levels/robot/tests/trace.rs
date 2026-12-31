//! Lee las trazas de Steam del Dr. Kahl (`GoldenMasterMod`, Regular) para `golden.rs`. No van en el repo: sin ellas, las
//! pruebas no comprueban nada.
use std::collections::BTreeMap;
use std::string::{String, ToString};
use std::vec::Vec;

/// El jugador en un cuadro: centro de su caja y si el juego esta en la pausa de un parry o de un super.
pub struct Row {
    pub center: (f32, f32),
    pub paused: bool,
}

/// Un objeto en un cuadro.
pub struct Seen {
    pub x: f32,
    pub y: f32,
}

/// Un proyectil: su prefab y (cuadro, x, y, giro).
pub struct Shot {
    pub kind: String,
    pub path: Vec<(usize, f32, f32, f32)>,
}

pub struct Trace {
    pub rows: Vec<Row>,
    /// Filas `A` (transform) de `_boss.csv`, por nombre.
    objects: BTreeMap<String, BTreeMap<usize, Seen>>,
    pub shots: Vec<Shot>,
    /// Filas `B` (collider) encendidas: de los enemigos sueltos hay varias por cuadro.
    boxes: BTreeMap<(usize, String), Vec<(f32, f32)>>,
}

fn num(s: &str) -> f32 {
    s.parse().unwrap_or(0.0)
}

fn cells(text: &str) -> impl Iterator<Item = Vec<&str>> {
    text.lines().filter(|l| l.starts_with(|c: char| c.is_ascii_digit())).map(|l| l.split(',').collect())
}

pub fn load(hour: &str) -> Option<Trace> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let read = |end: &str| std::fs::read_to_string(dir.join(std::format!("trace_robot_20261221_{hour}{end}"))).ok();
    let row = |c: Vec<&str>| {
        let mut b = c[20].split(';').skip(1).map(num);
        Row { center: (b.next().unwrap_or(0.0), b.next().unwrap_or(0.0)), paused: c[18] == "1" }
    };
    let mut objects: BTreeMap<_, BTreeMap<_, _>> = BTreeMap::new();
    let mut boxes: BTreeMap<_, Vec<_>> = BTreeMap::new();
    for c in cells(&read("_boss.csv")?).filter(|c| matches!(c[1], "A" | "B")) {
        let (f, x, y) = (c[0].parse().ok()?, num(c[3]), num(c[4]));
        if c[1] == "A" {
            objects.entry(c[2].to_string()).or_default().insert(f, Seen { x, y });
        } else if c[7] == "1" {
            boxes.entry((f, c[2].to_string())).or_default().push((x, y));
        }
    }
    let mut shots: BTreeMap<String, Shot> = BTreeMap::new();
    for c in cells(&read("_shots.csv")?).filter(|c| c[1] == "S" && c[3].starts_with("Robot")) {
        let f: usize = c[0].parse().ok()?;
        let s = shots.entry(c[2].to_string()).or_insert_with(|| Shot { kind: String::new(), path: Vec::new() });
        s.kind = c[3].trim_end_matches('*').to_string();
        s.path.push((f, num(c[4]), num(c[5]), num(c[6])));
    }
    // las gemas se reciclan: un salto de cuadros es otra gema
    let mut split = Vec::new();
    for (_, s) in shots {
        let mut path: Vec<(usize, f32, f32, f32)> = Vec::new();
        for p in s.path {
            let again =
                path.last().is_some_and(|q| p.0 > q.0 + 1 || (s.kind.contains("Gem") && (p.3 - q.3).abs() > 0.01));
            if again {
                split.push(Shot { kind: s.kind.clone(), path: core::mem::take(&mut path) });
            }
            path.push(p);
        }
        split.push(Shot { kind: s.kind, path });
    }
    split.sort_by_key(|s| s.path[0].0);
    Some(Trace { rows: cells(&read(".csv")?).map(row).collect(), objects, shots: split, boxes })
}

impl Trace {
    pub fn object(&self, name: &str) -> &BTreeMap<usize, Seen> {
        &self.objects[name]
    }

    pub fn circles(&self, f: usize, name: &str) -> &[(f32, f32)] {
        self.boxes.get(&(f, name.to_string())).map_or(&[], |v| v)
    }

    pub fn paused(&self, f: usize) -> bool {
        self.rows.get(f).is_some_and(|r| r.paused)
    }
}
