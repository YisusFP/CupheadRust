//! Disparos reales del juego (GameState) contra `<traza>_shots.csv` durante la reproduccion Golden Master.
//!
//! - El cambio de arma no esta en InputState: el arma en uso se toma del siguiente evento `F` (disparo basico)
//!   o `X` (EX) del `_shots.csv`, que trae el nombre del arma (Weapon.cs).
//! - Cada cuadro, cada proyectil vivo de PlayerOne en Steam (`dead=0`) busca uno del mismo tipo en Rust a menos
//!   de EPS en x e y. El resumen por tipo dice cuantos coinciden; MIN_LIVE exige coincidencias uno a uno.
use super::super::super::*;
use super::parse::{TraceMeta, parse_weapon};
use crate::weapons::loadout::ws_ref;
use std::collections::{BTreeMap, HashMap};
use std::path::Path;

const EPS: f32 = 0.05;

#[derive(Default)]
struct ShotAudit {
    missing_type: u32,
    displaced: u32,
    reused: u32,
    first: Option<(u32, f32, f32, Option<(f32, f32)>)>,
}

pub(super) struct Live {
    audit: BTreeMap<String, ShotAudit>,
    /// cuadro -> arma del evento F/X
    events: BTreeMap<u32, u8>,
    by_frame: HashMap<u32, Vec<(String, f32, f32)>>,
    /// tipo -> (coinciden, total)
    pub(super) stats: BTreeMap<String, (u32, u32)>,
    /// WeaponBoomerang.distanceIndex inicial (Random.Range(0, 4) en Awake, antes de la grabacion): se deduce del
    /// primer Roundabout basico de Steam.
    boomerang_index: Option<usize>,
    /// cuadro -> estado de UnityEngine.Random justo antes del fireBasic del Chaser (fila R del cuadro anterior,
    /// avanzada por los valores que gastaron jefe y efectos antes del disparo).
    homing_rng: HashMap<u32, [u32; 4]>,
    /// Filas K de `_boss.csv`: posicion de la camara con el temblor de Steam (que sale de UnityEngine.Random).
    pub(super) cam_k: HashMap<u32, (f32, f32)>,
    /// Mini zanahorias vivas de Steam por cuadro (x, y, rotacion, localScale): con check_boss=0 la IA de la
    /// Zanahoria de Rust no las pone donde Steam, y son lo unico de estas trazas que recibe dano de las balas.
    minis: HashMap<u32, Vec<(usize, f32, f32, f32, f32)>>, // (espacio fijo, x, y, rotacion, escala)
    /// Espacios de mini zanahorias vivas (dead=0) en cada cuadro.
    minis_alive: HashMap<u32, Vec<usize>>,
    /// Dano del primer golpe a la Cebolla (fila H): baja el boss_hp de Steam pero solo dispara SadStart.
    pub(super) onion_first_hit: f32,
}

