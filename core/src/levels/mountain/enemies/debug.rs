//! Formas de dano para el modo de depuracion (F1): `[12, x, y, medio ancho, medio alto, giro]`; los circulos van como
//! su caja.
use super::*;

pub fn debug_shapes(state: &GameState, out: &mut [[f32; 6]; 96]) -> usize {
    let g = game_ref(state);
    let (en, scroll) = (&g.en, g.scroll());
    let mut n = 0usize;
    let mut rect = |b: (f32, f32, f32, f32)| {
        if n < out.len() {
            out[n] = [12.0, b.0, b.1, b.2, b.3, 0.0];
            n += 1;
        }
    };
    let round = |c: (f32, f32, f32)| (c.0, c.1, c.2, c.2);
    en.miners.iter().filter(|m| m.alive()).for_each(|m| rect(m.bounds()));
    en.picks.iter().filter(|p| p.active).for_each(|p| rect((p.x, p.y, miner::PICK_R, miner::PICK_R)));
    en.satyrs.iter().filter(|e| e.active && e.col_on).for_each(|e| rect(e.bounds()));
    en.muds.iter().filter(|m| m.active && m.col_on).for_each(|m| rect(m.bounds()));
    en.dragons.iter().filter(|d| d.active).for_each(|d| rect(round(d.circle())));
    en.fires.iter().filter(|f| f.active).for_each(|f| rect((f.x, f.y, dragon::FIRE_R, dragon::FIRE_R)));
    en.flamers.iter().filter(|f| f.col_on).for_each(|f| rect(round(f.circle())));
    en.oils.iter().filter(|o| o.active).for_each(|o| rect(round(o.circle())));
    for (i, f) in en.fans.iter().enumerate().filter(|(_, f)| !f.dead) {
        rect(fan::bounds(f, i));
        rect(FANS[i].blow);
    }
    for (i, w) in en.walls.iter().enumerate() {
        wall::body(w, i, scroll).into_iter().chain(wall::head(w, i, scroll)).for_each(&mut rect);
    }
    if let Some(b) = cyclops::bounds(&en.cyclops) {
        rect(b);
    }
    n
}
