//! La plataforma de la entrada (`BaronessLevelPlatform`): va y viene a 200 px/s y el jugador va montado (`Rider`).
//!
//! `can_drop_through` y `drop_through` quedan listas; `player/update.rs` todavia no las llama para este nivel.
use super::*;

/// `YPosition` -15 mas la mitad de su caja de 184.67 x 44.
pub const TOP: f32 = -15.0 + 22.0;
pub const HALF_W: f32 = 92.335;
const SPEED: f32 = 200.0;
/// `-640 + LeftBoundaryOffset` y `Level.Right - RightBoundaryOffset`.
pub const LEFT_END: f32 = -640.0 + 180.0;
pub const RIGHT_END: f32 = RIGHT - 400.0;
const SAG: f32 = 8.0;
/// Rapidez del hundimiento (aproximada: el prefab no la expone).
const SAG_SPEED: f32 = 40.0;

pub fn platform() -> MovingPlatform {
    MovingPlatform::new(-312.0, TOP, HALF_W).with_sag(SAG, SAG_SPEED)
}

impl BaronessState {
    pub(super) fn step_platform(&mut self, dt: f32) {
        let goal = if self.platform_right { RIGHT_END } else { LEFT_END };
        let p = &mut self.platform;
        let x = p.x + (goal - p.x).clamp(-SPEED * dt, SPEED * dt);
        if x == goal {
            self.platform_right = !self.platform_right;
        }
        // `step` sin tween guarda la posicion anterior para `delta`
        p.step(dt);
        p.x = x;
        p.step_sag(dt, self.rider.ride >= 0);
    }

    fn surface(&self, i: usize) -> Option<MovingPlatform> {
        (i == 0).then_some(self.platform)
    }

    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let mut rider = self.rider;
        rider.after_player(state, 1, FLOOR, |i| self.surface(i));
        self.rider = rider;
    }
}

#[allow(dead_code)]
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, 1, |i| g.surface(i))
}

#[allow(dead_code)]
pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, 1, FLOOR);
    game(state).rider = rider;
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    let mut rider = g.rider;
    rider.before_player(state, 1, FLOOR, |i| g.surface(i));
    g.rider = rider;
    *game(state) = g;
}
