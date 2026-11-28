// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub fn rand01(rng: &mut u32) -> f32 {
    (next_rand(rng) & 0xFFFF) as f32 / 65535.0
}

pub fn rand_range(rng: &mut u32, min: f32, max: f32) -> f32 {
    min + (max - min) * rand01(rng)
}

// MinMax.RandomInt -> Random.Range((int)min, (int)max) con max EXCLUSIVO
pub fn rand_int(rng: &mut u32, min: i32, max_exclusive: i32) -> i32 {
    if max_exclusive <= min {
        return min;
    }
    min + (next_rand(rng) % (max_exclusive - min) as u32) as i32
}

pub fn rand_bool(rng: &mut u32) -> bool {
    next_rand(rng) & 1 == 1
}

pub fn parse_pattern(s: &str, pattern: &mut [u8; 24], delay: &mut [f32; 24]) -> u8 {
    let mut n = 0usize;
    for token in s.split(',') {
        let token = token.trim();
        if token.is_empty() || n >= pattern.len() {
            continue;
        }
        let bytes = token.as_bytes();
        pattern[n] = bytes[0];
        delay[n] = if bytes[0] == b'D' {
            token[1..].trim().parse::<f32>().unwrap_or(0.5)
        } else {
            0.0
        };
        n += 1;
    }
    n as u8
}
