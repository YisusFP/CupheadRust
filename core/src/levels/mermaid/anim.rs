//! Desplazamiento x animado del `CircleCollider2D` de la jefa. Los `.anim` mueven `m_Offset` en el grito, los peces y
//! el rayo; las tablas salen de la diferencia collider - `transform` cuadro a cuadro en `223940`.
use super::*;

/// `yell_anticipation_end` (f513..517), `yell_back` (f560..565) y `yell_end` (f750..761), un valor por cuadro.
const ANTICIPATION_END: [f32; 5] = [26.0, 14.0, -1.0, -14.0, -20.0];
const YELL_BACK: [f32; 6] = [-39.0, -29.0, -11.0, 6.0, 18.0, 20.0];
const YELL_END: [f32; 12] = [-40.0, -38.0, -34.0, -28.0, -22.0, -15.0, -7.0, 0.0, 7.0, 13.0, 17.0, 20.0];

fn at(table: &[f32], t: f32) -> f32 {
    table[((t * 60.0 + 0.5) as usize).min(table.len() - 1)]
}

impl MermaidState {
    pub(super) fn queen_offset(&self) -> f32 {
        let q = &self.queen;
        match (q.act, q.phase) {
            // `yell_start`: quieto 8 cuadros y sube suave hasta 70 en el cuadro 39
            (queen::YELL, 0) => {
                let k = ((q.pt * 60.0 - 8.0) / 31.0).clamp(0.0, 1.0);
                20.0 + 50.0 * k * k * (3.0 - 2.0 * k)
            }
            (queen::YELL, 1) => 70.0,
            (queen::YELL, 2) => at(&ANTICIPATION_END, q.pt),
            (queen::YELL, 3) => -60.0,
            (queen::YELL, 4) => at(&YELL_BACK, q.pt),
            (queen::YELL, _) => at(&YELL_END, q.pt),
            (queen::FISH, 0 | 1) => 20.0,
            // los ultimos 6 cuadros antes de `fish_idle` suben 10 px por cuadro
            (queen::FISH, 2) => (80.0 - q.t.max(0.0) * 600.0).max(20.0),
            // `fish_launch` vuelve a 20 entre los cuadros 89 y 107
            (queen::FISH, 8) => 80.0 - 60.0 * ((q.pt - 1.483) / 0.3).clamp(0.0, 1.0),
            (queen::FISH, _) => 80.0,
            _ => 20.0,
        }
    }

    pub(super) fn merdusa_offset(&self) -> f32 {
        let m = &self.med;
        match m.act {
            merdusa::ZAP_START => 40.0 * (1.0 - ((m.clock - 0.03) / 0.47).clamp(0.0, 1.0)),
            merdusa::ZAP => 0.0,
            merdusa::ZAP_END => 40.0 * ((m.clock - 0.017) / 0.133).clamp(0.0, 1.0),
            _ => 40.0,
        }
    }
}
