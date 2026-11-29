// Comprueba que las tablas generadas por tools/gen_animator.py (anim_*_gen.rs) coinciden con las que se
// escribieron a mano en anim.rs: duracion de cada clip y estado al que pasa solo al terminar.
use super::anim::{NONE, SHORT_LEN, SHORT_NEXT, TALL_LEN, TALL_NEXT};
use crate::animctl::AnimTable;

fn check(table: &AnimTable, names: &[u8], len: &[f32], next: &[u8]) {
    for (id, &g) in names.iter().enumerate() {
        let st = &table.states[g as usize];
        assert!((st.len - len[id]).abs() < 1e-3, "estado {id}: len {} vs {}", st.len, len[id]);
        let auto = st.trans.iter().find(|t| t.has_exit && t.conds.is_empty());
        match (auto, next[id]) {
            (None, n) => assert_eq!(n, NONE, "estado {id}: la tabla generada no tiene salida automatica"),
            (Some(t), n) => assert!(n != NONE && names[n as usize] == t.to, "estado {id}: destino {} vs {}", t.to, n),
        }
    }
}

#[test]
fn short_generated_table_matches_hand_written() {
    use super::anim_short_gen::*;
    let names = [
        S_IDLE,
        S_RAGE,
        S_RAGE_ANTICIPATE_LOOP,
        S_RAGE_ANTICIPATE_END,
        S_RAGE_ATTACK_LOOP,
        S_RAGE_ATTACK_END,
        S_CLAP,
        S_CLAP_SHOOT,
        S_CLAP_END,
        S_ROLL,
        S_ROLL_DELAY,
        S_ROLL_START,
        S_ROLL_LOOP,
        S_ROLL_END,
        S_CLAP_DELAY,
        S_INTRO_START,
        S_INTRO,
        S_INTRO_LOOP,
        S_INTRO_END,
    ];
    check(&TABLE, &names, &SHORT_LEN, &SHORT_NEXT);
}

#[test]
fn tall_generated_table_matches_hand_written() {
    use super::anim_tall_gen::*;
    let names = [
        S_IDLE,
        S_FAN,
        S_FAN_ATTACK,
        S_FAN_END,
        S_SPIT,
        S_SPIT_BUILDUP,
        S_SPIT_DELAY,
        S_SPIT_DELAY_END,
        S_SPIT_SHOOT,
        S_SPIT_SHOOT_REPEAT,
        S_SPIT_SHOOT_END,
        S_MORPH,
        S_MORPH_END,
        S_MORPH_LOOP,
        S_INTRO_START,
        S_INTRO,
    ];
    check(&TABLE, &names, &TALL_LEN, &TALL_NEXT);
}