pub(super) fn load(trace_path: &Path) -> Option<Live> {
    let name = trace_path.file_name()?.to_string_lossy().replace(".csv", "_shots.csv");
    let txt = std::fs::read_to_string(trace_path.with_file_name(name)).ok()?;
    let mut live = Live {
        events: BTreeMap::new(),
        by_frame: HashMap::new(),
        stats: BTreeMap::new(),
        audit: BTreeMap::new(),
        boomerang_index: None,
        homing_rng: HashMap::new(),
        cam_k: HashMap::new(),
        minis: HashMap::new(),
        minis_alive: HashMap::new(),
        onion_first_hit: 0.0,
    };
    if let Ok(btxt) = std::fs::read_to_string(
        trace_path.with_file_name(trace_path.file_name()?.to_string_lossy().replace(".csv", "_boss.csv")),
    ) {
        for l in btxt.lines() {
            let c: Vec<&str> = l.split(',').collect();
            if c.len() > 4
                && c[1] == "K"
                && let (Ok(f), Ok(x), Ok(y)) = (c[0].parse::<u32>(), c[3].parse::<f32>(), c[4].parse::<f32>())
            {
                live.cam_k.insert(f, (x, y));
            }
            if c.len() > 5 && c[1] == "H" && c[2].starts_with("Veggies_Onion") && live.onion_first_hit == 0.0 {
                live.onion_first_hit = c[5].parse().unwrap_or(0.0);
            }
        }
    }
    let mut rstate: BTreeMap<u32, [u32; 4]> = BTreeMap::new();
    let mut homing_spawns: Vec<(u32, f32)> = Vec::new();
    let mut mini_rows: Vec<(u32, String, f32, f32, f32, f32)> = Vec::new();
    let mut homing_ids: HashMap<String, (u32, f32, f32, f32)> = HashMap::new(); // id -> (cuadro, x, y, velocidad)
    let mut first_boom: Option<(f32, f32, f32, u32)> = None;
    let mut second_boom: Option<(f32, f32)> = None;
    let mut boom_id = String::new();
    for line in txt.lines() {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 11 {
            continue;
        }
        let Ok(f) = c[0].parse::<u32>() else { continue };
        match c[1] {
            "F" | "X" => {
                if let Some(w) = parse_weapon(c[10]) {
                    live.events.insert(f, w);
                }
            }
            "S" if c.len() >= 12
                && c[11] == "PlayerOne"
                && c[3].starts_with("Level_Weapon_Boomerang_Basic")
                && (first_boom.is_none() || (second_boom.is_none() && c[2] == boom_id)) =>
            {
                let (x, y, r): (f32, f32, f32) =
                    (c[4].parse().unwrap_or(0.0), c[5].parse().unwrap_or(0.0), c[6].parse().unwrap_or(0.0));
                if first_boom.is_none() && c[3].ends_with('*') {
                    first_boom = Some((x, y, r, f));
                    boom_id = c[2].to_string();
                } else if let Some((_, _, _, f0)) = first_boom
                    && f == f0 + 1
                {
                    second_boom = Some((x, y));
                }
                live.by_frame.entry(f).or_default().push((c[3].trim_end_matches('*').to_string(), x, y));
            }
            "S" if c.len() >= 12
                && c[11].starts_with("None")
                && c[3].trim_end_matches('*') == "Veggies_Carrot_Homing"
                && c[8] == "0" =>
            {
                let v: Vec<f32> = c[4..8].iter().map(|t| t.parse().unwrap_or(0.0)).collect();
                mini_rows.push((f, c[2].to_string(), v[0], v[1], v[2], v[3]));
            }
            "R" if c.len() >= 11 => {
                // {"s0":a;"s1":b;"s2":c;"s3":d}
                let v: Vec<i64> = c[10]
                    .split(';')
                    .filter_map(|kv| kv.split(':').nth(1)?.trim_end_matches('}').parse().ok())
                    .collect();
                if v.len() == 4 {
                    rstate.insert(f, [v[0] as u32, v[1] as u32, v[2] as u32, v[3] as u32]);
                }
            }
            "S" if c.len() >= 12 && c[11] == "PlayerOne" && c[8] == "0" && c[3] == "Level_Weapon_Homing_Basic*" => {
                homing_spawns.push((f, c[6].parse().unwrap_or(0.0)));
                homing_ids
                    .insert(c[2].to_string(), (f, c[4].parse().unwrap_or(0.0), c[5].parse().unwrap_or(0.0), -1.0));
                live.by_frame.entry(f).or_default().push((
                    "Level_Weapon_Homing_Basic".to_string(),
                    c[4].parse().unwrap_or(0.0),
                    c[5].parse().unwrap_or(0.0),
                ));
            }
            "S" if c.len() >= 12
                && c[11] == "PlayerOne"
                && c[8] == "0"
                && c[3] == "Level_Weapon_Homing_Basic"
                && homing_ids.get(c[2]).is_some_and(|h| h.0 + 1 == f) =>
            {
                let (x, y): (f32, f32) = (c[4].parse().unwrap_or(0.0), c[5].parse().unwrap_or(0.0));
                let h = homing_ids.get_mut(c[2]).unwrap();
                h.3 = ((x - h.1) * (x - h.1) + (y - h.2) * (y - h.2)).sqrt() * 60.0;
                live.by_frame.entry(f).or_default().push((c[3].to_string(), x, y));
            }
            "S" if c.len() >= 12 && c[11] == "PlayerOne" && c[8] == "0" => {
                if let (Ok(x), Ok(y)) = (c[4].parse(), c[5].parse()) {
                    live.by_frame.entry(f).or_default().push((c[3].trim_end_matches('*').to_string(), x, y));
                }
            }
            _ => {}
        }
    }
    if let (Some((x, y, r, _)), Some((x1, y1))) = (first_boom, second_boom) {
        let mut best = (f32::MAX, 0usize);
        for idx in 0..4 {
            for look in [1.0f32, -1.0] {
                let mut start = (idx + 3) % 4;
                let mut s = crate::weapons::kinds::boomerang::fire_basic(x, y, r, look, &mut start);
                crate::weapons::kinds::boomerang::update(&mut s, 1.0 / 60.0);
                let d = (s.x - x1).abs() + (s.y - y1).abs();
                if d < best.0 {
                    best = (d, idx);
                }
            }
        }
        live.boomerang_index = Some((best.1 + 3) % 4);
    }
    // Un espacio fijo de enemy_bullets por mini zanahoria de Steam mientras viva (el Chaser recuerda su objetivo por espacio).
    let mut slot_of: HashMap<String, (usize, u32)> = HashMap::new();
    let mut used = [u32::MAX; MAX_ENEMY_BULLETS];
    for (f, id, x, y, r, sc) in mini_rows {
        let slot = match slot_of.get(&id) {
            Some(&(s, _)) => s,
            None => {
                let Some(s) = (0..MAX_ENEMY_BULLETS).find(|&s| used[s] == u32::MAX || used[s] + 1 < f) else {
                    continue;
                };
                slot_of.insert(id.clone(), (s, f));
                s
            }
        };
        used[slot] = f;
        live.minis.entry(f).or_default().push((slot, x, y, r, sc));
        live.minis_alive.entry(f).or_default().push(slot);
    }
    let speed_of: HashMap<u32, f32> = homing_ids.values().map(|h| (h.0, h.3)).collect();
    for (f, rot) in homing_spawns {
        let want_speed = speed_of.get(&f).copied().unwrap_or(-1.0);
        let Some((_, base)) = rstate.range(..f).next_back() else { continue };
        let mut s = *base;
        for _ in 0..256 {
            let mut probe = s;
            crate::weapons::kinds::urandom::next(&mut probe);
            crate::weapons::kinds::urandom::next(&mut probe);
            let a = crate::weapons::kinds::urandom::range_f(&mut probe, -5.0, 5.0);
            let sp = 1000.0 + crate::weapons::kinds::urandom::range_f(&mut probe, -100.0, 100.0);
            let off = (rot - a).rem_euclid(45.0);
            if (off < 2e-3 || off > 45.0 - 2e-3) && (want_speed < 0.0 || (sp - want_speed).abs() < 0.5) {
                live.homing_rng.insert(f, s);
                break;
            }
            crate::weapons::kinds::urandom::next(&mut s);
        }
    }
    Some(live)
}

