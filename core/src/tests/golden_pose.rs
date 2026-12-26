//! Gesto de disparo de Cuphead: compara el clip *_fire / *_hold del port con el estado del Animator de Steam, que
//! <traza>_ev.csv guarda en cada cuadro (anim_hash). Solo cuentan los cuadros en que los dos estan en una postura
//! quieta de disparo: el resto del Animator (carrera, salto, EX) no se mira aqui.
use crate::types::GameState;
use std::collections::HashMap;
use std::path::Path;

/// (Animator.StringToHash de la ruta del estado, anim_id del port).
const STATES: [(i32, u8); 16] = [
    (-430299767, 5),   // Base Layer.Shoot_Fire
    (230850295, 5),    // Base Layer.Locked.Shoot_Forward_Fire
    (-335097441, 6),   // Base Layer.Shoot_Up_Fire
    (-398207297, 6),   // Base Layer.Locked.Shoot_Up_Fire
    (-664144117, 7),   // Base Layer.Locked.Shoot_D_Up_Fire
    (-43679811, 13),   // Base Layer.Duck.Duck_Shoot_Fire
    (1012592424, 14),  // Base Layer.Locked.Shoot_Down_Fire
    (-258300704, 15),  // Base Layer.Locked.Shoot_D_Down_Fire
    (-1588715199, 45), // Base Layer.Shoot_Hold
    (1255569983, 45),  // Base Layer.Locked.Shoot_Forward_Hold
    (-1424829097, 46), // Base Layer.Shoot_Up_Hold
    (-1353198985, 46), // Base Layer.Locked.Shoot_Up_Hold
    (-1619135549, 47), // Base Layer.Locked.Shoot_D_Up_Hold
    (2068769760, 48),  // Base Layer.Locked.Shoot_Down_Hold
    (-1215389656, 49), // Base Layer.Locked.Shoot_D_Down_Hold
    (-1166967947, 50), // Base Layer.Duck.Duck_Shoot_Hold
];

#[derive(Default)]
pub(super) struct Tally {
    steam: HashMap<u32, u8>,
    prev: u8,
    /// El tiro cayo en el cambio de *_fire a *_hold en la fila anterior.
    tie: bool,
    pub ties: u32,
    pub same: u32,
    pub total: u32,
}

impl Tally {
    pub(super) fn load(csv_path: &Path) -> Tally {
        let ev = csv_path.with_file_name(csv_path.file_name().unwrap().to_string_lossy().replace(".csv", "_ev.csv"));
        let mut out = Tally::default();
        for line in std::fs::read_to_string(ev).unwrap_or_default().lines().filter(|l| l.starts_with("tick,")) {
            let c: Vec<&str> = line.split(',').collect();
            let (Some(Ok(row)), Some(Ok(hash))) =
                (c.get(1).map(|v| v.parse::<u32>()), c.get(7).map(|v| v.parse::<i32>()))
            else {
                continue;
            };
            if let Some(&(_, id)) = STATES.iter().find(|s| s.0 == hash) {
                out.steam.insert(row.wrapping_sub(1), id);
            }
        }
        out
    }

    /// Empate: si el tiro cae justo al terminar *_fire, Steam lo pierde 2 de cada 3 veces y la otra repite el gesto,
    /// segun como caiga el cuadro de dibujo (3,915 casos en las trazas). El port siempre lo pierde; aqui se toma el
    /// de Steam, porque decide en que tiros cae el gesto del Peashooter hasta que se suelta el boton. Solo dibujo.
    pub(super) fn record(&mut self, frame: u32, state: &mut GameState) {
        let steam = self.steam.get(&frame).copied();
        let tie = core::mem::take(&mut self.tie);
        if let Some(id) = steam
            && tie
            && id < 45
            && state.anim_id >= 45
        {
            (state.anim_id, state.anim_time) = (id, 0.0);
            self.ties += 1;
        }
        let fired = state.sfx_flags & crate::types::SFX_SHOOT != 0;
        self.tie = fired && state.anim_id >= 45 && matches!(self.prev, 5..=7 | 13..=15);
        self.prev = state.anim_id;
        let Some(steam) = steam else { return };
        if matches!(state.anim_id, 5..=7 | 13..=15 | 45..=50) {
            self.total += 1;
            self.same += (state.anim_id == steam) as u32;
        }
    }
}
