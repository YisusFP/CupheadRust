// Tipos y muestreo comunes de los colliders animados que genera tools/gen_colliders.py.
// Col/ColE = BoxCollider2D (offset x, y, tamano x, y); Cir/CirE = CircleCollider2D (offset x, y, radio).
// La variante E trae ademas m_Enabled del fotograma.

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Col(pub f32, pub f32, pub f32, pub f32);
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ColE(pub bool, pub f32, pub f32, pub f32, pub f32);
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Cir(pub f32, pub f32, pub f32);
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct CirE(pub bool, pub f32, pub f32, pub f32);

/// Fotograma `t` segundos despues de empezar el clip; con bucle da la vuelta y sin bucle se queda en el ultimo.
pub fn frame<T: Copy>(rows: &[T], hz: f32, t: f32, looped: bool) -> T {
    let n = rows.len();
    let k = (t.max(0.0) * hz) as usize;
    rows[if looped { k % n } else { k.min(n - 1) }]
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn frame_loops_or_holds_last() {
        let rows = [Cir(0.0, 0.0, 1.0), Cir(0.0, 0.0, 2.0), Cir(0.0, 0.0, 3.0)];
        assert_eq!(frame(&rows, 24.0, 0.05, false).2, 2.0);
        assert_eq!(frame(&rows, 24.0, 9.0, false).2, 3.0);
        assert_eq!(frame(&rows, 24.0, 4.0 / 24.0, true).2, 2.0);
    }
}