/// Estado de armas que Steam no graba pero se deduce de `_shots.csv` (despues de game_set_weapon).
pub(super) fn apply_init(live: &Live, state: &mut GameState) {
    if let Some(i) = live.boomerang_index {
        crate::weapons::loadout::ws(state).boomerang_index = i;
    }
}

/// Pone en uso el arma del siguiente evento F/X (game_switch_weapon si cambia).
pub(super) fn sync_slot(live: &Live, state: &mut GameState, frame: u32, meta: &TraceMeta) {
    // El temblor de camara de Steam no se puede reproducir (UnityEngine.Random): se toma de K. La camara de Rust al
    // terminar el cuadro f-1 equivale a K(f).
    if let Some(&(kx, ky)) = live.cam_k.get(&frame) {
        state.shake_x = kx - state.cam_x;
        let base_y = if state.level_id == LEVEL_FOREST {
            crate::levels::forest::camera_pos(state).1
        } else if state.level_id == LEVEL_TREE {
            crate::levels::tree::camera_pos(state).1
        } else if state.level_id == LEVEL_MOUNTAIN {
            crate::levels::mountain::camera_pos(state).1
        } else {
            0.0
        };
        state.shake_y = ky - base_y;
    }
    if !live.minis.is_empty() {
        sync_minis(live, state, frame);
    }
    if let Some(s) = live.homing_rng.get(&frame) {
        crate::weapons::loadout::ws(state).urand = *s;
    }
    // El cambio de arma no esta grabado. Se reconstruye para que el arma que entra dispare justo en su primer
    // evento: su `t` guardado necesita k FixedUpdates para llegar a rapidFireRate y dispara en el siguiente, asi
    // que el cambio va k cuadros antes (el FixedUpdate del cambio ya cuenta) (Steam 180758: Roundabout en f5579, Peashooter en f5600).
    let Some((&ef, &w)) = live.events.range(frame..).next() else { return };
    let want_slot = if w == meta.weapon {
        0
    } else if w == meta.weapon2 {
        1
    } else {
        return;
    };
    // El Charge dispara al soltar tras cargar (timeStateThree): hay que equiparlo en cuanto pasa el ultimo evento
    // del arma anterior, no k cuadros antes del disparo (Steam 180552 f3285: suelta y sale cargado).
    if state.weapon_slot != want_slot && w != crate::types::WEAPON_CHARGE {
        let ws = crate::weapons::loadout::ws_ref(state);
        let t = ws.slot_fire_t[want_slot as usize];
        let rate = crate::weapons::loadout::fire_rate_of(w);
        let mut k = 0u32;
        let mut tt = t;
        while tt < rate && k < 600 {
            tt += 1.0 / 60.0;
            k += 1;
        }
        if ef > frame + k {
            return;
        }
    }
    let want = if w == meta.weapon {
        0
    } else if w == meta.weapon2 {
        1
    } else {
        return;
    };
    if state.weapon_slot != want {
        crate::game_switch_weapon(state);
    }
}

