//! Replay Golden Master del Mausoleo I (MausoleumLevel.cs). Los fantasmas nacen en el cuadro, el sitio y con el
//! tipo que grabo Steam (Random de Unity); lo demas corre solo: vuelo, parry, rebote del jugador y plataforma.
use super::parse::{TraceMeta, TraceRow};
use crate::levels::mausoleum::sim::Ghost;
use crate::levels::mausoleum::{GHOST_COUNT, KIND_REGULAR, KIND_SINE, game, game_ref};
use crate::types::*;
use std::collections::BTreeMap;
use std::path::Path;

const EPS: f32 = 0.05;
const GHOST_EPS: f32 = 4.5; // Un cuadro: Steam mueve en Update y graba en FixedUpdate.

pub(super) struct TraceGhost {
    pub(super) kind: u8,
    pub(super) start: (f32, f32),
    pub(super) born: u32,
    /// (cuadro, x, y, muerto)
    pub(super) path: Vec<(u32, f32, f32, bool)>,
}

pub(super) fn load_ghosts(trace: &Path) -> Vec<TraceGhost> {
    let file = trace.with_file_name(format!("{}_shots.csv", trace.file_stem().unwrap().to_string_lossy()));
    let Ok(text) = std::fs::read_to_string(file) else { return Vec::new() };
    let mut out: BTreeMap<u32, (String, TraceGhost)> = BTreeMap::new();
    let mut ids: BTreeMap<String, u32> = BTreeMap::new();
    for line in text.lines() {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 9 || c[1] != "S" || !c[3].starts_with("Mausoleum_") {
            continue;
        }
        let (f, x, y) = (c[0].parse::<u32>().unwrap(), c[4].parse::<f32>().unwrap(), c[5].parse::<f32>().unwrap());
        let n = ids.len() as u32;
        let key = *ids.entry(c[2].to_string()).or_insert(n);
        let g = out.entry(key).or_insert_with(|| {
            let kind = if c[3].contains("Sine") { KIND_SINE } else { KIND_REGULAR };
            (c[2].to_string(), TraceGhost { kind, start: (x, y), born: f, path: Vec::new() })
        });
        g.1.path.push((f, x, y, c[8] == "1"));
    }
    out.into_values().map(|g| g.1).collect()
}

