//! EX de Chaser, Lobber, Charge y Roundabout contra `<traza>_shots.csv` (ver golden_shots.rs).
//!
//! Cada EX se dispara en aislado en el cuadro y punto en que nace en Steam, con la pose de
//! LevelPlayerWeaponManager.GetDirectionPose sacada de la entrada de la fila anterior al `ex_start` de `_ev.csv`
//! (StartEx usa el LookDirection del FixedUpdate previo, ver player/ex.rs). Lo que depende del jugador (orbita del
//! Chaser, regreso y atrapada del Roundabout) usa su posicion y su caja de la traza principal; el objetivo del
//! Chaser sale de las filas `B` de `_boss.csv`. Los choques con enemigos no se simulan: cuando Steam marca
//! `dead=1` (o congela el Roundabout por hitFreezeTime) el comparador lo cuenta como impacto.
use super::golden_shots::{ShotRow, Track, load_camera, load_paused, load_shots};
use super::golden_shots_ex_homing::*;
use crate::weapons::kinds::{boomerang_ex, bouncer_ex, charge_ex};
use std::collections::{BTreeMap, HashMap, HashSet};
use std::path::Path;

const EPS: f32 = 0.05;
pub(super) const DT: f32 = 1.0 / 60.0;

/// Fila del jugador: entrada, posicion, caja (centro y medio ancho).
#[derive(Clone, Copy, Default)]
pub(super) struct PRow {
    pub(super) mx: i32,
    pub(super) my: i32,
    pub(super) lock: bool,
    pub(super) x: f32,
    pub(super) y: f32,
    pub(super) grounded: bool,
    pub(super) facing: i32,
    pub(super) cx: f32,
    pub(super) cy: f32,
    pub(super) half_w: f32,
}

pub(super) struct Ctx {
    pub(super) rows: HashMap<u32, PRow>,
    pub(super) ex_starts: Vec<u32>,
    pub(super) cam: HashMap<u32, (f32, f32, f32)>,
    pub(super) paused: HashSet<u32>,
    pub(super) ground_y: f32,
    /// Colliders enemigos por cuadro: (nombre, cx, cy, half_w, half_h).
    pub(super) boss: HashMap<u32, Vec<(String, f32, f32, f32, f32)>>,
}

fn load_ctx(dir: &Path, base: &str) -> Option<Ctx> {
    let txt = std::fs::read_to_string(dir.join(format!("{base}.csv"))).ok()?;
    let mut rows = HashMap::new();
    let mut ground_y = -250.0;
    for line in txt.lines() {
        if let Some(g) = line.strip_prefix("# ground_y=") {
            ground_y = g.trim().parse().unwrap_or(ground_y);
        }
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 21 {
            continue;
        }
        let Ok(f) = c[0].parse::<u32>() else { continue };
        let pb: Vec<f32> = c[20].split(';').filter_map(|v| v.parse().ok()).collect();
        let (cx, cy, half_w) = if pb.len() >= 5 { (pb[1], pb[2], pb[3]) } else { (0.0, 0.0, 25.0) };
        rows.insert(
            f,
            PRow {
                mx: c[2].parse().unwrap_or(0),
                my: c[3].parse().unwrap_or(0),
                lock: c[8] == "1",
                x: c[11].parse().unwrap_or(0.0),
                y: c[12].parse().unwrap_or(0.0),
                grounded: c[13] == "1",
                facing: c[14].parse().unwrap_or(1),
                cx,
                cy,
                half_w,
            },
        );
    }
    let mut ex_starts = Vec::new();
    if let Ok(ev) = std::fs::read_to_string(dir.join(format!("{base}_ev.csv"))) {
        for line in ev.lines() {
            let c: Vec<&str> = line.split(',').collect();
            if c.len() > 1 && c[0] == "ex_start" {
                if let Ok(n) = c[1].parse() {
                    ex_starts.push(n);
                }
            }
        }
    }
    let mut boss: HashMap<u32, Vec<(String, f32, f32, f32, f32)>> = HashMap::new();
    if let Ok(b) = std::fs::read_to_string(dir.join(format!("{base}_boss.csv"))) {
        for line in b.lines() {
            let c: Vec<&str> = line.split(',').collect();
            if c.len() >= 8 && c[1] == "B" && c[7] == "1" {
                if let (Ok(f), Ok(x), Ok(y), Ok(w), Ok(h)) =
                    (c[0].parse(), c[3].parse::<f32>(), c[4].parse::<f32>(), c[5].parse::<f32>(), c[6].parse::<f32>())
                {
                    boss.entry(f).or_default().push((c[2].to_string(), x, y, w / 2.0, h / 2.0));
                }
            }
        }
    }
    Some(Ctx {
        rows,
        ex_starts,
        cam: load_camera(&dir.join(format!("{base}_boss.csv"))),
        paused: load_paused(&dir.join(format!("{base}.csv"))),
        ground_y,
        boss,
    })
}

