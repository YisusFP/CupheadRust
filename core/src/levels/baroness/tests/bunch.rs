//! El racimo gira como en Steam (212544, filas `B` desde el cuadro 3300: 0.23 s despues de `ShootCounter`).
use super::super::shots::{self, Shots};

fn balls(t: f32) -> [(f32, f32); 3] {
    let mut s = Shots::default();
    shots::bunch(&mut s, (0.0, 0.0), (-100.0, 0.0), (0.0, 0.0), 0.0);
    let mut out = [(0.0, 0.0); 3];
    for (o, p) in out.iter_mut().zip(s.active_mut()) {
        p.t = t;
        let b = shots::shape(p).expect("viva");
        *o = (b.x, b.y);
    }
    out
}

#[test]
fn bunch_colliders_orbit_like_steam() {
    // posiciones de la bola 1 y la 3 respecto a la 2, en los cuadros 3300 y 3318
    for (t, one, three) in
        [(14.0 / 60.0, (-100.7, -41.4), (-32.4, -119.2)), (32.0 / 60.0, (51.0, -122.0), (147.0, -23.0))]
    {
        let [a, b, c] = balls(t);
        for (got, want) in [((a.0 - b.0, a.1 - b.1), one), ((c.0 - b.0, c.1 - b.1), three)] {
            let (dx, dy): (f32, f32) = (got.0 - want.0, got.1 - want.1);
            assert!(dx * dx + dy * dy < 16.0 * 16.0, "{t}: {got:?} {want:?}");
        }
    }
}
