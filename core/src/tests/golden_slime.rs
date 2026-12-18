//! Ruse of an Ooze (slime) con check_boss=0: replay asistido como frogs/flower.
//! - boss_hp: la vida de Steam al empezar el cuadro (fila anterior) se aplica con `apply_damage`, asi las
//!   transiciones Small -> Big -> Tombstone (SlimeLevel.OnStateChanged) caen en el cuadro de Steam aunque los
//!   disparos de Rust acierten distinto (el jefe esta en otra x si un salto difiere).
//! - jump_cr: las decisiones de UnityEngine.Random (indice del patron, numJumps, saltos R) se leen de los saltos
//!   del `_av.jsonl` (collider `Slime` / `BigSlime`) y se pasan a `levels::slime::sync::JUMP_SYNC`.
use super::*;
use crate::levels::slime::sync::{JUMP_SYNC, JumpSync, SteamJump};
use std::path::Path;

/// Espera en el suelo (de la ultima muestra en el aire a la primera del salto siguiente) por encima de la cual
/// el salto viene de un token `D.5` (0.5 s en vez de groundDelay 0.2/0.3 s). Con muestras cada 6 cuadros el hueco
/// es suelo + 1..11: chico 35-45 / 53-63, grande 37-47 / 52-62.
const LONG_GROUND: u32 = 50;
/// Primer salto del ciclo: del primer sprite de Jump_Squish (tras la intro o el punetazo) a la primera muestra en
/// el aire. Normal 30-36 cuadros; con `D.5` 48-54 (185838: f12 -> f60).
const LONG_FIRST: u32 = 43;

pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        JUMP_SYNC.with(|c| *c.borrow_mut() = None);
    }
}

fn num(v: &str) -> Option<f32> {
    v.trim().parse().ok()
}

/// (cuadro, x, y del collider, sprite) de un actor en cada muestra.
fn actor_samples(text: &str, collider: &str, sprite: &str) -> Vec<(u32, f32, f32, String)> {
    let mut out = Vec::new();
    let col_key = format!("{{\"o\":\"{collider}\",\"t\"");
    let spr_key = format!("{{\"o\":\"{sprite}\",\"s\":\"");
    for line in text.lines() {
        let Some(f) = line.strip_prefix("{\"f\":").and_then(|r| r.split(',').next()).and_then(|v| v.parse().ok())
        else {
            continue;
        };
        let Some(c) = line.find(&col_key) else { continue };
        let Some(b) = line[c..].find("\"b\":[").map(|p| c + p + 5) else { continue };
        let vals: Vec<&str> = line[b..].split(']').next().unwrap_or("").split(',').collect();
        let (Some(x), Some(y)) = (vals.first().and_then(|v| num(v)), vals.get(1).and_then(|v| num(v))) else {
            continue;
        };
        let spr = line
            .find(&spr_key)
            .map(|p| p + spr_key.len())
            .and_then(|p| line[p..].split('"').next())
            .unwrap_or("")
            .to_string();
        out.push((f, x, y, spr));
    }
    out
}

