//! Treetop Trouble: enemigos de Rust contra las filas A (transform + estado del Animator), B (Collider2D.bounds y
//! enabled) y H (impacto de bala) de `<traza>_boss.csv` (BossCapture). La fila f es el final del cuadro f-1: el tick f
//! de Rust se compara con la fila f+1. La traza falla si un cambio de estado del Animator cae en otro cuadro o una
//! posicion/collider se aleja mas de 3 px. TREE_EN=1 resume por enemigo; TREE_WP=<nombre> vuelca un enemigo.
//! El azar de Steam (Random.Range del BeetleSpawner) y las muertes por balas se toman de la grabacion (BEETLE_SYNC).
use super::golden_tree_logs::{self as tlogs, LogAudit};
use super::*;
use crate::levels::tree::enemies::{beetle, beetle_anim, data::*, woodpecker, wp_anim};
#[path = "golden_tree_beetles.rs"]
mod beetles;
#[path = "golden_tree_dragonfly.rs"]
mod df;
#[path = "golden_tree_dt.rs"]
mod dt;
#[path = "golden_tree_ladybugs.rs"]
mod ladybugs;
#[path = "golden_tree_mosq.rs"]
mod mosq;
use std::collections::HashMap;
use std::path::Path;

/// Error de posicion tolerado (px): con dos Update en un cuadro de render (sin FixedUpdate en medio) el reparto del
/// deltaTime entre ambos no se conoce.
const POS_TOL: f32 = 3.0;

/// Fila A (x, y, clip, tiempo normalizado), B (cx, cy, hw, hh, enabled) y H (impacto en ese cuadro).
#[derive(Clone, Default)]
struct Row {
    a: Option<(f32, f32, String, f32)>,
    b: Option<(f32, f32, f32, f32, bool)>,
    hit: bool,
}

/// Duracion de cada clip de los Animator portados ("" = estado sin clip: 1 s).
fn clip_len(clip: &str) -> f32 {
    match clip {
        "" => 1.0,
        "anim_platforming_woodpecker_attack_warning" => 0.25,
        "anim_platforming_woodpecker_attack_start" => 0.291_666_66,
        "anim_platforming_woodpecker_moving_up" => 0.416_666_66,
        "anim_platforming_woodpecker_moving_down" => 0.133_333_34,
        "anim_platforming_level_beetle_idle" => 0.25,
        "anim_platforming_level_beetle_turn_1" => 0.833_333_4,
        "anim_platforming_level_beetle_idle_2" => 0.416_666_66,
        c => crate::levels::tree::enemies::log_anim::clip_len(c).unwrap_or(0.0),
    }
}

fn wp_clip(s: u8) -> &'static str {
    match s {
        wp_anim::S_ATTACK_WARNING => "anim_platforming_woodpecker_attack_warning",
        wp_anim::S_ATTACK => "anim_platforming_woodpecker_attack_start",
        wp_anim::S_MOVING_UP => "anim_platforming_woodpecker_moving_up",
        wp_anim::S_MOVING_DOWN => "anim_platforming_woodpecker_moving_down",
        _ => "",
    }
}

fn beetle_clip(s: u8) -> &'static str {
    match s {
        beetle_anim::S_TURN => "anim_platforming_level_beetle_turn_1",
        beetle_anim::S_IDLE_2 => "anim_platforming_level_beetle_idle_2",
        _ => "anim_platforming_level_beetle_idle",
    }
}

#[derive(Default)]
pub(super) struct Audit {
    rows: HashMap<(u32, String), Row>,
    /// por enemigo: (cuadros comparados, cuadros con otro estado, error de posicion max, error del collider max,
    /// primer cuadro con otro estado)
    stats: HashMap<String, (u32, u32, f32, f32, Option<u32>)>,
    steam_changes: Vec<(String, u32, String)>,
    rust_changes: Vec<(String, u32, String)>,
    last_steam: HashMap<String, String>,
    last_rust: HashMap<String, String>,
    pub active: bool,
    /// deltaTime total de los Update entre la fila f y la f+1 (tiempo normalizado de los Animator).
    pub update_dt: HashMap<u32, f32>,
    /// frame_count del FixedUpdate de cada fila (`_ev.csv`: tick con next_row = k es la fila k-1).
    pub frame_of: HashMap<u32, u32>,
    /// Escarabajos: tick -> indice a activar; tick -> bits de muertes.
    beetle_act: HashMap<u32, usize>,
    beetle_kill: HashMap<u32, u32>,
    /// Falta alinear los escarabajos con la primera fila A disponible (inicio o reinicio del nivel).
    pending_init: bool,
    /// Decision del arnes que no se aplico (tick sin Update): pasa al siguiente tick con Update.
    carry: core::cell::Cell<(i32, u32)>,
    /// LogHandler y troncos (golden_tree_logs).
    logs: LogAudit,
    /// Mariquitas (golden_tree_ladybugs).
    lb: ladybugs::LbAudit,
    /// Mosquitos (golden_tree_mosq).
    mq: mosq::MqAudit,
    /// Dano de cada fila H de la libelula.
    df_hits: HashMap<u32, f32>,
    /// Filas de la traza del jugador en la pausa del parry (camara "off").
    pause_rows: std::collections::HashSet<u32>,
}

