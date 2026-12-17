//! Replay Golden Master de la casa de Elder Kettle (scene_level_house_elder_kettle): no usa GameState,
//! corre en intro::house (HouseState / house_update). Se compara x, y y grounded del jugador fila por fila.
use super::parse::{TraceMeta, TraceRow};
use crate::intro::{HouseState, house_init, house_update};

/// Id interno solo para el arnes (la casa no tiene LEVEL_* en el core).
pub(super) const LEVEL_HOUSE_TRACE: u8 = 200;

const EPS: f32 = 0.05;

pub(super) fn replay(name: &str, meta: &TraceMeta, rows: &[TraceRow]) -> Result<usize, String> {
    let mut st = core::mem::MaybeUninit::<HouseState>::uninit();
    // spawn 0 = partida nueva (playerOneSingle -460, -239); la grabacion empieza ya sin el dialogo
    house_init(st.as_mut_ptr(), meta.seed, 0);
    let mut st = unsafe { st.assume_init() };
    st.dialogue_active = false;
    st.dialogue_page = 0;
    st.can_shoot = true;
    if let Some(x) = meta.start_x {
        st.player.x = x;
    }
    if let Some(y) = meta.start_y {
        st.player.y = y;
    }
    for row in rows {
        house_update(&mut st, &row.input, false, row.dt);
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
    Ok(rows.len())
}
