//! Golden Master del dirigible: primer cuadro visible de cada ataque de Hilda Berg (sprite `BlimpLady` del
//! _av.jsonl) para el replay asistido de `levels/blimp/sync.rs`.

use std::path::Path;

use crate::levels::blimp::sync::{BLIMP_SYNC, BlimpSync, K_DASH, K_GEMINI, K_SAG, K_SHOOT, K_TAURUS, K_TORNADO};

/// Familia del sprite (`blimp_shoot_0004` -> `blimp_shoot`).
fn family(s: &str) -> String {
    // igual que el audit: quita el sufijo `_NNNN[a-z]?\d*`
    let s = s.to_ascii_lowercase();
    match s.rfind('_') {
        Some(i) if s[i + 1..].starts_with(|c: char| c.is_ascii_digit()) => s[..i].to_string(),
        _ => s,
    }
}

fn kind(fam: &str) -> Option<u8> {
    Some(match fam {
        "blimp_shoot" => K_SHOOT,
        "blimp_tornado" => K_TORNADO,
        "blimp_dash" => K_DASH,
        "taurus_attack" => K_TAURUS,
        "sagg_attack" => K_SAG,
        f if f.starts_with("gemini_") && f.ends_with("_attack") => K_GEMINI,
        _ => return None,
    })
}

/// (primer cuadro, K_*) de cada ataque de la jefa.
pub(super) fn attacks(txt: &str) -> Vec<(u32, u8)> {
    let key = "{\"o\":\"BlimpLady\",\"s\":\"";
    let mut out = Vec::new();
    let mut prev = String::new();
    for line in txt.lines() {
        let Some(f) = line.strip_prefix("{\"f\":").and_then(|r| r.split(|c| c == ',' || c == '}').next()) else {
            continue;
        };
        let Ok(f) = f.parse::<u32>() else { continue };
        let Some(i) = line.find(key) else { continue };
        let rest = &line[i + key.len()..];
        let Some(end) = rest.find('"') else { continue };
        let fam = family(&rest[..end]);
        if fam != prev {
            if let Some(k) = kind(&fam) {
                out.push((f, k));
            }
            prev = fam;
        }
    }
    out
}

pub(super) fn load(csv_path: &Path) {
    let Some(stem) = csv_path.file_stem().and_then(|s| s.to_str()) else { return };
    if !stem.starts_with("trace_blimp_") {
        return;
    }
    let Ok(txt) = std::fs::read_to_string(csv_path.with_file_name(format!("{stem}_av.jsonl"))) else { return };
    let a = attacks(&txt);
    if std::env::var("BLIMP_SYNC").is_ok() {
        eprintln!("BLIMP_SYNC {stem} {a:?}");
    }
    BLIMP_SYNC.with(|c| *c.borrow_mut() = Some(BlimpSync { frame: 0, attacks: a, intro_fixed: false }));
}

pub(super) fn set_frame(frame: u32) {
    BLIMP_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.frame = frame;
        }
    });
}

pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        BLIMP_SYNC.with(|c| *c.borrow_mut() = None);
    }
}

#[test]
fn attacks_are_read_from_the_lady_sprites() {
    let txt = "{\"f\":0,\"sp\":[{\"o\":\"BlimpLady\",\"s\":\"blimp_idle_0001\"}]}\n\
               {\"f\":6,\"sp\":[{\"o\":\"BlimpLady\",\"s\":\"blimp_shoot_0002\"}]}\n\
               {\"f\":12,\"sp\":[{\"o\":\"BlimpLady\",\"s\":\"blimp_shoot_0003\"}]}\n\
               {\"f\":18,\"sp\":[{\"o\":\"BlimpLady\",\"s\":\"taurus_attack_0001\"}]}";
    assert_eq!(attacks(txt), vec![(6, K_SHOOT), (18, K_TAURUS)]);
}
