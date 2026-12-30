//! Subirse a los columpios y a los vagones. Las reglas son las de `Rider` (`levels/rider.rs`); aqui solo va cuales
//! superficies hay y el golpe de la locomotora, que lanza al jugador por los aires.
use super::super::pit;
use super::coaster::{N_TOPS, TRACK_Y};
use super::*;

/// Superficies: primero los columpios y despues el tren (enganche, vagones y trompa).
pub(super) const N_RIDES: usize = N_SEATS + N_TOPS;
/// Las que se atraviesan con abajo + salto (`canFallThrough`): los columpios y el enganche.
const N_LOOSE: usize = N_SEATS + 1;
/// `OnPitKnockUp(y, 0.85)`.
const KNOCK_SCALE: f32 = 0.85;

impl ClownState {
    /// La superficie `i`, si existe ahora mismo.
    pub(super) fn ride(&self, i: usize) -> Option<MovingPlatform> {
        if i < N_SEATS { self.seat(i) } else { self.train.car(i - N_SEATS) }
    }

    fn before_player(&mut self, state: &mut GameState) {
        let mut rider = self.rider;
        if core::mem::take(&mut self.knock) && state.hp > 0 {
            pit::knock_up(state, TRACK_Y);
            state.y_norm *= KNOCK_SCALE;
            rider.clear();
        }
        rider.before_player(state, N_RIDES, FLOOR, |i| self.ride(i));
        if state.grounded && rider.ride >= 0 {
            state.x = state.x.clamp(X_BOUNDS.0, X_BOUNDS.1); // no lo saca de la arena
        }
        self.rider = rider;
    }

    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let mut rider = self.rider;
        rider.after_player(state, N_RIDES, FLOOR, |i| self.ride(i));
        self.rider = rider;
    }
}

/// El jugador esta parado sobre un columpio o el enganche (los vagones no se atraviesan hacia abajo).
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, N_LOOSE, |i| g.ride(i))
}

/// Abajo + salto sobre uno de ellos: cae hacia el suelo sin volver a aterrizar en el mismo asiento.
pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, N_LOOSE, FLOOR);
    game(state).rider = rider;
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    g.before_player(state);
    *game(state) = g;
}
