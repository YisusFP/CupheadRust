// Que animaciones van a hacer falta pronto (para que C++ cargue solo eso; ver devil_assets.cpp).
// El codigo original ya sabe el siguiente ataque: la lista de patrones es fija y el lado de la bomba
// se sortea al terminar el ataque anterior.
use super::*;

pub const DEVIL_UPCOMING_MAX: usize = 4;

#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct DevilUpcoming {
    pub p1: [u8; DEVIL_UPCOMING_MAX], // indices de DevilP1Anim
    pub p3: [u8; DEVIL_UPCOMING_MAX], // indices de DevilP3Anim
    pub n1: u8,
    pub n3: u8,
}

impl DevilUpcoming {
    fn add1(&mut self, a: u8) {
        if (self.n1 as usize) < DEVIL_UPCOMING_MAX {
            self.p1[self.n1 as usize] = a;
            self.n1 += 1;
        }
    }
    fn add3(&mut self, a: u8) {
        if (self.n3 as usize) < DEVIL_UPCOMING_MAX {
            self.p3[self.n3 as usize] = a;
            self.n3 += 1;
        }
    }
}

/// Primer clip del siguiente ataque de la Fase 1 (Head / Clap / Pitchfork).
pub fn next_p1_attack_anim(d: &DevilState) -> u8 {
    match MAIN_PATTERNS[(d.pattern_idx as usize) % MAIN_PATTERNS.len()] {
        0 => {
            if d.spider_next {
                ANIM_SPIDER_START
            } else {
                ANIM_DRAGON_START
            }
        }
        1 => ANIM_RAM_START,
        _ => ANIM_TRIDENT_START,
    }
}

/// Clip de la cabeza del siguiente ataque de la Fase 2 (bomba izq/der o espiral).
pub fn next_p2_head_anim(d: &DevilState) -> u8 {
    match d.sub_phase {
        3 => {
            if d.bomb_on_left {
                P3_HEAD_BOMB_L
            } else {
                P3_HEAD_BOMB_R
            }
        }
        4 => P3_HEAD_SPIRAL,
        _ => {
            if GIANT_HEAD_PATTERNS[(d.p3_pattern_idx as usize) % GIANT_HEAD_PATTERNS.len()] == 0 {
                if d.bomb_on_left {
                    P3_HEAD_BOMB_L
                } else {
                    P3_HEAD_BOMB_R
                }
            } else {
                P3_HEAD_SPIRAL
            }
        }
    }
}

pub fn devil_upcoming_of(state: &GameState) -> DevilUpcoming {
    let d = &state.devil;
    let mut u = DevilUpcoming::default();
    let pending = phase_change_requested(state);
    match d.boss_state {
        DEVIL_STATE_INTRO..=DEVIL_STATE_PITCHFORK => {
            if pending {
                u.add1(ANIM_DEATH_START);
            } else if d.boss_state == DEVIL_STATE_IDLE || d.boss_state == DEVIL_STATE_INTRO {
                // el ataque actual ya termino: se suelta y se trae el siguiente durante la vuelta de Idle
                u.add1(next_p1_attack_anim(d));
            }
        }
        DEVIL_STATE_END_P1 | DEVIL_STATE_P2_TRANS => {
            u.add3(P3_HEAD_IDLE);
            u.add3(next_p2_head_anim(d)); // primer ataque de la cabeza
        }
        DEVIL_STATE_P2_GIANT => {
            u.add3(P3_HEAD_IDLE);
            if pending {
                u.add3(P3_HEAD_TRANS_A);
            } else if d.p3_head_anim == P3_HEAD_IDLE {
                u.add3(next_p2_head_anim(d));
            }
        }
        DEVIL_STATE_P3_HANDS => {
            u.add3(P3_HEAD_GRIMACE);
            if pending {
                u.add3(P3_HEAD_TRANS_B);
            }
        }
        _ => {
            u.add3(P3_HEAD_CRY_START);
        }
    }
    u
}

/// FFI: rellena `out`; devuelve 0 si no es el nivel del Diablo.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn devil_upcoming(state: *const GameState, out: *mut DevilUpcoming) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_DEVIL {
        return 0;
    }
    unsafe { core::ptr::write(out, devil_upcoming_of(st)) };
    1
}

const _: () = assert!(core::mem::size_of::<DevilUpcoming>() == 10);

#[cfg(test)]
mod tests {
    use super::*;
    use core::mem::MaybeUninit;

    #[test]
    fn idle_asks_for_the_next_attack_and_pending_asks_for_death() {
        let mut s = MaybeUninit::<GameState>::uninit();
        crate::game_init_devil(s.as_mut_ptr(), 3);
        let mut s = unsafe { s.assume_init() };
        s.devil.boss_state = DEVIL_STATE_IDLE;
        let u = devil_upcoming_of(&s);
        assert_eq!(u.n1, 1);
        assert_eq!(u.p1[0], next_p1_attack_anim(&s.devil));
        s.enemy.hp = DEVIL_P1_END_HP - 1.0;
        assert_eq!(devil_upcoming_of(&s).p1[0], ANIM_DEATH_START);
    }
}