fn jumps_of(
    samples: &[(u32, f32, f32, String)],
    big: bool,
    restarts: &[u32],
    out: &mut Vec<SteamJump>,
    cycle: &mut u16,
) {
    // Suelo: la y mas repetida del collider (en reposo exacta; en el aire cambia cada muestra).
    let mut counts: Vec<(i32, u32)> = Vec::new();
    for (_, _, y, _) in samples {
        let k = (*y * 4.0) as i32;
        match counts.iter_mut().find(|(v, _)| *v == k) {
            Some(e) => e.1 += 1,
            None => counts.push((k, 1)),
        }
    }
    let Some(&(g, _)) = counts.iter().max_by_key(|e| e.1) else { return };
    let ground = g as f32 / 4.0;
    let mut in_air = false;
    let mut punching = false;
    let mut last_air: Option<u32> = None;
    let mut fresh = true; // el salto abre un ciclo: su espera se mide desde el primer Jump_Squish del ciclo
    let mut squish_from: Option<u32> = None;
    let mut prev_f = 0u32;
    let mut prev_ground_x: Option<f32> = None;
    for (f, x, y, spr) in samples {
        // en el suelo el slime no se desplaza: un salto de x entre dos muestras en el suelo es un Retry
        // (155411 f2935: de x 42 a 369 con la vida restaurada)
        let on_ground = (*y - ground).abs() < 0.5;
        let teleport = on_ground && prev_ground_x.is_some_and(|px| (px - *x).abs() > 100.0);
        prev_ground_x = if on_ground { Some(*x) } else { None };
        if (prev_f > 0 && *f > prev_f + 20) || teleport || restarts.iter().any(|&r| prev_f < r && r <= *f) {
            *cycle += 1; // reinicio del nivel (hueco en las muestras o restarts(): 185838 f318, f969, f1531)
            in_air = false;
            fresh = true;
            squish_from = None;
        }
        prev_f = *f;
        let p = spr.contains("punch") || spr.contains("morph") || spr.contains("intro");
        if p && !punching {
            *cycle += 1;
            fresh = true;
            squish_from = None;
        }
        punching = p;
        if fresh && !p && squish_from.is_none() && spr.contains("_jump_") {
            squish_from = Some(*f);
        }
        // el punetazo mueve el collider del cuerpo (Punch_Hold): no es un salto
        let air = *y > ground + 3.0 && !p;
        if air && !in_air {
            let long =
                if fresh { squish_from.map(|s0| f - s0 > LONG_FIRST) } else { last_air.map(|l| f - l > LONG_GROUND) };
            out.push(SteamJump { big, air: *f, peak: y - ground, long_ground: long, cycle: *cycle });
            fresh = false;
        }
        if air {
            if let Some(j) = out.last_mut() {
                j.peak = j.peak.max(y - ground);
            }
            last_air = Some(*f);
        }
        in_air = air;
    }
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) {
    if meta.level_id != LEVEL_SLIME || meta.check_boss {
        return;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else { return };
    let mut jumps = Vec::new();
    let mut cycle = 0u16;
    let rs = restarts(trace_path, meta);
    jumps_of(&actor_samples(&text, "Slime", "Slime/Sprite"), false, &rs, &mut jumps, &mut cycle);
    jumps_of(&actor_samples(&text, "BigSlime", "BigSlime/Sprite"), true, &rs, &mut jumps, &mut cycle);
    jumps.sort_by_key(|j| j.air);
    if std::env::var_os("SLIME_SYNC").is_some() {
        for j in &jumps {
            std::println!("SLIME_JUMP {stem} {j:?}");
        }
    }
    let (tomb_moves, tomb_smashes) = tomb_events(trace_path, &text);
    if std::env::var_os("SLIME_SYNC").is_some() {
        std::println!("SLIME_TOMB {stem} moves={tomb_moves:?} smashes={tomb_smashes:?}");
    }
    JUMP_SYNC.with(|c| *c.borrow_mut() = Some(JumpSync { frame: 0, jumps, tomb_moves, tomb_smashes }));
}

pub(super) fn before_tick(meta: &TraceMeta, state: &mut GameState, frame: u32, prev_boss_hp: Option<f32>) {
    if meta.level_id != LEVEL_SLIME || meta.check_boss {
        return;
    }
    JUMP_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.frame = frame;
        }
    });
    let Some(b) = prev_boss_hp else { return };
    if state.level_won || !state.enemy.alive {
        return;
    }
    if state.enemy.hp > b + 0.01 {
        let d = state.enemy.hp - b;
        crate::levels::slime::apply_damage(state, d);
    } else if b > 0.0 && state.enemy.hp < b {
        state.enemy.hp = b;
    }
}

/// Reinicios sin cambio de vida (Retry del menu de pausa antes de recibir o hacer dano): el grabador sigue
/// escribiendo, `frame_count` de `<traza>_ev.csv` salta y el slime vuelve a su x inicial (369) en el `_av.jsonl`.
/// 185838 fila 318: frame_count 1917 -> 2193 y Slime de x 510 a 369.
pub(super) fn restarts(trace_path: &Path, meta: &TraceMeta) -> Vec<u32> {
    let mut out = Vec::new();
    if meta.level_id != LEVEL_SLIME || meta.check_boss {
        return out;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let (Ok(ev), Ok(av)) = (
        std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_ev.csv"))),
        std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))),
    ) else {
        return out;
    };
    let xs: Vec<(u32, f32)> = av_x(&av);
    let mut prev: Option<i64> = None;
    for line in ev.lines().filter(|l| l.starts_with("tick,")) {
        let v: Vec<&str> = line.split(',').collect();
        let (Some(row), Some(fc)) =
            (v.get(1).and_then(|s| s.parse::<u32>().ok()), v.get(2).and_then(|s| s.parse::<i64>().ok()))
        else {
            continue;
        };
        if prev.is_some_and(|p| fc - p > 30) {
            let before = xs.iter().rev().find(|(f, _)| *f < row).map(|e| e.1);
            let after = xs.iter().find(|(f, _)| *f >= row).map(|e| e.1);
            if let (Some(b), Some(a)) = (before, after) {
                if (a - SLIME_START_X).abs() < 0.5 && (b - SLIME_START_X).abs() > 0.5 {
                    out.push(row);
                }
            }
        }
        prev = Some(fc);
    }
    out
}

