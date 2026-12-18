// Eleccion del siguiente patron de The Devil y del tipo de trinche (DevilLevelSittingDevil)
// Extraido de flames.rs (sin cambios de logica).
use super::*;

pub(crate) fn next_pitchfork_attack_type(state: &mut GameState) -> u8 {
    const P0: [u8; 3] = [4, 6, 5];
    const P1: [u8; 4] = [5, 4, 6, 4];
    const P2: [u8; 3] = [4, 5, 6];
    let seq: &[u8] = match state.devil.pitchfork_group {
        0 => &P0,
        1 => &P1,
        _ => &P2,
    };
    state.devil.pitchfork_idx = (state.devil.pitchfork_idx + 1) % (seq.len() as u8);
    seq[state.devil.pitchfork_idx as usize]
}

pub(crate) fn start_next_pattern(state: &mut GameState) {
    #[allow(unused_mut)]
    let mut pat = MAIN_PATTERNS[(state.devil.pattern_idx as usize) % MAIN_PATTERNS.len()];
    #[cfg(test)]
    if let Some(k) = super::super::sync::next_attack() {
        // Golden Master: patron (y cabeza/lado) que Steam ataco en este momento
        let want = match k {
            0..=2 => 0,
            3 => 1,
            _ => 2,
        };
        let n = MAIN_PATTERNS.len();
        if let Some(j) = (0..n).map(|j| (state.devil.pattern_idx as usize + j) % n).find(|&j| MAIN_PATTERNS[j] == want)
        {
            state.devil.pattern_idx = j as u8;
            pat = want;
        }
        if want == 0 {
            state.devil.spider_next = k == 0;
        }
        super::super::sync::set_dragon_left(k == 1);
    }
    state.devil.pattern_idx = (state.devil.pattern_idx + 1) % (MAIN_PATTERNS.len() as u8);
    state.devil.sub_phase = 0;
    state.devil.state_timer = 0.0;
    state.enemy.anim_time = 0.0;

    match pat {
        0 => {
            if state.devil.spider_next {
                state.devil.spider_next = false;
                state.devil.boss_state = DEVIL_STATE_SPIDER;
                state.devil.body_anim = ANIM_SPIDER_START;
                state.devil.spider_attacks_left = 3 + (next_rand(&mut state.rng) % 3) as u8; // Random.Range(3, 6)
                state.devil.sfx_flags |= DEVIL_SFX_SPIDER_INTRO;
            } else {
                state.devil.spider_next = true;
                state.devil.boss_state = DEVIL_STATE_DRAGON;
                state.devil.body_anim = ANIM_DRAGON_START;
                state.devil.dragon_left = rand_bool(&mut state.rng);
                #[cfg(test)]
                if let Some(l) = super::super::sync::take_dragon_left() {
                    state.devil.dragon_left = l; // Golden Master: isLeft de dragon_cr
                }
                state.devil.dragon_state = 0;
                state.devil.sfx_flags |= DEVIL_SFX_DRAGON_START;
            }
        }
        1 => {
            state.devil.boss_state = DEVIL_STATE_CLAP;
            state.devil.body_anim = ANIM_RAM_START;
            state.devil.sfx_flags |= DEVIL_SFX_RAM_START;
        }
        _ => {
            state.devil.boss_state = DEVIL_STATE_PITCHFORK;
            state.devil.body_anim = ANIM_TRIDENT_START;
            state.devil.trident_parts_on = false;
        }
    }
}
