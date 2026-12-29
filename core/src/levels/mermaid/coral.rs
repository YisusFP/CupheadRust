//! El coral de la cueva lastima: los dos `PolygonCollider2D` de `ScrollingCoral/ClusterBottom` (`BasicDamageDealingObject`),
//! una franja en el techo y otra en el suelo que dejan un paso ondulado, el mismo que sigue la cabeza.
use super::head::PERIOD;
use super::*;
use crate::math::floorf;

/// Borde de abajo y borde de arriba, de izquierda a derecha, con el coral sin mover.
struct Strip {
    low: &'static [(f32, f32)],
    high: &'static [(f32, f32)],
}

const LEFT: f32 = 674.0;
const ROOF: Strip = Strip {
    low: &[(700.0, 382.7), (1507.3, 185.8), (2107.0, 298.2), (2679.1, 176.4), (3470.5, 378.1), (3551.1, 498.7)],
    high: &[(700.0, 382.7), (775.9, 526.7), (2566.9, 373.4), (3551.1, 498.7)],
};
const FLOOR: Strip = Strip {
    low: &[(674.1, -185.4), (794.4, -318.3), (2522.4, -446.8), (3610.4, -308.9)],
    high: &[
        (674.1, -185.4),
        (869.6, -140.0),
        (1499.9, -277.8),
        (2088.4, -193.6),
        (2645.7, -298.0),
        (3581.7, -151.2),
        (3610.4, -308.9),
    ],
};

/// Alturas menor y mayor de un borde entre `l` y `r`; `(f32::MAX, f32::MIN)` si no llega ahi.
/// Sin `Option<(f32, f32)>`: en PSP se puede comparar el hueco sin valor de `None`, y con un NaN la consola se apaga.
fn span(edge: &[(f32, f32)], l: f32, r: f32) -> (f32, f32) {
    let (mut lo, mut hi) = (f32::MAX, f32::MIN);
    for w in edge.windows(2) {
        let ((xa, ya), (xb, yb)) = (w[0], w[1]);
        let (a, b) = (l.max(xa), r.min(xb));
        if a > b {
            continue;
        }
        let at = |x: f32| ya + (yb - ya) * (x - xa) / (xb - xa);
        let (ya, yb) = (at(a), at(b));
        (lo, hi) = (lo.min(ya).min(yb), hi.max(ya).max(yb));
    }
    (lo, hi)
}

impl Strip {
    fn touches(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        let (low, high) = (span(self.low, x - hw, x + hw).0, span(self.high, x - hw, x + hw).1);
        low < y + hh && high > y - hh
    }
}

impl MermaidState {
    /// La caja `(x, y, hw, hh)` toca el coral. Las copias van una tras otra cada [`PERIOD`] desde la primera.
    pub(super) fn coral_touches(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        let h = &self.head;
        if matches!(h.act, head::OFF | head::INTRO) {
            return false;
        }
        let at = x + h.scroll;
        let copy = floorf((at + hw - LEFT) / PERIOD);
        // el final de una copia pisa el principio de la siguiente
        [copy, copy - 1.0].into_iter().filter(|&k| k >= 0.0).any(|k| {
            let x = at - k * PERIOD;
            ROOF.touches(x, y, hw, hh) || FLOOR.touches(x, y, hw, hh)
        })
    }
}
