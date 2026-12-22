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
/// Steam: en el primer cuadro esta en -18.1 yendo a la izquierda.
const START_X: f32 = -14.8;
/// `PlatformingLevelPlatformSag`: tapa con el jugador encima y al bajarse (ya no vuelve arriba), y sus duraciones
/// (212544 f84 -> f108 y f115 -> f156).
pub const TOP_RIDDEN: f32 = -34.0 + 22.0;
pub const TOP_LEFT: f32 = -26.0 + 22.0;
const DOWN_SECS: f32 = 0.4;
const UP_SECS: f32 = 0.6;

/// Tween de la altura; `secs` 0 = aun no la han pisado.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Sag {
    ridden: bool,
    from: f32,
    t: f32,
    secs: f32,
}

fn out_bounce(k: f32) -> f32 {
    let (k, base) = if k < 1.0 / 2.75 {
        (k, 0.0)
    } else if k < 2.0 / 2.75 {
        (k - 1.5 / 2.75, 0.75)
    } else if k < 2.5 / 2.75 {
        (k - 2.25 / 2.75, 0.9375)
    } else {
        (k - 2.625 / 2.75, 0.984375)
    };
    7.5625 * k * k + base
}

impl Sag {
    pub(super) fn step(&mut self, ridden: bool, y: f32, dt: f32) -> f32 {
        if ridden != self.ridden {
            let secs = if ridden { DOWN_SECS } else { UP_SECS };
            *self = Sag { ridden, from: y, t: 0.0, secs };
        }
        if self.secs <= 0.0 {
            return y;
        }
        self.t += dt;
        let goal = if self.ridden { TOP_RIDDEN } else { TOP_LEFT };
        self.from + (goal - self.from) * out_bounce((self.t / self.secs).min(1.0))
    }
}

pub fn platform() -> MovingPlatform {
    MovingPlatform::new(START_X, TOP, HALF_W)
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
        p.y = self.sag.step(self.rider.ride >= 0, p.y, dt);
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
