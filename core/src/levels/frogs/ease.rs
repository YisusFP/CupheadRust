// Curvas de EaseUtils usadas por las balas de la tragamonedas (sin libm: el core corre en PSP).
use crate::math::sinf;

/// 2^-x para x >= 0 (aprox. de 3er orden en la parte fraccionaria; error < 1e-3).
fn exp2_neg(x: f32) -> f32 {
    let n = x as i32;
    let f = x - n as f32;
    let mut r = 1.0 - 0.693_147_2 * f + 0.240_226_5 * f * f - 0.055_504_1 * f * f * f + 0.009_618_1 * f * f * f * f;
    let mut i = 0;
    while i < n && i < 60 {
        r *= 0.5;
        i += 1;
    }
    r
}

pub fn ease_out_bounce(start: f32, end: f32, v: f32) -> f32 {
    let d = end - start;
    let mut v = v;
    if v < 372.0 / 1023.0 {
        return d * (7.5625 * v * v) + start;
    }
    if v < 744.0 / 1023.0 {
        v -= 558.0 / 1023.0;
        return d * (7.5625 * v * v + 0.75) + start;
    }
    if v < 930.0 / 1023.0 {
        v -= 837.0 / 1023.0;
        return d * (7.5625 * v * v + 0.9375) + start;
    }
    v -= 21.0 / 22.0;
    d * (7.5625 * v * v + 63.0 / 64.0) + start
}

pub fn ease_out_elastic(start: f32, end: f32, v: f32) -> f32 {
    let d = end - start;
    if v <= 0.0 {
        return start;
    }
    if v >= 1.0 {
        return end;
    }
    let p = 0.3;
    let s = p / 4.0;
    d * exp2_neg(10.0 * v) * sinf((v - s) * 6.283_185_5 / p) + d + start
}

pub fn ease_out_sine(start: f32, end: f32, v: f32) -> f32 {
    start + (end - start) * sinf(v * core::f32::consts::FRAC_PI_2)
}

pub fn ease_in_sine(start: f32, end: f32, v: f32) -> f32 {
    start + (end - start) * (1.0 - crate::math::cosf(v * core::f32::consts::FRAC_PI_2))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn bounce_ends_at_target_and_overshoots_never() {
        assert!((ease_out_bounce(100.0, 0.0, 1.0) - 0.0).abs() < 0.5);
        assert!((ease_out_bounce(100.0, 0.0, 0.0) - 100.0).abs() < 1e-3);
        for i in 0..=100 {
            let y = ease_out_bounce(100.0, 0.0, i as f32 / 100.0);
            assert!((-0.01..=100.01).contains(&y));
        }
    }

    #[test]
    fn elastic_matches_std_powf() {
        for i in 1..100 {
            let v = i as f32 / 100.0;
            let d = 1.0f32;
            let want = d * 2.0f32.powf(-10.0 * v) * ((v - 0.075) * 6.283_185_5 / 0.3).sin() + d;
            assert!((ease_out_elastic(0.0, 1.0, v) - want).abs() < 2e-3, "v={}", v);
        }
    }

    #[test]
    fn sine_eases_cover_range() {
        assert!((ease_out_sine(0.0, 500.0, 1.0) - 500.0).abs() < 1e-2);
        assert!((ease_in_sine(500.0, 0.0, 1.0)).abs() < 1e-2);
    }
}
