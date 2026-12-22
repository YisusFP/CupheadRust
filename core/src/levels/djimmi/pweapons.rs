//! Proyectiles del avion de Djimmi: delegados en `crate::plane::fight`.
use super::player;
use crate::types::GameState;

pub fn update(state: &mut GameState, dt: f32) {
    player::update_bullets(state, dt);
}
