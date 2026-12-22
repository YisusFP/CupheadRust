//! El carrito de la lata rota (no se atraviesa) y la repisa que aparece al reventar la lata (`canFallThrough`).
//!
//! `can_drop_through` y `drop_through` quedan listas; `player/update.rs` todavia no las llama para este nivel.
use super::attacks::{Action, SHELF_AT};
use super::*;

/// `CartPlatform/Platform`: centro (x + 19.66, -237.63), semiejes 139.22 x 5.83.
const CART_DX: f32 = 19.66;
pub const CART_TOP: f32 = -231.8;
const CART_HALF: f32 = 139.22;
/// `wall_bg_platform`: tapa en y = 30, de -525 a 525.
pub const SHELF_TOP: f32 = 30.0;
const SHELF_HALF: f32 = 525.0;
/// `CartPlatform/Pusher`: centro (x + 18.44, -238.5), semiejes 143.87 x 4.94.
const PUSH: (f32, f32, f32, f32) = (18.44, -238.5, 143.87, 4.94);
const N: usize = 2;
const SHELF: usize = 1;

fn cart(g: &MouseState) -> bool {
    matches!(g.stage, Stage::Broken | Stage::Transform)
}

pub fn shelf(g: &MouseState) -> bool {
    match g.stage {
        Stage::Can => false,
        Stage::Explode => matches!(g.can.action, Action::Explode) && g.can.t >= SHELF_AT,
        Stage::Broken | Stage::Transform => true,
        Stage::Cat => g.cat.t < cat::WALL_GONE,
    }
}

pub fn surface(g: &MouseState, i: usize) -> Option<MovingPlatform> {
    match i {
        0 => cart(g).then(|| MovingPlatform::new(g.broken.x + CART_DX, CART_TOP, CART_HALF)),
        SHELF => shelf(g).then(|| MovingPlatform::new(0.0, SHELF_TOP, SHELF_HALF)),
        _ => None,
    }
}

/// El carrito aparta de lado al jugador que esta en el suelo.
fn push(g: &MouseState, state: &mut GameState) {
    if !cart(g) {
        return;
    }
    let (py, hw, hh) = player_combat_box(state);
    let x = g.broken.x + PUSH.0;
    if box_box(state.x, py, hw, hh, x, PUSH.1, PUSH.2, PUSH.3) {
        let reach = PUSH.2 + hw;
        state.x = if state.x < x { x - reach } else { x + reach };
    }
}

pub fn platforms_before_player(state: &mut GameState) {
    let g = *game(state);
    let mut rider = g.rider;
    rider.before_player(state, N, FLOOR, |i| surface(&g, i));
    game(state).rider = rider;
}

/// Anota sobre que quedo el jugador, antes de mover el carrito.
pub fn after_player(g: &mut MouseState, state: &mut GameState) {
    let copy = *g;
    g.rider.after_player(state, N, FLOOR, |i| surface(&copy, i));
    push(&copy, state);
}

#[allow(dead_code)]
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.riding(N) == Some(SHELF) && g.rider.can_drop_through(state, N, |i| surface(g, i))
}

#[allow(dead_code)]
pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, N, FLOOR);
    game(state).rider = rider;
}
