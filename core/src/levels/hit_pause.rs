//! `DamageReceiver.pauseAnim_cr`: cada golpe de una super (`DamageSource.Super`) apaga el Animator del que lo recibe durante
//! `ENEMY_HIT_PAUSE_TIME` = 0,15 s y sacude la camara (10, 0,6 s). Las corrutinas siguen: sus `WaitForSeconds` cuentan y las
//! que esperan al Animator se quedan esperando. Goopy y su lapida tampoco se mueven (`hitPauseCoefficient`).
use crate::types::*;

/// Cuadros de 0,15 s.
const FRAMES: u8 = 9;

/// Se llama con el dano ya aplicado, como la corrutina, que empieza despues de `OnDamageTaken`.
pub fn hit(state: &mut GameState, held: &mut u8, dmg: f32) {
    if crate::weapons::loadout::from_super(state, dmg) {
        start(state, held);
    }
}

pub fn start(state: &mut GameState, held: &mut u8) {
    *held = FRAMES;
    crate::vfx::trigger_shake(state, 10.0, 0.6);
}

/// Un cuadro del Animator: `true` si sigue apagado.
pub fn step(held: &mut u8) -> bool {
    let off = *held > 0;
    *held = held.saturating_sub(1);
    off
}