/// Solo cuadros de pelea normal: el Mausoleo 2 (modo Normal) trae fantasmas que este nivel no tiene.
pub(super) fn replay(name: &str, trace: &Path, meta: &TraceMeta, rows: &[TraceRow]) -> Result<usize, String> {
    if meta.mode != DIFF_EASY {
        std::println!("  {name}: es el mausoleo de otra isla; solo se compara el de la isla 1");
        return Ok(0);
    }
    let ghosts = load_ghosts(trace);
    let mut st = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init_mausoleum(st.as_mut_ptr(), meta.seed);
    let mut st = unsafe { st.assume_init() };
    st.intro_state = INTRO_STATE_FIGHT;
    st.intro_timer = 0.0;
    st.x = meta.start_x.unwrap_or(st.x);
    st.y = meta.start_y.unwrap_or(st.y);
    schedule(&ghosts, rows)?;
    let won_at = ghosts.iter().filter_map(|g| g.path.iter().find(|p| p.3).map(|p| p.0)).max().unwrap_or(u32::MAX);
    let mut slot_of: Vec<Option<usize>> = vec![None; ghosts.len()];
    let mut worst = [0.0f32; 2];
    let cues = load_cues(trace);
    let mut heard: Vec<(u32, u32)> = Vec::new();
    let mut left = None;
    let mut parries = 0;
    for (n, row) in rows.iter().enumerate() {
        let g = game(&mut st);
        if !g.won {
            // Sin generador propio: los nacimientos salen de la grabacion. La revision que da la victoria corre
            // cada cuarto de segundo desde la ultima aparicion: aqui, en el cuadro que marca el sonido.
            g.wave = 2;
            g.spawn_counter = GHOST_COUNT;
            g.next_t = if row.frame > won_at && Some(&row.frame) == cues.first().map(|c| &c.0) { 0.0 } else { f32::MAX };
        } else if row.input.jump_pressed {
            crate::levels::mausoleum::confirm_dialogue(&mut st);
        }
        // El toque ocurre al final de la fila anterior a `parry_hit`; las filas en pausa no mueven nada.
        if row.paused {
            continue;
        }
        st.hitstop_timer = 0.0;
        let touch = rows.get(n + 1).is_some_and(|r| r.parry_hit);
        crate::game_update(&mut *st, &row.input, row.dt);
        let g = game_ref(&st);
        for (bit, _) in CUES {
            if g.sfx & bit != 0 {
                heard.push((row.frame, bit));
            }
        }
        if g.won && st.level_won {
            left = Some(row.frame); // Pide el mapa: Steam sigue moviendo al jugador bajo el fundido.
            break;
        }
        // main_pattern_cr corre despues de mover los fantasmas: nace quieto en su sitio.
        for (i, t) in ghosts.iter().enumerate() {
            if t.born == row.frame {
                let g = game(&mut st);
                let k = g.ghosts.iter().position(|s| !s.active).unwrap();
                // SPAWN_POSITIONS mas cercana: el primer dato de los ondulados ya trae un cuadro de vuelo.
                let from = crate::levels::mausoleum::SPAWN_POSITIONS
                    .iter()
                    .copied()
                    .min_by(|a, b| {
                        let d = |p: &(f32, f32)| (p.0 - t.start.0).hypot(p.1 - t.start.1);
                        d(a).total_cmp(&d(b))
                    })
                    .unwrap();
                g.ghosts[k] = Ghost::at(from, t.kind);
                slot_of[i] = Some(k);
            }
        }
        let mut errs = Vec::new();
        let hit = st.hitstop_timer > 0.0;
        if hit != touch {
            errs.push(format!("parry: esperado={touch} actual={hit}"));
        }
        parries += hit as u32;
        for (label, want, got) in [("x", row.x, st.x), ("y", row.y, st.y)] {
            if (want - got).abs() > EPS {
                errs.push(format!("{label}: esperado={want} actual={got} (diff={:.4})", got - want));
            }
        }
        if row.grounded.is_some_and(|v| v != st.grounded) {
            errs.push(format!("grounded: actual={}", st.grounded));
        }
        if row.hp.is_some_and(|v| v != st.hp) {
            errs.push(format!("hp: esperado={:?} actual={}", row.hp, st.hp));
        }
        for (i, t) in ghosts.iter().enumerate() {
            let (Some(k), Some(p)) = (slot_of[i], t.path.iter().find(|p| p.0 == row.frame)) else { continue };
            let s = &game_ref(&st).ghosts[k];
            if p.3 {
                if s.active {
                    errs.push(format!("fantasma {i} (nacido en {}) debia morir", t.born));
                }
                slot_of[i] = None;
            } else if !s.active && touch {
                slot_of[i] = None;
            } else if !s.active {
                errs.push(format!("fantasma {i} (nacido en {}) murio antes", t.born));
                slot_of[i] = None;
            } else {
                let d = (s.x - p.1).hypot(s.y - p.2);
                let w = &mut worst[(t.kind == KIND_SINE) as usize];
                *w = w.max(d);
                if d > GHOST_EPS {
                    errs.push(format!("fantasma {i} a {d:.2} px: Steam ({}, {}) Rust ({}, {})", p.1, p.2, s.x, s.y));
                }
            }
        }
        if !errs.is_empty() {
            return Err(format!("Divergencia Golden Master en '{name}' frame {}\n  {}", row.frame, errs.join("\n  ")));
        }
    }
    let marks = |c: &[(u32, u32)]| c.iter().map(|(f, b)| format!("{}@{f}", cue_name(*b))).collect::<Vec<_>>().join(" ");
    let late = cues.iter().zip(&heard).map(|(a, b)| if a.1 == b.1 { a.0.abs_diff(b.0) } else { 999 }).max();
    std::println!("  salida Steam: {}\n  salida Rust:  {} mapa@{left:?}", marks(&cues), marks(&heard));
    if cues.len() != heard.len() || late.is_none_or(|d| d > 3) {
        return Err(format!("{name}: la salida del caliz no sigue a Steam (peor {late:?} cuadros)"));
    }
    std::println!(
        "  {name}: {} fantasmas, {parries} parries propios; peor distancia {:.2} px (normal) y {:.2} px (ondulado)",
        ghosts.len(),
        worst[0],
        worst[1]
    );
    Ok(rows.len())
}

