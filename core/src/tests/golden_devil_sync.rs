//! The Devil con check_boss=0: ataques de la fase 1 (clip de `Sitting_Devil`) y de la cabeza gigante
//! (`devil_giant_head`) de Steam, de las filas A de `_boss.csv` (cada cuadro), para `levels::devil::sync`,
//! igual que el replay asistido de Goopy y la flor.
use super::*;
use crate::levels::devil::sync::{DEVIL_SYNC, DevilSync, SteamAttack};
use std::path::Path;

pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        DEVIL_SYNC.with(|c| *c.borrow_mut() = None);
    }
}

/// Primer clip de cada ataque (los `_start` de anim_level_devil_sitting_devil_*). El dragon empieza con
/// `dragon_morph_start` y el lado se sabe en el clip siguiente (`..._left` / `..._right`).
fn attack_kind(clip: &str) -> Option<u8> {
    let c = clip.strip_prefix("anim_level_devil_sitting_devil_")?;
    Some(match c {
        "spider_morph_start" => 0,
        "dragon_morph_start" => 1,
        "ram_morph_start" => 3,
        "trident_start" => 4,
        _ => return None,
    })
}

pub(super) fn load(trace_path: &Path, meta: &TraceMeta) {
    if meta.level_id != LEVEL_DEVIL || meta.check_boss {
        return;
    }
    let stem = trace_path.file_stem().and_then(|s| s.to_str()).unwrap_or("");
    let Ok(text) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_boss.csv"))) else { return };
    let mut attacks: Vec<SteamAttack> = Vec::new();
    let mut prev: Option<u8> = None;
    let mut ram_from: Option<u32> = None;
    let mut head: Vec<(u32, u8, bool)> = Vec::new();
    let mut head_prev = String::new();
    let mut whince: Vec<u32> = Vec::new();
    for line in text.lines() {
        let v: Vec<&str> = line.split(',').collect();
        if v.len() >= 9 && v[1] == "A" && v[2] == "devil_giant_head" && v[8] != head_prev {
            // fase 2: primer cuadro de cada bomb_attack_left/right y spiral_attack
            if let Ok(f) = v[0].parse::<u32>() {
                match v[8].strip_prefix("anim_level_devil_head_devil_") {
                    Some("bomb_attack_left") => head.push((f, 0, true)),
                    Some("bomb_attack_right") => head.push((f, 0, false)),
                    Some("spiral_attack") => head.push((f, 1, false)),
                    Some("whince_start") => whince.push(f),
                    _ => {}
                }
            }
            head_prev = v[8].to_string();
        }
        if v.len() < 9 || v[1] != "A" || v[2] != "Sitting_Devil" {
            continue;
        }
        let Ok(f) = v[0].parse::<u32>() else { continue };
        let k = attack_kind(v[8]);
        if let Some(k) = k {
            if prev != Some(k) {
                attacks.push(SteamAttack { frame: f, kind: k, ram_frames: 0 });
            }
        }
        if v[8].contains("dragon_morph_") && v[8].ends_with("_right") {
            if let Some(a) = attacks.last_mut().filter(|a| a.kind == 1) {
                a.kind = 2;
            }
        }
        // ram_morph: del primer cuadro del clip al primero de ram_morph_end
        if v[8] == "anim_level_devil_sitting_devil_ram_morph" && ram_from.is_none() {
            ram_from = Some(f);
        }
        if v[8] == "anim_level_devil_sitting_devil_ram_morph_end" {
            if let (Some(f0), Some(a)) =
                (ram_from.take(), attacks.last_mut().filter(|a| a.kind == 3 && a.ram_frames == 0))
            {
                a.ram_frames = f - f0;
            }
        }
        prev = k;
    }
    if std::env::var_os("DEVIL_SYNC").is_some() {
        std::println!("DEVIL_ATTACKS {stem} {attacks:?} head {head:?}");
    }
    DEVIL_SYNC.with(|c| {
        *c.borrow_mut() =
            Some(DevilSync { frame: 0, attacks, dragon_left: None, ram_frames: None, head, head_left: None, whince })
    });
}

pub(super) fn set_frame(meta: &TraceMeta, frame: u32) {
    if meta.level_id != LEVEL_DEVIL {
        return;
    }
    DEVIL_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.frame = frame;
        }
    });
}