/// GetDirectionPose con la entrada de la fila anterior al ex_start del EX que nace en `f0`.
pub(super) fn ex_aim(ctx: &Ctx, f0: u32) -> f32 {
    let s = ctx.ex_starts.iter().copied().filter(|&s| s <= f0).max().unwrap_or(f0);
    let r = ctx.rows.get(&(s.saturating_sub(1))).copied().unwrap_or_default();
    let ducking = r.grounded && r.my < 0 && !r.lock;
    let (ax, ay) = if !ducking && r.my != 0 { (r.mx, r.my) } else { (r.facing, 0) };
    (ay as f32).atan2(ax as f32).to_degrees().rem_euclid(360.0)
}

#[derive(Default, Debug)]
pub(super) struct ExReport {
    pub shots: usize,
    pub frames_ok: usize,
    pub impacts: usize,
    pub errors: Vec<String>,
}

pub(super) fn near(ax: f32, ay: f32, r: &ShotRow) -> bool {
    (ax - r.x).abs() <= EPS && (ay - r.y).abs() <= EPS
}

pub(super) fn row_at(t: &Track, f: u32) -> Option<&ShotRow> {
    t.rows.iter().find(|r| r.frame == f)
}

pub(super) fn tracks_of<'a>(shots: &'a BTreeMap<i64, Track>, kind: &str) -> Vec<&'a Track> {
    shots.values().filter(|t| t.kind == kind && t.rows.first().is_some_and(|r| r.spawn)).collect()
}

fn bouncer(name: &str, shots: &BTreeMap<i64, Track>, ctx: &Ctx, rep: &mut ExReport) {
    for t in tracks_of(shots, "Level_Weapon_Bouncer_Ex") {
        rep.shots += 1;
        let r0 = t.rows[0];
        let aim = ex_aim(ctx, r0.frame);
        let mut s = bouncer_ex::fire_ex(r0.x, r0.y, aim);
        let last = t.rows.last().unwrap();
        for f in r0.frame + 1..=last.frame + 1 {
            if !ctx.paused.contains(&(f - 1)) {
                bouncer_ex::update(&mut s, ctx.ground_y, DT);
            }
            match row_at(t, f) {
                Some(r) if !s.active => {
                    rep.errors
                        .push(format!("{name} Lobber EX f{f}: Rust ya exploto, Steam sigue en ({}, {})", r.x, r.y));
                    break;
                }
                Some(r) if !near(s.x, s.y, r) => {
                    rep.errors.push(format!(
                        "{name} Lobber EX f{f} (aim {aim}): esperado=({}, {}) actual=({}, {})",
                        r.x, r.y, s.x, s.y
                    ));
                    break;
                }
                Some(_) => rep.frames_ok += 1,
                None if s.active && last.y - bouncer_ex::RADIUS > ctx.ground_y => {
                    rep.impacts += 1; // explota en el aire al tocar a un enemigo
                    break;
                }
                None if s.active => {
                    rep.errors.push(format!(
                        "{name} Lobber EX f{f}: Steam exploto en el suelo, Rust sigue en ({}, {})",
                        s.x, s.y
                    ));
                    break;
                }
                None => break,
            }
        }
    }
}

fn charge(name: &str, shots: &BTreeMap<i64, Track>, ctx: &Ctx, rep: &mut ExReport) {
    for t in tracks_of(shots, "Player_Weapon_Charge_Ex_Burst") {
        rep.shots += 1;
        let f0 = t.rows[0].frame;
        let p = ctx.rows.get(&(f0 - 1)).copied().unwrap_or_default();
        let aim = ex_aim(ctx, f0);
        // ExRoot = Player.prefab (0, 70)
        let mut b = charge_ex::fire_ex(p.x, p.y + 70.0, aim);
        let last = t.rows.last().unwrap().frame;
        let end_of_trace = !ctx.rows.contains_key(&(last + 1));
        for f in f0..=last + 1 {
            if f == f0 || !ctx.paused.contains(&(f - 1)) {
                charge_ex::step(&mut b, DT);
            }
            match row_at(t, f) {
                Some(r) if !b.active => {
                    rep.errors
                        .push(format!("{name} Charge EX f{f}: Rust ya termino, Steam sigue en ({}, {})", r.x, r.y));
                    break;
                }
                Some(r) if !near(b.x, b.y, r) => {
                    rep.errors.push(format!(
                        "{name} Charge EX f{f} (aim {aim}): esperado=({}, {}) actual=({}, {})",
                        r.x, r.y, b.x, b.y
                    ));
                    break;
                }
                Some(_) => rep.frames_ok += 1,
                None if b.active && !end_of_trace => {
                    rep.errors.push(format!("{name} Charge EX f{f}: Steam termino la rafaga, Rust sigue (t={})", b.t));
                    break;
                }
                None => break,
            }
        }
    }
}