/// x del collider `Slime` en el transform inicial de scene_level_slime.unity (Slime en x 369).
const SLIME_START_X: f32 = 369.0;

fn av_x(av: &str) -> Vec<(u32, f32)> {
    let key = "{\"o\":\"Slime\",\"t\"";
    let mut out = Vec::new();
    for line in av.lines() {
        let Some(f) = line.strip_prefix("{\"f\":").and_then(|r| r.split(',').next()).and_then(|v| v.parse().ok())
        else {
            continue;
        };
        let Some(c) = line.find(key) else { continue };
        let Some(b) = line[c..].find("\"b\":[").map(|p| c + p + 5) else { continue };
        if let Some(x) = line[b..].split(',').next().and_then(num) {
            out.push((f, x));
        }
    }
    out
}

/// (pasadas (cuadro, direccion), golpes (cuadro, offset)).
type TombEvents = (Vec<(u32, i8)>, Vec<(u32, f32)>);

/// Lapida en el `_av.jsonl`: cada pasada que empieza tras Land/Smash (primer sprite lt_*/rt_*) y cada golpe
/// (primer sprite smash) con el offset de `attackOffsetString` que explica su x: SetPosition(Clamp(player.center.x
/// mas offset)) en el cuadro del centrado, entre la muestra anterior y la del golpe (x del jugador de la traza).
fn tomb_events(trace_path: &Path, av: &str) -> TombEvents {
    let mut moves = Vec::new();
    let mut smashes = Vec::new();
    let Ok(csv) = std::fs::read_to_string(trace_path) else { return (moves, smashes) };
    let mut px = std::collections::HashMap::new();
    for line in csv.lines().filter(|l| l.as_bytes().first().is_some_and(u8::is_ascii_digit)) {
        let v: Vec<&str> = line.split(',').collect();
        if let (Some(f), Some(x)) = (v.first().and_then(|s| s.parse::<u32>().ok()), v.get(11).and_then(|s| num(s))) {
            px.insert(f, x);
        }
    }
    let offsets: &[f32] = &[-150.0, -130.0, -90.0, -80.0, -70.0, 0.0, 70.0, 80.0, 130.0, 140.0, 150.0, -160.0];
    let mut waiting = false; // tras Land (slam) o Smash, hasta la primera pasada
    let mut prev_kind = "";
    let mut prev_f = 0u32;
    for (f, x, _, spr) in actor_samples(av, "Tombstone", "Tombstone/Sprite") {
        let s = spr.trim_start_matches("slime_tomb_");
        let kind = if s.starts_with("slam") {
            "slam"
        } else if s.starts_with("smash") {
            "smash"
        } else if s.starts_with("lt_") {
            "lt"
        } else if s.starts_with("rt_") {
            "rt"
        } else {
            "other"
        };
        if kind == "slam" {
            waiting = true;
        }
        // (el clip Smash deja muestras sin sprite: un golpe nuevo necesita una pasada entre medias)
        if kind == "smash" && prev_kind != "smash" && smashes.last().is_none_or(|s: &(u32, f32)| f > s.0 + 90) {
            waiting = true;
            let best = offsets.iter().copied().min_by(|a, b| {
                let d = |o: f32| {
                    (prev_f..=f)
                        .filter_map(|k| px.get(&k))
                        .map(|p| (x - (p + o).clamp(-500.0, 500.0)).abs())
                        .fold(f32::MAX, f32::min)
                };
                d(*a).total_cmp(&d(*b))
            });
            if let Some(o) = best {
                smashes.push((f, o));
            }
        }
        if waiting && (kind == "lt" || kind == "rt") {
            moves.push((f, if kind == "rt" { 1 } else { -1 }));
            waiting = false;
        }
        prev_kind = kind;
        prev_f = f;
    }
    (moves, smashes)
}
