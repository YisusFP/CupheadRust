//! Forest Follies: enemigos contra los colliders de `_av.jsonl` (un muestreo cada ~6 cuadros). Diagnostico (no falla):
//! con GM_ENEMIES=1 imprime por clase el error maximo/medio entre el centro del collider de Rust y el de Steam.
//! Ademas adelanta los enemigos (Start/Awake corren antes de Level.Started) para alinear la fila 0.
use super::*;
use crate::levels::forest::enemies::{self, data::*, ground::Ground, types::*};
use std::collections::HashMap;
use std::path::Path;

/// (frame, [(nombre del collider, x, y)]) de los colliders Enemy/EnemyProjectile.
pub(super) type AvEnemies = Vec<(u32, Vec<(String, f32, f32)>)>;

fn json_str<'a>(s: &'a str, key: &str) -> Option<&'a str> {
    let i = s.find(key)? + key.len();
    let rest = &s[i..];
    let e = rest.find('"')?;
    Some(&rest[..e])
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) -> AvEnemies {
    let mut out = Vec::new();
    if meta.level_id != LEVEL_FOREST {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else { return out };
    for line in text.lines() {
        let Some(fp) = line.find("\"f\":") else { continue };
        let f: u32 =
            line[fp + 4..].split(|c: char| !c.is_ascii_digit()).next().and_then(|v| v.parse().ok()).unwrap_or(0);
        let Some(bxp) = line.find("\"bx\":[") else { continue };
        let mut v = Vec::new();
        for ent in line[bxp..].split("{\"o\":\"").skip(1) {
            let Some(name) = ent.split('"').next() else { continue };
            let tag = json_str(ent, "\"tag\":\"").unwrap_or("");
            if tag != "Enemy" && tag != "EnemyProjectile" {
                continue;
            }
            let Some(b) = ent.find("\"b\":[") else { continue };
            let nums: Vec<f32> =
                ent[b + 5..].split(']').next().unwrap_or("").split(',').filter_map(|x| x.trim().parse().ok()).collect();
            if nums.len() >= 2 {
                let last = name.rsplit('/').next().unwrap_or(name).to_string();
                v.push((last, nums[0], nums[1]));
            }
        }
        out.push((f, v));
    }
    out
}

fn ground_center(e: &Ground) -> (f32, f32) {
    let b = e.bounds();
    (b.0, b.1)
}

/// Nombre de escena de cada enemigo de tierra puesto (mismo orden que GROUND: por nombre).
fn ground_names() -> Vec<String> {
    let (mut nb, mut ng) = (0, 0);
    GROUND
        .iter()
        .map(|d| {
            let (base, k) = if d.kind == GK_BLOB { ("BlobRunner", &mut nb) } else { ("FlowerGrunt", &mut ng) };
            let n = if *k == 0 { base.to_string() } else { format!("{base} ({k})") };
            *k += 1;
            n
        })
        .collect()
}

/// Error medio de los BlobRunner puestos contra una muestra del av (los FlowerGrunt dependen de los JumpTrigger).
fn ground_error(state: &GameState, sample: &[(String, f32, f32)]) -> f32 {
    let en = crate::levels::forest::enemies_ref(state);
    let names = ground_names();
    let (mut err, mut n) = (0.0f32, 0);
    for (i, name) in names.iter().enumerate() {
        let e = &en.ground[i];
        if e.kind != GK_BLOB {
            continue;
        }
        if let Some(s) = sample.iter().find(|s| &s.0 == name) {
            let c = ground_center(e);
            err += (c.0 - s.1).abs().max((c.1 - s.2).abs());
            n += 1;
        }
    }
    if n > 0 { err / n as f32 } else { 0.0 }
}

/// Cuadros entre Level.OnLevelStartEvent y la fila 0 (Spiker de 134605: Steam va 6 cuadros por delante).
const LEVEL_START_LEAD: u32 = 6;

/// Sprite del clip anim_platformer_forest_lobber_idle (24 fps, 1.25 s, ida y vuelta) en el tiempo `t`.
fn lobber_idle_sprite(t: f32) -> u32 {
    const SEQ: [u32; 30] =
        [10, 11, 12, 13, 14, 15, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 2, 3, 4, 5, 6, 7, 8, 9];
    let k = ((t.rem_euclid(1.25)) * 24.0 + 1e-3) as usize;
    SEQ[k.min(29)]
}

fn lobber_sprites(line: &str, name: &str) -> Option<u32> {
    let key = format!("{{\"o\":\"{name}\",\"s\":\"lobber_idle_");
    let p = line.find(&key)?;
    line[p + key.len()..].split('"').next()?.parse().ok()
}

/// Fase del Idle de cada Lobber en la fila 0 (Awake lo arranca en Random.Range(0, 1)): el sprite de f0 y el de f6 del av
/// (lobber_idle_00NN, ida y vuelta) fijan el tiempo del clip.
pub(super) fn sync_lobbers(trace_path: &Path, meta: &TraceMeta, state: &mut GameState) {
    if meta.level_id != LEVEL_FOREST {
        return;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else { return };
    let mut lines = text.lines();
    let (Some(l0), Some(l1)) = (lines.next(), lines.find(|l| l.starts_with("{\"f\":6,"))) else { return };
    let dt = 1.0f32 / 60.0;
    for (i, name) in ["Lobber (1)", "Lobber (2)", "Lobber (3)", "Lobber (4)"].iter().enumerate() {
        let (Some(a), Some(b)) = (lobber_sprites(l0, name), lobber_sprites(l1, name)) else { continue };
        // primer tiempo (pasos de 1/240 s) cuyo sprite coincide en f0 y en f6
        let mut best = None;
        for k in 0..300 {
            let t = k as f32 * 1.25 / 300.0;
            if lobber_idle_sprite(t) == a && lobber_idle_sprite(t + 6.0 * dt) == b {
                best = Some(t);
                break;
            }
        }
        if let Some(t) = best {
            crate::levels::forest::set_lobber_idle(state, i, t);
        }
    }
}

/// Adelanta los enemigos los cuadros que mejor alinean los de tierra con la fila 0 del av.
pub(super) fn preroll(av: &AvEnemies, meta: &TraceMeta, state: &mut GameState) {
    if meta.level_id != LEVEL_FOREST {
        return;
    }
    let Some((_, s0)) = av.iter().find(|x| x.0 == 0) else { return };
    let dt = 1.0f32 / 60.0;
    let copy = |s: &GameState| unsafe { core::ptr::read(s) };
    let mut best = (ground_error(state, s0), 0u32);
    let mut s = copy(state);
    for n in 1..240u32 {
        crate::levels::forest::preroll_enemies(&mut s, 1, dt);
        let e = ground_error(&s, s0);
        if e < best.0 {
            best = (e, n);
        }
    }
    // `best` es el estado que ve la fila 0 antes de su propio cuadro: se adelanta uno menos (como las plataformas).
    let start = LEVEL_START_LEAD.min(best.1.saturating_sub(1));
    crate::levels::forest::preroll_enemies(state, best.1.saturating_sub(1) - start, dt);
    crate::levels::forest::preroll_level_start(state, start, dt);
    if std::env::var("GM_ENEMIES").is_ok() {
        std::println!("  enemigos: preroll {} cuadros (error de tierra en f0 {:.2})", best.1, best.0);
    }
}

/// Cuadro de `level_acorn_maker_death` en el av (sonido del clip Death: el cuadro en que Steam la mato).
pub(super) fn maker_death_frame(trace_path: &Path, meta: &TraceMeta) -> Option<u32> {
    if meta.level_id != LEVEL_FOREST {
        return None;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let text = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))).ok()?;
    let line = text.lines().find(|l| l.contains("level_acorn_maker_death"))?;
    let fp = line.find("\"f\":")?;
    line[fp + 4..].split(|c: char| !c.is_ascii_digit()).next()?.parse().ok()
}

