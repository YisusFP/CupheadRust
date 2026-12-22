//! Ayudas de texto y tiempo para los patrones y los animadores.
use crate::math::floorf;

/// Un Animator con salida en `exitTime = 0` cambia al terminar la vuelta del clip en curso: cuanto dura en total
/// una espera `wait` sobre un clip en bucle de `period` segundos.
pub fn snap(wait: f32, period: f32) -> f32 {
    (floorf(wait / period + 0.001) + 1.0) * period
}

/// Elemento `i` de una lista separada por comas, dando la vuelta.
pub fn token(list: &str, i: usize) -> &str {
    let n = list.split(',').count();
    list.split(',').nth(i % n).unwrap_or("")
}

pub fn count(list: &str) -> usize {
    list.split(',').count()
}

/// Numero al principio de `s` (0 si no lo hay). `core` sabe leer f32 sin `alloc`.
pub fn num(s: &str) -> f32 {
    s.trim().parse::<f32>().unwrap_or(0.0)
}

/// Cuenta atras; `true` cuando vence.
pub fn expired(t: &mut f32, dt: f32) -> bool {
    *t -= dt;
    *t <= 1e-4
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn snap_matches_steam_mouth_and_anticipation_times() {
        // traza 223940: boca abierta 40 cuadros con mouthHold .5; espera D0.6 sobre el bucle de 2 cuadros
        assert!((snap(0.5, 1.0 / 6.0) - 4.0 / 6.0).abs() < 1e-5);
        assert!((snap(0.6, 1.0 / 12.0) - 8.0 / 12.0).abs() < 1e-5);
        assert_eq!((token("a,b", 3), count("a,b,c")), ("b", 3));
    }
}
