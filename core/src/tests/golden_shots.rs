//! Comparador de `<traza>_shots.csv` (GoldenMasterMod ShotCapture v1) contra los proyectiles del jugador en Rust.
//!
//! Columnas: frame,kind,id,type,x,y,rot,scale_x,dead,source,value,owner. Las filas `S` son proyectiles vivos en
//! ese cuadro (el tipo con `*` marca el cuadro en que nacen); solo se usan las de `owner == PlayerOne`.
//! La camara sale de las filas `K,camera` de `<traza>_boss.csv` (x, y, orthographicSize).
//!
//! Hoy GameState no sabe que arma lleva el jugador (las armas de `weapons::kinds` no estan conectadas: hace falta
//! cambiar el ABI, ver weapons/kinds/mod.rs), asi que el comparador valida cada EX de Spread en aislado: toma el
//! cuadro y la posicion en que nacen los 8 `Level_Weapon_Spread_Ex_Child` en Steam, dispara `spread_ex::fire_ex`
//! ahi y compara cuadro a cuadro x, y, rot y vida (incluido el Destroy al salir de pantalla).
use crate::weapons::kinds::ShotPool;
use crate::weapons::kinds::spread_ex;
use std::collections::{BTreeMap, HashMap};
use std::path::Path;

const EPS: f32 = 0.05;
const DT: f32 = 1.0 / 60.0;

#[derive(Clone, Copy, Debug)]
pub(super) struct ShotRow {
    pub frame: u32,
    pub x: f32,
    pub y: f32,
    pub rot: f32,
    pub dead: bool,
    pub spawn: bool,
}

/// Recorrido de un proyectil (por `id`) en orden de cuadros.
pub(super) struct Track {
    pub kind: String,
    pub rows: Vec<ShotRow>,
}

pub(super) fn load_shots(path: &Path) -> Option<BTreeMap<i64, Track>> {
    let txt = std::fs::read_to_string(path).ok()?;
    let mut out: BTreeMap<i64, Track> = BTreeMap::new();
    for line in txt.lines() {
        if line.starts_with('#') || line.starts_with("frame") {
            continue;
        }
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 12 || c[1] != "S" || c[11] != "PlayerOne" {
            continue;
        }
        let (Ok(frame), Ok(id)) = (c[0].parse::<u32>(), c[2].parse::<i64>()) else { continue };
        let spawn = c[3].ends_with('*');
        let row = ShotRow {
            frame,
            x: c[4].parse().ok()?,
            y: c[5].parse().ok()?,
            rot: c[6].parse().ok()?,
            dead: c[8] == "1",
            spawn,
        };
        out.entry(id)
            .or_insert_with(|| Track { kind: c[3].trim_end_matches('*').to_string(), rows: Vec::new() })
            .rows
            .push(row);
    }
    Some(out)
}

/// Camara por cuadro: (x, y, orthographicSize).
pub(super) fn load_camera(path: &Path) -> HashMap<u32, (f32, f32, f32)> {
    let mut out = HashMap::new();
    let Ok(txt) = std::fs::read_to_string(path) else { return out };
    for line in txt.lines() {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() >= 6 && c[1] == "K" && c[2] == "camera" {
            if let (Ok(f), Ok(x), Ok(y), Ok(o)) = (c[0].parse(), c[3].parse(), c[4].parse(), c[5].parse()) {
                out.insert(f, (x, y, o));
            }
        }
    }
    out
}

fn rot_eq(a: f32, b: f32) -> bool {
    let d = (a - b).rem_euclid(360.0);
    d < 0.01 || d > 359.99
}

/// Resultado de comparar todos los EX de Spread de una traza.
#[derive(Default, Debug)]
pub(super) struct SpreadExReport {
    pub volleys: usize,
    pub children: usize,
    pub frames_ok: usize,
    /// Hijos que en Steam mueren por impacto (dead=1): Rust no simula el choque en aislado.
    pub hits: usize,
    pub errors: Vec<String>,
}

/// Cuadros con `paused=1` en la traza principal (columna 19). La fila marcada aun muestra el ultimo Move: el
/// congelado empieza en la siguiente (Steam 180243 f2600 se mueve, f2601-2602 quietos).
pub(super) fn load_paused(path: &Path) -> std::collections::HashSet<u32> {
    let mut out = std::collections::HashSet::new();
    let Ok(txt) = std::fs::read_to_string(path) else { return out };
    for line in txt.lines() {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() > 18 && c[18] == "1" {
            if let Ok(f) = c[0].parse() {
                out.insert(f);
            }
        }
    }
    out
}

