//! Sorteos con semilla. Cada uno sale de (semilla, tema, turno) sin estado: agregar un tema no mueve los demas.
//!
//! No usa `rng.rs` a proposito: si ese generador cambiara, los codigos ya compartidos darian otro reto.

pub const TOPIC_BOSSES: u32 = 1;
pub const TOPIC_SHOT_A: u32 = 2;
pub const TOPIC_SHOT_B: u32 = 3;
pub const TOPIC_SUPER: u32 = 4;
pub const TOPIC_CHARM: u32 = 5;

const STEP: u32 = 0x9E37_79B9;

/// Finalizador de MurmurHash3: semillas seguidas dan valores sin parecido.
fn mix(mut h: u32) -> u32 {
    h ^= h >> 16;
    h = h.wrapping_mul(0x85EB_CA6B);
    h ^= h >> 13;
    h = h.wrapping_mul(0xC2B2_AE35);
    h ^ (h >> 16)
}

/// Entero en `0..n`.
pub fn draw(seed: u32, topic: u32, turn: u32, n: u32) -> u32 {
    let h = mix(mix(seed ^ topic.wrapping_mul(STEP)).wrapping_add((turn + 1).wrapping_mul(STEP)));
    ((u64::from(h) * u64::from(n)) >> 32) as u32
}

/// Baraja `items` en su sitio (Fisher-Yates).
pub fn shuffle(seed: u32, topic: u32, items: &mut [u8]) {
    for i in (1..items.len()).rev() {
        items.swap(i, draw(seed, topic, i as u32, i as u32 + 1) as usize);
    }
}

/// Otra semilla a partir de esta, para pedir un reto nuevo.
pub fn next_seed(seed: u32) -> u32 {
    mix(seed.wrapping_add(STEP))
}
