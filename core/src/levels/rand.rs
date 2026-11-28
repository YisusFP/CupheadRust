// Azar de los jefes (UnityEngine.Random.Range sobre el rng del core).
use crate::rng::next_rand;

pub fn rand01(rng: &mut u32) -> f32 {
    (next_rand(rng) & 0xFFFF) as f32 / 65535.0
}

pub fn rand_range(rng: &mut u32, min: f32, max: f32) -> f32 {
    min + (max - min) * rand01(rng)
}

/// Random.Range(int, int): max exclusivo.
pub fn rand_int(rng: &mut u32, min: i32, max_exclusive: i32) -> i32 {
    if max_exclusive <= min {
        return min;
    }
    min + (next_rand(rng) % (max_exclusive - min) as u32) as i32
}

pub fn rand_bool(rng: &mut u32) -> bool {
    next_rand(rng) & 1 == 1
}

/// KeyValue.ListFromString para patrones tipo "S:1, D:2.8, S:1": (letra, valor).
pub fn parse_kv(s: &str, out: &mut [(u8, f32); 12]) -> usize {
    let mut n = 0;
    for tok in s.split(',') {
        let tok = tok.trim();
        if tok.is_empty() || n >= out.len() {
            continue;
        }
        let b = tok.as_bytes();
        let val = tok.split(':').nth(1).and_then(|v| v.trim().parse::<f32>().ok()).unwrap_or(0.0);
        out[n] = (b[0].to_ascii_uppercase(), val);
        n += 1;
    }
    n
}
