// Reproduce las transiciones automaticas (Has Exit Time) de animator_level_frogs_short/tall:
// el codigo original solo dispara triggers o hace Play(); al terminar un clip el Animator pasa
// solo al siguiente estado. Sin esto la rana se queda congelada en el ultimo fotograma.
// Tambien da la BoxCollider2D del fotograma actual (los clips animan m_Offset/m_Size).
use super::colliders::*;
use super::short::*;
use super::tall::*;
use super::sim::TA_MORPH;

/// Clap_Delay (bucle de espera entre aplausos): estado que el codigo nunca pide directamente.
pub const SA_CLAP_DELAY: u8 = 14;
/// Morph_Loop de la rana alta (tras Morph, hasta OnMorphContinue).
pub const TA_MORPH_WAIT: u8 = 13;
const NONE: u8 = 255;

// duracion de cada clip (m_StopTime), indexada por SA_* / TA_*
const SHORT_LEN: [f32; 15] = [
    1.4999996, 0.875, 0.125, 0.29166666, 0.3333333, 1.1666666, 1.0833333, 0.45833328, 1.2083333, 1.2499998,
    0.125, 0.25, 0.3333333, 0.9166668, 0.125,
];
const TALL_LEN: [f32; 14] = [
    1.4999996, 2.1666665, 0.375, 1.6666662, 0.5833334, 0.6666667, 0.125, 0.125, 0.3333333, 0.125, 0.5416666,
    0.16666667, 1.0416667, 0.125,
];
// siguiente estado al terminar el clip (NONE = el clip se repite)
const SHORT_NEXT: [u8; 15] = [
    NONE,                // Idle
    SA_RAGE_ANTIC_LOOP,  // Rage
    NONE,                // Rage_Anticipate_Loop (espera OnRageAttack)
    SA_RAGE_ATTACK_LOOP, // Rage_Anticipate_End
    NONE,                // Rage_Attack_Loop (espera OnRageEnd)
    SA_IDLE,             // Rage_Attack_End
    SA_CLAP_DELAY,       // Clap
    SA_CLAP_DELAY,       // Clap_Shoot (Clapping = true)
    SA_IDLE,             // Clap_End
    SA_ROLL_DELAY,       // Roll
    NONE,                // Roll_Delay (espera OnRollContinue)
    SA_ROLLING_LOOP,     // Roll_Start
    NONE,                // Roll_Loop
    SA_IDLE,             // Roll_End
    NONE,                // Clap_Delay
];
const TALL_NEXT: [u8; 14] = [
    NONE,             // Idle
    TA_FAN_ATTACK,    // Fan
    NONE,             // Fan_Attack (espera OnFanEnd)
    TA_IDLE,          // Fan_End
    TA_SPIT_BUILDUP,  // Spit
    TA_SPIT_DELAY,    // Spit_Buildup
    NONE,             // Spit_Delay (espera OnFireflyStart)
    TA_SPIT_SHOOT,    // Spit_Delay_End
    NONE,             // Spit_Shoot (el codigo elige Repeat/End)
    TA_SPIT_BUILDUP,  // Spit_Shoot_Repeat
    TA_IDLE,          // Spit_Shoot_End
    TA_MORPH_WAIT,    // Morph
    NONE,             // Morph_End (la rana alta se oculta al terminar)
    NONE,             // Morph_Loop
];

fn resolve(len: &[f32], next: &[u8], mut a: u8, mut t: f32) -> (u8, f32) {
    let mut guard = 0;
    while (a as usize) < len.len() && next[a as usize] != NONE && t >= len[a as usize] && guard < 16 {
        t -= len[a as usize];
        a = next[a as usize];
        guard += 1;
    }
    if (a as usize) < len.len() && next[a as usize] == NONE && len[a as usize] > 0.0 {
        t %= len[a as usize];
    }
    (a, t.max(0.0))
}

/// Estado de animacion que se ve de verdad (anim pedida + tiempo desde que se pidio).
pub fn resolve_short(a: u8, t: f32) -> (u8, f32) {
    resolve(&SHORT_LEN, &SHORT_NEXT, a, t)
}
pub fn resolve_tall(a: u8, t: f32) -> (u8, f32) {
    resolve(&TALL_LEN, &TALL_NEXT, a, t)
}

fn frame(tab: &[Col], t: f32) -> Col {
    let i = ((t * 24.0) as usize).min(tab.len() - 1);
    tab[i]
}

/// Collider de la rana baja (offset x, y, tamano x, y en espacio local, sin voltear).
pub fn short_col(a: u8, t: f32) -> Col {
    let (a, t) = resolve_short(a, t);
    frame(SHORT_COLS[(a as usize).min(SHORT_COLS.len() - 1)], t)
}
pub fn tall_col(a: u8, t: f32) -> Col {
    let (a, t) = resolve_tall(a, t);
    frame(TALL_COLS[(a as usize).min(TALL_COLS.len() - 1)], t)
}

/// Collider de la llama del bisonte (Flame) segun el tiempo desde "Big" (negativo = llama chica).
pub fn bison_flame_col(big_t: f32) -> Col {
    if big_t < 0.0 {
        return Col(0.0, 70.0, 70.0, 140.0);
    }
    let large = BISON_FLAME_COLS[0];
    let len = large.len() as f32 / 24.0;
    if big_t < len {
        frame(large, big_t)
    } else {
        let lp = BISON_FLAME_COLS[1];
        frame(lp, (big_t - len) % (lp.len() as f32 / 24.0))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn roll_start_continues_into_roll_delay_instead_of_freezing() {
        assert_eq!(resolve_short(SA_ROLL_START, 2.0).0, SA_ROLL_DELAY);
        assert_eq!(resolve_short(SA_CLAP_SHOOT, 0.6).0, SA_CLAP_DELAY);
        assert_eq!(resolve_short(SA_RAGE_ATTACK_END, 3.0).0, SA_IDLE);
        assert_eq!(resolve_tall(TA_SPIT_SHOOT_END, 1.0).0, TA_IDLE);
        assert_eq!(resolve_tall(TA_MORPH, 0.5).0, TA_MORPH_WAIT);
    }

    #[test]
    fn rolling_collider_is_low_and_rage_punch_is_wide() {
        let c = short_col(SA_ROLLING_LOOP, 0.1);
        assert!(c.3 < 220.0 && c.1 < 100.0);
        let p = short_col(SA_RAGE_ATTACK_LOOP, 0.0);
        assert!(p.2 > 400.0);
        assert!(bison_flame_col(1.0).3 > 600.0);
    }
}
