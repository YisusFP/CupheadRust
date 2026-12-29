//! Replay Golden Master de los mausoleos (MausoleumLevel.cs): modo Easy, isla 1; Normal, isla 2; Hard, isla 3.
//! Los fantasmas nacen en el cuadro, el sitio y con el tipo que grabo Steam (Random de Unity); lo demas corre solo:
//! vuelo, parry, rebote del jugador y plataforma. `waves::spawner` hace lo contrario: las apariciones corren solas.
#[path = "golden_mausoleum_waves.rs"]
mod waves;

use super::parse::{TraceMeta, TraceRow};
use crate::levels::mausoleum::props::{ISLE1, ISLE2, ISLE3, Props};
use crate::levels::mausoleum::sim::Ghost;
use crate::levels::mausoleum::{
    KIND_BIG, KIND_CIRCLE, KIND_REGULAR, KIND_SINE, KIND_SMALL, SMALL_RADIUS, SMALL_ROOTS, SPAWN_POSITIONS, game,
    game_ref,
};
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
    /// El circular gira a +360 (`Rand.Bool` de MausoleumLevelCircleGhost.Start).
    pub(super) ccw: bool,
    rot: f32,
    /// Hasta cuando la ola lo espera: el grande, hasta que mueren los dos chicos en que se parte.
    until: u32,
}

impl TraceGhost {
    /// Cuadro en que ya no esta: marcado como muerto o, el circular y el grande (que se destruyen), sin mas filas.
    fn gone(&self) -> u32 {
        self.path.iter().find(|p| p.3).map_or_else(|| self.path.last().unwrap().0 + 1, |p| p.0)
    }

    /// Sitio de SPAWN_POSITIONS mas cercano: el primer dato de los ondulados ya trae un cuadro de vuelo.
    fn root(&self) -> usize {
        let d = |p: &(f32, f32)| (p.0 - self.start.0).hypot(p.1 - self.start.1);
        (0..SPAWN_POSITIONS.len()).min_by(|a, b| d(&SPAWN_POSITIONS[*a]).total_cmp(&d(&SPAWN_POSITIONS[*b]))).unwrap()
    }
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
            let kind = match c[3] {
                n if n.contains("Sine") => KIND_SINE,
                n if n.contains("Circle") => KIND_CIRCLE,
                n if n.contains("Big") => KIND_BIG,
                _ if c[7].starts_with("0.7") || c[7].starts_with("0.69") => KIND_SMALL,
                n => {
                    assert!(n.contains("Regular"), "fantasma sin portar: {n}");
                    KIND_REGULAR
                }
            };
            let rot = c[6].parse().unwrap();
            (c[2].to_string(), TraceGhost { kind, start: (x, y), born: f, path: Vec::new(), ccw: false, rot, until: 0 })
        });
        if g.1.path.len() == 1 {
            g.1.ccw = (c[6].parse::<f32>().unwrap() - g.1.rot + 540.0).rem_euclid(360.0) > 180.0;
        }
        g.1.path.push((f, x, y, c[8] == "1"));
    }
    // Los de un mismo grupo salen en el mismo cuadro y la grabacion los da al reves: el identificador de Unity baja
    // con cada objeto nuevo.
    let mut out: Vec<_> = out.into_values().collect();
    out.sort_by_key(|(id, g)| (g.born, -id.parse::<i64>().unwrap()));
    let mut out: Vec<TraceGhost> = out.into_iter().map(|g| g.1).collect();
    for i in 0..out.len() {
        let gone = out[i].gone();
        let small = |g: &&TraceGhost| out[i].kind == KIND_BIG && g.kind == KIND_SMALL && g.born == gone;
        out[i].until = out.iter().filter(small).map(TraceGhost::gone).max().unwrap_or(gone);
    }
    out
}

