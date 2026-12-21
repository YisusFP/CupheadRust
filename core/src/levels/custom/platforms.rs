//! Las plataformas frente al motor del jugador: sobre cual esta parado, cuando lo suelta y como baja de ellas.
//!
//! Orden esperado por cuadro: `before_player` -> motor del jugador -> `after_player` (al principio de `tick`).
//! Las plataformas son de un solo sentido (se atraviesan desde abajo) y el aterrizaje sigue `HandleRaycasts`:
//! alcance horizontal `half_w + 25.01` y tapa hasta 20 px por encima de los pies (`MovingPlatform::try_land`).
use super::super::pit;
use super::super::platform::LAND_TOLERANCE;
use super::state::CustomState;
use super::timeline::in_phase;
use crate::types::GameState;

/// Si la altura del suelo del jugador coincide con la tapa a menos de esto, esa plataforma lo sostiene.
const SUPPORT_EPS: f32 = 0.1;

/// El jugador deja de estar apoyado (`LeaveGround(true)`): cae con la ventana de coyote abierta.
fn leave_ground(state: &mut GameState, floor: f32) {
    crate::player::reset_super_and_ex(state);
    state.grounded = false;
    state.y_norm = 0.0;
    state.ground_y = floor;
    state.jump_timer = -crate::player::COYOTE_TIME;
}

impl CustomState {
    /// Plataforma sobre la que va el jugador (el indice debe existir: un buffer en ceros no lleva a nadie).
    fn riding(&self) -> Option<usize> {
        let i = self.ride;
        (i >= 0 && (i as usize) < self.spec().active_plats().len()).then_some(i as usize)
    }

    /// La plataforma `i` existe ahora: es de la fase actual o, durante la pausa de transicion, de la que termina.
    pub fn plat_on(&self, i: usize) -> bool {
        let Some(s) = self.spec().active_plats().get(i) else { return false };
        in_phase(s.phase_mask, self.life.phase) || (self.transition > 0.0 && in_phase(s.phase_mask, self.old_phase))
    }

    /// La plataforma `i` existe y alcanza a quien esta en `x`.
    fn holds(&self, i: usize, x: f32) -> bool {
        self.plat_on(i) && self.plats[i].in_reach(x)
    }

    /// Plataforma que el jugador acaba de atravesar hacia abajo y que no debe volver a sostenerlo.
    fn ignoring(&self) -> Option<usize> {
        let i = self.ignore_plat;
        (i >= 0 && (i as usize) < self.spec().active_plats().len()).then_some(i as usize)
    }

    /// Se puede bajar de una plataforma con abajo + salto: el jugador esta parado sobre una.
    pub fn can_drop_through(&self, state: &GameState) -> bool {
        state.grounded && self.riding().is_some_and(|i| self.plat_on(i))
    }

    /// Abajo + salto: el jugador cae atravesando la plataforma donde esta parado hasta el suelo del nivel.
    /// Sin `ignore_plat`, `try_land` la volveria a elegir al cuadro siguiente y el jugador se quedaria pegado.
    pub fn drop_through(&mut self, state: &mut GameState) {
        let Some(i) = self.riding() else { return };
        self.ignore_plat = i as i8;
        self.ride = -1;
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = self.floor();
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
        if state.grounded && self.riding().is_none() {
            leave_ground(state, self.floor()); // apoyado en el foso: no hay suelo que lo sostenga
        }
        if pit::before_player(state, self.spec().arena.ground_y) {
            self.ignore_plat = -1;
        }
    }

    /// Antes de mover al jugador: lo lleva con la plataforma donde esta parado y fija el suelo bajo sus pies.
    /// En el aire elige la tapa mas alta que lo sostiene, salvo la que acaba de atravesar.
    pub(super) fn before_player(&mut self, state: &mut GameState) {
        self.check_pit(state);
        let (x, y, grounded) = (state.x, state.y, state.grounded);
        let floor = self.floor();
        let mut gy = floor;
        let mut fall = false;
        if grounded {
            self.ignore_plat = -1;
            if let Some(i) = self.riding() {
                if self.holds(i, x) {
                    gy = self.plats[i].top_y();
                } else {
                    self.ride = -1;
                    fall = true;
                }
            }
        } else {
            // la plataforma atravesada se suelta al quedar fuera de alcance o 20 px (estricto) bajo su tapa
            if let Some(j) = self.ignoring() {
                let p = &self.plats[j];
                if !self.holds(j, x) || y < p.top_y() - LAND_TOLERANCE {
                    self.ignore_plat = -1;
                }
            }
            for i in 0..self.spec().active_plats().len() {
                if i as i8 == self.ignore_plat || !self.plat_on(i) {
                    continue;
                }
                if let Some(top) = self.plats[i].try_land(x, y) {
                    gy = gy.max(top);
                }
            }
        }
        state.ground_y = gy;
        if fall {
            leave_ground(state, floor);
        } else if let (true, Some(i)) = (grounded, self.riding()) {
            self.plats[i].carry_player(state);
        }
    }

    /// Despues de mover al jugador: anota sobre que plataforma quedo, o lo suelta si no lo sostiene ninguna
    /// (camino fuera del borde, `HandleRaycasts` -> `LeaveGround(true)`).
    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let (x, ground_y) = (state.x, state.ground_y);
        let floor = self.floor();
        let prev = self.riding();
        self.ride = -1;
        // el suelo manda (no `y`: al aterrizar los pies pueden estar hasta 20 px bajo la tapa)
        if !state.grounded || ground_y <= floor + SUPPORT_EPS {
            return;
        }
        let n = self.spec().active_plats().len();
        let supports = |g: &Self, i: usize| g.holds(i, x) && (ground_y - g.plats[i].top_y()).abs() < SUPPORT_EPS;
        // prefiere la que ya lo llevaba; si no, la primera que lo sostenga (p. ej. una vecina a la misma altura)
        match prev.filter(|&i| supports(self, i)).or_else(|| (0..n).find(|&i| supports(self, i))) {
            Some(i) => self.ride = i as i8,
            None => leave_ground(state, floor),
        }
    }
}