/// Tiempos de aparicion: con las mismas listas, main_pattern_cr debe tardar lo mismo entre grupo y grupo.
/// Cada parry son 10 filas en las que CupheadTime no avanza.
fn schedule(ghosts: &[TraceGhost], rows: &[TraceRow]) -> Result<(), String> {
    use crate::levels::mausoleum::{REG_ADD_DELAY, SINE_ADD_DELAY, SPAWN_EXTRA, W1_DELAYS, W2_DELAYS, W3_DELAYS};
    let mut groups: Vec<(u32, f32)> = Vec::new();
    for g in ghosts {
        match groups.last_mut() {
            Some((f, extra)) if *f == g.born => {
                *extra = if g.kind == KIND_SINE { SINE_ADD_DELAY } else { *extra + REG_ADD_DELAY }
            }
            _ => groups.push((g.born, if g.kind == KIND_SINE { SINE_ADD_DELAY } else { REG_ADD_DELAY })),
        }
    }
    let paused = |a: u32, b: u32| rows.iter().filter(|r| r.paused && r.frame > a && r.frame <= b).count() as f32;
    let mut waits = Vec::new();
    for (n, w) in groups.windows(2).enumerate() {
        let frames = (w[1].0 - w[0].0) as f32 - paused(w[0].0, w[1].0);
        waits.push((n + 1, frames, frames / 60.0 - w[0].1 - SPAWN_EXTRA));
    }
    // 7 contados por ola (un grupo R-R cuenta uno): los saltos 7 y 14 son el cambio de ola.
    for (wave, lists) in [&W1_DELAYS, &W2_DELAYS, &W3_DELAYS].into_iter().enumerate() {
        let got: Vec<f32> = waits.iter().filter(|w| (w.0 - 1) / 7 == wave && w.0 % 7 != 0).map(|w| w.2).collect();
        let flat: Vec<Vec<f32>> = lists.iter().map(|l| l.split(',').map(|v| v.parse().unwrap()).collect()).collect();
        let total: usize = flat.iter().map(Vec::len).sum();
        let ring: Vec<f32> = flat.concat();
        let best = (0..total)
            .map(|s| got.iter().enumerate().map(|(i, v)| (v - ring[(s + i) % total]).abs()).fold(0.0, f32::max))
            .fold(f32::MAX, f32::min);
        std::println!("  ola {}: esperas {got:.3?}; peor diferencia {:.1} cuadros", wave + 1, best * 60.0);
        if best * 60.0 > 2.5 {
            return Err(format!("ola {}: los tiempos de aparicion no coinciden: {got:?}", wave + 1));
        }
    }
    Ok(())
}

const CUES: [(u32, &str); 6] = [
    (crate::levels::mausoleum::MAUS_SFX_VICTORY, "+level_announcer_victory"),
    (crate::levels::mausoleum::MAUS_SFX_LID_POP, "+mausoleum_lid_pop"),
    (crate::levels::mausoleum::MAUS_SFX_JAR_TRAVEL, "+mausoleum_ghost_jar_travel"),
    (crate::levels::mausoleum::MAUS_SFX_QUEEN_APPEAR, "+mausoleum_ghost_jar_queen_ghost_appear"),
    (crate::levels::mausoleum::MAUS_SFX_SPEECH, "+mausoleum_queen_ghost_speech"),
    (crate::levels::mausoleum::MAUS_SFX_POWER_UP, "+player_power_up"),
];

fn cue_name(bit: u32) -> &'static str {
    CUES.iter().find(|c| c.0 == bit).map_or("?", |c| c.1.rsplit('_').next().unwrap())
}

/// Sonidos de la salida en _av.jsonl (el registro los anota en la fila siguiente).
fn load_cues(trace: &Path) -> Vec<(u32, u32)> {
    let file = trace.with_file_name(format!("{}_av.jsonl", trace.file_stem().unwrap().to_string_lossy()));
    let text = std::fs::read_to_string(file).unwrap_or_default();
    let mut out = Vec::new();
    for line in text.lines().filter(|l| l.contains("\"sfx\"")) {
        let frame: u32 = line[5..].split(',').next().unwrap().parse().unwrap();
        for (bit, name) in CUES {
            if line.contains(&format!("\"{name}\"")) {
                out.push((frame - 1, bit));
            }
        }
    }
    out
}