/// Reemplaza las mini zanahorias de Rust (y sus explosiones) por las de Steam al terminar el cuadro anterior.
fn sync_minis(live: &Live, state: &mut GameState, frame: u32) {
    let src = frame.saturating_sub(1);
    let list = live.minis.get(&src).map(|v| v.as_slice()).unwrap_or(&[]);
    // Las balas de Rust que ocupan los espacios fijos de Steam se mueven a otro espacio libre (o se descartan).
    for &(slot, ..) in list {
        let e = state.enemy_bullets[slot];
        if e.active && e.kind != 2 && e.kind != 4 {
            if let Some(j) =
                (0..MAX_ENEMY_BULLETS).find(|&j| !state.enemy_bullets[j].active && !list.iter().any(|m| m.0 == j))
            {
                state.enemy_bullets[j] = e;
            }
        }
        state.enemy_bullets[slot].active = false;
    }
    for eb in state.enemy_bullets.iter_mut().filter(|e| e.active && (e.kind == 2 || e.kind == 4)) {
        eb.active = false;
    }
    let mut scales = [1.0f32; MAX_ENEMY_BULLETS];
    for &(i, x, y, rot, sc) in list {
        let r = rot.to_radians();
        state.enemy_bullets[i] = EnemyBullet {
            scale_pct: 0,
            active: true,
            parryable: false,
            x,
            y,
            vx: crate::math::cosf(r) * 250.0,
            vy: crate::math::sinf(r) * 250.0,
            kind: 2,
            hp: 1000.0,
            anim_time: 1.0,
            death_delay: 0.0,
        };
        scales[i] = sc;
    }
    crate::weapons::MINI_SCALE.with(|c| c.set(scales));
}

/// Proyectiles de Rust por tipo de Steam.
fn rust_shots(state: &GameState, kind: &str) -> Vec<(f32, f32)> {
    let mut v = rust_alive(state, kind);
    // Choques y salidas de este cuadro: Steam aun muestra el proyectil (dead=0) en su ultima posicion.
    let k = match kind {
        "Level_Weapon_Spread_Basic" => 0,
        "Level_Weapon_Charge_Basic" => 5,
        "Level_Weapon_Spread_Ex_Child" => 6,
        "Level_Weapon_Bouncer_Basic" => 1,
        "Level_Weapon_Boomerang_Basic" => 2,
        "Level_Weapon_Homing_Basic" => 3,
        "Level_Weapon_Peashot_Basic" => 4,
        _ => 255,
    };
    let w = ws_ref(state);
    v.extend(w.deaths[..w.n_deaths as usize].iter().filter(|d| d.0 == k).map(|d| (d.1, d.2)));
    v
}

