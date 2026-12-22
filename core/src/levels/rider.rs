//! El jugador sobre superficies de un solo sentido: sobre cual va parado, cuando lo suelta y como baja de ellas.
//!
//! `Rider` son dos indices que guarda el nivel; las superficies (`MovingPlatform`) siguen siendo suyas y se las pide con
//! una funcion `surface(i)`, que da `None` si esa no existe ahora mismo. Orden de cada cuadro, el mismo de flor y ranas:
//!
//! ```text
//! fn platforms_before_player(state) {            // hook: antes del motor (y otra vez al ir cayendo)
//!     rider.before_player(state, N, SUELO, |i| self.superficie(i));
//! }
//! fn update(state, dt) {                         // hook: despues del motor
//!     rider.after_player(state, N, SUELO, |i| self.superficie(i));
//!     // .. y ahora si, mover las superficies
//! }
//! ```
//! El aterrizaje sigue `LevelPlayerMotor.HandleRaycasts` (`MovingPlatform::try_land`): se atraviesan desde abajo y
//! sostienen hasta 25.01 px fuera de su borde. Para bajar con abajo + salto, el motor pregunta `can_drop_through` y llama a
//! `drop_through`.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::platform::{LAND_TOLERANCE, MovingPlatform};
use crate::types::GameState;

/// Si la altura del suelo del jugador coincide con la tapa a menos de esto, esa superficie lo sostiene.
const SUPPORT_EPS: f32 = 0.1;

/// `LevelPlayerMotor.LeaveGround(true)`: deja de estar apoyado y cae hacia `floor` con la ventana de coyote abierta.
pub fn leave_ground(state: &mut GameState, floor: f32) {
    crate::player::reset_super_and_ex(state);
    state.grounded = false;
    state.y_norm = 0.0;
    state.ground_y = floor;
    state.jump_timer = -crate::player::COYOTE_TIME;
}

/// Sobre que superficie va el jugador. En los metodos, `n` es cuantas tiene el nivel y `floor` la altura de su suelo.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Rider {
    /// La que lo sostiene (-1 = ninguna).
    pub ride: i8,
    /// La que acaba de atravesar hacia abajo, que no debe volver a sostenerlo (-1 = ninguna).
    pub ignore: i8,
}

impl Default for Rider {
    fn default() -> Self {
        Rider::NONE
    }
}

/// Un indice fuera de la lista (tambien el 0 de un nivel sin superficies) no lleva a nadie.
fn index(i: i8, n: usize) -> Option<usize> {
    usize::try_from(i).ok().filter(|i| *i < n)
}

impl Rider {
    pub const NONE: Rider = Rider { ride: -1, ignore: -1 };

    /// La superficie que lo sostiene.
    pub fn riding(&self, n: usize) -> Option<usize> {
        index(self.ride, n)
    }

    /// Se olvida de todas (el nivel lanza al jugador por los aires, o cambia las superficies).
    pub fn clear(&mut self) {
        *self = Rider::NONE;
    }

    /// Antes de mover al jugador: lo lleva con la superficie donde va parado y fija el suelo bajo sus pies. En el aire
    /// elige la tapa mas alta que lo sostiene, salvo la que acaba de atravesar.
    pub fn before_player(
        &mut self,
        state: &mut GameState,
        n: usize,
        floor: f32,
        surface: impl Fn(usize) -> Option<MovingPlatform>,
    ) {
        if state.grounded {
            self.ignore = -1;
            match self.riding(n).map(&surface) {
                Some(Some(p)) => p.carry_player(state),
                Some(None) => {
                    self.ride = -1;
                    leave_ground(state, floor); // la que lo llevaba ya no esta
                }
                None => state.ground_y = floor,
            }
            return;
        }
        // la atravesada se suelta al quedar fuera de alcance o 20 px (estricto) bajo su tapa
        if let Some(j) = index(self.ignore, n) {
            let near = |p: MovingPlatform| p.in_reach(state.x) && state.y >= p.top_y() - LAND_TOLERANCE;
            if !surface(j).is_some_and(near) {
                self.ignore = -1;
            }
        }
        let free = (0..n).filter(|i| *i as i8 != self.ignore);
        let tops = free.filter_map(|i| surface(i)?.try_land(state.x, state.y));
        state.ground_y = tops.fold(floor, f32::max);
    }

    /// Despues de mover al jugador, y antes de mover las superficies: anota sobre cual quedo, o lo suelta si no lo
    /// sostiene ninguna (camino fuera del borde).
    pub fn after_player(
        &mut self,
        state: &mut GameState,
        n: usize,
        floor: f32,
        surface: impl Fn(usize) -> Option<MovingPlatform>,
    ) {
        let before = self.riding(n);
        self.ride = -1;
        // el suelo manda (no `y`: al aterrizar los pies pueden estar hasta 20 px bajo la tapa)
        if !state.grounded || state.ground_y <= floor + SUPPORT_EPS {
            return;
        }
        let holds = |i: &usize| {
            surface(*i).is_some_and(|p| p.in_reach(state.x) && (state.ground_y - p.top_y()).abs() < SUPPORT_EPS)
        };
        // prefiere la que ya lo llevaba; si no, la primera que lo sostenga (p. ej. una vecina a la misma altura)
        match before.filter(holds).or_else(|| (0..n).find(holds)) {
            Some(i) => self.ride = i as i8,
            None => leave_ground(state, floor),
        }
    }

    /// Esta parado sobre una de las primeras `n` superficies: las que se pueden atravesar hacia abajo.
    pub fn can_drop_through(
        &self,
        state: &GameState,
        n: usize,
        surface: impl Fn(usize) -> Option<MovingPlatform>,
    ) -> bool {
        state.grounded && self.riding(n).is_some_and(|i| surface(i).is_some())
    }

    /// Abajo + salto: cae atravesando la superficie donde va parado. Sin `ignore`, `try_land` la volveria a elegir al
    /// cuadro siguiente y el jugador se quedaria pegado.
    pub fn drop_through(&mut self, state: &mut GameState, n: usize, floor: f32) {
        let Some(i) = self.riding(n) else { return };
        *self = Rider { ride: -1, ignore: i as i8 };
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = floor;
    }
}

#[cfg(test)]
mod tests;