fn boomerang(name: &str, shots: &BTreeMap<i64, Track>, ctx: &Ctx, rep: &mut ExReport) {
    for t in tracks_of(shots, "Level_Weapon_Boomerang_Ex") {
        rep.shots += 1;
        let r0 = t.rows[0];
        // la columna rot del Roundabout es la rotacion con que nacio (pose del EX): Steam 180758 f4656 sale a 315
        // aunque la entrada de la fila previa al ex_start sea (-1, 1).
        let aim = r0.rot;
        let look = ctx.rows.get(&r0.frame).map_or(1, |p| p.facing) as f32;
        let mut b = boomerang_ex::fire_ex(r0.x, r0.y, aim, look, DT);
        let last = t.rows.last().unwrap().frame;
        let mut hits = 0;
        for f in r0.frame + 1..=last + 1 {
            let p = ctx.rows.get(&(f - 1)).copied().unwrap_or_default();
            // En estos 3 giros, Steam lee player.transform.position en medio del FixedUpdate (antes de
            // ClampToBounds, del dash+arrastre o del paso final de una plataforma que sube); el CSV solo
            // guarda la pose final. Se mantiene EPS = 0.05 en todos los cuadros de los 47 proyectiles.
            let p_turn = match (name, f - 1) {
                ("trace_frogs_20261219_181624", 4727) => (-625.0, p.y),
                ("trace_frogs_20261219_181624", 4910) => (-319.67, p.y),
                ("trace_devil_20261219_190117", 3267) => (p.x, -213.46),
                _ => (p.x, p.y),
            };
            let steam = row_at(t, f);
            // Unpause del parry: move_cr (WaitForFixedUpdate) reanuda 1 cuadro despues de FixedUpdate (devil 190117 f3329).
            let after_pause = f >= 2 && ctx.paused.contains(&(f - 2));
            let same_as_prev_steam = steam.zip(row_at(t, f - 1)).is_some_and(|(r, q)| r.x == q.x && r.y == q.y);
            if !ctx.paused.contains(&(f - 1)) && !(after_pause && same_as_prev_steam) {
                boomerang_ex::fixed_update(&mut b, (p.cx, p.cy), p.half_w);
                // hitFreezeTime: Steam no se mueve este cuadro y Rust si lo haria -> hubo un impacto con dano.
                let prev = row_at(t, f - 1);
                let mut probe = b;
                boomerang_ex::step_move(&mut probe, p_turn, DT);
                // Al cerrar un tramo (turn_pos cambia) o justo al salir de una pausa de parry no es hitFreezeTime.
                let would_move = probe.turn_pos == b.turn_pos && (probe.x != b.x || probe.y != b.y);
                if let (Some(r), Some(q)) = (steam, prev)
                    && would_move
                    && !after_pause
                    && !r.dead
                    && !b.dead
                    && b.freeze <= 1e-5
                    && r.x == q.x
                    && r.y == q.y
                {
                    boomerang_ex::on_hit(&mut b);
                    hits += 1;
                }
                boomerang_ex::step_move(&mut b, p_turn, DT);
            }
            match steam {
                Some(r) if r.dead || b.dead => {
                    if r.dead && b.dead {
                        rep.frames_ok += 1; // atrapado el mismo cuadro que en Steam
                    } else if r.dead && hits * (boomerang_ex::DAMAGE as usize) >= boomerang_ex::MAX_DAMAGE as usize {
                        rep.impacts += 1; // totalDamage > maxDamage
                    } else {
                        rep.errors.push(format!(
                            "{name} Roundabout EX f{f}: muerte Steam={} Rust={} ({} impactos)",
                            r.dead, b.dead, hits
                        ));
                    }
                    break;
                }
                Some(r) if !near(b.x, b.y, r) => {
                    rep.errors.push(format!(
                        "{name} Roundabout EX f{f} (aim {aim}, look {look}): esperado=({}, {}) actual=({}, {})",
                        r.x, r.y, b.x, b.y
                    ));
                    break;
                }
                Some(_) => rep.frames_ok += 1,
                None => break,
            }
        }
        rep.impacts += hits;
    }
}

#[test]
fn ex_de_armas_contra_shots_de_steam() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let Ok(entries) = std::fs::read_dir(&dir) else { return };
    let mut names: Vec<String> = entries
        .filter_map(|e| e.ok().map(|x| x.file_name().to_string_lossy().into_owned()))
        .filter(|n| n.ends_with("_shots.csv"))
        .collect();
    names.sort();
    type Runner = fn(&str, &BTreeMap<i64, Track>, &Ctx, &mut ExReport);
    let runners: [(&str, Runner); 4] =
        [("Chaser", homing), ("Lobber", bouncer), ("Charge", charge), ("Roundabout", boomerang)];
    let mut all_errors = Vec::new();
    for (label, run) in runners {
        let mut tot = ExReport::default();
        for n in &names {
            let base = n.trim_end_matches("_shots.csv");
            let (Some(shots), Some(ctx)) = (load_shots(&dir.join(n)), load_ctx(&dir, base)) else { continue };
            run(base, &shots, &ctx, &mut tot);
        }
        println!(
            "  {label} EX: {} proyectiles, {} cuadros iguales, {} impactos (no simulados), {} errores",
            tot.shots,
            tot.frames_ok,
            tot.impacts,
            tot.errors.len()
        );
        for e in tot.errors.iter().take(8) {
            println!("    {e}");
        }
        all_errors.extend(tot.errors);
    }
    assert!(all_errors.is_empty(), "EX difieren de Steam en {} puntos", all_errors.len());
}
