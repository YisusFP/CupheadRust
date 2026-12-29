//! Lee una traza de Steam del Capitan Brineybeard y saca de ella el orden de los ataques, para `golden.rs`.
use super::*;
use std::string::{String, ToString};
use std::vec::Vec;

pub(super) struct Row {
    pub input: InputState,
    pub at: (f32, f32),
    pub hp: i32,
    pub boss: f32,
    pub parry: bool,
    pub paused: bool,
    pub meter: f32,
}

/// Lo que se compara en cada cuadro: animacion del capitan, y centros del capitan, el barril y la campanilla (si esta).
#[derive(Default, Clone)]
pub(super) struct Seen {
    pub clip: String,
    pub boat: String,
    pub pirate_y: f32,
    pub barrel: (f32, f32),
    pub uvula: bool,
    pub ball: Option<f32>,
}

pub(super) enum Attack {
    Gun { shots: Vec<u32>, kinds: Vec<u8> },
    Visit { at: u32, who: u8, dogs: Vec<u32>, x: f32 },
}

pub(super) struct Trace {
    pub rows: Vec<Row>,
    pub seen: Vec<Seen>,
    pub attacks: Vec<Attack>,
    pub cannon: Vec<u32>,
    pub boat: u32,
    pub squid_dies: Vec<usize>,
}

fn num(s: &str) -> f32 {
    s.parse().unwrap_or(0.0)
}

pub(super) fn load(id: &str) -> Option<Trace> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let read = |part: &str| std::fs::read_to_string(dir.join(std::format!("trace_pirate_{id}{part}.csv"))).ok();
    let table = |text: &str| -> Vec<Vec<String>> {
        let data = text.lines().filter(|l| !l.starts_with('#') && !l.starts_with("frame"));
        data.map(|l| l.split(',').map(ToString::to_string).collect()).collect()
    };
    let rows: Vec<Row> = table(&read("")?).iter().map(|c| row(c)).collect();
    // hasta el K.O.: desde ahi Rust cuenta la pausa de la tarjeta y la traza no
    let n = rows.iter().position(|r| r.boss <= 0.0).unwrap_or(rows.len());
    let mut t = Trace {
        rows,
        seen: std::vec![Seen::default(); n],
        attacks: Vec::new(),
        cannon: Vec::new(),
        boat: u32::MAX,
        squid_dies: Vec::new(),
    };
    let mut births: Vec<(usize, String)> = Vec::new();
    for c in table(&read("_shots")?).iter().filter(|c| c[1] == "S") {
        let k = c[0].parse().unwrap_or(n);
        if k < n && c[3].starts_with("Pirate_Boat_Cannonball") {
            t.seen[k].ball = Some(num(&c[4]));
        }
        if k < n && c[3].starts_with("Pirate") && c[3].ends_with('*') {
            births.push((k, c[3].clone()));
        }
    }
    let mut visitor = (0, "");
    for c in table(&read("_boss")?) {
        let k: usize = c[0].parse().unwrap_or(n);
        if k >= n {
            continue;
        }
        let (x, y) = (num(&c[3]), num(&c[4]));
        let clip = c.get(8).map_or("", |s| s.trim_start_matches("anim_level_pirate_"));
        let s = &mut t.seen[k];
        match (c[1].as_str(), c[2].as_str()) {
            ("A", "Pirate") => s.clip = clip.to_string(),
            ("A", "Boat") => s.boat = clip.to_string(),
            ("B", "Pirate;Level") => s.pirate_y = y,
            ("B", "Barrel;Level") => s.barrel = (x, y),
            ("B", "Ully;Level") => s.uvula = c[7] == "1",
            ("A", "Pirate_Squid") => {
                if clip == "squid_die" && !t.squid_dies.last().is_some_and(|&d| d + 60 > k) {
                    t.squid_dies.push(k);
                }
                if visitor.0 + 1 < k || visitor.1 != "Q" {
                    births.push((k, std::format!("Q{x}")));
                }
                visitor = (k, "Q");
            }
            ("A", "Pirate_Shark") => {
                if visitor.0 + 1 < k || visitor.1 != "H" {
                    births.push((k, "H".to_string()));
                }
                visitor = (k, "H");
            }
            _ => {}
        }
    }
    births.sort_by_key(|b| b.0);
    plan(&mut t, &births);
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
    let (at, hp, boss) = ((num(&c[11]), num(&c[12])), c[15].parse().unwrap(), num(&c[16]));
    Row { input, at, hp, boss, parry: on(17), paused: on(18), meter: num(&c[22]) }
}

