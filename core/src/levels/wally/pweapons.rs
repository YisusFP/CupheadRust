//! Proyectiles del avion de Wally: delegados en `crate::plane::fight`.
use super::plane;
use crate::types::GameState;

pub fn update(state: &mut GameState, dt: f32) {
    plane::update_bullets(state, dt);
}
