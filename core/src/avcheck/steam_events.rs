//! Decisiones al azar de Steam leidas de `<traza>_av.jsonl`, para que la reproduccion tome las mismas
//! (UnityEngine.Random no tiene semilla grabada). Solo hechos discretos que se ven en los snapshots:
//! orden de patrones genericos de la jefa (HA / tornado), Sagitario o Geminis, y cada canonero, estrella y
//! OVNI nuevo (tipo, altura y cuadro en que aparece).

/// Aparicion de una entidad en Steam: primer snapshot donde se ve, tipo y centro y del collider.
pub struct Ev {
    pub f: u32,
    pub kind: u8,
    pub y: f32,
    pub used: bool,
}

#[derive(Default)]
pub struct SteamEvents {
    /// (cuadro, b'S' / b'T') cada vez que BlimpLady entra en blimp_shoot / blimp_tornado.
    pub lady: Vec<(u32, u8)>,
    pub lady_next: usize,
    /// P_SAG o P_GEMINI (0 si la traza no llega a SagOrGem).
    pub sag_or_gem: u8,
    /// Comienzo estimado (cuadro, con el numero de sprite del clip a 24 fps) de cada ataque de la jefa:
    /// 0 HA, 1 tornado, 2 dash, 3 Taurus_Attack, 4 Sagittarius attack, 5 Gemini_Attack.
    pub starts: Vec<(f32, u8)>,
    pub enemies: Vec<Ev>,
    pub stars: Vec<Ev>,
    pub ufos: Vec<Ev>,
}

struct Obj {
    o: String,
    s: String,
    x: f32,
    y: f32,
}

fn field<'a>(obj: &'a str, key: &str) -> Option<&'a str> {
    let k = format!("\"{key}\":");
    let i = obj.find(&k)? + k.len();
    Some(&obj[i..])
}

fn str_field(obj: &str, key: &str) -> String {
    field(obj, key).and_then(|v| v.strip_prefix('"')).and_then(|v| v.split('"').next()).unwrap_or("").to_string()
}

/// Objetos `{...}` del arreglo `key` (los objetos no anidan llaves).
fn objs(line: &str, key: &str) -> Vec<Obj> {
    let Some(rest) = field(line, key).and_then(|v| v.strip_prefix('[')) else { return Vec::new() };
    let mut out = Vec::new();
    let mut s = rest;
    while let Some(st) = s.find('{') {
        if s[..st].contains(']') {
            break;
        }
        let Some(len) = s[st..].find('}') else { break };
        let o = &s[st + 1..st + len];
        let b = field(o, "b").unwrap_or("[0,0,0,0]");
        let nums: Vec<f32> =
            b[1..b.find(']').unwrap_or(1)].split(',').map(|x| x.trim().parse().unwrap_or(0.0)).collect();
        if nums.len() >= 2 {
            out.push(Obj { o: str_field(o, "o"), s: str_field(o, "s"), x: nums[0], y: nums[1] });
        }
        s = &s[st + len + 1..];
    }
    out
}

fn family(s: &str) -> &str {
    let mut e = s.len();
    loop {
        let t = s[..e].trim_end_matches(|c: char| c.is_ascii_digit());
        if t.len() == e || !t.ends_with('_') || t.len() <= 1 {
            return &s[..e];
        }
        e = t.len() - 1;
    }
}

/// Instancias nuevas de `kinds` (prefijo de objeto -> tipo): sin otra del mismo tipo a menos de `link` px en
/// el snapshot anterior y (si `min_x`) entrando por la derecha.
fn spawns(frames: &[(u32, Vec<Obj>)], kinds: &[(&str, u8)], link: f32, min_x: f32) -> Vec<Ev> {
    let mut out = Vec::new();
    let mut prev: Vec<(u8, f32, f32)> = Vec::new();
    for (f, bx) in frames {
        let mut cur = Vec::new();
        for b in bx {
            let Some(&(_, k)) = kinds.iter().find(|(p, _)| b.o.starts_with(p) && !b.o.contains('/')) else { continue };
            cur.push((k, b.x, b.y));
            let seen = prev.iter().any(|&(pk, px, py)| pk == k && (px - b.x).hypot(py - b.y) < link);
            if !seen && b.x >= min_x {
                out.push(Ev { f: *f, kind: k, y: b.y, used: false });
            }
        }
        prev = cur;
    }
    out
}

impl SteamEvents {
    pub fn load(path: &str) -> Option<SteamEvents> {
        let txt = std::fs::read_to_string(path).ok()?;
        let mut ev = SteamEvents::default();
        let mut frames = Vec::new();
        let mut last_lady = String::new();
        for l in txt.lines() {
            if !l.contains("\"bx\":") {
                continue;
            }
            let Some(f) = field(l, "f").and_then(|x| x.split([',', '}']).next()).and_then(|x| x.parse().ok()) else {
                continue;
            };
            for s in objs(l, "sp") {
                let fam = family(&s.s);
                if fam.starts_with("sagg_") && ev.sag_or_gem == 0 {
                    ev.sag_or_gem = crate::levels::blimp::P_SAG;
                } else if fam.starts_with("gemini_") && ev.sag_or_gem == 0 {
                    ev.sag_or_gem = crate::levels::blimp::P_GEMINI;
                }
                if s.o == "BlimpLady" && fam != last_lady {
                    match fam {
                        "blimp_shoot" => ev.lady.push((f, b'S')),
                        "blimp_tornado" => ev.lady.push((f, b'T')),
                        _ => {}
                    }
                    let code = match fam {
                        "blimp_shoot" => 0,
                        "blimp_tornado" => 1,
                        "blimp_dash" => 2,
                        "taurus_attack" => 3,
                        "sagg_attack" => 4,
                        "gemini_a_attack" => 5,
                        _ => 255,
                    };
                    if code != 255 {
                        let n: f32 = s.s[fam.len()..].trim_start_matches('_').parse().unwrap_or(1.0);
                        ev.starts.push((f as f32 - (n - 1.0).max(0.0) * 2.5, code));
                    }
                    last_lady = fam.to_string();
                }
            }
            frames.push((f, objs(l, "bx")));
        }
        let enemies = [("FlyingBlimp_EnemyA", 0), ("FlyingBlimp_EnemyB", 1)];
        let stars = [
            ("FlyingBlimp_Star_A", 0),
            ("FlyingBlimp_Star_B", 1),
            ("FlyingBlimp_Star_C", 2),
            ("FlyingBlimp_Star_Pink", 3),
        ];
        let ufos = [("FlyingBlimp_UFO_A", 0), ("FlyingBlimp_UFO_B", 1)];
        ev.enemies = spawns(&frames, &enemies, 160.0, 560.0);
        ev.stars = spawns(&frames, &stars, 160.0, 450.0);
        ev.ufos = spawns(&frames, &ufos, 250.0, -1e9);
        Some(ev)
    }
}
