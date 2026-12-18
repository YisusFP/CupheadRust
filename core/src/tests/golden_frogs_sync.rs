//! Golden Master de las ranas: duracion de cada escupida de luciernagas (tallfrog_spit -> tallfrog_idle) y de
//! cada aplauso (shortfrog_clap -> shortfrog_idle) vista en el _av.jsonl, para que fireflies_cr / clap_cr
//! elijan el patron (Random.Range sobre `patterns`) que uso Steam.

use std::path::Path;

use crate::levels::frogs::assist::{SPAN_ASSIST, SPAN_SHORT_CLAP, SPAN_TALL_SPIT, SpanAssist};

/// Familia del sprite de un objeto en una linea (`{"o":"Frog_Tall","s":"tallfrog_spit_0003"` -> `tallfrog_spit`).
fn family<'a>(line: &'a str, obj: &str) -> Option<&'a str> {
    let key = format!("{{\"o\":\"{obj}\",\"s\":\"");
    let rest = &line[line.find(&key)? + key.len()..];
    let s = &rest[..rest.find('"')?];
    Some(s)
}

/// (primer cuadro, tipo, cuadros hasta idle) de cada ataque de la traza.
pub(super) fn spans(txt: &str) -> Vec<(u32, u8, u32)> {
    let mut out = Vec::new();
    let mut open: [Option<u32>; 2] = [None, None];
    let objs = [
        ("Frog_Tall", "tallfrog_spit", "tallfrog_idle", SPAN_TALL_SPIT),
        ("Frog_Short", "shortfrog_clap", "shortfrog_idle", SPAN_SHORT_CLAP),
    ];
    for line in txt.lines() {
        let Some(f) = line.strip_prefix("{\"f\":").and_then(|r| r.split(|c| c == ',' || c == '}').next()) else {
            continue;
        };
        let Ok(f) = f.parse::<u32>() else { continue };
        for (k, &(obj, atk, idle, kind)) in objs.iter().enumerate() {
            let Some(fam) = family(line, obj).map(str::to_ascii_lowercase) else { continue };
            if fam.starts_with(atk) && open[k].is_none() {
                open[k] = Some(f);
            } else if fam.starts_with(idle) {
                if let Some(s) = open[k].take() {
                    out.push((s, kind, f - s));
                }
            }
        }
    }
    out
}

pub(super) fn load(csv_path: &Path) {
    let Some(stem) = csv_path.file_stem().and_then(|s| s.to_str()) else { return };
    if !stem.starts_with("trace_frogs_") {
        return;
    }
    let Ok(txt) = std::fs::read_to_string(csv_path.with_file_name(format!("{stem}_av.jsonl"))) else { return };
    let attacks = spans(&txt);
    if std::env::var("FROGS_SYNC").is_ok() {
        eprintln!("FROGS_SYNC {stem} {attacks:?}");
    }
    SPAN_ASSIST.with(|c| *c.borrow_mut() = Some(SpanAssist { frame: 0, attacks }));
}

/// Fila en que el port (sin ajuste) entra en Intro_End de la rana baja (SfxEndIntro, "+level_frogs_short_intro_start").
const PORT_INTRO_END_ROW: u32 = 35;

/// Las tarjetas READY?/WALLOP! corren en tiempo real y la intro de las ranas avanza durante ellas, asi que la fase
/// del Animator al empezar la traza varia entre grabaciones (Steam oye SfxEndIntro en las filas 33-35). Se adelanta
/// la intro del port los cuadros que haga falta para caer en la misma fila que Steam.
pub(super) fn align_intro(csv_path: &Path, state: &mut crate::GameState) {
    let Some(stem) = csv_path.file_stem().and_then(|s| s.to_str()) else { return };
    if !stem.starts_with("trace_frogs_") {
        return;
    }
    let Ok(txt) = std::fs::read_to_string(csv_path.with_file_name(format!("{stem}_av.jsonl"))) else { return };
    let Some(row) = txt
        .lines()
        .find(|l| l.contains("\"+level_frogs_short_intro_start\""))
        .and_then(|l| l.strip_prefix("{\"f\":")?.split(|c| c == ',' || c == '}').next()?.parse::<u32>().ok())
    else {
        return;
    };
    // update_intro solo avanza la intro (ranas y reloj) fuera de INTRO_STATE_SPAWN: sirve tambien ya en FIGHT.
    crate::levels::frogs::preroll_intro(state, PORT_INTRO_END_ROW.saturating_sub(row));
}

pub(super) fn set_frame(frame: u32) {
    SPAN_ASSIST.with(|c| {
        if let Some(a) = c.borrow_mut().as_mut() {
            a.frame = frame;
        }
    });
}

pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        SPAN_ASSIST.with(|c| *c.borrow_mut() = None);
    }
}

#[test]
fn spans_are_read_from_the_sprites() {
    let txt = "{\"f\":6,\"sp\":[{\"o\":\"Frog_Tall\",\"s\":\"tallfrog_spit_0001\"}]}\n\
               {\"f\":12,\"sp\":[{\"o\":\"Frog_Tall\",\"s\":\"tallfrog_spit_0004\"}]}\n\
               {\"f\":300,\"sp\":[{\"o\":\"Frog_Tall\",\"s\":\"tallfrog_idle_0001\"}]}";
    assert_eq!(spans(txt), vec![(6, SPAN_TALL_SPIT, 294)]);
}
