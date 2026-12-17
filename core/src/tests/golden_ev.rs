//! Replay asistido con eventos reales del grabador (<traza>_ev.csv de tools/GoldenMasterMod/EvCapture.cs).
//! El Animator del jugador corre en Update (m_UpdateMode Normal) y _WeaponFireEx cae justo en 0.25 s del clip,
//! asi que su cuadro respecto al motor depende del deltaTime real y no se puede simular. Con el archivo de
//! eventos, el disparo del EX se toma de "ex_fire" (antes de BeginEx); la posicion y el retroceso los sigue
//! calculando el port y se comparan contra la traza como siempre. El fin del EX (_WeaponEndEx) se toma de
//! "ex_end" por la misma razon. Sin archivo de eventos no cambia nada.
use super::super::*;
use std::path::Path;

#[derive(Default, Debug)]
pub(super) struct ExEvents {
    /// next_row de cada evento: ocurrio despues de la fila next_row-1 y antes del motor de la fila next_row.
    pub start: Vec<u32>,
    pub fire: Vec<u32>,
    pub end: Vec<u32>,
    /// Filas de fin donde la segunda EnableGravity ya corrio antes del motor: el FixedUpdate de esa fila cae
    /// al menos dos cuadros de render despues del Update del ex_end (002504: ex_end en el cuadro 17945, fila
    /// 607 en el 17947, sin Update intermedio con FixedUpdate; 155411: fila 788 en 12880 = cuadro siguiente).
    pub rearm_done: Vec<u32>,
    /// Filas (fin + 1) donde exMove_cr aun no desperto: el cuadro de render siguiente al ex_end tuvo dos
    /// FixedUpdate, asi que la segunda EnableGravity cae en fin + 2 (220928: ex_end 4321 en el cuadro 14704,
    /// filas 4321 y 4322 en 14705, vy = 0 antes de 4323).
    pub rearm_late: Vec<u32>,
}

pub(super) fn load(csv_path: &Path) -> Option<ExEvents> {
    let stem = csv_path.file_stem()?.to_str()?;
    let txt = std::fs::read_to_string(csv_path.with_file_name(format!("{stem}_ev.csv"))).ok()?;
    let mut ev = ExEvents::default();
    // tick con next_row = k: FixedUpdate de la fila k-1 y su cuadro de render (frame_count)
    let mut tick_frame = std::collections::HashMap::new();
    let mut end_frames = Vec::new();
    for line in txt.lines().filter(|l| !l.starts_with('#') && !l.starts_with("event,")) {
        let mut c = line.split(',');
        let (Some(name), Some(row)) = (c.next(), c.next().and_then(|r| r.parse::<u32>().ok())) else {
            continue;
        };
        let frame = c.next().and_then(|f| f.parse::<u32>().ok()).unwrap_or(0);
        match name {
            "ex_start" => ev.start.push(row),
            "ex_fire" => ev.fire.push(row),
            "ex_end" => {
                ev.end.push(row);
                end_frames.push((row, frame));
            }
            "tick" | "tick_paused" => {
                tick_frame.insert(row, frame);
            }
            _ => {}
        }
    }
    for (row, f) in end_frames {
        if tick_frame.get(&(row + 1)).is_some_and(|&k| k >= f + 2) {
            ev.rearm_done.push(row);
        } else if tick_frame.get(&(row + 2)).is_some_and(|&k| k < f + 2) {
            ev.rearm_late.push(row + 1);
        }
    }
    Some(ev)
}

/// Marca (o no) el disparo del EX para la fila que se va a simular.
pub(super) fn set_fire(ev: Option<&ExEvents>, frame: u32) {
    let v = ev.map(|e| e.fire.contains(&frame));
    crate::player::EX_FIRE_ASSIST.with(|c| c.set(v));
    let end = ev.map(|e| e.end.contains(&frame));
    crate::player::EX_END_ASSIST.with(|c| c.set(end));
    let rearm = ev.is_some_and(|e| e.rearm_done.contains(&frame));
    crate::player::EX_REARM_DONE.with(|c| c.set(rearm));
    let late = ev.is_some_and(|e| e.rearm_late.contains(&frame));
    crate::player::EX_REARM_LATE.with(|c| c.set(late));
}

/// Deja el port sin asistencia al terminar (tambien si la traza diverge).
pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        crate::player::EX_FIRE_ASSIST.with(|c| c.set(None));
        crate::player::EX_END_ASSIST.with(|c| c.set(None));
        crate::player::EX_REARM_DONE.with(|c| c.set(false));
        crate::player::EX_REARM_LATE.with(|c| c.set(false));
        crate::levels::flower::TRACE_HP_ASSIST.with(|c| c.set(false));
    }
}

/// Contraste informativo: ex_start / ex_end grabados contra el inicio y fin del EX del port.
pub(super) fn audit(ev: &ExEvents, frame: u32, was_in_ex: bool, state: &GameState, notes: &mut Vec<String>) {
    let in_ex = state.ex_timer > 0.0;
    if ev.start.contains(&frame) && !(in_ex && !was_in_ex) {
        notes.push(format!(
            "ex_start grabado en fila {frame}: el port {}",
            if in_ex { "ya estaba en EX" } else { "no empezo el EX" }
        ));
    }
    if !ev.start.contains(&frame) && in_ex && !was_in_ex {
        notes.push(format!("el port empezo un EX en la fila {frame} sin ex_start grabado"));
    }
    if ev.fire.contains(&frame) && !state.ex_fired {
        notes.push(format!("ex_fire grabado en fila {frame} sin EX pendiente en el port"));
    }
    if ev.end.contains(&frame) && in_ex {
        notes.push(format!("ex_end grabado en fila {frame}: el port sigue en EX"));
    }
}

#[test]
fn ev_csv_is_read_next_to_its_trace() {
    let dir = std::env::temp_dir().join("cuphead_ev_selftest");
    std::fs::create_dir_all(&dir).unwrap();
    let csv = dir.join("trace_slime_x.csv");
    std::fs::write(
        dir.join("trace_slime_x_ev.csv"),
        "# GoldenMasterMod EvCapture v1\nevent,next_row,frame_count,in_fixed,time,fixed_time,delta_time,anim_hash,anim_norm,anim_len,update_mode\n\
         tick,1,10,1,0,0,0.0166,0,0,0,0\nex_start,40,49,1,0,0,0.0166,0,0,0,0\nex_fire,56,65,0,0,0,0.0166,0,0.46,0.54,0\nex_end,73,82,0,0,0,0.0166,0,1,0.54,0\n",
    )
    .unwrap();
    let ev = load(&csv).expect("eventos");
    assert_eq!((ev.start, ev.fire, ev.end), (vec![40], vec![56], vec![73]));
    assert!(load(&dir.join("trace_sin_eventos.csv")).is_none());
}