/// Cuadros donde Unity corrio dos FixedUpdate en el mismo frame_count (sin Update intermedio:
/// AbstractProjectile.Update no puede destruir por salida de pantalla entre f y f+1).
fn load_same_render_frame(path: &Path) -> std::collections::HashSet<u32> {
    let mut out = std::collections::HashSet::new();
    let Ok(txt) = std::fs::read_to_string(path) else { return out };
    let mut prev_fc: Option<i64> = None;
    for line in txt.lines() {
        let Some(rest) = line.strip_prefix("tick,") else { continue };
        let c: Vec<&str> = rest.split(',').collect();
        if c.len() >= 2
            && let (Ok(f), Ok(fc)) = (c[0].parse::<u32>(), c[1].parse::<i64>())
        {
            if prev_fc == Some(fc) {
                out.insert(f);
            }
            prev_fc = Some(fc);
        }
    }
    out
}

/// Ultimo cuadro grabado en la traza principal (no comparar `last + 1` fuera del CSV).
fn load_max_frame(path: &Path) -> Option<u32> {
    let txt = std::fs::read_to_string(path).ok()?;
    txt.lines().rev().find_map(|l| l.split(',').next()?.parse::<u32>().ok())
}

pub(super) fn compare_spread_ex(
    name: &str,
    shots: &BTreeMap<i64, Track>,
    cam: &HashMap<u32, (f32, f32, f32)>,
    paused: &std::collections::HashSet<u32>,
    same_fc: &std::collections::HashSet<u32>,
    max_frame: Option<u32>,
) -> SpreadExReport {
    let mut rep = SpreadExReport::default();
    // rafagas: hijos que nacen en el mismo cuadro
    let mut volleys: BTreeMap<u32, Vec<&Track>> = BTreeMap::new();
    for t in shots.values() {
        if t.kind == "Level_Weapon_Spread_Ex_Child" && t.rows.first().is_some_and(|r| r.spawn) {
            volleys.entry(t.rows[0].frame).or_default().push(t);
        }
    }
    for (&f0, tracks) in &volleys {
        rep.volleys += 1;
        if tracks.len() != spread_ex::CHILD_COUNT {
            rep.errors.push(format!(
                "{name} f{f0}: {} hijos en Steam, Rust crea {}",
                tracks.len(),
                spread_ex::CHILD_COUNT
            ));
            continue;
        }
        let (sx, sy) = (tracks[0].rows[0].x, tracks[0].rows[0].y);
        let mut pool = ShotPool::new();
        spread_ex::fire_ex(&mut pool, sx, sy);
        // hijo de Rust por rotacion
        let mut by_steam: Vec<(&Track, usize)> = Vec::new();
        for t in tracks {
            let i = (0..spread_ex::CHILD_COUNT).find(|&i| rot_eq(spread_ex::child_rot(i), t.rows[0].rot));
            match i {
                Some(i) => by_steam.push((t, i)),
                None => rep.errors.push(format!("{name} f{f0}: rot {} sin hijo en Rust", t.rows[0].rot)),
            }
        }
        rep.children += by_steam.len();
        let last = tracks.iter().map(|t| t.rows.last().unwrap().frame).max().unwrap();
        let mut done = vec![false; by_steam.len()];
        let mut ambiguous_cam = vec![false; by_steam.len()];
        for f in f0..=last + 1 {
            if max_frame.is_some_and(|mf| f > mf) {
                break;
            }
            if f > f0 && !paused.contains(&(f - 1)) {
                let Some(&previous) = cam.get(&(f - 1)) else { break };
                let current = cam.get(&f).copied().unwrap_or(previous);
                let (cx, cy, o) = crate::weapons::projectile_camera(previous, current);
                // Update() de AbstractProjectile no corre si hubo doble FixedUpdate en el mismo frame_count.
                let check_screen = !same_fc.contains(&(f + 1));
                for (k, &(_, i)) in by_steam.iter().enumerate() {
                    let s = &pool.shots[i];
                    if s.active && check_screen {
                        let nx = s.x + s.vx * DT;
                        let ny = s.y + s.vy * DT;
                        let in_p = spread_ex::on_screen(nx, ny, previous.0, previous.1, previous.2);
                        let in_c = spread_ex::on_screen(nx, ny, current.0, current.1, current.2);
                        ambiguous_cam[k] = in_p != in_c;
                    } else {
                        ambiguous_cam[k] = false;
                    }
                }
                spread_ex::step_with_flags(&mut pool, DT, cx, cy, o, check_screen);
                // BossCapture lee K,camera en FixedUpdate: entre f-1 y f, AbstractProjectile.Update() pudo ver
                // la camara previa o la actual (shake en LateUpdate). Si discrepan, el cuadro siguiente desempata.
                for (k, &(_, i)) in by_steam.iter().enumerate() {
                    if ambiguous_cam[k] && !pool.shots[i].active {
                        let s = &mut pool.shots[i];
                        let dx = s.x - s.start_x;
                        let dy = s.y - s.start_y;
                        let by_dist = s.destroy_distance > 0.0
                            && crate::math::sqrtf(dx * dx + dy * dy) >= s.destroy_distance;
                        if !by_dist {
                            s.active = true;
                        }
                    }
                }
            }
            for (k, (t, i)) in by_steam.iter().enumerate() {
                if done[k] {
                    continue;
                }
                let s = &pool.shots[*i];
                match t.rows.iter().find(|r| r.frame == f) {
                    Some(r) if r.dead => {
                        rep.hits += 1;
                        done[k] = true;
                    }
                    Some(r) => {
                        if !s.active {
                            rep.errors.push(format!(
                                "{name} f{f} hijo rot {}: Rust ya lo destruyo, Steam sigue en ({}, {})",
                                r.rot, r.x, r.y
                            ));
                            done[k] = true;
                        } else if (s.x - r.x).abs() > EPS
                            || (s.y - r.y).abs() > EPS
                            || !rot_eq(spread_ex::child_rot(*i), r.rot)
                        {
                            rep.errors.push(format!(
                                "{name} f{f} hijo rot {}: esperado=({}, {}) actual=({}, {})",
                                r.rot, r.x, r.y, s.x, s.y
                            ));
                            done[k] = true;
                        } else {
                            rep.frames_ok += 1;
                        }
                    }
                    None => {
                        if s.active && !ambiguous_cam[k] {
                            rep.errors.push(format!(
                                "{name} f{f} hijo rot {}: Steam ya lo destruyo, Rust sigue en ({}, {})",
                                t.rows[0].rot, s.x, s.y
                            ));
                        }
                        done[k] = true;
                    }
                }
            }
        }
    }
    rep
}

