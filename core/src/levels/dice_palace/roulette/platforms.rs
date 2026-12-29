//! `DicePalaceRouletteLevelPlatform`: cuatro fichas rosas que se parrean. El parry las voltea y se puede estar encima
//! `platformOpenDuration`; luego vuelven a ser boton.
use super::*;

pub const N_CHIPS: usize = 4;
pub const Y: f32 = 10.0;
/// (x, `isOffset`): las corridas llevan los clips `A`; las otras, los `B`.
pub const PLACES: [(f32, bool); N_CHIPS] = [(-392.0, false), (-143.0, true), (107.0, false), (384.0, true)];
/// `CircleCollider2D` del boton.
pub const RADIUS: f32 = 60.67;
/// `BoxCollider2D` de `Platform` a escala 1.
const HALF: (f32, f32) = (79.0, 16.0);
/// Separacion con la que el motor deja al jugador sobre una tapa (Steam: parado en 26,0025).
const SKIN: f32 = 0.0025;

pub const IDLE: u8 = 0;
/// `*_Transition`: crece de 0,83 a 1 en 7 cuadros.
pub const FLIP: u8 = 1;
/// `*_Boil`: volteada.
pub const OPEN: u8 = 2;
/// `*_Transition_Reverse` (el mismo clip al reves).
pub const BACK: u8 = 3;
/// Segundos de cada clip; `IDLE` dura uno mas en las corridas.
const LENS: [f32; 4] = [25.0 / 24.0, 8.0 / 24.0, 6.0 / 24.0, 8.0 / 24.0];
const GROW: f32 = 7.0 / 24.0;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Chip {
    /// Segundos en el clip.
    pub t: f32,
    left: u16,
    pub clip: u8,
    /// `!enabled`: es plataforma.
    pub open: bool,
    /// El boton estaba encendido en la fisica de este cuadro.
    pub armed: bool,
}

impl Chip {
    pub fn new() -> Chip {
        // `Idle_*` empieza 0,1 s despues de cargar la escena
        Chip { t: MINI_LEAD - 0.1, left: 0, clip: IDLE, open: false, armed: true }
    }

    /// Los clips volteados apagan el `CircleCollider2D` (curva `m_Enabled`) hasta que vuelve `Idle_*`.
    pub fn ready(&self) -> bool {
        self.clip == IDLE && !self.open
    }

    /// `OnParryPostPause`.
    pub fn flip(&mut self, secs: f32) {
        (self.open, self.armed, self.left) = (true, false, wait_frames(secs));
        (self.clip, self.t) = (FLIP, 0.0);
    }

    pub fn step(&mut self, offset: bool, dt: f32) {
        self.armed = self.ready();
        if self.open {
            self.left = self.left.saturating_sub(1);
            self.open = self.left > 0;
        }
        if self.clip == OPEN && !self.open {
            (self.clip, self.t) = (BACK, 0.0);
            return;
        }
        let len = LENS[self.clip as usize] + if offset && self.clip == IDLE { 1.0 / 24.0 } else { 0.0 };
        let Some(rest) = lap(&mut self.t, dt, len) else { return };
        match self.clip {
            FLIP => (self.clip, self.t) = (OPEN, rest),
            BACK => (self.clip, self.t) = (IDLE, rest),
            _ => {}
        }
    }

    /// Fija lo que falta para que se cierre.
    #[cfg(test)]
    pub fn left_for(&mut self, frames: u16) {
        self.left = frames;
    }

    /// Semiejes de la plataforma mientras se puede estar encima.
    pub fn half(&self) -> Option<(f32, f32)> {
        let u = if self.clip == FLIP { (self.t / GROW).min(1.0) } else { 1.0 };
        let scale = 0.83 + 0.17 * u * u * (3.0 - 2.0 * u);
        self.open.then_some((HALF.0 * scale, HALF.1 * scale))
    }
}

/// Tapa de la ficha `i`.
fn plate(i: usize, (hw, hh): (f32, f32)) -> MovingPlatform {
    MovingPlatform::new(PLACES[i].0, Y + hh + SKIN, hw)
}

impl RouletteState {
    fn surface(&self, i: usize) -> Option<MovingPlatform> {
        Some(plate(i, self.chips.get(i)?.half()?))
    }

    /// Ficha rosa al alcance del parry.
    pub(super) fn chip_near(&self, px: f32, py: f32) -> Option<usize> {
        let near = |i: &usize| circle_box(px, py, PARRY_RADIUS + RADIUS, PLACES[*i].0, Y, 0.0, 0.0);
        (0..N_CHIPS).filter(|i| self.chips[*i].armed).find(near)
    }

    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let mut rider = self.rider;
        rider.after_player(state, N_CHIPS, FLOOR, |i| self.surface(i));
        self.rider = rider;
    }
}

pub fn platforms_before_player(state: &mut GameState) {
    let g = *game_ref(state);
    let mut rider = g.rider;
    // si se acaba de cerrar bajo sus pies, el motor lo nota despues de moverse: un cuadro mas a la misma altura (f156)
    let under = rider.riding(N_CHIPS).filter(|_| state.grounded);
    let surface = |i| g.surface(i).or_else(|| (under == Some(i)).then(|| plate(i, HALF)));
    rider.before_player(state, N_CHIPS, FLOOR, surface);
    game(state).rider = rider;
}

pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, N_CHIPS, |i| g.surface(i))
}

pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, N_CHIPS, FLOOR);
    game(state).rider = rider;
}
