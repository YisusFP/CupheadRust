//! Subirse a los columpios y a los vagones: superficies de un solo sentido que arrastran a quien va encima.
//!
//! Mismas reglas y mismo orden que `custom/platforms.rs`: `before_player` antes del motor y `after_player` despues.
use super::super::pit;
use super::coaster::{N_CARS, TRACK_Y};
use super::*;

/// Superficies: primero los columpios y despues los vagones.
pub(super) const N_RIDES: usize = N_SEATS + N_CARS;
/// `OnPitKnockUp(y, 0.85)`.
const KNOCK_SCALE: f32 = 0.85;
const SUPPORT_EPS: f32 = 0.1;

/// `LeaveGround(true)`: deja de estar apoyado, con la ventana de coyote abierta.
fn leave_ground(state: &mut GameState) {
    crate::player::reset_super_and_ex(state);
    state.grounded = false;
    state.y_norm = 0.0;
    state.ground_y = FLOOR;
    state.jump_timer = -crate::player::COYOTE_TIME;
}

impl ClownState {
    /// La superficie `i`, si existe ahora mismo.
    pub(super) fn ride(&self, i: usize) -> Option<MovingPlatform> {
        if i < N_SEATS { self.seat(i) } else { self.train.car(i - N_SEATS) }
    }

    fn riding(&self) -> Option<MovingPlatform> {
        usize::try_from(self.ride).ok().filter(|i| *i < N_RIDES).and_then(|i| self.ride(i))
    }

    fn before_player(&mut self, state: &mut GameState) {
        if core::mem::take(&mut self.knock) && state.hp > 0 {
            pit::knock_up(state, TRACK_Y);
            state.y_norm *= KNOCK_SCALE;
            self.ride = -1;
            self.ignore_ride = -1;
        }
        if state.grounded {
            self.ignore_ride = -1;
            match self.riding() {
                Some(p) => {
                    p.carry_player(state);
                    state.x = state.x.clamp(X_BOUNDS.0, X_BOUNDS.1); // no lo saca de la arena
                }
                None if self.ride >= 0 => {
                    self.ride = -1;
                    leave_ground(state);
                }
                None => state.ground_y = FLOOR,
            }
            return;
        }
        if let Ok(j) = usize::try_from(self.ignore_ride) {
            match self.ride(j) {
                Some(p) if p.in_reach(state.x) && state.y >= p.top_y() - super::super::platform::LAND_TOLERANCE => {}
                _ => self.ignore_ride = -1,
            }
        }
        // en el aire, la tapa mas alta que lo sostiene (excepto la que acaba de atravesar)
        let tops = (0..N_RIDES)
            .filter(|&i| i as i8 != self.ignore_ride)
            .filter_map(|i| self.ride(i)?.try_land(state.x, state.y));
        state.ground_y = tops.fold(FLOOR, f32::max);
    }

    /// Anota sobre que quedo parado, o lo suelta si camino fuera del borde.
    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let before = core::mem::replace(&mut self.ride, -1);
        if !state.grounded || state.ground_y <= FLOOR + SUPPORT_EPS {
            return;
        }
        let holds = |g: &Self, i: usize| {
            g.ride(i).is_some_and(|p| p.in_reach(state.x) && (state.ground_y - p.top_y()).abs() < SUPPORT_EPS)
        };
        let kept = usize::try_from(before).ok().filter(|i| holds(self, *i));
        match kept.or_else(|| (0..N_RIDES).find(|i| holds(self, *i))) {
            Some(i) => self.ride = i as i8,
            None => leave_ground(state),
        }
    }
}

/// El jugador esta parado sobre un columpio (los vagones no se atraviesan hacia abajo).
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    state.grounded && usize::try_from(g.ride).ok().filter(|&i| i < N_SEATS).is_some_and(|i| g.seat(i).is_some())
}

/// Abajo + salto sobre un columpio: cae hacia el suelo sin volver a aterrizar en el mismo asiento.
pub fn drop_through(state: &mut GameState) {
    let g = game(state);
    if !usize::try_from(g.ride).ok().filter(|&i| i < N_SEATS).is_some_and(|i| g.seat(i).is_some()) {
        return;
    }
    g.ignore_ride = g.ride;
    g.ride = -1;
    state.grounded = false;
    state.y_norm = 0.0;
    state.ground_y = FLOOR;
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    g.before_player(state);
    *game(state) = g;
}