#[test]
fn spread_ex_contra_shots_de_steam() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let Ok(entries) = std::fs::read_dir(&dir) else { return };
    let mut names: Vec<String> = entries
        .filter_map(|e| e.ok().map(|x| x.file_name().to_string_lossy().into_owned()))
        .filter(|n| n.ends_with("_shots.csv"))
        .collect();
    names.sort();
    let mut total = SpreadExReport::default();
    for n in &names {
        let base = n.trim_end_matches("_shots.csv");
        let Some(shots) = load_shots(&dir.join(n)) else { continue };
        let cam = load_camera(&dir.join(format!("{base}_boss.csv")));
        let paused = load_paused(&dir.join(format!("{base}.csv")));
        let same_fc = load_same_render_frame(&dir.join(format!("{base}_ev.csv")));
        let max_frame = load_max_frame(&dir.join(format!("{base}.csv")));
        let r = compare_spread_ex(base, &shots, &cam, &paused, &same_fc, max_frame);
        if r.volleys > 0 {
            println!(
                "  {base}: {} EX de Spread, {} hijos, {} cuadros iguales, {} impactos (no simulados), {} errores",
                r.volleys,
                r.children,
                r.frames_ok,
                r.hits,
                r.errors.len()
            );
        }
        total.volleys += r.volleys;
        total.children += r.children;
        total.frames_ok += r.frames_ok;
        total.hits += r.hits;
        total.errors.extend(r.errors);
    }
    for e in total.errors.iter().take(20) {
        println!("    {e}");
    }
    assert!(total.errors.is_empty(), "Spread EX difiere de Steam en {} puntos", total.errors.len());
}
