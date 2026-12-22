//! Las plataformas de un nivel de datos frente al motor del jugador: cuales existen en cada fase, y el foso.
//!
//! Orden esperado por cuadro: `before_player` -> motor del jugador -> `after_player` (al principio de `tick`). Las reglas
//! para subirse, viajar y bajar son las de `Rider` (`levels/rider.rs`).
use super::super::pit;
use super::super::platform::MovingPlatform;
use super::super::rider::leave_ground;
use super::state::CustomState;
use super::timeline::in_phase;
use crate::types::GameState;

impl CustomState {
    /// Cuantas plataformas tiene el nivel.
    fn n_plats(&self) -> usize {
        self.spec().active_plats().len()
    }

    /// La plataforma `i` existe ahora: es de la fase actual o, durante la pausa de transicion, de la que termina.
    pub fn plat_on(&self, i: usize) -> bool {
        let Some(s) = self.spec().active_plats().get(i) else { return false };
        in_phase(s.phase_mask, self.life.phase) || (self.transition > 0.0 && in_phase(s.phase_mask, self.old_phase))
    }

    /// La plataforma `i`, si existe y alcanza a quien esta en `x` (tambien suelta a quien ya va montado: en el ultimo
    /// borde de una que se le adelanta, cae un cuadro antes).
    fn under(&self, i: usize, x: f32) -> Option<MovingPlatform> {
        (self.plat_on(i) && self.plats[i].in_reach(x)).then(|| self.plats[i])
    }

    /// Se puede bajar de una plataforma con abajo + salto: el jugador esta parado sobre una.
    pub fn can_drop_through(&self, state: &GameState) -> bool {
        self.rider.can_drop_through(state, self.n_plats(), |i| self.plat_on(i).then(|| self.plats[i]))
    }

    /// Abajo + salto: el jugador cae atravesando la plataforma donde esta parado hasta el suelo del nivel.
    pub fn drop_through(&mut self, state: &mut GameState) {
        let (n, floor) = (self.n_plats(), self.floor());
        self.rider.drop_through(state, n, floor);
    }

    /// Suelo del nivel para el motor; sobre un foso no hay donde aterrizar.
    fn floor(&self) -> f32 {
        let a = &self.spec().arena;
        if a.hazard_floor { pit::no_floor(a.ground_y) } else { a.ground_y }
    }

    /// Suelo de peligro, una vez por cuadro y antes del motor (como `LevelPit.FixedUpdate`).
    fn check_pit(&mut self, state: &mut GameState) {
        if !self.spec().arena.hazard_floor || !core::mem::take(&mut self.pit_check) {
            return;
        }
        if state.grounded && self.rider.riding(self.n_plats()).is_none() {
            leave_ground(state, self.floor()); // apoyado en el foso: no hay suelo que lo sostenga
        }
        if pit::before_player(state, self.spec().arena.ground_y) {
            self.rider.ignore = -1;
        }
    }

    /// Antes de mover al jugador (`Rider::before_player`), despues de revisar el foso.
    pub(super) fn before_player(&mut self, state: &mut GameState) {
        self.check_pit(state);
        let (mut rider, x) = (self.rider, state.x);
        rider.before_player(state, self.n_plats(), self.floor(), |i| self.under(i, x));
        self.rider = rider;
    }

    /// Despues de mover al jugador (`Rider::after_player`).
    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let (mut rider, x) = (self.rider, state.x);
        rider.after_player(state, self.n_plats(), self.floor(), |i| self.under(i, x));
        self.rider = rider;
    }
}