fn rust_alive(state: &GameState, kind: &str) -> Vec<(f32, f32)> {
    let w = ws_ref(state);
    match kind {
        "Level_Weapon_Peashot_Basic" => state.bullets.iter().filter(|b| b.active).map(|b| (b.x, b.y)).collect(),
        "Level_Weapon_Peashot_Ex" => {
            state.ex_bullets.iter().filter(|b| b.active && !b.dead).map(|b| (b.x, b.y)).collect()
        }
        "Level_Weapon_Spread_Basic" => {
            w.pool.shots.iter().filter(|s| s.active && !s.ex && s.radius == 24.0).map(|s| (s.x, s.y)).collect()
        }
        "Level_Weapon_Spread_Ex_Child" => {
            w.pool.shots.iter().filter(|s| s.active && s.ex).map(|s| (s.x, s.y)).collect()
        }
        "Level_Weapon_Charge_Basic" => {
            w.pool.shots.iter().filter(|s| s.active && !s.ex && s.radius != 24.0).map(|s| (s.x, s.y)).collect()
        }
        "Level_Weapon_Homing_Basic" => w.homings.iter().filter(|s| s.active).map(|s| (s.x, s.y)).collect(),
        "Level_Weapon_Homing_Ex" => w.homing_ex.iter().filter(|s| s.active).map(|s| (s.x, s.y)).collect(),
        "Level_Weapon_Bouncer_Basic" => w.bouncers.iter().filter(|s| s.active).map(|s| (s.x, s.y)).collect(),
        "Level_Weapon_Bouncer_Ex" => w.bouncer_ex.iter().filter(|s| s.active).map(|s| (s.x, s.y)).collect(),
        "Level_Weapon_Boomerang_Basic" => w.boomerangs.iter().filter(|s| s.active).map(|s| (s.x, s.y)).collect(),
        "Level_Weapon_Boomerang_Ex" => {
            w.boomerang_ex.iter().filter(|s| s.active && !s.dead).map(|s| (s.x, s.y)).collect()
        }
        "Player_Weapon_Charge_Ex_Burst" => w.charge_ex.iter().filter(|s| s.active).map(|s| (s.x, s.y)).collect(),
        _ => Vec::new(),
    }
}

// Un candidato puede satisfacer como maximo una fila por cuadro. Reasignar
// coincidencias ambiguas evita que el resultado dependa del orden del CSV.
fn assign(row: usize, edges: &[Vec<usize>], used: &mut [Option<usize>], seen: &mut [bool]) -> bool {
    for &i in &edges[row] {
        if seen[i] { continue; }
        seen[i] = true;
        if used[i].is_none_or(|prior| assign(prior, edges, used, seen)) {
            used[i] = Some(row);
            return true;
        }
    }
    false
}

pub(super) fn compare(live: &mut Live, state: &GameState, frame: u32, trace: Option<&str>) {
    let Some(rows) = live.by_frame.get(&frame) else { return };
    let mut groups = BTreeMap::<&str, Vec<(f32, f32)>>::new();
    for (kind, x, y) in rows {
        groups.entry(kind).or_default().push((*x, *y));
    }
    for (kind, expected) in groups {
        let list = rust_shots(state, kind);
        let mut used = vec![None; list.len()];
        let mut seen = vec![false; list.len()];
        let mut edges = Vec::with_capacity(expected.len());
        let audit = live.audit.entry(kind.to_owned()).or_default();
        let stats = live.stats.entry(kind.to_owned()).or_default();
        for (row, &(x, y)) in expected.iter().enumerate() {
            edges.push(list.iter().enumerate().filter_map(|(i, &(rx, ry))|
                ((rx-x).abs() <= EPS && (ry-y).abs() <= EPS).then_some(i)
            ).collect::<Vec<_>>());
            stats.1 += 1;
            if edges[row].is_empty() {
                if list.is_empty() { audit.missing_type += 1; } else { audit.displaced += 1; }
            } else {
                // Conservar tambien el indicador historico para MIN_LIVE.
                stats.0 += 1;
                seen.fill(false);
                if assign(row, &edges, &mut used, &mut seen) { continue; }
                audit.reused += 1;
            }
            if let Some(name) = trace {
                let why = if list.is_empty() { "missing" } else if edges[row].is_empty() { "offset" } else { "reused" };
                println!("GM_SHOT {name} {frame} {kind} {why} {x} {y}");
            }
            audit.first.get_or_insert_with(|| {
                let distance = |(a,b): (f32,f32)| (a-x).abs().max((b-y).abs());
                let nearest = list.iter().copied().min_by(|a,b| distance(*a).total_cmp(&distance(*b)));
                (frame, x, y, nearest)
            });
        }
    }
}

