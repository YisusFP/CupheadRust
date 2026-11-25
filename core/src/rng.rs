pub fn next_rand(seed: &mut u32) -> u32 {
    let mut x = if *seed == 0 { 0x12345678 } else { *seed };
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *seed = x;
    x
}
