//! Replay Golden Master de la casa de Elder Kettle (scene_level_house_elder_kettle): no usa GameState,
//! corre en intro::house (HouseState / house_update). Se compara x, y y grounded del jugador fila por fila.
use super::parse::{TraceMeta, TraceRow};
use crate::intro::{
    HOUSE_SFX_POTION, HOUSE_SFX_REVEAL, HOUSE_SFX_TALK, HOUSE_WALK_DELAY, HouseState, house_init, house_update,
};

/// Id interno solo para el arnes (la casa no tiene LEVEL_* en el core).
pub(super) const LEVEL_HOUSE_TRACE: u8 = 200;

const EPS: f32 = 0.05;

pub(super) fn replay(name: &str, meta: &TraceMeta, rows: &[TraceRow]) -> Result<usize, String> {
    let mut st = core::mem::MaybeUninit::<HouseState>::uninit();
    // spawn 0 = partida nueva (playerOneSingle -460, -239); la grabacion empieza ya sin el dialogo
    house_init(st.as_mut_ptr(), meta.seed, 0);
    let mut st = unsafe { st.assume_init() };
    // Partida nueva grabada desde el principio: el jugador echa a andar solo, sin tocar nada.
    let first = rows.iter().position(|r| (r.x - rows[0].x).abs() > EPS);
    let intro = first.filter(|&i| rows[..=i].iter().all(|r| r.input.move_x == 0));
    if let Some(i) = intro {
        st.ek_anim_time = HOUSE_WALK_DELAY - i as f32 / 60.0;
    } else {
        st.dialogue_active = false;
        st.dialogue_page = 0;
        st.can_shoot = true;
    }
    let cues = load_cues(name);
    let mut heard = Vec::new();
    if let Some(x) = meta.start_x {
        st.player.x = x;
    }
    if let Some(y) = meta.start_y {
        st.player.y = y;
    }
    for row in rows {
        house_update(&mut st, &row.input, false, row.dt);
        if intro.is_some() {
            if st.house_sfx & HOUSE_SFX_TALK != 0 {
                heard.push((row.frame + 1, VOICES[st.voice as usize]));
            }
            if st.house_sfx & HOUSE_SFX_REVEAL != 0 {
                heard.push((row.frame + 1, "sfx_potion_reveal"));
            }
            if st.house_sfx & HOUSE_SFX_POTION != 0 {
                heard.push((row.frame + 1, "sfx_potion_poof"));
            }
        }
        let p = &st.player;
        let mut errs = Vec::new();
        if (p.x - row.x).abs() > EPS {
            errs.push(format!("x: esperado={} actual={} (diff={:.5})", row.x, p.x, (p.x - row.x).abs()));
        }
        if (p.y - row.y).abs() > EPS {
            errs.push(format!("y: esperado={} actual={} (diff={:.5})", row.y, p.y, (p.y - row.y).abs()));
        }
        if let Some(g) = row.grounded
            && g != p.grounded
        {
            errs.push(format!("grounded: esperado={g} actual={}", p.grounded));
        }
        if !errs.is_empty() {
            return Err(format!("Divergencia Golden Master en '{name}' frame {}\n  {}", row.frame, errs.join("\n  ")));
        }
    }
    if intro.is_some() {
        let late = cues.iter().zip(&heard).map(|(a, b)| if a.1 == b.1 { a.0.abs_diff(b.0) } else { 999 }).max();
        std::println!("  {name}: {} frases y sonidos de la tetera, peor diferencia {late:?} cuadros", heard.len());
        if cues.len() != heard.len() || late.is_none_or(|d| d > 2) {
            return Err(format!("{name}: la charla no sigue a Steam\n  Steam {cues:?}\n  Rust  {heard:?}"));
        }
    }
    Ok(rows.len())
}

/// En el orden de HOUSE_VOICE_*.
const VOICES: [&str; 6] = ["ek_mckellen", "ek_mckellen2", "ek_laugh", "ek_laugh2", "ek_excitedburst", "ek_excitedburst2"];

fn load_cues(name: &str) -> Vec<(u32, &'static str)> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let text = std::fs::read_to_string(dir.join(name.replace(".csv", "_av.jsonl"))).unwrap_or_default();
    let mut out = Vec::new();
    for line in text.lines().filter(|l| l.contains("\"sfx\"")) {
        let frame: u32 = line[5..].split(',').next().unwrap().parse().unwrap();
        for v in VOICES.into_iter().chain(["sfx_potion_reveal", "sfx_potion_poof"]) {
            if line.contains(&format!("\"+{v}\"")) {
                out.push((frame, v));
            }
        }
    }
    out
}
