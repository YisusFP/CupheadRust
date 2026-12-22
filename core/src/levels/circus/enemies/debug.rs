//! Formas de dano para el modo de depuracion (F1): `[12, x, y, medio ancho, medio alto, giro]`; los circulos van como
//! su caja. 13 = lo que solo sirve para el parry, el blanco de las tablas y la trampolin.
use super::*;

pub fn debug_shapes(state: &GameState, out: &mut [[f32; 6]; 128]) -> usize {
    let g = game_ref(state);
    let en = &g.en;
    let mut n = 0usize;
    let mut push = |kind: f32, b: (f32, f32, f32, f32)| {
        if n < out.len() {
            out[n] = [kind, b.0, b.1, b.2, b.3, 0.0];
            n += 1;
        }
    };
    let sq = |c: (f32, f32, f32)| (c.0, c.1, c.2, c.2);
    for (b, d) in en.bells.iter().zip(BELLS.iter()).filter(|(b, _)| b.col_on()) {
        push(13.0, (b.m.x, b.m.y, d.r, d.r));
    }
    for (d, p) in en.dunks.iter().zip(DUNKS.iter()).filter(|(d, _)| d.st == dunk::D_IDLE) {
        let _ = d;
        push(13.0, (p.0, p.1, TARGET_HALF.0, TARGET_HALF.1));
    }
    for r in en.runners.iter() {
        if let Some(b) = r.body() {
            push(12.0, b);
        }
        if let Some(c) = r.ball() {
            push(12.0, sq(c));
        }
    }
    for b in en.balloons.iter().filter(|b| b.active) {
        push(12.0, sq(b.circle()));
    }
    for c in en.magicians.iter().filter_map(|m| m.circle()) {
        push(12.0, sq(c));
    }
    for b in en.bots.iter().flatten().filter_map(|b| b.body()) {
        push(12.0, b);
    }
    for b in en.cannon.boxes() {
        push(12.0, b);
    }
    for i in (0..PRETZELS.len()).filter(|&i| en.pretzels[i].hp > 0.0) {
        push(12.0, pretzel_box(i, &g.terrain.movers, en.pretzel_t));
    }
    for b in [en.arcade.body(), en.hotdog.body()].into_iter().flatten() {
        push(12.0, b);
    }
    for s in en.shots.iter().filter(|s| s.alive()) {
        match s.form() {
            shots::Form::Circle(x, y, r) => push(12.0, (x, y, r, r)),
            shots::Form::Box(x, y, hw, hh) => push(12.0, (x, y, hw, hh)),
        }
    }
    n
}
