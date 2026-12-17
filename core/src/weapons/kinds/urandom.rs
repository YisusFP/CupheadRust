//! UnityEngine.Random (xorshift128, el mismo estado `s0..s3` que graba GoldenMasterMod en las filas `R`).
//! Comprobado con Steam veggies 180243 f3427: desde el estado R de f3426, los valores 9 y 10 dan el angulo
//! (+2.9115) y la velocidad (977.0) del Chaser con `Range(min, max) = max + (min - max) * value`.

pub fn next(s: &mut [u32; 4]) -> u32 {
    let t = s[0] ^ (s[0] << 11);
    s[0] = s[1];
    s[1] = s[2];
    s[2] = s[3];
    s[3] = s[3] ^ (s[3] >> 19) ^ t ^ (t >> 8);
    s[3]
}

/// Random.value en [0, 1].
pub fn value(s: &mut [u32; 4]) -> f32 {
    (next(s) & 0x7F_FFFF) as f32 / 8_388_607.0
}

/// Random.Range(float, float).
pub fn range_f(s: &mut [u32; 4], min: f32, max: f32) -> f32 {
    let v = value(s);
    max + (min - max) * v
}

/// Random.Range(int, int), max exclusivo.
pub fn range_i(s: &mut [u32; 4], min: i32, max: i32) -> i32 {
    if max <= min {
        return min;
    }
    min + (next(s) % (max - min) as u32) as i32
}

/// MathUtils.RandomBool: Random.value > 0.5f.
pub fn random_bool(s: &mut [u32; 4]) -> bool {
    value(s) > 0.5
}