pub(super) fn replay(name: &str, trace: &Path, meta: &TraceMeta, rows: &[TraceRow]) -> Result<usize, String> {
    let (init, props): (extern "C" fn(*mut GameState, u32), &Props) = match meta.mode {
        DIFF_EASY => (crate::game_init_mausoleum, &ISLE1),
        DIFF_NORMAL => (crate::game_init_mausoleum_2, &ISLE2),
        _ => (crate::game_init_mausoleum_3, &ISLE3),
    };
    let ghosts = load_ghosts(trace);
    let fresh = || {
        let mut st = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
        init(st.as_mut_ptr(), meta.seed);
        let mut st = unsafe { st.assume_init() };
        st.intro_state = INTRO_STATE_FIGHT;
        st.intro_timer = 0.0;
        st.hp = meta.start_hp.unwrap_or(st.hp);
        // Con el Super ya ganado la urna no tiembla y al ganar no sale el caliz.
        game(&mut st).no_chalice = !read_av(trace).contains("+mausoleum_ghost_jar_shake");
        st
    };
    let mut st = fresh();
    st.x = meta.start_x.unwrap_or(st.x);
    st.y = meta.start_y.unwrap_or(st.y);
    let cues = load_cues(trace);
    let lost = cues.is_empty();
    let from_list: Vec<&TraceGhost> = ghosts.iter().filter(|g| g.kind != KIND_SMALL).collect();
    waves::spawner(name, fresh(), props, &from_list, rows, lost)?;
    let won_at = ghosts.iter().map(TraceGhost::gone).max().unwrap_or(u32::MAX);
    let mut slot_of: Vec<Option<usize>> = vec![None; ghosts.len()];
    let mut worst = [0.0f32; 5];
    let mut heard: Vec<(u32, u32)> = Vec::new();
    let mut left = None;
    let mut closed_early = false;
    let mut parries = 0;
    for (n, row) in rows.iter().enumerate() {
        let g = game(&mut st);
        if !g.won {
            // Sin generador propio: los nacimientos salen de la grabacion. La revision que da la victoria corre
            // cada cuarto de segundo desde la ultima aparicion: aqui, en el cuadro que marca el sonido.
            g.wave = 2;
            g.spawn_counter = props.ghost_count;
            g.next_t =
                if row.frame > won_at && Some(&row.frame) == cues.first().map(|c| &c.0) { 0.0 } else { f32::MAX };
        } else if row.input.jump_pressed && !closed_early {
            crate::levels::mausoleum::confirm_dialogue(&mut st);
        }
        // El toque ocurre al final de la fila anterior a `parry_hit`; las filas en pausa no mueven nada, pero un salto
        // pulsado en ellas vale para el siguiente parry (221426 f769).
        if row.paused {
            st.buffer_timer += row.dt;
            // AbstractParryEffect.hit_cr ya no llama a BufferInputs en el ultimo cuadro: lo pulsado ahi se pierde
            // (114752 f1566).
            if rows.get(n + 1).is_some_and(|r| r.paused) {
                crate::player::buffer_inputs(&mut st, &row.input);
            }
            // La espera de main_pattern_cr puede acabar justo en el primer cuadro de la pausa (114639 f3242).
            for (i, t) in ghosts.iter().enumerate().filter(|(_, t)| t.born == row.frame && t.kind != KIND_SMALL) {
                let k = put(&mut st, t, props);
                // AbstractProjectile salta su primer FixedUpdate, que aqui llega al reanudar.
                game(&mut st).ghosts[k].still = t.kind != KIND_SINE;
                slot_of[i] = Some(k);
            }
            continue;
        }
        st.hitstop_timer = 0.0;
        let touch = rows.get(n + 1).is_some_and(|r| r.parry_hit);
        let before = game_ref(&st).ghosts;
        crate::game_update(&mut *st, &row.input, row.dt);
        // El boton que cierra el dialogo puede llegar entre el FixedUpdate y el Update del mismo cuadro: la burbuja se
        // cierra ya y el FixedUpdate siguiente, con el control devuelto, salta (221426 f4390; en 210114 f3999, no).
        closed_early = game_ref(&st).talking
            && row.grounded == Some(true)
            && rows.get(n + 1).is_some_and(|r| r.input.jump_pressed && r.grounded == Some(false));
        if closed_early {
            crate::levels::mausoleum::confirm_dialogue(&mut st);
            game(&mut st).chalice_t = 1e-6;
        }
        let g = game_ref(&st);
        for (bit, _) in CUES {
            if g.sfx & bit != 0 {
                heard.push((row.frame, bit));
            }
        }
        if g.urn_hit {
            left = Some(row.frame);
            break;
        }
        if g.won && st.level_won {
            left = Some(row.frame); // Pide el mapa: Steam sigue moviendo al jugador bajo el fundido.
            break;
        }
        // main_pattern_cr corre despues de mover los fantasmas: nace quieto en su sitio.
        for (i, t) in ghosts.iter().enumerate() {
            if t.born == row.frame && t.kind != KIND_SMALL {
                slot_of[i] = Some(put(&mut st, t, props));
            }
        }
        let mut errs = Vec::new();
        // El grande parado deja dos chicos en sitios al azar: se comprueba que Steam los saque de esas dos raices y se
        // ponen donde los puso.
        let big = before
            .iter()
            .zip(&game_ref(&st).ghosts)
            .position(|(b, a)| b.active && b.kind == KIND_BIG && a.kind != KIND_BIG);
        let born = rows.get(n + 1).map_or(0, |r| r.frame);
        let pair: Vec<usize> =
            (0..ghosts.len()).filter(|i| ghosts[*i].kind == KIND_SMALL && ghosts[*i].born == born).collect();
        if big.is_some() != !pair.is_empty() || pair.len() % 2 != 0 {
            errs.push(format!("grande partido: Rust {big:?}, Steam {pair:?}"));
        } else if let Some(big) = big {
            slot_of.iter_mut().filter(|s| **s == Some(big)).for_each(|s| *s = None);
            let mut b = before[big];
            // El vuelo de este cuadro y el paso que la fisica ya ve adelantado (Ghost::at_physics).
            b.fly(row.dt);
            b.fly(row.dt);
            let (c, s) = (b.angle.cos(), b.angle.sin());
            let fresh: Vec<usize> = (0..before.len())
                .filter(|k| {
                    let g = &game_ref(&st).ghosts[*k];
                    g.active && g.kind == KIND_SMALL && !(before[*k].active && before[*k].kind == KIND_SMALL)
                })
                .collect();
            for ((k, i), root) in fresh.into_iter().zip(&pair).zip(SMALL_ROOTS) {
                let from = (b.x + root.0 * c - root.1 * s, b.y + root.0 * s + root.1 * c);
                let g = &mut game(&mut st).ghosts[k];
                for (who, at) in [("Rust", (g.x, g.y)), ("Steam", ghosts[*i].start)] {
                    let d = (at.0 - from.0).hypot(at.1 - from.1);
                    if d > SMALL_RADIUS + EPS {
                        errs.push(format!("chico de {who} a {d:.2} px de su raiz"));
                    }
                }
                *g = Ghost::at(ghosts[*i].start, KIND_SMALL, props, false);
                slot_of[*i] = Some(k);
            }
        }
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
            let Some(k) = slot_of[i].filter(|_| t.born <= row.frame) else { continue };
            let s = &game_ref(&st).ghosts[k];
            let Some(p) = t.path.iter().find(|p| p.0 == row.frame) else {
                if s.active {
                    errs.push(format!("fantasma {i} (nacido en {}) debia morir", t.born));
                }
                slot_of[i] = None;
                continue;
            };
            if p.3 {
                if s.active {
                    errs.push(format!("fantasma {i} (nacido en {}) debia morir", t.born));
                }
                slot_of[i] = None;
            } else if !s.active && touch && t.gone() <= born {
                slot_of[i] = None;
            } else if !s.active {
                errs.push(format!("fantasma {i} (nacido en {}) murio antes: en Steam, en {}", t.born, t.gone()));
                slot_of[i] = None;
            } else {
                let d = (s.x - p.1).hypot(s.y - p.2);
                let w = &mut worst[t.kind as usize];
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
    if lost {
        // La grabacion se corta cuando el fantasma llega a la urna: Rust pierde en el cuadro que sigue a la ultima fila.
        let (last, mut late) = (rows.last().unwrap(), 0);
        while left.is_none() && late < 5 {
            crate::game_update(&mut *st, &last.input, last.dt);
            late += 1;
            left = game_ref(&st).urn_hit.then_some(last.frame + late);
        }
        std::println!("  derrota: Steam acaba en {}; Rust pierde en {left:?}", last.frame);
        if left != Some(last.frame + 1) || st.hp != 0 {
            return Err(format!("{name}: Rust pierde en {left:?} y Steam justo despues de {}", last.frame));
        }
        print_worst(name, &ghosts, parries, &worst);
        return Ok(rows.len());
    }
    let marks = |c: &[(u32, u32)]| c.iter().map(|(f, b)| format!("{}@{f}", cue_name(*b))).collect::<Vec<_>>().join(" ");
    let late = cues.iter().zip(&heard).map(|(a, b)| if a.1 == b.1 { a.0.abs_diff(b.0) } else { 999 }).max();
    std::println!("  salida Steam: {}\n  salida Rust:  {} mapa@{left:?}", marks(&cues), marks(&heard));
    if cues.len() != heard.len() || late.is_none_or(|d| d > 3) {
        return Err(format!("{name}: la salida del caliz no sigue a Steam (peor {late:?} cuadros)"));
    }
    print_worst(name, &ghosts, parries, &worst);
    Ok(rows.len())
}

/// Saca en Rust el fantasma `t` por donde salio en Steam. Devuelve su casilla.
fn put(st: &mut GameState, t: &TraceGhost, props: &Props) -> usize {
    let g = game(st);
    let k = g.ghosts.iter().position(|s| !s.active).unwrap();
    g.ghosts[k] = Ghost::at(SPAWN_POSITIONS[t.root()], t.kind, props, t.ccw);
    k
}

fn print_worst(name: &str, ghosts: &[TraceGhost], parries: u32, worst: &[f32; 5]) {
    std::println!("  {name}: {} fantasmas, {parries} parries propios; peor distancia en px:", ghosts.len());
    for (kind, label) in [
        (KIND_REGULAR, "normal"),
        (KIND_SINE, "ondulado"),
        (KIND_CIRCLE, "circular"),
        (KIND_BIG, "grande"),
        (KIND_SMALL, "chico"),
    ] {
        if ghosts.iter().any(|g| g.kind == kind) {
            std::println!("    {label}: {:.2}", worst[kind as usize]);
        }
    }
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

fn read_av(trace: &Path) -> String {
    let file = trace.with_file_name(format!("{}_av.jsonl", trace.file_stem().unwrap().to_string_lossy()));
    std::fs::read_to_string(file).unwrap_or_default()
}

/// Sonidos de la salida en _av.jsonl (el registro los anota en la fila siguiente).
fn load_cues(trace: &Path) -> Vec<(u32, u32)> {
    let text = read_av(trace);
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