/// Los ataques en orden, segun las animaciones y lo que va naciendo.
fn plan(t: &mut Trace, births: &[(usize, String)]) {
    let mut next = births.iter().peekable();
    for k in 0..t.seen.len() {
        let was = if k > 0 { t.seen[k - 1].clone() } else { Seen::default() };
        let now = &t.seen[k];
        if now.boat != was.boat && now.boat == "boat_cannon" {
            t.cannon.push(k as u32);
        }
        if now.boat != was.boat && now.boat == "boat_transform_wince_start" {
            t.boat = k as u32;
        }
        if now.clip != was.clip {
            match now.clip.as_str() {
                "gun_start" => t.attacks.push(Attack::Gun { shots: Vec::new(), kinds: Vec::new() }),
                "whistle_start" => {
                    t.attacks.push(Attack::Visit { at: k as u32, who: 0, dogs: Vec::new(), x: 0.0 });
                }
                "gun_shoot" => {
                    if let Some(Attack::Gun { shots, .. }) = t.attacks.last_mut() {
                        shots.push(k as u32);
                    }
                }
                _ => {}
            }
        }
        while let Some((_, name)) = next.next_if(|b| b.0 == k) {
            match (t.attacks.last_mut(), name.as_str()) {
                (Some(Attack::Gun { kinds, .. }), "Pirate_Gun_Bullet*") => kinds.push(b'P'),
                (Some(Attack::Gun { kinds, .. }), "Pirate_Gun_Bullet_Regular*") => kinds.push(b'R'),
                (Some(Attack::Visit { who, dogs, .. }), "Pirate_DogFish*") => {
                    *who = b'D';
                    dogs.push(k as u32);
                }
                (Some(Attack::Visit { who, .. }), "H") => *who = b'H',
                (Some(Attack::Visit { who, x, .. }), q) if q.starts_with('Q') => (*who, *x) = (b'Q', num(&q[1..])),
                _ => {}
            }
        }
    }
}

impl Trace {
    /// El cuadro que esta `n` cuadros sin pausa despues de `k`.
    pub fn after(&self, mut k: u32, mut n: u32) -> u32 {
        while n > 0 {
            k += 1;
            n -= u32::from(!self.rows.get(k as usize).is_some_and(|r| r.paused));
        }
        k
    }

    fn before(&self, mut k: u32, mut n: u32) -> u32 {
        while n > 0 && k > 0 {
            k -= 1;
            n -= u32::from(!self.rows[k as usize].paused);
        }
        k
    }

    /// Cuadros sin pausa entre dos.
    pub fn gap(&self, a: u32, b: u32) -> u32 {
        (a.min(b)..a.max(b)).filter(|&k| !self.rows[k as usize].paused).count() as u32
    }

    /// Patron de `gun` y cuadro de `StartGun` que explican los disparos; `None` si son de otro estado de vida.
    pub fn solve(&self, gun: &super::super::defs::Gun, shots: &[u32]) -> Option<(usize, u32)> {
        let mut best = (6 * shots.len() as u32, 0, 0);
        for (i, pattern) in gun.patterns.iter().enumerate() {
            let fired = offsets(gun, pattern);
            if fired.len() == shots.len() {
                let at = self.before(shots[0], fired[0]);
                let off = fired.iter().zip(shots).map(|(&f, &s)| self.after(at, f).abs_diff(s)).sum();
                best = best.min((off, i, at));
            }
        }
        (best.2 > 0).then_some((best.1, best.2))
    }
}

/// Cuadros desde `StartGun` hasta cada `FireGun`.
fn offsets(gun: &super::super::defs::Gun, pattern: &str) -> Vec<u32> {
    let (mut at, mut out) = (u32::from(frames(gun.start_delay)), Vec::new());
    for (fires, n) in (0..).map_while(|i| director::token(pattern, i)) {
        for _ in 0..if fires { n as u32 } else { 0 } {
            at += u32::from(frames(gun.shot_delay)) + 1;
            out.push(at);
        }
        at += if fires { 1 } else { u32::from(frames(n)) + 1 };
    }
    out
}