fn names() -> Vec<&'static str> {
    WOODPECKERS.iter().map(|d| d.name).chain(BEETLES.iter().map(|d| d.name)).chain(["Dragonfly"]).collect()
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) -> Audit {
    let mut a = Audit::default();
    a.carry.set((-1, 0));
    if meta.level_id != LEVEL_TREE {
        return a;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_boss.csv"))) else { return a };
    let names = names();
    for line in text.lines() {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 8 || !matches!(c[1], "A" | "B" | "H") {
            continue;
        }
        let Ok(f) = c[0].parse::<u32>() else { continue };
        let name = c[2].split(';').next().unwrap_or("");
        if !names.contains(&name) {
            continue;
        }
        let num = |i: usize| c.get(i).and_then(|s| s.parse::<f32>().ok()).unwrap_or(0.0);
        let r = a.rows.entry((f, name.to_string())).or_default();
        match c[1] {
            "A" => r.a = Some((num(3), num(4), c.get(8).map(|s| s.trim()).unwrap_or("").to_string(), num(6))),
            "B" => r.b = Some((num(3), num(4), num(5), num(6), c[7] == "1")),
            _ => {
                r.hit = true;
                if name == "Dragonfly" {
                    *a.df_hits.entry(f).or_default() += num(5);
                }
            }
        }
    }
    let mut lt = tlogs::parse(&text);
    for (f, k, ra, rb) in std::mem::take(&mut lt.rows) {
        let r = a.rows.entry((f, k)).or_default();
        r.a = r.a.take().or(ra);
        r.b = r.b.or(rb);
    }
    a.logs = LogAudit::new(&mut lt);
    a.load_ladybugs(&text, &std::fs::read_to_string(trace_path).unwrap_or_default());
    a.load_mosq(&text);
    crate::levels::tree::enemies::LOG_PICKS.with(|c| *c.borrow_mut() = None);
    a.active = !a.rows.is_empty();
    a.pending_init = true;
    a.load_dt(trace_path, stem);
    a.load_beetles();
    a
}

impl Audit {
    fn a(&self, f: u32, name: &str) -> Option<&(f32, f32, String, f32)> {
        self.rows.get(&(f, name.to_string())).and_then(|r| r.a.as_ref())
    }

    /// Despues del tick: lo que el tick no consumio (0 Update) queda para el siguiente.
    pub(super) fn after_tick(&self) {
        crate::levels::tree::enemies::LOG_DAMAGE.with(|c| c.set(None));
        ladybugs::after_tick();
        if let Some((a, k)) = crate::levels::tree::enemies::BEETLE_SYNC.with(|c| c.get())
            && (a >= 0 || k != 0)
        {
            self.carry.set((a, k));
        }
    }

    /// Reinicio del nivel dentro de la grabacion: vuelve a alinear los escarabajos.
    pub(super) fn restart(&mut self) {
        self.pending_init = true;
        self.logs.pending = true;
    }

    /// Antes del tick `frame` (fila `paused` de la traza del jugador): Update de Steam hasta el FixedUpdate siguiente,
    /// lo que el arnes decide de los escarabajos y, al empezar, su estado como en la primera fila A.
    pub(super) fn before_tick(&mut self, frame: u32, paused: bool, state: &mut GameState) {
        if self.pending_init && self.active && BEETLES.iter().all(|d| self.a(frame, d.name).is_some()) {
            self.pending_init = false;
            self.init_state(frame, state);
            crate::levels::tree::enemies::harness_mosq_sync(state);
            for d in BEETLES.iter() {
                self.last_rust.remove(d.name);
                self.last_steam.remove(d.name);
            }
        }
        if self.logs.pending
            && self.active
            && LOG_HANDLERS.iter().all(|d| self.rows.contains_key(&(frame, d.name.to_string())))
        {
            let rows = &self.rows;
            self.logs.init(frame, state, |f, k| rows.get(&(f, k.to_string())).and_then(|r| r.a.clone()));
            for (k, ..) in tlogs::rust_rows(state) {
                self.last_rust.remove(&k);
                self.last_steam.remove(&k);
            }
        }
        self.set_dt(frame, paused);
        self.mosq_tick(frame, state);
        self.df_tick(frame);
        let end = paused && !self.pause_rows.contains(&(frame + 1));
        crate::levels::tree::enemies::PAUSE_END.with(|c| c.set(Some(end)));
    }

    fn compare(&mut self, name: &str, frame: u32, pos: (f32, f32), clip: &str, bounds: Option<(f32, f32, f32, f32)>) {
        let Some(row) = self.rows.get(&(frame + 1, name.to_string())).cloned() else { return };
        if std::env::var("TREE_WP").is_ok_and(|v| v == name) {
            std::println!(
                "EN f{} {name} pos=({:.2},{:.2}) clip={clip} col={:?} steam={:?} {:?}",
                frame + 1,
                pos.0,
                pos.1,
                bounds,
                row.a,
                row.b
            );
        }
        if self.last_rust.get(name).map(String::as_str) != Some(clip) {
            self.rust_changes.push((name.to_string(), frame + 1, clip.to_string()));
            self.last_rust.insert(name.to_string(), clip.to_string());
        }
        let st = self.stats.entry(name.to_string()).or_default();
        if let Some((x, y, sc, _)) = &row.a {
            if self.last_steam.get(name) != Some(sc) {
                self.steam_changes.push((name.to_string(), frame + 1, sc.clone()));
                self.last_steam.insert(name.to_string(), sc.clone());
            }
            st.0 += 1;
            if sc != clip {
                st.1 += 1;
                st.4.get_or_insert(frame + 1);
            }
            st.2 = st.2.max((pos.0 - x).abs().max((pos.1 - y).abs()));
        }
        if let Some((cx, cy, hw, hh, on)) = row.b {
            let e = match bounds {
                Some(b) if on => (b.0 - cx).abs().max((b.1 - cy).abs()).max((b.2 - hw).abs()).max((b.3 - hh).abs()),
                None if !on => 0.0,
                _ => 999.0, // encendido en uno y apagado en el otro
            };
            st.3 = st.3.max(e);
        }
    }

    /// Tras el tick `frame` de Rust.
    pub(super) fn record(&mut self, frame: u32, state: &GameState) {
        if !self.active {
            return;
        }
        let en = *crate::levels::tree::enemies_ref(state);
        if !self.logs.pending {
            for (k, pos, clip, b) in tlogs::rust_rows(state) {
                self.compare(&k, frame, pos, clip, b);
            }
        }
        self.record_ladybugs(frame, state);
        self.record_mosq(frame, state);
        self.record_df(frame, state);
        for (w, d) in en.woodpeckers.iter().zip(WOODPECKERS.iter()) {
            self.compare(d.name, frame, (w.x, w.y), wp_clip(w.anim.state), Some(woodpecker::bounds(w, d)));
        }
        // el escarabajo aun no esta alineado con Steam (se alinea antes del tick siguiente)
        let aligning = self.pending_init;
        for (b, d) in en.beetles.iter().zip(BEETLES.iter()) {
            if aligning {
                break;
            }
            let c = beetle::circle(b, d);
            if std::env::var("TREE_WP").is_ok_and(|v| v == d.name) {
                std::println!(
                    "BT f{} t={:.5} st={} act={} hs={} st0={} dp={} pi={} sr={}",
                    frame + 1,
                    b.anim.t,
                    b.anim.state,
                    b.activated,
                    b.has_started,
                    b.started,
                    b.dp,
                    b.path_index,
                    b.sr_on
                );
            }
            self.compare(
                d.name,
                frame,
                (b.x, b.y),
                beetle_clip(b.anim.state),
                b.col_on.then_some((c.0, c.1, c.2, c.2)),
            );
        }
    }

    /// Cambios de estado de Steam sin el mismo cambio en Rust en el mismo cuadro.
    pub(super) fn mismatched_changes(&self) -> Vec<String> {
        let mut out = Vec::new();
        for (who, f, clip) in &self.steam_changes {
            if !self.rust_changes.iter().any(|(w, g, c)| w == who && g == f && c == clip) {
                let rust = self
                    .rust_changes
                    .iter()
                    .filter(|(w, _, c)| w == who && c == clip)
                    .map(|(_, g, _)| *g)
                    .min_by_key(|g| g.abs_diff(*f));
                out.push(format!("{who} f{f} -> '{clip}' (Rust: {:?})", rust));
            }
        }
        out
    }

    /// Error de la traza: cambios de estado en otro cuadro o posiciones/colliders lejos de Steam.
    pub(super) fn verdict(&self, name: &str) -> Result<(), String> {
        let bad = self.mismatched_changes();
        if !bad.is_empty() {
            return Err(format!("{name}: enemigos del arbol, cambio de estado distinto: {}", bad[0]));
        }
        for (k, (_, _, ep, eb, _)) in &self.stats {
            if *ep > POS_TOL || *eb > POS_TOL {
                return Err(format!("{name}: enemigos del arbol, {k}: posicion a {ep:.3} de Steam (collider {eb:.3})"));
            }
        }
        Ok(())
    }

    pub(super) fn report(&self, name: &str) {
        if !self.active || std::env::var("TREE_EN").is_err() {
            return;
        }
        let mut keys: Vec<_> = self.stats.keys().cloned().collect();
        keys.sort();
        for k in keys {
            let (n, bad, ep, eb, first) = self.stats[&k];
            if bad > 0 || ep > 0.1 || eb > 0.1 {
                std::println!(
                    "  {name}: {k}: {n} cuadros, {bad} con otro estado (primero {first:?}), pos max {ep:.3}, collider max {eb:.3}"
                );
            }
        }
        for m in self.mismatched_changes().iter().take(12) {
            std::println!("    cambio distinto: {m}");
        }
    }
}
