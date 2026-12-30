//! Une el motor del jugador con su Animator (animator.rs) y saca el polvo de carrera (OnRunDust).
use super::animator::{Motor, run_dust, table};
use super::*;

/// Un cuadro del Animator con lo que dejo el motor en este FixedUpdate.
pub(super) fn finish_anim(state: &mut GameState, input: &InputState, dt: f32) {
    let w = crate::weapons::loadout::ws(state);
    let (mut animator, start_y) = (w.animator, w.frame_start.1);
    let motor = Motor {
        look: (input.move_x, input.move_y),
        facing: state.facing,
        dy: state.y - start_y,
        grounded: state.grounded,
        locked: state.locked,
        ducking: state.ducking,
        dashing: state.dash_timer > 0.0,
        acting: state.ex_timer > 0.0,
        shooting: state.is_shooting,
        fired: state.sfx_flags & SFX_SHOOT != 0,
    };
    let prev = (state.anim_id, state.anim_time);
    let now = animator.frame(prev, &motor, dt);
    crate::weapons::loadout::ws(state).animator = animator;
    (state.anim_id, state.anim_time) = now;
    if state.grounded && run_dust(prev, now, dt) {
        let rx = state.x - (state.facing as f32) * 14.0;
        crate::vfx::spawn_vfx(state, VFX_RUN_DUST, 0, rx, state.ground_y + 8.0, 0.0, 0.0, 0.0, 0.0, 1);
    }
}

/// OnParryStart: el clip sale del amuleto (P. Sugar sigue en el parry; Whetstone usa el hacha si aun no la gasto).
pub(super) fn start_parry(state: &mut GameState) {
    let charm = crate::weapons::loadout::charm(state);
    let w = crate::weapons::loadout::ws(state);
    let axe = charm == CHARM_PARRY_ATTACK && !w.whetstone_used;
    w.animator.parry(charm == CHARM_PARRY_PLUS, axe);
}

/// OnDamageTaken: LeaveGround va antes, asi que siempre es Hit_Air (Steam: 8,051 cuadros, ninguno de Hit_Ground).
pub(crate) fn start_hit(state: &mut GameState) {
    crate::weapons::loadout::ws(state).animator.play(table::HIT_HIT_AIR);
}