/// La vida de la maquina depende de a que enemigo va cada bala (Rust aun no reproduce al cuadro todos los enemigos que
/// las frenan): si en el cuadro en que Steam la mato sigue viva en Rust, se la mata (sus paredes dejan de estorbar).
pub(super) fn sync_maker(death: Option<u32>, state: &mut GameState, frame: u32, notes: &mut Vec<String>) {
    let Some(d) = death else { return };
    if frame == d {
        if crate::levels::forest::force_maker_death(state) {
            notes.push(format!("maquina de bellotas: Steam la mato en f{d} y Rust aun no (forzada)"));
        }
    } else if frame < d && crate::levels::forest::maker_dead(state) && !notes.iter().any(|n| n.contains("antes")) {
        notes.push(format!("maquina de bellotas: Rust la mato en f{frame}, antes que Steam (f{d})"));
    }
}

/// Spikers alineados con el av (su tween corre con el deltaTime de Update).
pub(super) fn absorb_spikers(av: &AvEnemies, state: &mut GameState, frame: u32) {
    if state.level_id != LEVEL_FOREST {
        return;
    }
    let Some((_, sample)) = av.iter().find(|x| x.0 == frame) else { return };
    for (i, n) in ["Spiker", "Spiker (1)", "Spiker (2)", "Spiker (4)"].iter().enumerate() {
        if let Some(s) = sample.iter().find(|s| s.0 == *n) {
            crate::levels::forest::nudge_spiker(state, i, s.2);
        }
    }
}

