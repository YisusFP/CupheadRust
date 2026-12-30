//! Cagney Carnation con check_boss=0: ataques de Steam (sprite de `Level/FlowerMan` en el `_av.jsonl`) para
//! `levels::flower::sync`, igual que el replay asistido de Goopy. Un ataque empieza cuando el sprite pasa de
//! idle/blink a `flower_phase_one_laser_top|bottom`, `_hands` o `_gatling`.
use super::*;
use crate::levels::flower::sync::{FLOWER_SYNC, FlowerSync, SteamAttack};
use std::path::Path;

pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        FLOWER_SYNC.with(|c| *c.borrow_mut() = None);
    }
}

fn attack_kind(sprite: &str) -> Option<u8> {
    let s = sprite.strip_prefix("flower_phase_one_")?;
    Some(if s.starts_with("laser_top") {
        0
    } else if s.starts_with("laser_bottom") {
        1
    } else if s.starts_with("hands") {
        2
    } else if s.starts_with("gatling") {
        3
    } else {
        return None;
    })
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) {
    if meta.level_id != LEVEL_FLOWER || meta.check_boss {
        return;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_av.jsonl"))) else { return };
    let key = "{\"o\":\"Level/FlowerMan\",\"s\":\"";
    let mut attacks: Vec<SteamAttack> = Vec::new();
    let mut prev: Option<u8> = None;
    let mut was_open = false;
    // apertura sin tipo todavia: (cuadro, boomerangs y semillas vistos antes de abrir)
    let mut pending: Option<(u32, usize, usize)> = None;
    for line in text.lines() {
        let Some(f) =
            line.strip_prefix("{\"f\":").and_then(|r| r.split(',').next()).and_then(|v| v.parse::<u32>().ok())
        else {
            continue;
        };
        let Some(p) = line.find(key).map(|p| p + key.len()) else { continue };
        let spr = line[p..].split('"').next().unwrap_or("");
        let booms = line.matches("\"o\":\"Flower_Boomerang(Clone)\",\"t\"").count();
        let seeds = line.matches("\"o\":\"Flower_Bullet_Seed(Clone)\",\"t\"").count();
        if let Some((f0, b0, s0)) = pending {
            let t = if booms > b0 {
                b'B'
            } else if seeds > s0 {
                b'S'
            } else {
                0
            };
            if t != 0 || f > f0 + 45 {
                if let Some(a) = attacks.last_mut() {
                    let k = a.n_pods.saturating_sub(1) as usize;
                    a.pods[k] = t;
                }
                pending = None;
            }
        }
        let k = attack_kind(spr);
        if let (Some(p), Some(a)) = (prev, attacks.last_mut()) {
            if k != Some(p) {
                a.len = f - a.frame;
            }
        }
        if let Some(k) = k {
            if prev != Some(k) {
                attacks.push(SteamAttack { frame: f, kind: k, pods: [0; 8], n_pods: 0, len: 0 });
            }
        }
        // PotHandsOpen = flower_phase_one_hands_0013..0018: una apertura por entrada
        let open = k == Some(2)
            && spr
                .rsplit('_')
                .next()
                .and_then(|n| n.get(..4))
                .and_then(|n| n.parse::<u32>().ok())
                .is_some_and(|n| (13..=18).contains(&n));
        if open && !was_open {
            if let Some(a) = attacks.last_mut() {
                if (a.n_pods as usize) < a.pods.len() {
                    a.n_pods += 1;
                    pending = Some((f, booms, seeds));
                }
            }
        }
        was_open = open;
        prev = k;
    }
    let spits = spit_counts(&text, key);
    if std::env::var_os("FLOWER_SYNC").is_some() {
        std::println!("FLOWER_SPITS {stem} {spits:?}");
        for a in &attacks {
            std::println!("FLOWER_ATTACK {stem} {a:?}");
        }
    }
    FLOWER_SYNC.with(|c| {
        *c.borrow_mut() = Some(FlowerSync { frame: 0, attacks, laser: None, late: false, pod: None, spits, first_spit_done: false })
    });
}

pub(super) fn set_frame(meta: &TraceMeta, frame: u32) {
    if meta.level_id != LEVEL_FLOWER {
        return;
    }
    FLOWER_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.frame = frame;
        }
    });
}

/// Episodios de PollenAttack de la fase 2: 1 escupitajo (~54-60 cuadros de `flower_phase2_spit`) o 2 seguidos
/// (consecutiveAttackHold 2.1 s de por medio: >= 90 cuadros).
fn spit_counts(text: &str, key: &str) -> Vec<u8> {
    let mut out = Vec::new();
    let mut start: Option<u32> = None;
    for line in text.lines() {
        let Some(f) =
            line.strip_prefix("{\"f\":").and_then(|r| r.split(',').next()).and_then(|v| v.parse::<u32>().ok())
        else {
            continue;
        };
        let Some(p) = line.find(key).map(|p| p + key.len()) else { continue };
        let spit = line[p..].starts_with("flower_phase2_spit");
        match (spit, start) {
            (true, None) => start = Some(f),
            (false, Some(f0)) if line[p..].starts_with("flower_phase2_idle") => {
                out.push(if f - f0 >= 90 { 2 } else { 1 });
                start = None;
            }
            _ => {}
        }
    }
    out
}
