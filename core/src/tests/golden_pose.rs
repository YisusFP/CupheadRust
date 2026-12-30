//! Animator del jugador: compara cuadro a cuadro el estado de player/animator.rs con el del Animator de Steam, que
//! <traza>_ev.csv guarda como anim_hash, anim_norm y anim_len.
use crate::player::animator::table::HASHES;
use crate::types::GameState;
use std::collections::HashMap;
use std::path::Path;

fn is_fire(state: u8) -> bool {
    crate::player::animator::table::STATES[state as usize].go.last().is_some_and(|g| g.exit == 0.0)
}

#[derive(Default)]
pub(super) struct Tally {
    /// Fila -> (estado de la tabla, segundos dentro del clip).
    steam: HashMap<u32, (u8, f32)>,
    pub same: u32,
    pub total: u32,
    pub ties: u32,
    /// De los iguales, los que ademas van a menos de un cuadro del mismo punto del clip.
    pub in_time: u32,
    pairs: HashMap<(u8, u8), (u32, u32)>,
}

impl Tally {
    pub(super) fn load(csv_path: &Path) -> Tally {
        let ev = csv_path.with_file_name(csv_path.file_name().unwrap().to_string_lossy().replace(".csv", "_ev.csv"));
        let mut out = Tally::default();
        for line in std::fs::read_to_string(ev).unwrap_or_default().lines().filter(|l| l.starts_with("tick,")) {
            let c: Vec<&str> = line.split(',').collect();
            let num = |i: usize| c.get(i).and_then(|v| v.parse::<f32>().ok());
            let (Some(Ok(row)), Some(Ok(hash)), Some(norm), Some(len)) =
                (c.get(1).map(|v| v.parse::<u32>()), c.get(7).map(|v| v.parse::<i32>()), num(8), num(9))
            else {
                continue;
            };
            if let Some(id) = HASHES.iter().position(|&h| h == hash) {
                out.steam.insert(row.wrapping_sub(1), (id as u8, (norm % 1.0) * len));
            }
        }
        out
    }

    /// Empate: si el tiro cae justo al terminar *_fire, Steam lo pierde 2 de cada 3 veces y la otra repite el gesto,
    /// segun como caiga el cuadro de dibujo (3,915 casos en las trazas). El port siempre lo pierde; aqui se toma el
    /// de Steam, porque decide en que tiros cae el gesto del Peashooter hasta que se suelta el boton. Solo dibujo.
    fn settle_tie(&mut self, frame: u32, state: &mut GameState) {
        let fired = state.sfx_flags & crate::types::SFX_SHOOT != 0;
        let holds = (45..=50).contains(&state.anim_id) && state.anim_time < 1.0 / 60.0;
        let next = self.steam.get(&(frame + 1)).copied();
        if fired && holds && next.is_some_and(|n| n.1 < 0.001 && is_fire(n.0)) {
            crate::weapons::loadout::ws(state).animator.keep_shot();
            self.ties += 1;
        }
    }

    pub(super) fn record(&mut self, frame: u32, state: &mut GameState) {
        self.settle_tie(frame, state);
        let Some(&(steam, t)) = self.steam.get(&frame) else { return };
        if state.hp <= 0 {
            return;
        }
        let port = crate::weapons::loadout::ws_ref(state).animator.state();
        self.total += 1;
        let e = self.pairs.entry((steam, port)).or_insert((0, frame));
        e.0 += 1;
        if port == steam {
            self.same += 1;
            let len = crate::player::animator::table::STATES[port as usize].len;
            let d = (state.anim_time % len - t).abs();
            self.in_time += (d.min(len - d) < 0.018) as u32;
        }
    }

    /// Los pares distintos mas frecuentes, para depurar (POSE=1).
    pub(super) fn dump(&self, name: &str) {
        if std::env::var_os("POSE").is_none() {
            return;
        }
        for (&(a, b), &(n, f)) in self.pairs.iter() {
            std::println!("POSE {name} {a} {b} {n} {f}");
        }
    }
}