/// Minimo de posiciones iguales a Steam por traza y tipo (2026-12-04). Las mini zanahorias y la vida de la Papa y la
/// Cebolla ya se sincronizan desde Steam. Lo que falta: la entrada de la Cebolla 2 cuadros antes (onion_cr espera con
/// el reloj de Update de Steam), choques de Lobber con el suelo que Steam registra un cuadro tarde (180552 f355) y la
/// Zanahoria, cuya vida no se sincroniza. Si una cifra sube, subela aqui.
const MIN_LIVE: &[(&str, &str, u32, u32)] = &[
    ("trace_veggies_20261204_180133.csv", "Level_Weapon_Homing_Basic", 2890, 2890),
    ("trace_veggies_20261204_180133.csv", "Level_Weapon_Spread_Basic", 16054, 16054),
    ("trace_veggies_20261204_180243.csv", "Level_Weapon_Homing_Basic", 11201, 11248),
    ("trace_veggies_20261204_180243.csv", "Level_Weapon_Homing_Ex", 1854, 1934),
    ("trace_veggies_20261204_180243.csv", "Level_Weapon_Spread_Basic", 21340, 21340),
    ("trace_veggies_20261204_180243.csv", "Level_Weapon_Spread_Ex_Child", 4054, 4054),
    ("trace_veggies_20261204_180552.csv", "Level_Weapon_Bouncer_Basic", 6271, 7314),
    ("trace_veggies_20261204_180552.csv", "Level_Weapon_Bouncer_Ex", 90, 90),
    ("trace_veggies_20261204_180552.csv", "Level_Weapon_Charge_Basic", 1721, 1812),
    ("trace_veggies_20261204_180552.csv", "Player_Weapon_Charge_Ex_Burst", 85, 85),
    ("trace_veggies_20261204_180758.csv", "Level_Weapon_Boomerang_Basic", 15150, 15375),
    ("trace_veggies_20261204_180758.csv", "Level_Weapon_Boomerang_Ex", 825, 935),
    ("trace_veggies_20261204_180758.csv", "Level_Weapon_Peashot_Basic", 3668, 3668),
    ("trace_veggies_20261204_180758.csv", "Level_Weapon_Peashot_Ex", 20, 20),
    // Referencia del 17/12. Limites de regresion, no equivalencia al original.
    // Diablo (2026-12-17, Claude): fases 1, 2 y 3 en replay asistido (ataques, esperas y murcielagos de Steam);
    // los minimos suben (EX de Spread de 233025: 56 -> 1016).
    ("trace_devil_20261213_232403.csv", "Level_Weapon_Peashot_Basic", 6907, 8246),
    ("trace_devil_20261213_232403.csv", "Level_Weapon_Peashot_Ex", 188, 500),
    ("trace_devil_20261213_232701.csv", "Level_Weapon_Peashot_Basic", 7256, 12779),
    ("trace_devil_20261213_232701.csv", "Level_Weapon_Peashot_Ex", 332, 530),
    ("trace_devil_20261213_233025.csv", "Level_Weapon_Bouncer_Basic", 80, 85),
    ("trace_devil_20261213_233025.csv", "Level_Weapon_Bouncer_Ex", 7, 8),
    // Activar check_devil_minion_hit para armas no-Peashooter sube Spread_Basic (+3358) y Bouncer_Basic (+4);
    // Spread_Ex_Child baja 22 por posicion no sincronizada de esbirros en fase 3 (f3823).
    ("trace_devil_20261213_233025.csv", "Level_Weapon_Spread_Basic", 15645, 21906),
    ("trace_devil_20261213_233025.csv", "Level_Weapon_Spread_Ex_Child", 994, 1028),
    ("trace_devil_20261214_103717.csv", "Level_Weapon_Peashot_Basic", 14235, 16290),
    ("trace_devil_20261214_103717.csv", "Level_Weapon_Peashot_Ex", 204, 481),
    ("trace_platforming_level_1_2_20261210_144823.csv", "Level_Weapon_Peashot_Basic", 9380, 9868),
    ("trace_platforming_level_1_2_20261210_145127.csv", "Level_Weapon_Peashot_Basic", 7547, 8266),
    ("trace_platforming_level_1_2_20261210_145127.csv", "Level_Weapon_Peashot_Ex", 12, 283),
    ("trace_platforming_level_1_2_20261210_150445.csv", "Level_Weapon_Peashot_Basic", 5602, 6275),
    ("trace_platforming_level_1_2_20261210_150445.csv", "Level_Weapon_Peashot_Ex", 0, 251),
    ("trace_platforming_level_1_2_20261210_150719.csv", "Level_Weapon_Peashot_Basic", 6643, 13906),
    ("trace_platforming_level_1_2_20261210_150719.csv", "Level_Weapon_Peashot_Ex", 20, 86),
    ("trace_platforming_level_1_2_20261210_151004.csv", "Level_Weapon_Peashot_Basic", 523, 564),
    ("trace_veggies_20261210_144739.csv", "Level_Weapon_Peashot_Basic", 180, 180),
    ("trace_veggies_20261210_144739.csv", "Level_Weapon_Spread_Basic", 9149, 9149),
    ("trace_veggies_20261212_225536.csv", "Level_Weapon_Bouncer_Basic", 2639, 2705),
    ("trace_veggies_20261212_225536.csv", "Level_Weapon_Bouncer_Ex", 21, 21),
    ("trace_veggies_20261212_225536.csv", "Level_Weapon_Spread_Basic", 2603, 6174),
    ("trace_veggies_20261212_225654.csv", "Level_Weapon_Bouncer_Basic", 1428, 1561),
    ("trace_veggies_20261212_225654.csv", "Level_Weapon_Bouncer_Ex", 29, 29),
    ("trace_veggies_20261212_225654.csv", "Level_Weapon_Spread_Basic", 2845, 8611),
    ("trace_veggies_20261212_225815.csv", "Level_Weapon_Bouncer_Basic", 2647, 2655),
    ("trace_veggies_20261212_225815.csv", "Level_Weapon_Bouncer_Ex", 7, 7),
    ("trace_veggies_20261212_225815.csv", "Level_Weapon_Spread_Basic", 4393, 6528),
    ("trace_veggies_20261212_225815.csv", "Level_Weapon_Spread_Ex_Child", 373, 373),
];

pub(super) fn report(name: &str, live: &Live) {
    for &(_, kind, _, _) in MIN_LIVE.iter().filter(|m| m.0 == name) {
        assert!(live.stats.contains_key(kind), "{name}: falta el grupo de proyectiles {kind}");
    }
    for (k, (ok, tot)) in &live.stats {
        println!("    disparos {name}: {k}: {ok}/{tot} posiciones iguales a Steam");
        let a = &live.audit[k];
        let unique = ok - a.reused;
        assert_eq!(unique + a.missing_type + a.displaced + a.reused, *tot);
        println!("    auditoria {name} {k} unicos={unique}/{tot} sin_tipo={} fuera={} reutilizados={} primero={:?}",
            a.missing_type, a.displaced, a.reused, a.first);
        if let Some(&(_, _, min, total)) = MIN_LIVE.iter().find(|m| m.0 == name && m.1 == k) {
            assert_eq!(*tot, total, "{name} {k}: cambio el numero de filas de Steam ({tot} != {total})");
            assert!(unique >= min, "{name} {k}: regresion de disparos unicos {unique}/{tot} (minimo {min})");
        }
    }
}
