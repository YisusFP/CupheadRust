// Extraido de mod.rs (sin cambios de logica).
use super::*;

/// `p = CurrentPropertyState.jump` capturado por jump_cr al empezar el ciclo (ver diff.rs).
pub(super) fn jump_cfg(state: &GameState, s: &SlimeState) -> &'static JumpProps {
    // El grande solo vive en BigSlime/Tombstone (mismas propiedades): no depende del valor capturado.
    jump_props(state, if s.mode == MODE_SMALL { s.jump_state } else { JS_BIG })
}

pub(super) fn max_x(big: bool) -> f32 {
    if big { 500.0 } else { 560.0 } // scene_level_slime.unity (BigSlime / Slime)
}

pub(super) fn anim(big: bool, small: u8, big_id: u8) -> u8 {
    if big { big_id } else { small }
}

pub(super) fn set_anim(s: &mut SlimeState, id: u8) {
    if s.anim != id {
        s.anim = id;
        s.anim_time = 0.0;
    }
}

pub(super) fn squish_start(big: bool) -> u8 {
    anim(big, A_SMALL_SQUISH_START, A_BIG_SQUISH_START)
}

pub(super) fn squish_loop(big: bool) -> u8 {
    anim(big, A_SMALL_SQUISH_LOOP, A_BIG_SQUISH_LOOP)
}

pub(super) fn squish_end(big: bool) -> u8 {
    anim(big, A_SMALL_SQUISH_END, A_BIG_SQUISH_END)
}

pub(super) fn jump_up(big: bool) -> u8 {
    anim(big, A_SMALL_JUMP_UP, A_BIG_JUMP_UP)
}

pub(super) fn air_down(big: bool) -> u8 {
    anim(big, A_SMALL_AIR_DOWN, A_BIG_AIR_DOWN)
}

pub(super) fn up_turn(big: bool) -> u8 {
    anim(big, A_SMALL_JUMP_UP_TURN, A_BIG_JUMP_UP_TURN)
}

pub(super) fn down_turn(big: bool) -> u8 {
    anim(big, A_SMALL_AIR_DOWN_TURN, A_BIG_AIR_DOWN_TURN)
}

pub(super) fn in_punch_position(state: &GameState, s: &SlimeState) -> bool {
    let big = s.mode == MODE_BIG;
    let (min_x, max_x_punch) = if big { (-425.0, 200.0) } else { (-1000.0, 200.0) };
    let x = state.enemy.x;
    if state.x > x { x > min_x && x < max_x_punch } else { x > -max_x_punch && x < -min_x }
}
