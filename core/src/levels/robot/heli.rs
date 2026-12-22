//! Fase 2: la cabeza voladora cruza la pantalla de lado a lado y lanza una bomba mientras esta fuera
//! (`RobotLevelHelihead.horizontalMovement_cr` y `attack_cr`; posiciones de la traza 232817).
use super::props::HELI_HEIGHTS;
use super::*;

/// Extremos del centro de la caja: donde reaparece a cada lado y donde se da la vuelta.
const LEFT_X: f32 = -950.8;
const RIGHT_X: f32 = 902.2;
const TURN_X: f32 = 940.0;
/// La caja va desplazada del `transform` segun hacia donde mire.
const BOX_DY: f32 = 233.0;
pub const HELI_HALF: (f32, f32) = (104.25, 72.9);
/// Cuadros fuera de pantalla antes de soltar la bomba, y su desplazamiento.
const BOMB_AT: u32 = 7;
const BOMB_DX: f32 = 93.0;
/// Recta inicial de esas bombas (4 s).
const BOMB_STRAIGHT: u32 = 240;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Heli {
    /// Centro de la caja.
    pub x: f32,
    /// `transform.y`.
    pub y: f32,
    /// +1 hacia la derecha.
    pub dir: f32,
    /// Cuadros parado fuera de pantalla.
    wait: u32,
    idle: u32,
    pub height: u8,
    /// Vida que le queda antes de que llegue el Dr. Kahl (0.1 del total).
    pub hp: f32,
}

impl Heli {
    pub fn on(&self) -> bool {
        self.wait == 0
    }

    pub fn box_(&self) -> (f32, f32, f32, f32) {
        (self.x, self.y - self.dir * BOX_DY, HELI_HALF.0, HELI_HALF.1)
    }
}

impl RobotState {
    pub(super) fn start_heli(&mut self, state: &mut GameState) {
        self.enter(HELI);
        let height = rand_int(&mut state.rng, 0, HELI_HEIGHTS.len() as i32) as u8;
        let wait = frames(self.props().heli_wait) - 2;
        let y = LEVEL_GROUND + HELI_HEIGHTS[height as usize];
        self.heli = Heli { x: LEFT_X, y, dir: 1.0, wait, idle: 0, height, hp: 0.1 * self.props().total };
    }

    pub(super) fn step_heli(&mut self) {
        let p = self.props();
        let h = &mut self.heli;
        if h.wait > 0 {
            h.wait -= 1;
            h.idle += 1;
            if h.idle == BOMB_AT {
                let (x, y, deg) = (h.x - h.dir * BOMB_DX, h.y + h.dir * 12.0, if h.dir > 0.0 { 0.0 } else { 180.0 });
                self.spawn_bomb(x, y, deg, BOMB_STRAIGHT);
            }
            return;
        }
        h.x += h.dir * p.heli_speed / 60.0;
        if h.x * h.dir >= TURN_X {
            h.x = if h.dir > 0.0 { RIGHT_X } else { LEFT_X };
            h.dir = -h.dir;
            h.height = (h.height + 1) % HELI_HEIGHTS.len() as u8;
            h.y = LEVEL_GROUND + HELI_HEIGHTS[h.height as usize];
            h.wait = frames(p.heli_wait);
            h.idle = 0;
        }
    }
}