/// Acumulado por clase: (muestras, error maximo, suma de errores, no emparejados).
#[derive(Default)]
pub(super) struct Audit {
    visible: Vec<(u32, f32, [usize; 8], [usize; 8])>,
    pub per: HashMap<&'static str, (u32, f32, f32, u32)>,
}

fn class_of(name: &str) -> &'static str {
    for c in [
        "BlobRunner",
        "FlowerGrunt",
        "Chomper",
        "Lobber_Projectile",
        "Lobber",
        "Mushroom_Projectile",
        "Mushroom",
        "Spiker",
        "Acorn_Machine",
        "Acorn",
    ] {
        if name.starts_with(c) {
            return c;
        }
    }
    "otro"
}

impl Audit {
    fn add(&mut self, c: &'static str, err: Option<f32>) {
        let e = self.per.entry(c).or_default();
        match err {
            Some(d) => {
                e.0 += 1;
                e.1 = e.1.max(d);
                e.2 += d;
            }
            None => e.3 += 1,
        }
    }

    pub(super) fn record(&mut self, av: &AvEnemies, state: &GameState, frame: u32) {
        if state.level_id != LEVEL_FOREST {
            return;
        }
        let Some((_, sample)) = av.iter().find(|x| x.0 == frame) else { return };
        let en = crate::levels::forest::enemies_ref(state);
        if std::env::var("GM_EN_TRACE").is_ok_and(|w| w == "lobber") {
            let a: Vec<String> = en
                .shots
                .iter()
                .filter(|p| p.active && p.kind == 0)
                .map(|p| format!("({:.0},{:.0})", p.x, p.y))
                .collect();
            let s: Vec<String> = sample
                .iter()
                .filter(|s| s.0 == "Lobber_Projectile")
                .map(|s| format!("({:.0},{:.0})", s.1, s.2))
                .collect();
            let l: Vec<String> = en.lobbers.iter().map(|l| format!("{}{}{:.2}", l.phase, l.anim, l.anim_t)).collect();
            std::println!("TR f{frame} rust {a:?} steam {s:?} lob {l:?} p=({:.0},{:.0})", state.x, state.y);
        }
        if std::env::var("GM_EN_TRACE").is_ok_and(|w| w == "maker") {
            let ac = en.acorns.iter().filter(|a| a.active).count();
            let st = sample.iter().filter(|s| s.0 == "Acorn").count();
            let a: Vec<String> = en
                .acorns
                .iter()
                .filter(|a| a.active)
                .map(|a| format!("({:.0},{:.0} ph{} d{} e{})", a.x, a.y, a.phase, a.dir, a.entered))
                .collect();
            let s: Vec<String> =
                sample.iter().filter(|s| s.0 == "Acorn").map(|s| format!("({:.0},{:.0})", s.1, s.2)).collect();
            std::println!(
                "TR f{frame} maker hp {:.2} dying {} acorns rust {ac} steam {st} {:?} {:?} cam=({:.0},{:.0}) p=({:.0},{:.0})",
                en.maker.hp,
                en.maker.dying,
                a,
                s,
                crate::levels::forest::camera_pos(state).0,
                crate::levels::forest::camera_pos(state).1,
                state.x,
                state.y
            );
        }
        if let Ok(want) = std::env::var("GM_EN_TRACE")
            && let Some(k) = want.strip_prefix("Spiker")
        {
            let i: usize = match k.trim() {
                "" => 0,
                "(1)" => 1,
                "(2)" => 2,
                _ => 3,
            };
            let s = &en.spikers[i];
            let st = sample.iter().find(|s| s.0 == want).map(|s| (s.1, s.2));
            std::println!(
                "TR f{frame} rust=({:.2},{:.2}) seg={} ph={} t={:.3} steam={:?}",
                s.x,
                s.y,
                s.seg,
                s.phase,
                s.t,
                st
            );
        }
        if let Ok(want) = std::env::var("GM_EN_TRACE") {
            let names = ground_names();
            if let Some(i) = names.iter().position(|n| *n == want) {
                let e = &en.ground[i];
                let c = ground_center(e);
                let s = sample.iter().find(|s| s.0 == want).map(|s| (s.1, s.2));
                std::println!(
                    "TR f{frame} rust=({:.2},{:.2}) dir={} g={} turn={} co={} anim={} steam={:?}",
                    c.0,
                    c.1,
                    e.dir,
                    e.grounded,
                    e.turning,
                    e.co,
                    e.anim,
                    s
                );
            }
        }
        // Rust: (clase, x, y) de cada collider activo
        let mut rust: Vec<(&'static str, f32, f32)> = Vec::new();
        for e in en.ground.iter().filter(|e| e.active && e.col_on) {
            let c = ground_center(e);
            rust.push((if e.kind == GK_BLOB { "BlobRunner" } else { "FlowerGrunt" }, c.0, c.1));
        }
        for c in en.chompers.iter().filter(|c| c.alive) {
            let cc = enemies::chomper::center(c);
            rust.push(("Chomper", cc.0, cc.1));
        }
        for (i, l) in en.lobbers.iter().enumerate().filter(|(_, l)| l.alive) {
            let c = enemies::shooter::collider(l, enemies::shooter::SH_LOBBER, &LOBBERS[i]);
            rust.push(("Lobber", c.0, c.1));
        }
        for (i, m) in en.mushrooms.iter().enumerate().filter(|(_, m)| m.alive) {
            let c = enemies::shooter::collider(m, enemies::shooter::SH_MUSHROOM, &MUSHROOMS[i]);
            rust.push(("Mushroom", c.0, c.1));
        }
        for s in en.spikers.iter().filter(|s| s.alive) {
            rust.push(("Spiker", s.x, s.y));
        }
        for a in en.acorns.iter().filter(|a| a.active) {
            let c = a.center();
            rust.push(("Acorn", c.0, c.1));
        }
        for p in en.shots.iter().filter(|p| p.active) {
            rust.push((
                if p.kind == enemies::shooter::SH_LOBBER { "Lobber_Projectile" } else { "Mushroom_Projectile" },
                p.x,
                p.y,
            ));
        }
        if !en.maker.dying {
            rust.push(("Acorn_Machine", ACORN_MAKER.x, ACORN_MAKER.y - 20.0));
        }
        if std::env::var_os("GM_FOREST_COUNTS").is_some() {
            // Same camera rectangle on both sides. Count active collider centers only,
            // excluding projectiles, scenery and decorative sprites.
            let kinds = ["BlobRunner", "FlowerGrunt", "Chomper", "Lobber", "Mushroom", "Spiker", "Acorn", "Acorn_Machine"];
            let mut counts = [[0usize; 8]; 2];
            for (side, points) in [
                rust.iter().copied().collect::<Vec<_>>(),
                sample.iter().map(|(n,x,y)| (class_of(n),*x,*y)).collect(),
            ].into_iter().enumerate() {
                for (name,x,y) in points {
                    if let Some(k) = kinds.iter().position(|c| *c == name)
                        && crate::levels::forest::projectile_on_screen(state,x,y,(0.0,0.0,0.0))
                    {
                        counts[side][k] += 1;
                    }
                }
            }
            self.visible.push((frame, state.x, counts[0], counts[1]));
        }
        // cada collider de Steam contra el mas cercano de su clase en Rust
        for (name, x, y) in sample {
            let c = class_of(name);
            let d =
                rust.iter().filter(|r| r.0 == c).map(|r| (r.1 - x).abs().max((r.2 - y).abs())).fold(f32::MAX, f32::min);
            self.add(c, (d < 400.0).then_some(d));
        }
    }

    pub(super) fn report(&self, name: &str) {
        for (frame,x,rust,steam) in &self.visible {
            std::println!("FOREST_COUNTS {name} {frame} {x:.1} {rust:?} {steam:?}");
        }
        if self.per.is_empty() || std::env::var("GM_ENEMIES").is_err() {
            return;
        }
        let mut v: Vec<_> = self.per.iter().collect();
        v.sort_by_key(|x| x.0);
        std::println!("  {name}: enemigos contra el av (muestras, error max, medio, sin pareja en 400 px):");
        for (c, (n, mx, sum, miss)) in v {
            std::println!(
                "    {c:20} {n:5} max {mx:8.2} medio {:7.2} sin pareja {miss}",
                if *n > 0 { sum / *n as f32 } else { 0.0 }
            );
        }
    }
}
